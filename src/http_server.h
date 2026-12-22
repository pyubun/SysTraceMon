// http_server.h - HTTP server wrapping cpp-httplib with API route handlers
#pragma once

#include "ring_buffer.h"
#include "collector.h"
#include "icon_extractor.h"
#include "archive.h"
#include <httplib.h>
#include <string>
#include <memory>
#include <atomic>
#include <deque>
#include <mutex>

class Persistence;

struct ServerConfig {
    int port = 26616;
    int interval_ms = 1000;
    size_t heatmap_capacity = 86400;
    size_t snapshot_capacity = 7200;
    size_t max_processes = 500;
    bool persist_enabled = true;
    std::string data_dir;
    int flush_interval_ms = 10000;
    int archive_retention_days = 7;       // long-term history on disk
    size_t archive_top_processes = 50;    // top active processes per archived record
};

class SysTraceServer {
public:
    explicit SysTraceServer(ServerConfig config = {});
    ~SysTraceServer();

    bool start();
    void stop();
    void shutdown_async();
    bool is_stopped() const { return stopped_.load(); }
    int actual_port() const { return actual_port_; }

private:
    void setup_routes();
    void on_lag_event(const LagEvent& ev);

    ServerConfig config_;
    std::unique_ptr<RingBuffer> buffer_;
    std::unique_ptr<Collector> collector_;
    std::unique_ptr<Persistence> persistence_;
    std::unique_ptr<Archive> archive_;
    std::unique_ptr<IconCache> icons_;
    std::chrono::steady_clock::time_point start_time_;
    std::unique_ptr<httplib::Server> server_;
    std::deque<LagEvent> events_;          // bounded lag event history
    std::mutex events_mutex_;
    static constexpr size_t MAX_EVENTS = 500;
    std::atomic<bool> stopped_{false};     // signal observed by main loop
    std::atomic<bool> stop_once_{false};   // guards the actual stop body
    int actual_port_ = 0;
};