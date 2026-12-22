// ring_buffer.h - Two-level ring buffer with read-write lock for heatmap and snapshot storage
#pragma once

#include <deque>
#include <mutex>
#include <shared_mutex>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>

#ifndef _WINDOWS_
typedef unsigned long DWORD;
#endif

struct ProcessInfo {
    DWORD       pid     = 0;
    uint32_t    name_id = 0;   // index into the global NamePool (was std::string name)
    double      cpu_pct         = 0.0;
    double      mem_mb          = 0.0;
    double      io_read_bps     = -1.0;
    double      io_write_bps    = -1.0;
};

struct HeatmapEntry {
    time_t timestamp    = 0;
    double cpu_pct      = 0.0;
    double mem_pct      = 0.0;
    double gpu_pct      = -1.0;   // -1 = counter unavailable
    double dpc_pct      = -1.0;   // % DPC Time (driver deferred work)
    double irq_pct      = -1.0;   // % Interrupt Time (hardware ISR)
    double disk_read_bps  = -1.0;
    double disk_write_bps = -1.0;
    double disk_resp_r_ms = -1.0; // Avg. Disk sec/Read in ms (_Total)
    double disk_resp_w_ms = -1.0; // Avg. Disk sec/Write in ms (_Total)
    uint32_t busy_disk_id = 0;    // NamePool id of busiest physical disk label
    double busy_disk_ms   = -1.0; // that disk's worst response in ms
    double net_up_bps   = -1.0;
    double net_down_bps = -1.0;
};

struct SystemSnapshot {
    time_t timestamp = 0;
    double cpu_pct   = 0.0;
    double mem_pct   = 0.0;
    double gpu_pct   = -1.0;
    double dpc_pct   = -1.0;
    double irq_pct   = -1.0;
    double disk_read_bps  = -1.0;
    double disk_write_bps = -1.0;
    double disk_resp_r_ms = -1.0;
    double disk_resp_w_ms = -1.0;
    uint32_t busy_disk_id = 0;
    double busy_disk_ms   = -1.0;
    double net_up_bps   = -1.0;
    double net_down_bps = -1.0;
    std::vector<ProcessInfo> processes;
};

// A detected lag spike: timestamp, kind ("cpu"/"disk"/"mem"/"gpu"), and a
// human-readable detail. Events are kept in a bounded ring by the server.
struct LagEvent {
    time_t timestamp = 0;
    std::string kind;
    std::string detail;
    double value = 0.0;
};

class RingBuffer {
public:
    explicit RingBuffer(size_t heatmap_capacity = 86400,
                        size_t snapshot_capacity = 3600)
        : heatmap_capacity_(heatmap_capacity),
          snapshot_capacity_(snapshot_capacity) {}

    void push(SystemSnapshot snapshot) {
        std::unique_lock lock(mutex_);

        HeatmapEntry entry;
        entry.timestamp     = snapshot.timestamp;
        entry.cpu_pct       = snapshot.cpu_pct;
        entry.mem_pct       = snapshot.mem_pct;
        entry.gpu_pct       = snapshot.gpu_pct;
        entry.dpc_pct       = snapshot.dpc_pct;
        entry.irq_pct       = snapshot.irq_pct;
        entry.disk_read_bps  = snapshot.disk_read_bps;
        entry.disk_write_bps = snapshot.disk_write_bps;
        entry.disk_resp_r_ms = snapshot.disk_resp_r_ms;
        entry.disk_resp_w_ms = snapshot.disk_resp_w_ms;
        entry.busy_disk_id = snapshot.busy_disk_id;
        entry.busy_disk_ms = snapshot.busy_disk_ms;
        entry.net_up_bps   = snapshot.net_up_bps;
        entry.net_down_bps = snapshot.net_down_bps;

        if (heatmap_data_.size() >= heatmap_capacity_) {
            heatmap_data_.pop_front();
        }
        heatmap_data_.push_back(std::move(entry));

        if (snapshot_data_.size() >= snapshot_capacity_) {
            snapshot_data_.pop_front();
        }
        snapshot_data_.push_back(std::move(snapshot));
    }

    void push_snapshot_only(SystemSnapshot snapshot) {
        std::unique_lock lock(mutex_);
        if (snapshot_data_.size() >= snapshot_capacity_) {
            snapshot_data_.pop_front();
        }
        snapshot_data_.push_back(std::move(snapshot));
    }

    void push_heatmap_only(HeatmapEntry entry) {
        std::unique_lock lock(mutex_);
        if (heatmap_data_.size() >= heatmap_capacity_) {
            heatmap_data_.pop_front();
        }
        heatmap_data_.push_back(std::move(entry));
    }

    std::vector<HeatmapEntry> get_heatmap_range(time_t from, time_t to) const {
        std::shared_lock lock(mutex_);
        std::vector<HeatmapEntry> result;
        for (const auto& e : heatmap_data_) {
            if (e.timestamp >= from && e.timestamp <= to) {
                result.push_back(e);
            }
        }
        return result;
    }

    std::vector<HeatmapEntry> get_all_heatmap() const {
        std::shared_lock lock(mutex_);
        return std::vector<HeatmapEntry>(heatmap_data_.begin(), heatmap_data_.end());
    }

    const SystemSnapshot* find_nearest_snapshot(time_t t, int max_delta_seconds = 120) const {
        std::shared_lock lock(mutex_);
        if (snapshot_data_.empty()) return nullptr;

        auto it = std::lower_bound(snapshot_data_.begin(), snapshot_data_.end(), t,
            [](const SystemSnapshot& s, time_t val) {
                return s.timestamp < val;
            });

        if (it == snapshot_data_.end()) {
            it = std::prev(it);
        } else if (it != snapshot_data_.begin()) {
            auto prev_it = std::prev(it);
            if (t - prev_it->timestamp <= it->timestamp - t) {
                it = prev_it;
            }
        }

        if (std::abs(static_cast<long long>(it->timestamp - t)) <= max_delta_seconds) {
            return &(*it);
        }
        return nullptr;
    }

    time_t oldest_heatmap_time() const {
        std::shared_lock lock(mutex_);
        if (heatmap_data_.empty()) return 0;
        return heatmap_data_.front().timestamp;
    }

    time_t newest_heatmap_time() const {
        std::shared_lock lock(mutex_);
        if (heatmap_data_.empty()) return 0;
        return heatmap_data_.back().timestamp;
    }

    time_t oldest_snapshot_time() const {
        std::shared_lock lock(mutex_);
        if (snapshot_data_.empty()) return 0;
        return snapshot_data_.front().timestamp;
    }

    time_t newest_snapshot_time() const {
        std::shared_lock lock(mutex_);
        if (snapshot_data_.empty()) return 0;
        return snapshot_data_.back().timestamp;
    }

    const SystemSnapshot* earliest_snapshot() const {
        std::shared_lock lock(mutex_);
        if (snapshot_data_.empty()) return nullptr;
        return &snapshot_data_.front();
    }

    struct HeatmapAverage {
        double cpu_pct      = 0.0;
        double mem_pct      = 0.0;
        double gpu_pct      = -1.0;
        double dpc_pct      = -1.0;
        double irq_pct      = -1.0;
        double disk_read_bps  = -1.0;
        double disk_write_bps = -1.0;
        double disk_resp_r_ms = -1.0;
        double disk_resp_w_ms = -1.0;
        uint32_t busy_disk_id = 0;
        double busy_disk_ms   = -1.0;
        double net_up_bps   = -1.0;
        double net_down_bps = -1.0;
        int    count        = 0;
    };

    HeatmapAverage average_heatmap_range(time_t from, time_t to) const {
        std::shared_lock lock(mutex_);
        HeatmapAverage avg;
        double sum_cpu = 0, sum_mem = 0, sum_gpu = 0, sum_dr = 0, sum_dw = 0, sum_nu = 0, sum_nd = 0;
        double sum_drr = 0, sum_drw = 0;
        int gpu_count = 0, dr_count = 0, dw_count = 0, nu_count = 0, nd_count = 0, drr_count = 0, drw_count = 0;
        for (const auto& e : heatmap_data_) {
            if (e.timestamp < from) continue;
            if (e.timestamp > to) break;
            sum_cpu += e.cpu_pct;
            sum_mem += e.mem_pct;
            if (e.gpu_pct >= 0) { sum_gpu += e.gpu_pct; gpu_count++; }
            if (e.dpc_pct > avg.dpc_pct) avg.dpc_pct = e.dpc_pct;
            if (e.irq_pct > avg.irq_pct) avg.irq_pct = e.irq_pct;
            if (e.disk_read_bps >= 0) { sum_dr += e.disk_read_bps; dr_count++; }
            if (e.disk_write_bps >= 0) { sum_dw += e.disk_write_bps; dw_count++; }
            if (e.disk_resp_r_ms >= 0) { sum_drr += e.disk_resp_r_ms; drr_count++; }
            if (e.disk_resp_w_ms >= 0) { sum_drw += e.disk_resp_w_ms; drw_count++; }
            if (e.busy_disk_ms > avg.busy_disk_ms) { avg.busy_disk_ms = e.busy_disk_ms; avg.busy_disk_id = e.busy_disk_id; }
            if (e.net_up_bps >= 0) { sum_nu += e.net_up_bps; nu_count++; }
            if (e.net_down_bps >= 0) { sum_nd += e.net_down_bps; nd_count++; }
            avg.count++;
        }
        if (avg.count > 0) {
            avg.cpu_pct = sum_cpu / avg.count;
            avg.mem_pct = sum_mem / avg.count;
            avg.gpu_pct        = (gpu_count > 0) ? sum_gpu / gpu_count : -1.0;
            avg.disk_read_bps  = (dr_count > 0)  ? sum_dr / dr_count  : -1.0;
            avg.disk_write_bps = (dw_count > 0) ? sum_dw / dw_count : -1.0;
            avg.disk_resp_r_ms = (drr_count > 0) ? sum_drr / drr_count : -1.0;
            avg.disk_resp_w_ms = (drw_count > 0) ? sum_drw / drw_count : -1.0;
            avg.net_up_bps   = (nu_count > 0)  ? sum_nu / nu_count  : -1.0;
            avg.net_down_bps = (nd_count > 0) ? sum_nd / nd_count : -1.0;
        }
        return avg;
    }

    size_t heatmap_size() const {
        std::shared_lock lock(mutex_);
        return heatmap_data_.size();
    }

    size_t snapshot_size() const {
        std::shared_lock lock(mutex_);
        return snapshot_data_.size();
    }

    size_t latest_process_count() const {
        std::shared_lock lock(mutex_);
        if (snapshot_data_.empty()) return 0;
        return snapshot_data_.back().processes.size();
    }

private:
    std::deque<HeatmapEntry>  heatmap_data_;
    std::deque<SystemSnapshot> snapshot_data_;
    size_t heatmap_capacity_;
    size_t snapshot_capacity_;
    mutable std::shared_mutex mutex_;
};