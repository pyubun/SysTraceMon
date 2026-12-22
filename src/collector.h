// collector.h - System resource collector using Windows API (CPU, memory, disk IO, per-process stats)
#pragma once

#include "ring_buffer.h"
#include <windows.h>
#include <psapi.h>
#include <pdh.h>
#include <atomic>
#include <thread>
#include <unordered_map>
#include <functional>

struct LagEvent;
class IconCache;

struct CollectorConfig {
    int interval_ms = 1000;
    size_t max_processes = 500;
};

class Persistence;

class Collector {
public:
    explicit Collector(RingBuffer& buffer, CollectorConfig config = {},
                       Persistence* persist = nullptr);
    ~Collector();

    void start();
    void stop();

    // Called when a lag spike is detected. Set by the server before start().
    void set_event_callback(std::function<void(const LagEvent&)> cb) { event_cb_ = std::move(cb); }
    void set_snapshot_callback(std::function<void(const SystemSnapshot&)> cb) { snapshot_cb_ = std::move(cb); }
    void set_icon_cache(IconCache* cache) { icon_cache_ = cache; }

private:
    void run();
    void collect_once();

    static uint64_t filetime_to_uint64(const FILETIME& ft);

    RingBuffer& buffer_;
    CollectorConfig config_;
    std::atomic<bool> running_{false};
    std::thread thread_;

    struct SystemCpuSample {
        uint64_t idle   = 0;
        uint64_t kernel = 0;
        uint64_t user   = 0;
    };

    struct ProcessCpuContext {
        DWORD pid;
        uint32_t name_id = 0;
        uint64_t prev_kernel_time = 0;
        uint64_t prev_user_time   = 0;
        uint64_t prev_read_bytes  = 0;
        uint64_t prev_write_bytes = 0;
        bool has_io_baseline      = false;
    };

    struct NetInterfaceSample {
        uint64_t bytes_sent     = 0;
        uint64_t bytes_received = 0;
    };

    SystemCpuSample prev_sys_cpu_{};
    bool first_sample_ = true;

    PDH_HQUERY pdh_query_ = nullptr;
    PDH_HCOUNTER pdh_counter_read_ = nullptr;
    PDH_HCOUNTER pdh_counter_write_ = nullptr;
    PDH_HCOUNTER pdh_counter_drr_ = nullptr;  // Avg. Disk sec/Read (_Total)
    PDH_HCOUNTER pdh_counter_drw_ = nullptr;  // Avg. Disk sec/Write (_Total)
    bool first_disk_sample_ = true;
    bool disk_io_available_ = true;
    bool disk_resp_available_ = true;

    // Per-physical-disk response counters (wildcard instances like "0 c: d:").
    PDH_HQUERY disk_detail_query_ = nullptr;
    PDH_HCOUNTER disk_detail_read_ = nullptr;   // \PhysicalDisk(*)\Avg. Disk sec/Read
    PDH_HCOUNTER disk_detail_write_ = nullptr;  // \PhysicalDisk(*)\Avg. Disk sec/Write
    bool disk_detail_available_ = true;

    // GPU utilization via PDH "\GPU Engine(*)\Utilization Percentage".
    // Windows reports one instance per engine per process (e.g. gpueng_0_1_1234_engtype_3D).
    // We aggregate by engtype and take the busiest engine's value, matching Task Manager.
    PDH_HQUERY gpu_query_ = nullptr;
    PDH_HCOUNTER gpu_counter_ = nullptr;
    bool gpu_available_ = true;

    // DPC / interrupt time via PDH "% DPC Time" / "% Interrupt Time".
    // Separate query so a slow/failed provider never blocks the disk counters.
    PDH_HQUERY cpu_time_query_ = nullptr;
    PDH_HCOUNTER dpc_counter_ = nullptr;
    PDH_HCOUNTER irq_counter_ = nullptr;
    bool cpu_time_available_ = true;

    NetInterfaceSample prev_net_{};
    bool first_net_sample_ = true;

    std::unordered_map<DWORD, ProcessCpuContext> proc_contexts_;

    // Lag spike detection state
    std::function<void(const LagEvent&)> event_cb_;
    std::function<void(const SystemSnapshot&)> snapshot_cb_;
    time_t last_event_time_ = 0;
    double prev_cpu_for_spike_ = -1.0;

    Persistence* persistence_ = nullptr;
    IconCache* icon_cache_ = nullptr;

    bool query_disk_io(double& read_bps, double& write_bps);
    bool query_disk_response(double& read_ms, double& write_ms);
    // Find the busiest physical disk. Returns its label (e.g. "0 (C: D:)") and
    // worst response time in ms. Label id is interned into NamePool.
    bool query_busiest_disk(uint32_t& name_id, double& resp_ms);
    bool query_gpu(double& gpu_pct);
    bool query_cpu_time(double& dpc_pct, double& irq_pct);
    bool query_network(double& up_bps, double& down_bps);
    void detect_spikes(time_t now, double cpu_pct, double mem_pct, double drr_ms, double drw_ms,
                       uint32_t busy_disk_id, double busy_disk_ms, double dpc_pct);
    std::string get_process_name(DWORD pid);
};