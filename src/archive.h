// archive.h - Long-term on-disk history archive (layer 2).
//
// Keeps up to N days of system metrics + top active processes at a coarse
// interval (default 10s), in a compact float32 format. Stays entirely on disk;
// only a lightweight timestamp->offset index lives in memory (~1MB for 7 days).
// Queries locate a record by binary search on the index and fseek-read one
// record, so history length never inflates RAM usage.
#pragma once

#include "ring_buffer.h"
#include <string>
#include <vector>
#include <mutex>
#include <cstdint>

struct ArchiveEntry {
    time_t timestamp = 0;
    double cpu_pct = -1.0, mem_pct = -1.0, gpu_pct = -1.0;
    double dpc_pct = -1.0, irq_pct = -1.0;
    double disk_read_bps = -1.0, disk_write_bps = -1.0;
    double disk_resp_r_ms = -1.0, disk_resp_w_ms = -1.0;
    uint32_t busy_disk_id = 0;
    double busy_disk_ms = -1.0;
    double net_up_bps = -1.0, net_down_bps = -1.0;
    std::vector<ProcessInfo> processes;  // top N active processes only
};

struct ArchiveRange {
    time_t oldest = 0;
    time_t newest = 0;
    size_t count = 0;
    int interval_seconds = 10;
};

class Archive {
public:
    Archive(const std::string& data_dir, int retention_days, size_t top_processes);
    ~Archive();

    bool open();
    void close();

    // Write one snapshot if at least interval_seconds elapsed since last write.
    // Returns true when a record was actually written.
    bool write_if_due(const SystemSnapshot& snap);

    // Query helpers (thread-safe, disk-backed, do not touch in-memory ring).
    ArchiveRange range() const;
    std::vector<ArchiveEntry> read_range(time_t from, time_t to, size_t max_points) const;
    bool read_nearest(time_t t, ArchiveEntry& out) const;

    // Drop records older than retention_days. Called occasionally.
    void trim_if_due(time_t now);

private:
    struct IndexItem { time_t ts; long offset; };

    std::string dir_;
    std::string path_;
    int retention_days_;
    int interval_seconds_ = 10;
    size_t top_n_;

    mutable std::mutex mutex_;
    FILE* file_ = nullptr;
    std::vector<IndexItem> index_;
    time_t last_write_ = 0;
    time_t last_trim_ = 0;

    std::string archive_path() const;
    bool rebuild_index();
    bool append_record(const ArchiveEntry& e);
    bool read_record_at(long offset, ArchiveEntry& out) const;
    bool trim_locked(time_t now);
};
