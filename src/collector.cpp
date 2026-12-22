// collector.cpp - System resource data collection implementation
#include "collector.h"
#include "persistence.h"
#include "icon_extractor.h"
#include "name_pool.h"

// Windows headers must be included in a specific order to avoid conflicts
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <iphlpapi.h>
#include <pdhmsg.h>
#include <chrono>
#include <cmath>
#include <set>
#include <cctype>

// Link libraries
#pragma comment(lib, "pdh.lib")
#pragma comment(lib, "iphlpapi.lib")

Collector::Collector(RingBuffer& buffer, CollectorConfig config, Persistence* persist)
    : buffer_(buffer), config_(std::move(config)), persistence_(persist) {
    // PDH query will be initialized lazily in query_disk_io()
}

Collector::~Collector() {
    stop();
    if (pdh_query_ != nullptr) {
        PdhCloseQuery(pdh_query_);
        pdh_query_ = nullptr;
    }
    if (gpu_query_ != nullptr) {
        PdhCloseQuery(gpu_query_);
        gpu_query_ = nullptr;
    }
    if (disk_detail_query_ != nullptr) {
        PdhCloseQuery(disk_detail_query_);
        disk_detail_query_ = nullptr;
    }
    if (cpu_time_query_ != nullptr) {
        PdhCloseQuery(cpu_time_query_);
        cpu_time_query_ = nullptr;
    }
}

void Collector::start() {
    if (running_.load()) return;
    running_.store(true);
    thread_ = std::thread(&Collector::run, this);
}

void Collector::stop() {
    running_.store(false);
    if (thread_.joinable()) {
        thread_.join();
    }
}

void Collector::run() {
    auto next_wake = std::chrono::steady_clock::now();
    const auto interval = std::chrono::milliseconds(config_.interval_ms);

    while (running_.load()) {
        next_wake += interval;
        collect_once();
        std::this_thread::sleep_until(next_wake);
    }
}

uint64_t Collector::filetime_to_uint64(const FILETIME& ft) {
    return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}

// detect_spikes() - Flag a lag spike when a metric crosses a user-noticeable threshold.
// A 5s cooldown prevents one stall from producing many events. Thresholds are chosen
// for desktops/laptops: >20ms disk response is where Windows starts to feel sticky.
void Collector::detect_spikes(time_t now, double cpu_pct, double mem_pct,
                              double drr_ms, double drw_ms,
                              uint32_t busy_disk_id, double busy_disk_ms,
                              double dpc_pct) {
    if (!event_cb_) return;
    const time_t COOLDOWN = 5;
    if (last_event_time_ > 0 && now - last_event_time_ < COOLDOWN) return;
    // Skip the first sample (no baseline for deltas).
    if (prev_cpu_for_spike_ < 0) { prev_cpu_for_spike_ = cpu_pct; return; }

    LagEvent ev;
    ev.timestamp = now;
    double disk_resp = (drr_ms > drw_ms) ? drr_ms : drw_ms;  // worst direction

    if (disk_resp >= 20.0) {
        ev.kind = "disk";
        ev.value = (busy_disk_ms >= 0) ? busy_disk_ms : disk_resp;
        char detail[160];
        std::string disk_label = (busy_disk_id > 0) ? names().get(busy_disk_id) : std::string("未知磁盘");
        if (busy_disk_ms >= 0) {
            snprintf(detail, sizeof(detail), "%s 响应 %.1fms（总计读 %.1f / 写 %.1f），超过 20ms 卡顿阈值",
                     disk_label.c_str(), busy_disk_ms, drr_ms, drw_ms);
        } else {
            snprintf(detail, sizeof(detail), "磁盘响应 %.1fms（读 %.1f / 写 %.1f），超过 20ms 卡顿阈值",
                     disk_resp, drr_ms, drw_ms);
        }
        ev.detail = detail;
    } else if (dpc_pct >= 10.0) {
        // High DPC time = a driver is hogging the CPU. This is the classic
        // "system stutters but Task Manager CPU% looks fine" case.
        ev.kind = "dpc";
        ev.value = dpc_pct;
        char detail[128];
        snprintf(detail, sizeof(detail), "DPC 时间 %.1f%%，超过 10%% 阈值 — 通常是网卡/显卡/杀软驱动在后台占用 CPU",
                 dpc_pct);
        ev.detail = detail;
    } else if (cpu_pct >= 80.0 && cpu_pct - prev_cpu_for_spike_ >= 25.0) {
        ev.kind = "cpu";
        ev.value = cpu_pct;
        char detail[96];
        snprintf(detail, sizeof(detail), "CPU 瞬时飙升至 %.1f%%（较上次 +%.1f）",
                 cpu_pct, cpu_pct - prev_cpu_for_spike_);
        ev.detail = detail;
    } else {
        prev_cpu_for_spike_ = cpu_pct;
        return;
    }

    prev_cpu_for_spike_ = cpu_pct;
    last_event_time_ = now;
    event_cb_(ev);
}

// query_disk_io() - Query disk read/write bytes per second using PDH (Performance Data Helper)
// PDH is the official Windows API for querying performance counters.
// We use the "\PhysicalDisk(_Total)\Disk Read Bytes/sec" and "\Disk Write Bytes/sec" counters.
bool Collector::query_disk_io(double& read_bps, double& write_bps) {
    if (!disk_io_available_) {
        read_bps = -1.0;
        write_bps = -1.0;
        return false;
    }

    if (pdh_query_ == nullptr) {
        PDH_STATUS status = PdhOpenQuery(nullptr, 0, &pdh_query_);
        if (status != ERROR_SUCCESS) {
            disk_io_available_ = false;
            read_bps = -1.0;
            write_bps = -1.0;
            return false;
        }

        status = PdhAddEnglishCounterA(pdh_query_, "\\PhysicalDisk(_Total)\\Disk Read Bytes/sec", 0, &pdh_counter_read_);
        if (status != ERROR_SUCCESS) {
            PdhCloseQuery(pdh_query_);
            pdh_query_ = nullptr;
            disk_io_available_ = false;
            read_bps = -1.0;
            write_bps = -1.0;
            return false;
        }

        status = PdhAddEnglishCounterA(pdh_query_, "\\PhysicalDisk(_Total)\\Disk Write Bytes/sec", 0, &pdh_counter_write_);
        if (status != ERROR_SUCCESS) {
            PdhCloseQuery(pdh_query_);
            pdh_query_ = nullptr;
            disk_io_available_ = false;
            read_bps = -1.0;
            write_bps = -1.0;
            return false;
        }

        // Response-time counters are optional; failure here must not kill throughput collection.
        PdhAddEnglishCounterA(pdh_query_, "\\PhysicalDisk(_Total)\\Avg. Disk sec/Read", 0, &pdh_counter_drr_);
        PdhAddEnglishCounterA(pdh_query_, "\\PhysicalDisk(_Total)\\Avg. Disk sec/Write", 0, &pdh_counter_drw_);
        if (pdh_counter_drr_ == nullptr || pdh_counter_drw_ == nullptr) {
            disk_resp_available_ = false;
        }

        // First call to PdhCollectQueryData establishes the baseline
        PdhCollectQueryData(pdh_query_);
        first_disk_sample_ = true;
        read_bps = -1.0;
        write_bps = -1.0;
        return false;
    }

    PDH_STATUS status = PdhCollectQueryData(pdh_query_);
    if (status != ERROR_SUCCESS) {
        read_bps = -1.0;
        write_bps = -1.0;
        return false;
    }

    if (first_disk_sample_) {
        first_disk_sample_ = false;
        read_bps = -1.0;
        write_bps = -1.0;
        return false;
    }

    PDH_FMT_COUNTERVALUE val_read, val_write;
    status = PdhGetFormattedCounterValue(pdh_counter_read_, PDH_FMT_DOUBLE, nullptr, &val_read);
    if (status != ERROR_SUCCESS) {
        read_bps = -1.0;
    } else {
        read_bps = val_read.doubleValue;
    }

    status = PdhGetFormattedCounterValue(pdh_counter_write_, PDH_FMT_DOUBLE, nullptr, &val_write);
    if (status != ERROR_SUCCESS) {
        write_bps = -1.0;
    } else {
        write_bps = val_write.doubleValue;
    }

    return true;
}

// query_disk_response() - Avg. Disk sec/Read and /Write, converted to milliseconds.
// This is the real "is the disk stalling" metric (throughput alone can look fine
// while a single IO queues for 200ms). Uses the query already opened by query_disk_io.
bool Collector::query_disk_response(double& read_ms, double& write_ms) {
    read_ms = -1.0;
    write_ms = -1.0;
    if (!disk_resp_available_ || pdh_query_ == nullptr) return false;
    // The first sample is a baseline; the shared query is collected in query_disk_io,
    // so by the time we get here current values are valid after the first cycle.
    if (first_disk_sample_) return false;

    PDH_FMT_COUNTERVALUE vr, vw;
    if (PdhGetFormattedCounterValue(pdh_counter_drr_, PDH_FMT_DOUBLE, nullptr, &vr) == ERROR_SUCCESS) {
        if (vr.doubleValue >= 0) read_ms = vr.doubleValue * 1000.0;  // sec -> ms
    }
    if (PdhGetFormattedCounterValue(pdh_counter_drw_, PDH_FMT_DOUBLE, nullptr, &vw) == ERROR_SUCCESS) {
        if (vw.doubleValue >= 0) write_ms = vw.doubleValue * 1000.0;
    }
    return read_ms >= 0 || write_ms >= 0;
}

// query_busiest_disk() - Find the physical disk with the worst response time.
// Windows labels PhysicalDisk instances like "0 c: d:" (physical disk 0 with
// partitions C: and D:). Response time is a physical-disk property, so all
// partitions of one disk share it; we normalize the label to "磁盘 0 (C: D:)".
bool Collector::query_busiest_disk(uint32_t& name_id, double& resp_ms) {
    name_id = 0;
    resp_ms = -1.0;
    if (!disk_detail_available_) return false;

    if (disk_detail_query_ == nullptr) {
        PDH_STATUS st = PdhOpenQuery(nullptr, 0, &disk_detail_query_);
        if (st != ERROR_SUCCESS) { disk_detail_available_ = false; return false; }
        st = PdhAddEnglishCounterA(disk_detail_query_, "\\PhysicalDisk(*)\\Avg. Disk sec/Read", 0, &disk_detail_read_);
        if (st != ERROR_SUCCESS) { PdhCloseQuery(disk_detail_query_); disk_detail_query_ = nullptr; disk_detail_available_ = false; return false; }
        st = PdhAddEnglishCounterA(disk_detail_query_, "\\PhysicalDisk(*)\\Avg. Disk sec/Write", 0, &disk_detail_write_);
        if (st != ERROR_SUCCESS) { PdhCloseQuery(disk_detail_query_); disk_detail_query_ = nullptr; disk_detail_available_ = false; return false; }
        PdhCollectQueryData(disk_detail_query_);  // baseline
        return false;
    }
    if (PdhCollectQueryData(disk_detail_query_) != ERROR_SUCCESS) return false;

    auto read_array = [](PDH_HCOUNTER counter, std::unordered_map<std::string, double>& out) {
        ULONG bufsz = 0, cnt = 0;
        PDH_STATUS st = PdhGetFormattedCounterArrayA(counter, PDH_FMT_DOUBLE, &bufsz, &cnt, nullptr);
        if (st != PDH_MORE_DATA || bufsz == 0 || cnt == 0) return;
        std::vector<BYTE> buf(bufsz);
        PPDH_FMT_COUNTERVALUE_ITEM_A items = reinterpret_cast<PPDH_FMT_COUNTERVALUE_ITEM_A>(buf.data());
        if (PdhGetFormattedCounterArrayA(counter, PDH_FMT_DOUBLE, &bufsz, &cnt, items) != ERROR_SUCCESS) return;
        for (ULONG i = 0; i < cnt; ++i) {
            std::string inst = items[i].szName ? items[i].szName : "";
            if (inst.empty()) continue;
            // Skip the _Total pseudo-instance (case-insensitive).
            std::string lower = inst;
            for (char& c : lower) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
            if (lower == "_total") continue;
            double v = items[i].FmtValue.doubleValue * 1000.0;  // sec -> ms
            if (v < 0) continue;
            if (v > out[inst]) out[inst] = v;
        }
    };

    std::unordered_map<std::string, double> by_disk;
    read_array(disk_detail_read_, by_disk);
    read_array(disk_detail_write_, by_disk);

    std::string worst_name;
    double worst = -1.0;
    for (const auto& kv : by_disk) {
        if (kv.second > worst) { worst = kv.second; worst_name = kv.first; }
    }
    if (worst_name.empty()) return false;

    // Normalize "0 c: d:" -> "磁盘 0 (C: D:)".
    std::string label = "磁盘 ";
    size_t sp = worst_name.find(' ');
    std::string diskno = (sp == std::string::npos) ? worst_name : worst_name.substr(0, sp);
    label += diskno;
    if (sp != std::string::npos) {
        std::string letters = worst_name.substr(sp + 1);  // e.g. "c: d:"
        for (char& c : letters) {
            if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        }
        label += " (" + letters + ")";
    }

    name_id = names().intern(label);
    resp_ms = (worst > 1000.0) ? 1000.0 : worst;
    return true;
}

// get_process_name() - Retrieve process executable name from PID via QueryFullProcessImageNameA
std::string Collector::get_process_name(DWORD pid) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProcess) {
        HANDLE hProcess2 = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
        if (!hProcess2) return "<unknown>(" + std::to_string(pid) + ")";
        char buf[MAX_PATH];
        DWORD buf_size = MAX_PATH;
        BOOL ok = QueryFullProcessImageNameA(hProcess2, 0, buf, &buf_size);
        CloseHandle(hProcess2);
        if (!ok) return "<unknown>(" + std::to_string(pid) + ")";
        std::string full_path(buf, buf_size);
        size_t pos = full_path.find_last_of("\\/");
        return (pos != std::string::npos) ? full_path.substr(pos + 1) : full_path;
    }

    char buf[MAX_PATH];
    DWORD buf_size = MAX_PATH;
    BOOL ok = QueryFullProcessImageNameA(hProcess, 0, buf, &buf_size);
    CloseHandle(hProcess);

    if (!ok) return "<unknown>(" + std::to_string(pid) + ")";
    std::string full_path(buf, buf_size);
    size_t pos = full_path.find_last_of("\\/");
    return (pos != std::string::npos) ? full_path.substr(pos + 1) : full_path;
}

// query_cpu_time() - Query "% DPC Time" and "% Interrupt Time" (ISR time).
// These report the share of CPU spent in deferred procedure calls and hardware
// interrupt servicing. High DPC time means a driver is hogging the CPU, which
// causes UI stutter that Task Manager's CPU% does not reveal separately.
// Both are instantaneous percentages (valid on first sample), no baseline needed.
bool Collector::query_cpu_time(double& dpc_pct, double& irq_pct) {
    dpc_pct = -1.0;
    irq_pct = -1.0;
    if (!cpu_time_available_) return false;

    if (cpu_time_query_ == nullptr) {
        PDH_STATUS status = PdhOpenQueryA(nullptr, 0, &cpu_time_query_);
        if (status != ERROR_SUCCESS || cpu_time_query_ == nullptr) {
            cpu_time_available_ = false;
            return false;
        }
        status = PdhAddEnglishCounterA(cpu_time_query_, "\\Processor(_Total)\\% DPC Time", 0, &dpc_counter_);
        if (status != ERROR_SUCCESS) {
            PdhCloseQuery(cpu_time_query_);
            cpu_time_query_ = nullptr;
            cpu_time_available_ = false;
            return false;
        }
        status = PdhAddEnglishCounterA(cpu_time_query_, "\\Processor(_Total)\\% Interrupt Time", 0, &irq_counter_);
        if (status != ERROR_SUCCESS) {
            PdhCloseQuery(cpu_time_query_);
            cpu_time_query_ = nullptr;
            cpu_time_available_ = false;
            return false;
        }
    }

    if (PdhCollectQueryData(cpu_time_query_) != ERROR_SUCCESS) return false;

    PDH_FMT_COUNTERVALUE dpc_val{}, irq_val{};
    if (PdhGetFormattedCounterValue(dpc_counter_, PDH_FMT_DOUBLE, nullptr, &dpc_val) == ERROR_SUCCESS &&
        dpc_val.CStatus == PDH_CSTATUS_VALID_DATA && dpc_val.doubleValue >= 0) {
        dpc_pct = dpc_val.doubleValue;
    }
    if (PdhGetFormattedCounterValue(irq_counter_, PDH_FMT_DOUBLE, nullptr, &irq_val) == ERROR_SUCCESS &&
        irq_val.CStatus == PDH_CSTATUS_VALID_DATA && irq_val.doubleValue >= 0) {
        irq_pct = irq_val.doubleValue;
    }
    return dpc_pct >= 0 || irq_pct >= 0;
}

// query_gpu() - Query GPU utilization via PDH "\GPU Engine(*)\Utilization Percentage".
// Windows emits one instance per (engine, process), named like:
//   gpueng_0_1_1234_engtype_3D
// Task Manager's "GPU Utilization" is the busiest engine type's total across processes.
// We replicate that: sum instances grouped by engtype substring, then take the max group.
bool Collector::query_gpu(double& gpu_pct) {
    gpu_pct = -1.0;
    if (!gpu_available_) return false;

    if (gpu_query_ == nullptr) {
        PDH_STATUS status = PdhOpenQuery(nullptr, 0, &gpu_query_);
        if (status != ERROR_SUCCESS) {
            gpu_available_ = false;
            return false;
        }
        status = PdhAddEnglishCounterA(gpu_query_,
            "\\GPU Engine(*)\\Utilization Percentage", 0, &gpu_counter_);
        if (status != ERROR_SUCCESS) {
            PdhCloseQuery(gpu_query_);
            gpu_query_ = nullptr;
            gpu_available_ = false;
            return false;
        }
        // First collection establishes the baseline.
        PdhCollectQueryData(gpu_query_);
        return false;
    }

    PDH_STATUS status = PdhCollectQueryData(gpu_query_);
    if (status != ERROR_SUCCESS) return false;

    ULONG buffer_size = 0;
    ULONG item_count = 0;
    // MinGW has no PdhGetFormattedCounterArrayDouble helper; use the generic
    // ANSI variant with PDH_FMT_DOUBLE. PDH_MORE_DATA comes from pdhmsg.h.
    status = PdhGetFormattedCounterArrayA(gpu_counter_, PDH_FMT_DOUBLE,
                                          &buffer_size, &item_count, nullptr);
    if (status != PDH_MORE_DATA || buffer_size == 0 || item_count == 0) {
        // PDH_NO_DATA is common on machines without a GPU engine counter.
        return false;
    }

    std::vector<BYTE> buf(buffer_size);
    PPDH_FMT_COUNTERVALUE_ITEM_A items =
        reinterpret_cast<PPDH_FMT_COUNTERVALUE_ITEM_A>(buf.data());
    status = PdhGetFormattedCounterArrayA(gpu_counter_, PDH_FMT_DOUBLE,
                                          &buffer_size, &item_count, items);
    if (status != ERROR_SUCCESS) return false;

    // Group utilization by engine type. Parse "engtype_" from each instance name.
    // A fixed small map keeps overhead negligible (usually 3-6 engine types).
    std::unordered_map<std::string, double> by_type;
    static const std::string engtype_tag = "engtype_";
    for (ULONG i = 0; i < item_count; ++i) {
        double v = items[i].FmtValue.doubleValue;
        if (v < 0 || v > 100) continue;
        const char* name = items[i].szName ? items[i].szName : "";
        std::string sname(name);
        size_t pos = sname.find(engtype_tag);
        std::string type = (pos != std::string::npos)
            ? sname.substr(pos + engtype_tag.size())
            : std::string("all");
        by_type[type] += v;
    }

    double busiest = -1.0;
    for (const auto& kv : by_type) {
        if (kv.second > busiest) busiest = kv.second;
    }
    if (busiest >= 0) {
        gpu_pct = (busiest > 100.0) ? 100.0 : busiest;
        return true;
    }
    return false;
}

// query_network() - Query system-wide network upload/download bytes per second using GetIfTable2
// Sums octets across all operational non-loopback interfaces and computes delta between samples.
bool Collector::query_network(double& up_bps, double& down_bps) {
    up_bps = -1.0;
    down_bps = -1.0;

    PMIB_IF_TABLE2 if_table = nullptr;
    DWORD err = GetIfTable2(&if_table);
    if (err != NO_ERROR) {
        return false;
    }

    uint64_t total_sent = 0;
    uint64_t total_received = 0;

    for (ULONG i = 0; i < if_table->NumEntries; ++i) {
        auto& row = if_table->Table[i];
        if (row.Type == IF_TYPE_SOFTWARE_LOOPBACK) {
            continue;
        }
        if (row.OperStatus != IfOperStatusUp) {
            continue;
        }
        total_sent += row.OutOctets;
        total_received += row.InOctets;
    }

    FreeMibTable(if_table);

    if (first_net_sample_) {
        prev_net_.bytes_sent = total_sent;
        prev_net_.bytes_received = total_received;
        first_net_sample_ = false;
        return false;
    }

    double interval_sec = config_.interval_ms / 1000.0;
    uint64_t delta_sent = total_sent - prev_net_.bytes_sent;
    uint64_t delta_received = total_received - prev_net_.bytes_received;
    prev_net_.bytes_sent = total_sent;
    prev_net_.bytes_received = total_received;

    up_bps = static_cast<double>(delta_sent) / interval_sec;
    down_bps = static_cast<double>(delta_received) / interval_sec;
    return true;
}

// collect_once() - Collect one cycle of system/process metrics and push to ring buffer
void Collector::collect_once() {
    try {
        time_t timestamp = std::time(nullptr);

        bool was_first = first_sample_;

        // ===== System CPU =====
        FILETIME idle_ft, kernel_ft, user_ft;
        double system_cpu = -1.0;
        uint64_t sys_delta_total = 0;

        if (GetSystemTimes(&idle_ft, &kernel_ft, &user_ft)) {
            SystemCpuSample curr;
            curr.idle   = filetime_to_uint64(idle_ft);
            curr.kernel = filetime_to_uint64(kernel_ft);
            curr.user   = filetime_to_uint64(user_ft);

            if (!first_sample_) {
                uint64_t delta_idle   = curr.idle   - prev_sys_cpu_.idle;
                uint64_t delta_kernel = curr.kernel - prev_sys_cpu_.kernel;
                uint64_t delta_user   = curr.user   - prev_sys_cpu_.user;
                uint64_t total = delta_kernel + delta_user;

                if (total > 0) {
                    system_cpu = (1.0 - static_cast<double>(delta_idle) / static_cast<double>(total)) * 100.0;
                    system_cpu = std::clamp(system_cpu, 0.0, 100.0);
                }
                sys_delta_total = total;
            }

            prev_sys_cpu_ = curr;
            first_sample_ = false;
        }

        // ===== System Memory =====
        double memory_pct = -1.0;
        if (!was_first) {
            MEMORYSTATUSEX mem_info;
            mem_info.dwLength = sizeof(mem_info);
            if (GlobalMemoryStatusEx(&mem_info)) {
                memory_pct = static_cast<double>(mem_info.dwMemoryLoad);
            }
        }

        // ===== GPU =====
        double gpu_pct = -1.0;
        query_gpu(gpu_pct);

        // ===== DPC / Interrupt time =====
        double dpc_pct = -1.0, irq_pct = -1.0;
        query_cpu_time(dpc_pct, irq_pct);

        // ===== Disk IO =====
        double disk_read_bps = -1.0, disk_write_bps = -1.0;
        query_disk_io(disk_read_bps, disk_write_bps);

        // ===== Disk response time (ms) =====
        double disk_resp_r_ms = -1.0, disk_resp_w_ms = -1.0;
        query_disk_response(disk_resp_r_ms, disk_resp_w_ms);

        // Identify which physical disk is busiest (for lag attribution).
        uint32_t busy_disk_id = 0;
        double busy_disk_ms = -1.0;
        query_busiest_disk(busy_disk_id, busy_disk_ms);

        // ===== Network =====
        double net_up_bps = -1.0, net_down_bps = -1.0;
        query_network(net_up_bps, net_down_bps);

        // ===== Process List =====
        std::vector<ProcessInfo> processes;
        std::set<DWORD> active_pids;

        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32 pe32;
            pe32.dwSize = sizeof(PROCESSENTRY32);

            if (Process32First(snapshot, &pe32)) {
                do {
                    DWORD pid = pe32.th32ProcessID;
                    active_pids.insert(pid);

                    if (processes.size() >= config_.max_processes) continue;

                    ProcessInfo info;
                    info.pid = pid;

                    // Process name
                    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                    if (!hProcess) {
                        hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
                    }

                    if (hProcess) {
                        // Process name from full path
                        char name_buf[MAX_PATH];
                        DWORD name_size = MAX_PATH;
                        if (QueryFullProcessImageNameA(hProcess, 0, name_buf, &name_size)) {
                            std::string full_path(name_buf, name_size);
                            size_t pos = full_path.find_last_of("\\/");
                            std::string pname = (pos != std::string::npos) ? full_path.substr(pos + 1) : full_path;
                            info.name_id = names().intern(pname);
                            // Record path for icon extraction only on first sight of this pid,
                            // keeping the per-second sampling path cheap.
                            if (icon_cache_ && proc_contexts_.find(pid) == proc_contexts_.end()) {
                                icon_cache_->set_path(pname, full_path);
                            }
                        } else {
                            info.name_id = names().intern(pe32.szExeFile);
                        }

                        // Process CPU
                        FILETIME create_ft, exit_ft, proc_kernel_ft, proc_user_ft;
                        if (GetProcessTimes(hProcess, &create_ft, &exit_ft, &proc_kernel_ft, &proc_user_ft)) {
                            uint64_t curr_kernel = filetime_to_uint64(proc_kernel_ft);
                            uint64_t curr_user   = filetime_to_uint64(proc_user_ft);

                            auto ctx_it = proc_contexts_.find(pid);
                            if (ctx_it != proc_contexts_.end() && sys_delta_total > 0) {
                                uint64_t proc_delta = (curr_kernel - ctx_it->second.prev_kernel_time)
                                                   + (curr_user   - ctx_it->second.prev_user_time);
                                double pct = static_cast<double>(proc_delta) / static_cast<double>(sys_delta_total) * 100.0;
                                info.cpu_pct = std::clamp(pct, 0.0, 100.0);
                                ctx_it->second.prev_kernel_time = curr_kernel;
                                ctx_it->second.prev_user_time   = curr_user;
                                ctx_it->second.name_id = info.name_id;
                            } else {
                                proc_contexts_[pid] = {pid, info.name_id, curr_kernel, curr_user, 0, 0, false};
                            }
                        }

                        // Process Disk IO
                        IO_COUNTERS io_counters;
                        if (GetProcessIoCounters(hProcess, &io_counters)) {
                            uint64_t curr_read  = io_counters.ReadTransferCount;
                            uint64_t curr_write = io_counters.WriteTransferCount;
                            auto io_it = proc_contexts_.find(pid);
                            if (io_it != proc_contexts_.end() && io_it->second.has_io_baseline) {
                                double interval_sec = config_.interval_ms / 1000.0;
                                uint64_t delta_read  = curr_read  - io_it->second.prev_read_bytes;
                                uint64_t delta_write = curr_write - io_it->second.prev_write_bytes;
                                info.io_read_bps  = static_cast<double>(delta_read)  / interval_sec;
                                info.io_write_bps = static_cast<double>(delta_write) / interval_sec;
                                io_it->second.prev_read_bytes  = curr_read;
                                io_it->second.prev_write_bytes = curr_write;
                            } else if (io_it != proc_contexts_.end()) {
                                io_it->second.prev_read_bytes  = curr_read;
                                io_it->second.prev_write_bytes = curr_write;
                                io_it->second.has_io_baseline   = true;
                            }
                        }

                        // Process Memory
                        PROCESS_MEMORY_COUNTERS_EX pmc;
                        pmc.cb = sizeof(pmc);
                        if (GetProcessMemoryInfo(hProcess, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof(pmc))) {
                            info.mem_mb = static_cast<double>(pmc.WorkingSetSize) / (1024.0 * 1024.0);
                        }

                        CloseHandle(hProcess);
                    } else {
                        info.name_id = names().intern(pe32.szExeFile);
                    }

                    if (!was_first) {
                        processes.push_back(std::move(info));
                    }
                } while (Process32Next(snapshot, &pe32));
            }
            CloseHandle(snapshot);
        }

        // ===== Cleanup exited processes from context =====
        for (auto it = proc_contexts_.begin(); it != proc_contexts_.end(); ) {
            if (active_pids.find(it->first) == active_pids.end()) {
                it = proc_contexts_.erase(it);
            } else {
                ++it;
            }
        }

        // Sort by CPU desc, then by memory desc
        std::sort(processes.begin(), processes.end(),
            [](const ProcessInfo& a, const ProcessInfo& b) {
                if (a.cpu_pct != b.cpu_pct) return a.cpu_pct > b.cpu_pct;
                return a.mem_mb > b.mem_mb;
            });

        // ===== Build snapshot =====
        SystemSnapshot snap;
        snap.timestamp      = timestamp;
        snap.cpu_pct        = system_cpu;
        snap.mem_pct        = memory_pct;
        snap.gpu_pct        = gpu_pct;
        snap.dpc_pct        = dpc_pct;
        snap.irq_pct        = irq_pct;
        snap.disk_read_bps  = disk_read_bps;
        snap.disk_write_bps = disk_write_bps;
        snap.disk_resp_r_ms = disk_resp_r_ms;
        snap.disk_resp_w_ms = disk_resp_w_ms;
        snap.busy_disk_id = busy_disk_id;
        snap.busy_disk_ms = busy_disk_ms;
        snap.net_up_bps   = net_up_bps;
        snap.net_down_bps = net_down_bps;
        snap.processes      = std::move(processes);

        if (persistence_) {
            HeatmapEntry he;
            he.timestamp      = snap.timestamp;
            he.cpu_pct        = snap.cpu_pct;
            he.mem_pct        = snap.mem_pct;
            he.gpu_pct        = snap.gpu_pct;
            he.dpc_pct        = snap.dpc_pct;
            he.irq_pct        = snap.irq_pct;
            he.disk_read_bps  = snap.disk_read_bps;
            he.disk_write_bps = snap.disk_write_bps;
            he.disk_resp_r_ms = snap.disk_resp_r_ms;
            he.disk_resp_w_ms = snap.disk_resp_w_ms;
            he.busy_disk_id = snap.busy_disk_id;
            he.busy_disk_ms = snap.busy_disk_ms;
            he.net_up_bps     = snap.net_up_bps;
            he.net_down_bps   = snap.net_down_bps;
            persistence_->write_heatmap(he);
            persistence_->write_snapshot(snap);
            persistence_->flush_if_needed(timestamp);
        }

        // Detect lag spikes using the same sample (before it is moved into the buffer).
        // DPC spikes matter even when total CPU is low, so don't gate on cpu_pct.
        detect_spikes(timestamp, snap.cpu_pct, snap.mem_pct,
                      snap.disk_resp_r_ms, snap.disk_resp_w_ms,
                      snap.busy_disk_id, snap.busy_disk_ms, snap.dpc_pct);

        // Long-term archive write (throttled internally to 10s). Must run before
        // the snapshot is moved into the ring buffer.
        if (snapshot_cb_) snapshot_cb_(snap);

        buffer_.push(std::move(snap));
    } catch (const std::exception& e) {
        // Swallow exception, try again next cycle
    } catch (...) {
        // Swallow unknown exception
    }
}