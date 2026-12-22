// persistence.cpp - Binary append-log persistence implementation
#include "persistence.h"
#include "name_pool.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <sys/stat.h>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

constexpr uint32_t HEAT_MAGIC = 0x4D485453; // "STHM"
constexpr uint32_t SNAP_MAGIC = 0x4E535453; // "STSN"
constexpr uint32_t NAME_MAGIC = 0x4D414E53; // "SNAM"
// v2 added gpu_pct; v3 added disk response; v4 interns process names; v5 adds
// busiest physical disk (name_id + response ms); v6 adds dpc_pct + irq_pct.
// Old files are rejected.
constexpr uint32_t FILE_VERSION = 6;

#pragma pack(push, 1)
struct HeatHeader {
    uint32_t magic;
    uint32_t version;
    uint32_t interval_ms;
    uint32_t reserved;
};

struct HeatRecord {
    int64_t  timestamp;
    double   cpu_pct;
    double   mem_pct;
    double   gpu_pct;
    double   dpc_pct;
    double   irq_pct;
    double   disk_read_bps;
    double   disk_write_bps;
    double   disk_resp_r_ms;
    double   disk_resp_w_ms;
    uint32_t busy_disk_id;
    double   busy_disk_ms;
    double   net_up_bps;
    double   net_down_bps;
};

struct SnapFixedHeader {
    int64_t  timestamp;
    double   cpu_pct;
    double   mem_pct;
    double   gpu_pct;
    double   dpc_pct;
    double   irq_pct;
    double   disk_read_bps;
    double   disk_write_bps;
    double   disk_resp_r_ms;
    double   disk_resp_w_ms;
    uint32_t busy_disk_id;
    double   busy_disk_ms;
    double   net_up_bps;
    double   net_down_bps;
    uint32_t proc_count;
};
#pragma pack(pop)

constexpr size_t HEAT_HEADER_SIZE = sizeof(HeatHeader);
constexpr size_t HEAT_RECORD_SIZE = sizeof(HeatRecord);
constexpr size_t SNAP_HEADER_SIZE = sizeof(HeatHeader);
constexpr size_t SNAP_FIXED_SIZE  = sizeof(SnapFixedHeader);

bool dir_exists(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0 && (info.st_mode & S_IFDIR);
}

bool make_dir(const std::string& path) {
#ifdef _WIN32
    return CreateDirectoryA(path.c_str(), nullptr) || GetLastError() == ERROR_ALREADY_EXISTS;
#else
    return mkdir(path.c_str(), 0755) == 0 || errno == EEXIST;
#endif
}

std::string exe_dir() {
#ifdef _WIN32
    char buf[MAX_PATH];
    DWORD len = GetModuleFileNameA(nullptr, buf, MAX_PATH);
    if (len == 0) return ".";
    std::string full(buf, len);
    size_t pos = full.find_last_of("\\/");
    return (pos != std::string::npos) ? full.substr(0, pos) : ".";
#else
    return ".";
#endif
}

} // namespace

std::string Persistence::heat_path() const {
    return dir_ + "\\systrace_heatmap.bin";
}

std::string Persistence::snap_path() const {
    return dir_ + "\\systrace_snapshots.bin";
}

std::string Persistence::name_path() const {
    return dir_ + "\\systrace_nametable.bin";
}

// Name table: header(magic,version,count) + repeated (id:uint32, len:uint16, name bytes).
void Persistence::load_name_table() {
    FILE* f = fopen(name_path().c_str(), "rb");
    if (!f) return;
    uint32_t magic = 0, version = 0, count = 0;
    if (fread(&magic, 1, 4, f) != 4 || fread(&version, 1, 4, f) != 4 || fread(&count, 1, 4, f) != 4) {
        fclose(f);
        return;
    }
    if (magic != NAME_MAGIC || version != FILE_VERSION || count > 100000) {
        fclose(f);
        return;
    }
    std::vector<std::pair<uint32_t, std::string>> items;
    items.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t id; uint16_t len;
        if (fread(&id, 1, 4, f) != 4 || fread(&len, 1, 2, f) != 2) break;
        if (len > 512) break;
        std::string name(len, '\0');
        if (len && fread(&name[0], 1, len, f) != len) break;
        items.emplace_back(id, name);
    }
    fclose(f);
    if (!items.empty()) names().load(items);
}

void Persistence::save_name_table() {
    auto items = names().entries();
    if (items.empty()) return;
    FILE* f = fopen(name_path().c_str(), "wb");
    if (!f) return;
    uint32_t magic = NAME_MAGIC, version = FILE_VERSION, count = static_cast<uint32_t>(items.size());
    fwrite(&magic, 1, 4, f);
    fwrite(&version, 1, 4, f);
    fwrite(&count, 1, 4, f);
    for (const auto& kv : items) {
        uint32_t id = kv.first;
        uint16_t len = static_cast<uint16_t>(kv.second.size() > 512 ? 512 : kv.second.size());
        fwrite(&id, 1, 4, f);
        fwrite(&len, 1, 2, f);
        if (len) fwrite(kv.second.data(), 1, len, f);
    }
    fclose(f);
}

Persistence::Persistence(const std::string& data_dir,
                         int interval_ms,
                         size_t heatmap_capacity,
                         size_t snapshot_capacity)
    : interval_ms_(interval_ms),
      heatmap_cap_(heatmap_capacity),
      snapshot_cap_(snapshot_capacity) {
    if (data_dir.empty()) {
        dir_ = exe_dir();
    } else {
        dir_ = data_dir;
    }
}

Persistence::~Persistence() {
    close_files();
}

bool Persistence::open_files() {
    if (!dir_exists(dir_)) {
        make_dir(dir_);
    }

    // Open an existing data file; if its header magic/version doesn't match the
    // current record layout, truncate and write a fresh header so old v2/v1 data
    // can never be misread as v3 (which would misalign every field).
    auto open_or_reset = [this](const std::string& path, uint32_t magic, FILE** out) {
        FILE* f = fopen(path.c_str(), "r+b");
        if (f) {
            HeatHeader hdr{};
            bool valid = (fread(&hdr, 1, HEAT_HEADER_SIZE, f) == HEAT_HEADER_SIZE)
                      && hdr.magic == magic && hdr.version == FILE_VERSION;
            if (!valid) {
                fprintf(stderr, "[SysTrace] Resetting incompatible data file: %s\n", path.c_str());
                f = freopen(path.c_str(), "w+b", f);
                if (!f) return false;
                HeatHeader fresh{magic, FILE_VERSION, static_cast<uint32_t>(interval_ms_), 0};
                fwrite(&fresh, 1, HEAT_HEADER_SIZE, f);
                fflush(f);
            }
        } else {
            f = fopen(path.c_str(), "w+b");
            if (f) {
                HeatHeader fresh{magic, FILE_VERSION, static_cast<uint32_t>(interval_ms_), 0};
                fwrite(&fresh, 1, HEAT_HEADER_SIZE, f);
                fflush(f);
            }
        }
        *out = f;
        return f != nullptr;
    };

    if (!open_or_reset(heat_path(), HEAT_MAGIC, &heat_file_)) return false;
    if (!open_or_reset(snap_path(), SNAP_MAGIC, &snap_file_)) {
        fclose(heat_file_);
        heat_file_ = nullptr;
        return false;
    }

    fseek(heat_file_, 0, SEEK_END);
    fseek(snap_file_, 0, SEEK_END);
    load_name_table();  // rebuild the interned name pool before snapshot recovery
    return true;
}

void Persistence::close_files() {
    if (names().dirty()) save_name_table();
    if (heat_file_) { fflush(heat_file_); fclose(heat_file_); heat_file_ = nullptr; }
    if (snap_file_) { fflush(snap_file_); fclose(snap_file_); snap_file_ = nullptr; }
}

bool Persistence::read_heatmap_record(FILE* f, HeatmapEntry& e) {
    HeatRecord rec;
    size_t n = fread(&rec, 1, HEAT_RECORD_SIZE, f);
    if (n != HEAT_RECORD_SIZE) return false;
    e.timestamp      = static_cast<time_t>(rec.timestamp);
    e.cpu_pct        = rec.cpu_pct;
    e.mem_pct        = rec.mem_pct;
    e.gpu_pct        = rec.gpu_pct;
    e.dpc_pct        = rec.dpc_pct;
    e.irq_pct        = rec.irq_pct;
    e.disk_read_bps  = rec.disk_read_bps;
    e.disk_write_bps = rec.disk_write_bps;
    e.disk_resp_r_ms = rec.disk_resp_r_ms;
    e.disk_resp_w_ms = rec.disk_resp_w_ms;
    e.busy_disk_id = rec.busy_disk_id;
    e.busy_disk_ms = rec.busy_disk_ms;
    e.net_up_bps     = rec.net_up_bps;
    e.net_down_bps   = rec.net_down_bps;
    return true;
}

bool Persistence::write_heatmap_record(FILE* f, const HeatmapEntry& e) {
    HeatRecord rec;
    rec.timestamp      = static_cast<int64_t>(e.timestamp);
    rec.cpu_pct        = e.cpu_pct;
    rec.mem_pct        = e.mem_pct;
    rec.gpu_pct        = e.gpu_pct;
    rec.dpc_pct        = e.dpc_pct;
    rec.irq_pct        = e.irq_pct;
    rec.disk_read_bps  = e.disk_read_bps;
    rec.disk_write_bps = e.disk_write_bps;
    rec.disk_resp_r_ms = e.disk_resp_r_ms;
    rec.disk_resp_w_ms = e.disk_resp_w_ms;
    rec.busy_disk_id = e.busy_disk_id;
    rec.busy_disk_ms = e.busy_disk_ms;
    rec.net_up_bps     = e.net_up_bps;
    rec.net_down_bps   = e.net_down_bps;
    return fwrite(&rec, 1, HEAT_RECORD_SIZE, f) == HEAT_RECORD_SIZE;
}

bool Persistence::read_snapshot_record(FILE* f, SystemSnapshot& s) {
    SnapFixedHeader fh;
    size_t n = fread(&fh, 1, SNAP_FIXED_SIZE, f);
    if (n != SNAP_FIXED_SIZE) return false;

    if (fh.proc_count > 2000) return false;

    s.timestamp      = static_cast<time_t>(fh.timestamp);
    s.cpu_pct        = fh.cpu_pct;
    s.mem_pct        = fh.mem_pct;
    s.gpu_pct        = fh.gpu_pct;
    s.dpc_pct        = fh.dpc_pct;
    s.irq_pct        = fh.irq_pct;
    s.disk_read_bps  = fh.disk_read_bps;
    s.disk_write_bps = fh.disk_write_bps;
    s.disk_resp_r_ms = fh.disk_resp_r_ms;
    s.disk_resp_w_ms = fh.disk_resp_w_ms;
    s.busy_disk_id = fh.busy_disk_id;
    s.busy_disk_ms = fh.busy_disk_ms;
    s.net_up_bps     = fh.net_up_bps;
    s.net_down_bps   = fh.net_down_bps;
    s.processes.clear();
    s.processes.reserve(fh.proc_count);

    for (uint32_t i = 0; i < fh.proc_count; ++i) {
        uint32_t pid, name_id;
        if (fread(&pid, 1, 4, f) != 4) return false;
        if (fread(&name_id, 1, 4, f) != 4) return false;

        double cpu, mem, ior, iow;
        if (fread(&cpu, 1, 8, f) != 8) return false;
        if (fread(&mem, 1, 8, f) != 8) return false;
        if (fread(&ior, 1, 8, f) != 8) return false;
        if (fread(&iow, 1, 8, f) != 8) return false;

        ProcessInfo pi;
        pi.pid          = pid;
        pi.name_id      = name_id;
        pi.cpu_pct      = cpu;
        pi.mem_mb       = mem;
        pi.io_read_bps  = ior;
        pi.io_write_bps = iow;
        s.processes.push_back(std::move(pi));
    }
    return true;
}

bool Persistence::write_snapshot_record(FILE* f, const SystemSnapshot& s) {
    SnapFixedHeader fh;
    fh.timestamp      = static_cast<int64_t>(s.timestamp);
    fh.cpu_pct        = s.cpu_pct;
    fh.mem_pct        = s.mem_pct;
    fh.gpu_pct        = s.gpu_pct;
    fh.dpc_pct        = s.dpc_pct;
    fh.irq_pct        = s.irq_pct;
    fh.disk_read_bps  = s.disk_read_bps;
    fh.disk_write_bps = s.disk_write_bps;
    fh.disk_resp_r_ms = s.disk_resp_r_ms;
    fh.disk_resp_w_ms = s.disk_resp_w_ms;
    fh.busy_disk_id = s.busy_disk_id;
    fh.busy_disk_ms = s.busy_disk_ms;
    fh.net_up_bps     = s.net_up_bps;
    fh.net_down_bps   = s.net_down_bps;
    fh.proc_count     = static_cast<uint32_t>(s.processes.size());

    if (fwrite(&fh, 1, SNAP_FIXED_SIZE, f) != SNAP_FIXED_SIZE) return false;

    for (const auto& p : s.processes) {
        uint32_t pid = p.pid;
        if (fwrite(&pid, 1, 4, f) != 4) return false;
        uint32_t name_id = p.name_id;
        if (fwrite(&name_id, 1, 4, f) != 4) return false;

        if (fwrite(&p.cpu_pct, 1, 8, f) != 8) return false;
        if (fwrite(&p.mem_mb, 1, 8, f) != 8) return false;
        if (fwrite(&p.io_read_bps, 1, 8, f) != 8) return false;
        if (fwrite(&p.io_write_bps, 1, 8, f) != 8) return false;
    }
    return true;
}

bool Persistence::recover(RingBuffer& buf) {
    if (!heat_file_ || !snap_file_) return false;

    // Reject files written by an older record layout. Reading v2 records with
    // the v3 struct (extra 16 bytes) silently misaligns every field.
    HeatHeader hh, sh;
    bool heat_ver_ok = false, snap_ver_ok = false;
    if (fseek(heat_file_, 0, SEEK_SET) == 0 && fread(&hh, 1, HEAT_HEADER_SIZE, heat_file_) == HEAT_HEADER_SIZE) {
        heat_ver_ok = (hh.magic == HEAT_MAGIC && hh.version == FILE_VERSION);
    }
    if (fseek(snap_file_, 0, SEEK_SET) == 0 && fread(&sh, 1, SNAP_HEADER_SIZE, snap_file_) == SNAP_HEADER_SIZE) {
        snap_ver_ok = (sh.magic == SNAP_MAGIC && sh.version == FILE_VERSION);
    }
    if (!heat_ver_ok) fprintf(stderr, "[SysTrace] Heatmap data skipped (old/incompatible format)\n");
    if (!snap_ver_ok) fprintf(stderr, "[SysTrace] Snapshot data skipped (old/incompatible format)\n");

    // === Recover heatmap ===
    fseek(heat_file_, 0, SEEK_END);
    long heat_size = ftell(heat_file_);
    if (heat_size < static_cast<long>(HEAT_HEADER_SIZE)) {
        fprintf(stderr, "[SysTrace] Heatmap file too small, skipping recovery\n");
    } else {
        long record_bytes = heat_size - static_cast<long>(HEAT_HEADER_SIZE);
        long total_records = record_bytes / static_cast<long>(HEAT_RECORD_SIZE);

        if (!heat_ver_ok) total_records = 0;  // incompatible layout: discard old data
        if (total_records > 0) {
            long skip = 0;
            if (static_cast<size_t>(total_records) > heatmap_cap_) {
                skip = total_records - static_cast<long>(heatmap_cap_);
            }

            fseek(heat_file_, static_cast<long>(HEAT_HEADER_SIZE) + skip * static_cast<long>(HEAT_RECORD_SIZE), SEEK_SET);

            int recovered = 0;
            HeatmapEntry e;
            while (read_heatmap_record(heat_file_, e)) {
                buf.push_heatmap_only(e);
                recovered++;
            }
            fprintf(stderr, "[SysTrace] Recovered %d heatmap records\n", recovered);
        }
    }

    // === Recover snapshots ===
    if (!snap_ver_ok) return true;  // incompatible layout: discard old data
    fseek(snap_file_, 0, SEEK_END);
    long snap_size = ftell(snap_file_);
    if (snap_size < static_cast<long>(SNAP_HEADER_SIZE)) {
        fprintf(stderr, "[SysTrace] Snapshot file too small, skipping recovery\n");
        return true;
    }

    // First pass: collect file offsets of all records
    fseek(snap_file_, static_cast<long>(SNAP_HEADER_SIZE), SEEK_SET);
    std::vector<long> offsets;
    long pos = static_cast<long>(SNAP_HEADER_SIZE);
    SystemSnapshot s;
    while (true) {
        long curr = ftell(snap_file_);
        if (!read_snapshot_record(snap_file_, s)) break;
        offsets.push_back(curr);
    }

    if (offsets.empty()) {
        fprintf(stderr, "[SysTrace] No valid snapshot records to recover\n");
        return true;
    }

    // Determine which records to keep (last snapshot_cap_ entries)
    size_t start_idx = 0;
    if (offsets.size() > snapshot_cap_) {
        start_idx = offsets.size() - snapshot_cap_;
    }

    // We need to re-read the kept records and push them to buffer
    // But the buffer already has heatmap data pushed above.
    // The snapshots need to go into the snapshot deque in the RingBuffer.
    // Since RingBuffer.push() adds to both heatmap and snapshot deques,
    // we need a method to add snapshot-only data.
    // For simplicity, we'll re-read the kept snapshots and push them.
    // However, this would also add duplicate heatmap entries.
    //
    // Approach: We'll add a method to RingBuffer to push snapshot-only.
    // For now, let's just push the snapshots normally - the heatmap
    // duplicates will be deduplicated by timestamp (oldest pushed first,
    // and ring buffer capacity will trim excess).

    // Actually, better approach: read all kept snapshots, then clear
    // the buffer's snapshot deque and refill it.
    // But RingBuffer doesn't expose that. Let's add a push_snapshot_only method.

    // For now, let's just note how many snapshots we recovered
    // and push them directly. The heatmap data was already pushed above
    // and the snapshot push will add heatmap entries too, but since
    // we're within capacity limits, it should be fine.

    int snap_recovered = 0;
    for (size_t i = start_idx; i < offsets.size(); ++i) {
        fseek(snap_file_, offsets[i], SEEK_SET);
        if (read_snapshot_record(snap_file_, s)) {
            buf.push_snapshot_only(std::move(s));
            snap_recovered++;
        }
    }
    fprintf(stderr, "[SysTrace] Recovered %d snapshot records (total found: %zu)\n",
            snap_recovered, offsets.size());

    return true;
}

bool Persistence::trim_heatmap() {
    if (!heat_file_) return false;

    fseek(heat_file_, 0, SEEK_END);
    long file_size = ftell(heat_file_);
    if (file_size < static_cast<long>(HEAT_HEADER_SIZE)) return false;

    long record_bytes = file_size - static_cast<long>(HEAT_HEADER_SIZE);
    long total_records = record_bytes / static_cast<long>(HEAT_RECORD_SIZE);

    if (static_cast<size_t>(total_records) <= heatmap_cap_) {
        fseek(heat_file_, 0, SEEK_END);
        return true;
    }

    long keep = static_cast<long>(heatmap_cap_);
    long skip = total_records - keep;

    // Read the records we want to keep
    fseek(heat_file_, static_cast<long>(HEAT_HEADER_SIZE) + skip * static_cast<long>(HEAT_RECORD_SIZE), SEEK_SET);
    std::vector<HeatRecord> records(keep);
    size_t read = fread(records.data(), HEAT_RECORD_SIZE, keep, heat_file_);
    if (read != static_cast<size_t>(keep)) return false;

    // Rewrite file with only kept records
    std::string tmp_path = heat_path() + ".tmp";
    FILE* tmp = fopen(tmp_path.c_str(), "wb");
    if (!tmp) return false;

    HeatHeader hdr{HEAT_MAGIC, FILE_VERSION, static_cast<uint32_t>(interval_ms_), 0};
    fwrite(&hdr, 1, HEAT_HEADER_SIZE, tmp);
    fwrite(records.data(), HEAT_RECORD_SIZE, keep, tmp);
    fflush(tmp);
    fclose(tmp);

    fclose(heat_file_);
    heat_file_ = nullptr;

#ifdef _WIN32
    DeleteFileA(heat_path().c_str());
    MoveFileA(tmp_path.c_str(), heat_path().c_str());
#else
    rename(tmp_path.c_str(), heat_path().c_str());
#endif

    heat_file_ = fopen(heat_path().c_str(), "r+b");
    fseek(heat_file_, 0, SEEK_END);
    fprintf(stderr, "[SysTrace] Trimmed heatmap file: %ld -> %ld records\n", total_records, keep);
    return true;
}

bool Persistence::trim_snapshots() {
    if (!snap_file_) return false;

    fseek(snap_file_, 0, SEEK_END);
    long file_size = ftell(snap_file_);
    if (file_size < static_cast<long>(SNAP_HEADER_SIZE)) return false;

    // First pass: find all record offsets
    fseek(snap_file_, static_cast<long>(SNAP_HEADER_SIZE), SEEK_SET);
    std::vector<long> offsets;
    SystemSnapshot s;
    while (true) {
        long curr = ftell(snap_file_);
        if (!read_snapshot_record(snap_file_, s)) break;
        offsets.push_back(curr);
    }

    if (offsets.size() <= snapshot_cap_) {
        fseek(snap_file_, 0, SEEK_END);
        return true;
    }

    size_t start_idx = offsets.size() - snapshot_cap_;

    // Rewrite file with only kept records
    std::string tmp_path = snap_path() + ".tmp";
    FILE* tmp = fopen(tmp_path.c_str(), "wb");
    if (!tmp) return false;

    HeatHeader hdr{SNAP_MAGIC, FILE_VERSION, static_cast<uint32_t>(interval_ms_), 0};
    fwrite(&hdr, 1, SNAP_HEADER_SIZE, tmp);

    for (size_t i = start_idx; i < offsets.size(); ++i) {
        fseek(snap_file_, offsets[i], SEEK_SET);
        if (read_snapshot_record(snap_file_, s)) {
            write_snapshot_record(tmp, s);
        }
    }
    fflush(tmp);
    fclose(tmp);

    fclose(snap_file_);
    snap_file_ = nullptr;

#ifdef _WIN32
    DeleteFileA(snap_path().c_str());
    MoveFileA(tmp_path.c_str(), snap_path().c_str());
#else
    rename(tmp_path.c_str(), snap_path().c_str());
#endif

    snap_file_ = fopen(snap_path().c_str(), "r+b");
    fseek(snap_file_, 0, SEEK_END);
    fprintf(stderr, "[SysTrace] Trimmed snapshot file: %zu -> %zu records\n", offsets.size(), snapshot_cap_);
    return true;
}

void Persistence::trim() {
    trim_heatmap();
    trim_snapshots();
    // Ensure file positions are at end for appending
    if (heat_file_) fseek(heat_file_, 0, SEEK_END);
    if (snap_file_) fseek(snap_file_, 0, SEEK_END);
}

void Persistence::write_heatmap(const HeatmapEntry& e) {
    if (heat_file_) {
        write_heatmap_record(heat_file_, e);
    }
}

void Persistence::write_snapshot(const SystemSnapshot& s) {
    if (snap_file_) {
        write_snapshot_record(snap_file_, s);
    }
}

void Persistence::flush_if_needed(time_t now) {
    if (now - last_flush_ < flush_interval_ms_ / 1000) return;
    if (heat_file_) fflush(heat_file_);
    if (snap_file_) fflush(snap_file_);
    if (names().dirty()) {
        save_name_table();
        names().clear_dirty();
    }
    last_flush_ = now;
}
