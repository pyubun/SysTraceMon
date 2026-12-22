// http_server.cpp - HTTP server route handlers and lifecycle management
#include "http_server.h"
#include "persistence.h"
#include "json_serializer.h"
#include "embed_index.h"
#include "embed_history.h"
#include "embed_logo.h"
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <chrono>

SysTraceServer::SysTraceServer(ServerConfig config)
    : config_(std::move(config)),
      buffer_(std::make_unique<RingBuffer>(config_.heatmap_capacity, config_.snapshot_capacity)),
      start_time_(std::chrono::steady_clock::now()),
      server_(std::make_unique<httplib::Server>()) {
    CollectorConfig coll_cfg;
    coll_cfg.interval_ms = config_.interval_ms;
    coll_cfg.max_processes = config_.max_processes;

    if (config_.persist_enabled) {
        persistence_ = std::make_unique<Persistence>(
            config_.data_dir, config_.interval_ms,
            config_.heatmap_capacity, config_.snapshot_capacity);
    }

    icons_ = std::make_unique<IconCache>();
    if (!config_.data_dir.empty()) {
        icons_->set_library_dir(config_.data_dir + "\\icons");
    }
    if (config_.persist_enabled && !config_.data_dir.empty()) {
        archive_ = std::make_unique<Archive>(
            config_.data_dir, config_.archive_retention_days, config_.archive_top_processes);
    }
    collector_ = std::make_unique<Collector>(*buffer_, coll_cfg, persistence_.get());
    collector_->set_icon_cache(icons_.get());
    collector_->set_event_callback([this](const LagEvent& ev) { on_lag_event(ev); });
    collector_->set_snapshot_callback([this](const SystemSnapshot& snap) {
        if (archive_) archive_->write_if_due(snap);
    });
}

void SysTraceServer::on_lag_event(const LagEvent& ev) {
    std::lock_guard<std::mutex> lock(events_mutex_);
    if (events_.size() >= MAX_EVENTS) events_.pop_front();
    events_.push_back(ev);
    fprintf(stderr, "[SysTrace] LAG EVENT: %s - %s\n", ev.kind.c_str(), ev.detail.c_str());
}

SysTraceServer::~SysTraceServer() {
    stop();
}

bool SysTraceServer::start() {
    setup_routes();

    server_->set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    if (archive_) {
        if (archive_->open()) {
            ArchiveRange ar = archive_->range();
            fprintf(stderr, "[SysTrace] Archive opened: %zu records, %lld..%lld\n",
                    ar.count, static_cast<long long>(ar.oldest), static_cast<long long>(ar.newest));
        } else {
            fprintf(stderr, "[SysTrace] Warning: could not open long-term archive\n");
        }
    }

    if (persistence_) {
        if (persistence_->open_files()) {
            fprintf(stderr, "[SysTrace] Recovering data from disk...\n");
            persistence_->recover(*buffer_);
            persistence_->trim();
        } else {
            // Do NOT reset(): the collector holds a raw pointer obtained at
            // construction time; destroying the object here leaves a dangling
            // pointer and crashes on the first write. Keep the object alive with
            // null file handles -- write_*() already guard against null.
            fprintf(stderr, "[SysTrace] Warning: failed to open persistence files, continuing without persistence\n");
        }
    }

    collector_->start();

    if (!server_->bind_to_port("0.0.0.0", config_.port)) {
        fprintf(stderr, "[SysTrace] Failed to bind port %d\n", config_.port);

        if (config_.port == 26616) {
            for (int p = config_.port + 1; p < config_.port + 10; ++p) {
                if (server_->bind_to_port("0.0.0.0", p)) {
                    actual_port_ = p;
                    fprintf(stderr, "[SysTrace] Bound to alternative port %d\n", p);
                    break;
                }
            }
            if (actual_port_ == 0) {
                fprintf(stderr, "[SysTrace] No available port found\n");
                return false;
            }
        } else {
            return false;
        }
    } else {
        actual_port_ = config_.port;
    }

    fprintf(stderr, "[SysTrace] Server starting on http://localhost:%d\n", actual_port_);
    server_->listen_after_bind();
    return true;
}

void SysTraceServer::stop() {
    stopped_.store(true);
    if (stop_once_.exchange(true)) return;  // only one thread runs the stop body
    if (collector_) collector_->stop();   // joins collector thread -> flushes persistence
    if (archive_) {
        archive_->trim_if_due(std::time(nullptr));
        archive_->close();
    }
    if (server_) server_->stop();
}

// shutdown_async() - Signal shutdown from an HTTP handler. We only set the flag
// here; the main loop observes is_stopped() and performs the single stop() call.
// Calling stop() directly from a detached thread races with the main loop and
// triggers a cpp-httplib assertion (double stop on an invalid socket).
void SysTraceServer::shutdown_async() {
    stopped_.store(true);
}

// setup_routes() - Register all HTTP GET handlers: /, /api/heatmap, /api/snapshot, /api/status
void SysTraceServer::setup_routes() {
    // GET / - serve index.html
    server_->Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(INDEX_HTML, "text/html; charset=utf-8");
    });

    // GET /history - serve the long-term history & analysis page
    server_->Get("/history", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(HISTORY_HTML, "text/html; charset=utf-8");
    });

    // GET /logo.svg - serve the embedded SVG logo
    server_->Get("/logo.svg", [](const httplib::Request&, httplib::Response& res) {
        res.set_header("Content-Type", "image/svg+xml; charset=utf-8");
        res.set_header("Cache-Control", "public, max-age=3600");
        res.set_content(LOGO_SVG, "image/svg+xml; charset=utf-8");
    });

    // GET /api/heatmap
    server_->Get("/api/heatmap", [this](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");

        time_t from = 0, to = 0;
        int step = 1;

        if (req.has_param("from")) {
            try { from = std::stoll(req.get_param_value("from")); }
            catch (...) {
                res.status = 400;
                res.set_content(json::serialize_error("invalid_param", "Parameter 'from' must be an integer timestamp"), "application/json");
                return;
            }
        }
        if (req.has_param("to")) {
            try { to = std::stoll(req.get_param_value("to")); }
            catch (...) {
                res.status = 400;
                res.set_content(json::serialize_error("invalid_param", "Parameter 'to' must be an integer timestamp"), "application/json");
                return;
            }
        }
        if (req.has_param("step")) {
            try { step = std::stoi(req.get_param_value("step")); }
            catch (...) {
                res.status = 400;
                res.set_content(json::serialize_error("invalid_param", "Parameter 'step' must be an integer"), "application/json");
                return;
            }
        }

        if (from > 0 && to > 0 && from > to) {
            res.status = 400;
            res.set_content(json::serialize_error("invalid_range", "Parameter 'from' must be less than 'to'"), "application/json");
            return;
        }

        time_t oldest = buffer_->oldest_heatmap_time();
        time_t newest = buffer_->newest_heatmap_time();

        if (oldest == 0) {
            res.set_content(json::serialize_heatmap({}, 0, 0), "application/json");
            return;
        }

        if (from == 0) from = oldest;
        if (to == 0) to = newest;

        if (from < oldest) from = oldest;
        if (to > newest) to = newest;

        auto data = buffer_->get_heatmap_range(from, to);

        if (step > 1 && data.size() > static_cast<size_t>(step)) {
            std::vector<HeatmapEntry> sampled;
            size_t i = 0;
            while (i < data.size()) {
                double max_cpu = -1.0, max_mem = -1.0, max_gpu = -1.0;
                double max_dpc = -1.0, max_irq = -1.0;
                double max_dr = -1.0, max_dw = -1.0, max_nu = -1.0, max_nd = -1.0;
                double max_drr = -1.0, max_drw = -1.0, max_busy_ms = -1.0;
                uint32_t max_busy_id = 0;
                for (size_t j = 0; j < static_cast<size_t>(step) && i + j < data.size(); ++j) {
                    const auto& d = data[i + j];
                    if (d.cpu_pct > max_cpu) max_cpu = d.cpu_pct;
                    if (d.mem_pct > max_mem) max_mem = d.mem_pct;
                    if (d.gpu_pct > max_gpu) max_gpu = d.gpu_pct;
                    if (d.dpc_pct > max_dpc) max_dpc = d.dpc_pct;
                    if (d.irq_pct > max_irq) max_irq = d.irq_pct;
                    if (d.disk_read_bps > max_dr) max_dr = d.disk_read_bps;
                    if (d.disk_write_bps > max_dw) max_dw = d.disk_write_bps;
                    if (d.disk_resp_r_ms > max_drr) max_drr = d.disk_resp_r_ms;
                    if (d.disk_resp_w_ms > max_drw) max_drw = d.disk_resp_w_ms;
                    if (d.busy_disk_ms > max_busy_ms) { max_busy_ms = d.busy_disk_ms; max_busy_id = d.busy_disk_id; }
                    if (d.net_up_bps > max_nu) max_nu = d.net_up_bps;
                    if (d.net_down_bps > max_nd) max_nd = d.net_down_bps;
                }
                HeatmapEntry entry;
                entry.timestamp = data[i].timestamp;
                entry.cpu_pct = (max_cpu >= 0) ? max_cpu : -1.0;
                entry.mem_pct = (max_mem >= 0) ? max_mem : -1.0;
                entry.gpu_pct = (max_gpu >= 0) ? max_gpu : -1.0;
                entry.dpc_pct = (max_dpc >= 0) ? max_dpc : -1.0;
                entry.irq_pct = (max_irq >= 0) ? max_irq : -1.0;
                entry.disk_read_bps  = (max_dr >= 0) ? max_dr : -1.0;
                entry.disk_write_bps = (max_dw >= 0) ? max_dw : -1.0;
                entry.disk_resp_r_ms = (max_drr >= 0) ? max_drr : -1.0;
                entry.disk_resp_w_ms = (max_drw >= 0) ? max_drw : -1.0;
                entry.busy_disk_id = max_busy_id;
                entry.busy_disk_ms = (max_busy_ms >= 0) ? max_busy_ms : -1.0;
                entry.net_up_bps   = (max_nu >= 0) ? max_nu : -1.0;
                entry.net_down_bps = (max_nd >= 0) ? max_nd : -1.0;
                sampled.push_back(entry);
                i += step;
            }
            res.set_content(json::serialize_heatmap(sampled, from, to), "application/json");
        } else {
            res.set_content(json::serialize_heatmap(data, from, to), "application/json");
        }
    });

    // GET /api/snapshot
    server_->Get("/api/snapshot", [this](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");

        if (!req.has_param("time")) {
            res.status = 400;
            res.set_content(json::serialize_error("missing_param", "Missing required parameter 'time'"), "application/json");
            return;
        }

        time_t t = 0;
        try { t = std::stoll(req.get_param_value("time")); }
        catch (...) {
            res.status = 400;
            res.set_content(json::serialize_error("invalid_param", "Parameter 'time' must be an integer timestamp"), "application/json");
            return;
        }

        if (buffer_->snapshot_size() == 0) {
            res.status = 404;
            res.set_content(json::serialize_error("no_data", "No snapshot data available yet"), "application/json");
            return;
        }

        const SystemSnapshot* snap = buffer_->find_nearest_snapshot(t);
        if (!snap) {
            time_t oldest = buffer_->oldest_snapshot_time();
            time_t newest = buffer_->newest_snapshot_time();

            if (t < oldest && oldest > 0) {
                const SystemSnapshot* earliest = buffer_->earliest_snapshot();
                if (earliest) {
                    auto avg = buffer_->average_heatmap_range(oldest, newest);
                    res.set_content(json::serialize_aggregate_snapshot(
                        avg.cpu_pct, avg.mem_pct, avg.gpu_pct, avg.dpc_pct, avg.irq_pct,
                        avg.disk_read_bps, avg.disk_write_bps,
                        avg.disk_resp_r_ms, avg.disk_resp_w_ms,
                        avg.busy_disk_id, avg.busy_disk_ms,
                        avg.net_up_bps, avg.net_down_bps,
                        *earliest, t, oldest), "application/json");
                    return;
                }
            }

            if (t < oldest || t > newest) {
                res.status = 404;
                // Distinguish "too old" from "future" and point users to the archive.
                std::string msg;
                if (t < oldest) {
                    msg = "该时刻的进程快照已超出内存保留范围（最近 " +
                          std::to_string(config_.snapshot_capacity / 60) +
                          " 分钟）。曲线仍可查看；要看当时的进程，请点右上角「历史分析」查询归档。";
                } else {
                    msg = "该时刻尚未到达，无法查看。";
                }
                res.set_content(json::serialize_error("snapshot_expired", msg), "application/json");
            } else {
                res.status = 404;
                res.set_content(json::serialize_error("no_nearby_snapshot",
                    "该时刻附近（120 秒内）没有进程快照。若时间较久远，请点右上角「历史分析」查归档。"), "application/json");
            }
            return;
        }

        res.set_content(json::serialize_snapshot(*snap, t), "application/json");
    });

    // GET /api/attribution?time=T&window=10 - spike attribution: compare snapshot
    // at T against the baseline T-window seconds earlier, ranking process deltas.
    server_->Get("/api/attribution", [this](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");

        if (!req.has_param("time")) {
            res.status = 400;
            res.set_content(json::serialize_error("missing_param", "Missing required parameter 'time'"), "application/json");
            return;
        }
        time_t t = 0;
        try { t = std::stoll(req.get_param_value("time")); }
        catch (...) {
            res.status = 400;
            res.set_content(json::serialize_error("invalid_param", "Parameter 'time' must be an integer"), "application/json");
            return;
        }
        int window = 10;
        if (req.has_param("window")) {
            try { window = std::stoi(req.get_param_value("window")); } catch (...) {}
            if (window < 2) window = 2;
            if (window > 300) window = 300;
        }

        const SystemSnapshot* snap_now = buffer_->find_nearest_snapshot(t);
        if (!snap_now) {
            res.status = 404;
            res.set_content(json::serialize_error("no_snapshot", "No snapshot at requested time"), "application/json");
            return;
        }
        const SystemSnapshot* snap_base = buffer_->find_nearest_snapshot(snap_now->timestamp - window);
        if (!snap_base) {
            res.status = 404;
            res.set_content(json::serialize_error("no_baseline",
                "No baseline snapshot " + std::to_string(window) + "s before the event (outside retained window)"), "application/json");
            return;
        }

        res.set_content(json::serialize_attribution(*snap_now, *snap_base, t, window), "application/json");
    });

    // GET /api/status
    server_->Get("/api/status", [this](const httplib::Request&, httplib::Response& res) {
        auto uptime = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::steady_clock::now() - start_time_).count();

        res.set_header("Content-Type", "application/json; charset=utf-8");
        res.set_content(json::serialize_status(
            "1.2.0-svcmgr",
            uptime,
            buffer_->snapshot_size(),
            buffer_->heatmap_size(),
            buffer_->oldest_snapshot_time(),
            buffer_->newest_snapshot_time(),
            buffer_->latest_process_count(),
            config_.interval_ms
        ), "application/json");
    });

    // GET /api/shutdown - graceful stop for service managers (flushes persistence).
    server_->Get("/api/shutdown", [this](const httplib::Request&, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");
        res.set_content(R"({"status":"shutting_down"})", "application/json");
        shutdown_async();
    });

    // GET /api/events - detected lag spikes (newest first), for heatmap markers.
    server_->Get("/api/events", [this](const httplib::Request&, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");
        std::lock_guard<std::mutex> lock(events_mutex_);
        std::string out = "{\"count\":" + std::to_string(events_.size()) + ",\"events\":[";
        for (auto it = events_.rbegin(); it != events_.rend(); ++it) {
            if (it != events_.rbegin()) out += ",";
            char buf[512];
            snprintf(buf, sizeof(buf),
                "{\"t\":%lld,\"kind\":\"%s\",\"value\":%.2f,\"detail\":\"%s\"}",
                static_cast<long long>(it->timestamp),
                json::escape(it->kind).c_str(),
                it->value,
                json::escape(it->detail).c_str());
            out += buf;
        }
        out += "]}";
        res.set_content(out, "application/json");
    });

    // GET /api/icon?name=xxx.exe - return a cached PNG data URI for a process icon.
    server_->Get("/api/icon", [this](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");
        if (!req.has_param("name")) {
            res.status = 400;
            res.set_content(R"({"error":"missing name"})", "application/json");
            return;
        }
        std::string name = req.get_param_value("name");
        std::string path = req.has_param("path") ? req.get_param_value("path") : "";
        std::string icon = icons_ ? icons_->get_icon(name, path) : "";
        std::string out = "{\"name\":\"" + json::escape(name) + "\",\"icon\":\"" + icon + "\"}";  // name from URL is already UTF-8
        res.set_content(out, "application/json");
    });

    // ====== Long-term history (disk-backed archive, not in RAM) ======
    server_->Get("/api/history/range", [this](const httplib::Request&, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");
        if (!archive_) {
            res.set_content(R"({"error":"archive disabled"})", "application/json");
            return;
        }
        ArchiveRange r = archive_->range();
        char buf[160];
        snprintf(buf, sizeof(buf),
            R"({"oldest":%lld,"newest":%lld,"count":%zu,"interval_seconds":%d})",
            static_cast<long long>(r.oldest), static_cast<long long>(r.newest),
            r.count, r.interval_seconds);
        res.set_content(buf, "application/json");
    });

    server_->Get("/api/history/heatmap", [this](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");
        if (!archive_) {
            res.set_content(R"({"error":"archive disabled"})", "application/json");
            return;
        }
        if (!req.has_param("from") || !req.has_param("to")) {
            res.status = 400;
            res.set_content(R"({"error":"need from and to"})", "application/json");
            return;
        }
        time_t from = 0, to = 0;
        try { from = std::stoll(req.get_param_value("from")); to = std::stoll(req.get_param_value("to")); }
        catch (...) { res.status = 400; res.set_content(R"({"error":"bad time"})", "application/json"); return; }
        size_t max_points = 720;
        if (req.has_param("points")) {
            try { max_points = std::stoul(req.get_param_value("points")); } catch (...) {}
            if (max_points < 60) max_points = 60;
            if (max_points > 5000) max_points = 5000;
        }
        std::vector<ArchiveEntry> arch = archive_->read_range(from, to, max_points);

        // Reuse the existing heatmap serializer by converting to HeatmapEntry.
        std::vector<HeatmapEntry> data;
        data.reserve(arch.size());
        for (const auto& a : arch) {
            HeatmapEntry e;
            e.timestamp = a.timestamp;
            e.cpu_pct = a.cpu_pct; e.mem_pct = a.mem_pct; e.gpu_pct = a.gpu_pct;
            e.dpc_pct = a.dpc_pct; e.irq_pct = a.irq_pct;
            e.disk_read_bps = a.disk_read_bps; e.disk_write_bps = a.disk_write_bps;
            e.disk_resp_r_ms = a.disk_resp_r_ms; e.disk_resp_w_ms = a.disk_resp_w_ms;
            e.busy_disk_id = a.busy_disk_id; e.busy_disk_ms = a.busy_disk_ms;
            e.net_up_bps = a.net_up_bps; e.net_down_bps = a.net_down_bps;
            data.push_back(e);
        }
        res.set_content(json::serialize_heatmap(data, from, to), "application/json");
    });

    server_->Get("/api/history/snapshot", [this](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Content-Type", "application/json; charset=utf-8");
        if (!archive_) {
            res.set_content(R"({"error":"archive disabled"})", "application/json");
            return;
        }
        if (!req.has_param("time")) {
            res.status = 400;
            res.set_content(R"({"error":"need time"})", "application/json");
            return;
        }
        time_t t = 0;
        try { t = std::stoll(req.get_param_value("time")); }
        catch (...) { res.status = 400; res.set_content(R"({"error":"bad time"})", "application/json"); return; }

        ArchiveEntry a;
        if (!archive_->read_nearest(t, a)) {
            res.status = 404;
            res.set_content(R"({"error":"no archive record near that time"})", "application/json");
            return;
        }
        SystemSnapshot snap;
        snap.timestamp = a.timestamp;
        snap.cpu_pct = a.cpu_pct; snap.mem_pct = a.mem_pct; snap.gpu_pct = a.gpu_pct;
        snap.dpc_pct = a.dpc_pct; snap.irq_pct = a.irq_pct;
        snap.disk_read_bps = a.disk_read_bps; snap.disk_write_bps = a.disk_write_bps;
        snap.disk_resp_r_ms = a.disk_resp_r_ms; snap.disk_resp_w_ms = a.disk_resp_w_ms;
        snap.busy_disk_id = a.busy_disk_id; snap.busy_disk_ms = a.busy_disk_ms;
        snap.net_up_bps = a.net_up_bps; snap.net_down_bps = a.net_down_bps;
        snap.processes = a.processes;  // already top-N active
        res.set_content(json::serialize_snapshot(snap, t), "application/json");
    });
}