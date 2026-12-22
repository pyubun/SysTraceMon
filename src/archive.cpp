// archive.cpp - Compact disk-backed long-term history. See archive.h.
#include "archive.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <sys/stat.h>

namespace {

constexpr uint32_t ARCH_MAGIC = 0x56484153;  // "SAVH"
constexpr uint32_t ARCH_VERSION = 1;

// Fixed header per record (packed). All numeric metrics stored as float32.
#pragma pack(push, 1)
struct ArchHeader {
    uint32_t magic;
    uint32_t version;
    int64_t  timestamp;
    float    cpu_pct, mem_pct, gpu_pct, dpc_pct, irq_pct;
    float    disk_read_bps, disk_write_bps;
    float    disk_resp_r_ms, disk_resp_w_ms;
    uint32_t busy_disk_id;
    float    busy_disk_ms;
    float    net_up_bps, net_down_bps;
    uint16_t proc_count;
};
#pragma pack(pop)

// Per-process packed record: pid + name_id + 4 float metrics.
#pragma pack(push, 1)
struct ArchProc {
    uint32_t pid;
    uint32_t name_id;
    float    cpu_pct, mem_mb, io_read_bps, io_write_bps;
};
#pragma pack(pop)

constexpr size_t ARCH_FILE_HEADER = 8;
constexpr size_t ARCH_REC_HEADER = sizeof(ArchHeader);
constexpr size_t ARCH_PROC_SIZE = sizeof(ArchProc);

float to_f(double v) {
    if (v < 0 || !std::isfinite(v)) return -1.0f;
    return static_cast<float>(v);
}
double to_d(float v) {
    if (v < 0 || !std::isfinite(v)) return -1.0;
    return static_cast<double>(v);
}

bool dir_exists(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && (st.st_mode & S_IFDIR);
}

// Score processes by "activeness" so the archive keeps the ones that could
// explain a slowdown: CPU + IO throughput (MB/s weighted to be comparable).
double activity_score(const ProcessInfo& p) {
    double score = p.cpu_pct;
    if (p.io_read_bps > 0) score += p.io_read_bps / 1048576.0 * 8.0;
    if (p.io_write_bps > 0) score += p.io_write_bps / 1048576.0 * 8.0;
    return score;
}

}  // namespace

Archive::Archive(const std::string& data_dir, int retention_days, size_t top_processes)
    : dir_(data_dir),
      retention_days_(retention_days > 0 ? retention_days : 7),
      top_n_(top_processes > 0 ? top_processes : 50) {
    path_ = archive_path();
}

Archive::~Archive() { close(); }

std::string Archive::archive_path() const {
    return dir_ + "\\systrace_archive.bin";
}

bool Archive::open() {
    if (!dir_exists(dir_)) {
        // Best-effort create; caller usually already created data_dir.
        std::string cmd = "mkdir \"" + dir_ + "\"";
        std::system(cmd.c_str());
    }
    std::lock_guard<std::mutex> lock(mutex_);
    file_ = fopen(path_.c_str(), "r+b");
    if (!file_) {
        file_ = fopen(path_.c_str(), "w+b");
        if (!file_) return false;
        uint32_t hdr[2] = {ARCH_MAGIC, ARCH_VERSION};
        fwrite(hdr, 1, ARCH_FILE_HEADER, file_);
        fflush(file_);
    } else {
        uint32_t hdr[2] = {0, 0};
        if (fread(hdr, 1, ARCH_FILE_HEADER, file_) != ARCH_FILE_HEADER ||
            hdr[0] != ARCH_MAGIC || hdr[1] != ARCH_VERSION) {
            // Incompatible or corrupt: rebuild from scratch.
            fclose(file_);
            file_ = fopen(path_.c_str(), "w+b");
            if (!file_) return false;
            uint32_t fresh[2] = {ARCH_MAGIC, ARCH_VERSION};
            fwrite(fresh, 1, ARCH_FILE_HEADER, file_);
            fflush(file_);
        }
    }
    return rebuild_index();
}

void Archive::close() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (file_) { fflush(file_); fclose(file_); file_ = nullptr; }
}

bool Archive::rebuild_index() {
    index_.clear();
    if (!file_) return false;
    fseek(file_, 0, SEEK_END);
    long file_size = ftell(file_);
    if (file_size < static_cast<long>(ARCH_FILE_HEADER)) return true;

    fseek(file_, ARCH_FILE_HEADER, SEEK_SET);
    long pos = ARCH_FILE_HEADER;
    ArchHeader h{};
    while (pos + static_cast<long>(ARCH_REC_HEADER) <= file_size) {
        if (fread(&h, 1, ARCH_REC_HEADER, file_) != ARCH_REC_HEADER) break;
        if (h.magic != ARCH_MAGIC || h.version != ARCH_VERSION) break;
        long rec_size = static_cast<long>(ARCH_REC_HEADER) + static_cast<long>(h.proc_count) * static_cast<long>(ARCH_PROC_SIZE);
        if (rec_size < static_cast<long>(ARCH_REC_HEADER) || pos + rec_size > file_size) break;
        index_.push_back({static_cast<time_t>(h.timestamp), pos});
        pos += rec_size;
        fseek(file_, pos, SEEK_SET);
    }
    return true;
}

bool Archive::append_record(const ArchiveEntry& e) {
    if (!file_) return false;
    ArchHeader h{};
    h.magic = ARCH_MAGIC;
    h.version = ARCH_VERSION;
    h.timestamp = static_cast<int64_t>(e.timestamp);
    h.cpu_pct = to_f(e.cpu_pct);
    h.mem_pct = to_f(e.mem_pct);
    h.gpu_pct = to_f(e.gpu_pct);
    h.dpc_pct = to_f(e.dpc_pct);
    h.irq_pct = to_f(e.irq_pct);
    h.disk_read_bps = to_f(e.disk_read_bps);
    h.disk_write_bps = to_f(e.disk_write_bps);
    h.disk_resp_r_ms = to_f(e.disk_resp_r_ms);
    h.disk_resp_w_ms = to_f(e.disk_resp_w_ms);
    h.busy_disk_id = e.busy_disk_id;
    h.busy_disk_ms = to_f(e.busy_disk_ms);
    h.net_up_bps = to_f(e.net_up_bps);
    h.net_down_bps = to_f(e.net_down_bps);
    size_t n = e.processes.size() > top_n_ ? top_n_ : e.processes.size();
    h.proc_count = static_cast<uint16_t>(n);

    fseek(file_, 0, SEEK_END);
    long pos = ftell(file_);
    if (fwrite(&h, 1, ARCH_REC_HEADER, file_) != ARCH_REC_HEADER) return false;
    std::vector<ArchProc> buf(n);
    for (size_t i = 0; i < n; ++i) {
        const auto& p = e.processes[i];
        buf[i].pid = p.pid;
        buf[i].name_id = p.name_id;
        buf[i].cpu_pct = to_f(p.cpu_pct);
        buf[i].mem_mb = to_f(p.mem_mb);
        buf[i].io_read_bps = to_f(p.io_read_bps);
        buf[i].io_write_bps = to_f(p.io_write_bps);
    }
    if (n > 0 && fwrite(buf.data(), ARCH_PROC_SIZE, n, file_) != n) return false;
    fflush(file_);
    index_.push_back({e.timestamp, pos});
    return true;
}

bool Archive::write_if_due(const SystemSnapshot& snap) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!file_) return false;
    if (last_write_ > 0 && snap.timestamp - last_write_ < interval_seconds_) return false;

    ArchiveEntry e;
    e.timestamp = snap.timestamp;
    e.cpu_pct = snap.cpu_pct; e.mem_pct = snap.mem_pct; e.gpu_pct = snap.gpu_pct;
    e.dpc_pct = snap.dpc_pct; e.irq_pct = snap.irq_pct;
    e.disk_read_bps = snap.disk_read_bps; e.disk_write_bps = snap.disk_write_bps;
    e.disk_resp_r_ms = snap.disk_resp_r_ms; e.disk_resp_w_ms = snap.disk_resp_w_ms;
    e.busy_disk_id = snap.busy_disk_id; e.busy_disk_ms = snap.busy_disk_ms;
    e.net_up_bps = snap.net_up_bps; e.net_down_bps = snap.net_down_bps;

    // Keep the most active processes.
    std::vector<const ProcessInfo*> sorted;
    sorted.reserve(snap.processes.size());
    for (const auto& p : snap.processes) sorted.push_back(&p);
    std::sort(sorted.begin(), sorted.end(), [](const ProcessInfo* a, const ProcessInfo* b) {
        return activity_score(*a) > activity_score(*b);
    });
    size_t n = sorted.size() > top_n_ ? top_n_ : sorted.size();
    e.processes.reserve(n);
    for (size_t i = 0; i < n; ++i) e.processes.push_back(*sorted[i]);

    bool ok = append_record(e);
    if (ok) last_write_ = snap.timestamp;
    return ok;
}

bool Archive::read_record_at(long offset, ArchiveEntry& out) const {
    if (!file_) return false;
    ArchHeader h{};
    fseek(file_, offset, SEEK_SET);
    if (fread(&h, 1, ARCH_REC_HEADER, file_) != ARCH_REC_HEADER) return false;
    if (h.magic != ARCH_MAGIC || h.version != ARCH_VERSION) return false;

    out = ArchiveEntry{};
    out.timestamp = static_cast<time_t>(h.timestamp);
    out.cpu_pct = to_d(h.cpu_pct); out.mem_pct = to_d(h.mem_pct); out.gpu_pct = to_d(h.gpu_pct);
    out.dpc_pct = to_d(h.dpc_pct); out.irq_pct = to_d(h.irq_pct);
    out.disk_read_bps = to_d(h.disk_read_bps); out.disk_write_bps = to_d(h.disk_write_bps);
    out.disk_resp_r_ms = to_d(h.disk_resp_r_ms); out.disk_resp_w_ms = to_d(h.disk_resp_w_ms);
    out.busy_disk_id = h.busy_disk_id; out.busy_disk_ms = to_d(h.busy_disk_ms);
    out.net_up_bps = to_d(h.net_up_bps); out.net_down_bps = to_d(h.net_down_bps);

    size_t n = h.proc_count;
    if (n > 0) {
        std::vector<ArchProc> buf(n);
        if (fread(buf.data(), ARCH_PROC_SIZE, n, file_) != n) return false;
        out.processes.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            ProcessInfo p;
            p.pid = buf[i].pid; p.name_id = buf[i].name_id;
            p.cpu_pct = to_d(buf[i].cpu_pct); p.mem_mb = to_d(buf[i].mem_mb);
            p.io_read_bps = to_d(buf[i].io_read_bps); p.io_write_bps = to_d(buf[i].io_write_bps);
            out.processes.push_back(p);
        }
    }
    return true;
}

ArchiveRange Archive::range() const {
    std::lock_guard<std::mutex> lock(mutex_);
    ArchiveRange r;
    r.interval_seconds = interval_seconds_;
    r.count = index_.size();
    if (!index_.empty()) {
        r.oldest = index_.front().ts;
        r.newest = index_.back().ts;
    }
    return r;
}

bool Archive::read_nearest(time_t t, ArchiveEntry& out) const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (index_.empty()) return false;
    size_t lo = 0, hi = index_.size();
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (index_[mid].ts < t) lo = mid + 1; else hi = mid;
    }
    size_t best = 0;
    if (lo == 0) best = 0;
    else if (lo >= index_.size()) best = index_.size() - 1;
    else {
        long d_prev = static_cast<long>(t - index_[lo - 1].ts);
        long d_next = static_cast<long>(index_[lo].ts - t);
        best = (d_prev <= d_next) ? lo - 1 : lo;
    }
    return read_record_at(index_[best].offset, out);
}

std::vector<ArchiveEntry> Archive::read_range(time_t from, time_t to, size_t max_points) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<ArchiveEntry> out;
    if (index_.empty()) return out;

    // Collect index positions within [from, to].
    std::vector<size_t> picked;
    for (size_t i = 0; i < index_.size(); ++i) {
        if (index_[i].ts >= from && index_[i].ts <= to) picked.push_back(i);
    }
    if (picked.empty()) return out;
    // Downsample to max_points evenly.
    if (picked.size() > max_points) {
        std::vector<size_t> ds;
        ds.reserve(max_points);
        for (size_t i = 0; i < max_points; ++i) {
            size_t idx = static_cast<size_t>(i * picked.size() / max_points);
            ds.push_back(picked[idx]);
        }
        picked.swap(ds);
    }
    out.reserve(picked.size());
    for (size_t i : picked) {
        ArchiveEntry e;
        if (read_record_at(index_[i].offset, e)) out.push_back(std::move(e));
    }
    return out;
}

bool Archive::trim_locked(time_t now) {
    if (!file_) return false;
    time_t cutoff = now - static_cast<time_t>(retention_days_) * 86400;
    size_t drop = 0;
    while (drop < index_.size() && index_[drop].ts < cutoff) ++drop;
    if (drop == 0) return false;

    // Rewrite file keeping records from index_[drop] onward.
    std::string tmp = path_ + ".tmp";
    FILE* tf = fopen(tmp.c_str(), "w+b");
    if (!tf) return false;
    uint32_t hdr[2] = {ARCH_MAGIC, ARCH_VERSION};
    fwrite(hdr, 1, ARCH_FILE_HEADER, tf);
    std::vector<IndexItem> new_index;
    new_index.reserve(index_.size() - drop);
    for (size_t i = drop; i < index_.size(); ++i) {
        ArchiveEntry e;
        if (!read_record_at(index_[i].offset, e)) continue;
        long new_off = ftell(tf);
        ArchHeader h{};
        h.magic = ARCH_MAGIC; h.version = ARCH_VERSION;
        h.timestamp = static_cast<int64_t>(e.timestamp);
        h.cpu_pct = to_f(e.cpu_pct); h.mem_pct = to_f(e.mem_pct); h.gpu_pct = to_f(e.gpu_pct);
        h.dpc_pct = to_f(e.dpc_pct); h.irq_pct = to_f(e.irq_pct);
        h.disk_read_bps = to_f(e.disk_read_bps); h.disk_write_bps = to_f(e.disk_write_bps);
        h.disk_resp_r_ms = to_f(e.disk_resp_r_ms); h.disk_resp_w_ms = to_f(e.disk_resp_w_ms);
        h.busy_disk_id = e.busy_disk_id; h.busy_disk_ms = to_f(e.busy_disk_ms);
        h.net_up_bps = to_f(e.net_up_bps); h.net_down_bps = to_f(e.net_down_bps);
        h.proc_count = static_cast<uint16_t>(e.processes.size() > top_n_ ? top_n_ : e.processes.size());
        fwrite(&h, 1, ARCH_REC_HEADER, tf);
        std::vector<ArchProc> buf(h.proc_count);
        for (size_t k = 0; k < h.proc_count; ++k) {
            const auto& p = e.processes[k];
            buf[k].pid = p.pid; buf[k].name_id = p.name_id;
            buf[k].cpu_pct = to_f(p.cpu_pct); buf[k].mem_mb = to_f(p.mem_mb);
            buf[k].io_read_bps = to_f(p.io_read_bps); buf[k].io_write_bps = to_f(p.io_write_bps);
        }
        if (h.proc_count > 0) fwrite(buf.data(), ARCH_PROC_SIZE, h.proc_count, tf);
        new_index.push_back({e.timestamp, new_off});
    }
    fflush(tf);
    fclose(tf);
    fclose(file_);
    file_ = fopen(path_.c_str(), "w+b");
    FILE* src = fopen(tmp.c_str(), "rb");
    if (file_ && src) {
        char buf[65536];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), src)) > 0) fwrite(buf, 1, n, file_);
        fclose(src);
        fflush(file_);
    }
    remove(tmp.c_str());
    index_.swap(new_index);
    return true;
}

void Archive::trim_if_due(time_t now) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (last_trim_ > 0 && now - last_trim_ < 3600) return;  // at most hourly
    last_trim_ = now;
    trim_locked(now);
}
