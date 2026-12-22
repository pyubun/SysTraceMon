// embed_history.h - Auto-generated from web/history.html by scripts/embed_index.py
// DO NOT EDIT MANUALLY

#pragma once

constexpr const char* HISTORY_HTML = R"rawliteral(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>历史记录 · SysTrace</title>
<link rel="icon" type="image/svg+xml" href="/logo.svg">
<style>
:root{--bg-primary:#0f0e17;--bg-secondary:#1a1a2e;--bg-card:#16213e;--bg-card-hover:#1c2847;--bg-surface:#0f3460;--border:#2a2a4a;--border-light:#3a3a5c;--text-primary:#e8e8e8;--text-secondary:#a0a0b8;--text-muted:#6c6c8a;--accent:#0f9b8e;--accent-glow:rgba(78,205,196,.25);--brand:#e94560;--brand-glow:rgba(233,69,96,.3);--cpu-blue:#4ecdc4;--mem-green:#d4a017;--gpu-pink:#db2777;--disk-orange:#ea580c;--disk-purple:#9333ea;--net-up-cyan:#0891b2;--net-down-blue:#3b82f6;--spike-red:#dc2626;--spike-orange:#ea580c;--row-even:#141428;--row-odd:#191930;--glow:text-shadow 0 0 12px rgba(255,255,255,.05)}
html[data-theme="light"]{--bg-primary:#f4f6fa;--bg-secondary:#ffffff;--bg-card:#ffffff;--bg-card-hover:#f0f4f9;--bg-surface:#e8eef6;--border:#d9e0e8;--border-light:#b8c2cd;--text-primary:#1a2230;--text-secondary:#4a5768;--text-muted:#7b8796;--accent:#0d9488;--accent-glow:rgba(13,148,136,.15);--brand:#e11d48;--brand-glow:rgba(225,29,72,.15);--cpu-blue:#0d9488;--mem-green:#b8860b;--gpu-pink:#db2777;--disk-orange:#ea580c;--disk-purple:#9333ea;--net-up-cyan:#0891b2;--net-down-blue:#2563eb;--spike-red:#dc2626;--spike-orange:#ea580c;--row-even:#f7f9fc;--row-odd:#ffffff}
*{margin:0;padding:0;box-sizing:border-box}
body{background:var(--bg-primary);background-image:radial-gradient(ellipse at 50% 0%,#1a1a3e 0%,transparent 70%);color:var(--text-primary);font-family:-apple-system,BlinkMacSystemFont,'Segoe UI','Helvetica Neue',Arial,sans-serif;font-size:14px;min-height:100vh;overflow-x:hidden}
#app{max-width:1440px;margin:0 auto;padding:24px 28px 20px}

/* ====== Header ====== */
header{display:flex;justify-content:space-between;align-items:center;padding:16px 24px;background:var(--bg-secondary);border:1px solid var(--border);border-radius:14px;margin-bottom:24px;position:relative;overflow:hidden;backdrop-filter:blur(8px)}
header::before{content:'';position:absolute;top:0;left:0;right:0;height:2px;background:linear-gradient(90deg,var(--accent),var(--brand),var(--disk-purple),var(--accent));background-size:200% 100%;animation:gradientShift 4s ease infinite}
header::after{content:'';position:absolute;inset:0;background:radial-gradient(ellipse at 20% 50%,rgba(78,205,196,.03) 0%,transparent 60%);pointer-events:none}
@keyframes gradientShift{0%{background-position:0% 50%}50%{background-position:100% 50%}100%{background-position:0% 50%}}
.logo{display:flex;align-items:center;gap:12px;z-index:1}
.logo-icon{width:38px;height:38px;border-radius:10px;object-fit:contain;box-shadow:0 0 16px var(--accent-glow),0 0 4px rgba(78,205,196,.15)}
header h1{font-size:22px;font-weight:700;color:var(--text-primary);letter-spacing:-0.5px;text-shadow:0 0 20px rgba(232,232,232,.05)}
header h1 span{color:var(--brand);font-weight:800}
.hist-entry{margin-left:6px;padding:6px 12px;border:0.5px solid var(--border);border-radius:7px;background:var(--bg-card);color:var(--text-secondary);font-size:11px;text-decoration:none;white-space:nowrap;transition:all .18s}
.hist-entry:hover{border-color:var(--accent);color:var(--accent)}
.realtime-cards{display:flex;gap:10px;z-index:1;flex:1;margin-left:40px}
.rt-card{background:var(--bg-card);border:1px solid var(--border);border-radius:12px;padding:10px 14px;display:flex;align-items:center;gap:12px;flex:1;min-width:0;transition:all .25s ease;position:relative}
.rt-card::after{content:'';position:absolute;top:0;left:0;bottom:0;width:0;background:linear-gradient(90deg,transparent,rgba(255,255,255,.02));transition:width .3s ease}
.rt-card:hover{border-color:var(--border-light);box-shadow:0 4px 20px rgba(0,0,0,.3),0 0 0 1px var(--border-light)}
.rt-card:hover::after{width:100%}
.rt-card:active{transform:scale(.98)}
.rt-card .rt-icon{width:40px;height:40px;border-radius:10px;display:flex;align-items:center;justify-content:center;font-size:11px;font-weight:800;flex-shrink:0;position:relative}
.rt-card.cpu-card .rt-icon{background:rgba(78,205,196,.12);color:var(--cpu-blue);box-shadow:inset 0 0 12px rgba(78,205,196,.08)}
.rt-card.mem-card .rt-icon{background:rgba(255,230,109,.12);color:var(--mem-green);box-shadow:inset 0 0 12px rgba(255,230,109,.08)}
.rt-card.gpu-card .rt-icon{background:rgba(236,72,153,.12);color:var(--gpu-pink);box-shadow:inset 0 0 12px rgba(236,72,153,.08)}
.rt-card .rt-body{display:flex;flex-direction:column;min-width:0}
.rt-card .rt-label{font-size:9px;text-transform:uppercase;letter-spacing:1.2px;color:var(--text-muted);line-height:1;white-space:nowrap}
.rt-card .rt-value{font-size:20px;font-weight:700;line-height:1.15;font-variant-numeric:tabular-nums;color:var(--text-primary);transition:color .3s,text-shadow .3s}
.rt-card .rt-value.warn{color:#ff9f43;text-shadow:0 0 12px rgba(255,159,67,.3)}
.rt-card .rt-value.danger{color:#f87171;text-shadow:0 0 12px rgba(248,113,113,.3)}
.rt-card .rt-mini{height:3px;border-radius:2px;margin-top:4px;background:var(--border);overflow:hidden}
.rt-card .rt-mini .rt-fill{height:100%;border-radius:2px;transition:width .5s ease}
.rt-sub{font-size:10px;color:var(--text-muted);font-variant-numeric:tabular-nums;margin-top:2px;line-height:1}
.rt-sub.hot{color:var(--spike-red)}
.rt-sub.warm{color:var(--spike-orange)}
.rt-card.cpu-card .rt-fill{background:linear-gradient(90deg,#4ecdc4,#38b2ac)}
.rt-card.mem-card .rt-fill{background:linear-gradient(90deg,#ffe66d,#fbbf24)}
.rt-card.gpu-card .rt-fill{background:linear-gradient(90deg,#ec4899,#db2777)}
.rt-card.nu-card .rt-icon{background:rgba(34,211,238,.12);color:var(--net-up-cyan);box-shadow:inset 0 0 12px rgba(34,211,238,.08)}
.rt-card.nd-card .rt-icon{background:rgba(96,165,250,.12);color:var(--net-down-blue);box-shadow:inset 0 0 12px rgba(96,165,250,.08)}
.rt-card.dr-card .rt-icon{background:rgba(255,159,67,.12);color:var(--disk-orange);box-shadow:inset 0 0 12px rgba(255,159,67,.08)}
.rt-card.dw-card .rt-icon{background:rgba(168,85,247,.12);color:var(--disk-purple);box-shadow:inset 0 0 12px rgba(168,85,247,.08)}
.rt-card.nu-card .rt-fill{background:linear-gradient(90deg,#22d3ee,#06b6d4)}
.rt-card.nd-card .rt-fill{background:linear-gradient(90deg,#60a5fa,#3b82f6)}
.rt-card.dr-card .rt-fill{background:linear-gradient(90deg,#ff9f43,#fb923c)}
.rt-card.dw-card .rt-fill{background:linear-gradient(90deg,#a855f7,#9333ea)}

/* ====== Metric Tabs ====== */
.section{margin-bottom:20px}
.section-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px}
.section-title{font-size:14px;font-weight:600;color:var(--text-secondary);display:flex;align-items:center;gap:8px;letter-spacing:.3px}
.section-title svg{width:15px;height:15px;opacity:.6}
.metric-tabs{display:flex;gap:4px;background:var(--bg-secondary);border:1px solid var(--border);border-radius:10px;padding:3px}
.metric-tab{padding:7px 18px;border:none;border-radius:8px;cursor:pointer;font-size:12px;font-weight:500;background:transparent;color:var(--text-muted);transition:all .2s ease;font-family:inherit;position:relative}
.metric-tab:hover{color:var(--text-primary);background:rgba(255,255,255,.04)}
.metric-tab.active{background:linear-gradient(135deg,rgba(78,205,196,.15),rgba(78,205,196,.08));color:var(--accent);box-shadow:0 1px 8px rgba(78,205,196,.15)}
.metric-tab:active{transform:scale(.96)}

/* ====== Heatmap Container ====== */
.heatmap-container{position:relative;background:var(--bg-card);border:1px solid var(--border);border-radius:14px;padding:20px 20px 14px;overflow:hidden;box-shadow:0 4px 28px rgba(0,0,0,.25),0 0 0 1px rgba(255,255,255,.02) inset}
.heatmap-container::before{content:'';position:absolute;top:-1px;left:20px;right:20px;height:1px;background:linear-gradient(90deg,transparent,rgba(78,205,196,.2),transparent)}
.heatmap-container::after{content:'';position:absolute;inset:0;pointer-events:none;box-shadow:inset 0 2px 10px rgba(0,0,0,.4);border-radius:14px}
canvas#heatmap{width:100%;height:180px;display:block;cursor:crosshair;border-radius:8px}
canvas#heatmap:focus{outline:none}
canvas#heatmap:focus-visible{box-shadow:0 0 0 2px rgba(78,205,196,.3)}

/* ====== Skeleton Loading ====== */
.skeleton-overlay{position:absolute;inset:20px 20px 14px;border-radius:8px;overflow:hidden;pointer-events:none;z-index:2;display:flex;flex-direction:column;gap:6px;padding:12px 0}
.skeleton-overlay.hidden{display:none}
.skel-bar{height:6px;border-radius:3px;background:linear-gradient(90deg,#1e2140 25%,#2a2d55 50%,#1e2140 75%);background-size:200% 100%;animation:shimmer 1.8s ease-in-out infinite;opacity:.5}
.skel-bar:nth-child(1){width:60%;animation-delay:0s}
.skel-bar:nth-child(2){width:100%;animation-delay:.2s}
.skel-bar:nth-child(3){width:80%;animation-delay:.4s}
.skel-bar:nth-child(4){width:45%;animation-delay:.6s}
.skel-bar:nth-child(5){width:90%;animation-delay:.25s}
.skel-bar:nth-child(6){width:70%;animation-delay:.45s}
@keyframes shimmer{0%{background-position:200% 0}100%{background-position:-200% 0}}

/* ====== Tooltip ====== */
.tooltip{position:fixed;background:rgba(15,14,23,.95);border:1px solid var(--border-light);border-radius:12px;padding:16px 18px;font-size:12px;pointer-events:none;z-index:1000;display:none;box-shadow:0 12px 40px rgba(0,0,0,.6),0 0 0 1px rgba(255,255,255,.05);min-width:200px;backdrop-filter:blur(16px)}
.tooltip::before{content:'';position:absolute;top:0;left:0;right:0;height:2px;background:linear-gradient(90deg,var(--accent),var(--brand));border-radius:12px 12px 0 0}
.tooltip .tt-time{color:var(--accent);font-size:13px;font-weight:700;margin-bottom:10px;padding-bottom:8px;border-bottom:1px solid rgba(255,255,255,.08)}
.tt-row{display:flex;justify-content:space-between;align-items:center;padding:4px 0}
.tt-row .tt-label{color:var(--text-muted);font-size:11px;letter-spacing:.3px}
.tt-row .tt-val{font-weight:600;font-variant-numeric:tabular-nums;color:var(--text-primary)}
.tt-bar-wrap{height:3px;background:var(--border);border-radius:2px;margin-top:1px;flex:0 0 70px;margin-left:8px;overflow:hidden}
.tt-bar{height:100%;border-radius:2px;transition:width .2s ease}

/* ====== Legend ====== */
.legend{display:flex;gap:20px;margin-top:14px;font-size:11px;color:var(--text-muted);justify-content:center;align-items:center}
.legend-item{display:flex;align-items:center;gap:5px}
.legend-item .swatch{width:16px;height:8px;border-radius:2px;box-shadow:0 0 4px rgba(0,0,0,.3)}

/* ====== Time Controls ====== */
.time-controls{display:flex;flex-wrap:wrap;align-items:center;gap:10px;margin-top:14px;padding:0 4px}
.time-left{display:flex;align-items:center;gap:6px;flex-wrap:wrap}
.quick-presets{display:flex;gap:4px;flex-wrap:wrap}
.preset-btn{padding:5px 12px;border:1px solid var(--border);border-radius:8px;background:var(--bg-secondary);color:var(--text-muted);font-size:11px;font-weight:500;cursor:pointer;transition:all .2s;font-family:inherit;white-space:nowrap}
.preset-btn:hover{border-color:var(--border-light);color:var(--text-primary);background:var(--bg-card)}
.preset-btn:active{transform:scale(.95)}
.preset-btn.active{border-color:var(--accent);color:var(--accent);background:rgba(78,205,196,.08)}
.time-input-group{display:flex;align-items:center;gap:6px}
.time-input-group input[type="datetime-local"]{background:var(--bg-secondary);border:1px solid var(--border);border-radius:8px;color:var(--text-primary);padding:5px 10px;font-size:12px;font-family:inherit;outline:none;transition:border-color .2s;min-width:180px}
.time-input-group input[type="datetime-local"]:focus{border-color:var(--accent)}
.time-input-group input[type="datetime-local"]::-webkit-calendar-picker-indicator{filter:invert(.7)}
.time-input-group input[type="datetime-local"]::-webkit-datetime-edit{color:var(--text-primary)}
.time-input-group input[type="datetime-local"]::-webkit-date-and-time-value{color:var(--text-primary)}
.time-input-group input[type="datetime-local"]:invalid{color:var(--text-muted)}
.time-input-group input[type="datetime-local"].input-error{border-color:var(--brand)!important}
.go-btn{padding:5px 14px;border:1px solid var(--accent);border-radius:8px;background:rgba(78,205,196,.1);color:var(--accent);font-size:11px;font-weight:600;cursor:pointer;transition:all .2s;font-family:inherit}
.go-btn:hover{background:rgba(78,205,196,.2)}
.go-btn:active{transform:scale(.95)}
.time-right{display:flex;align-items:center;gap:6px;margin-left:auto}
.refresh-label{font-size:10px;color:var(--text-muted);text-transform:uppercase;letter-spacing:.8px;white-space:nowrap}
.refresh-btns{display:flex;gap:4px}
.refresh-btn{padding:5px 10px;border:1px solid var(--border);border-radius:8px;background:var(--bg-secondary);color:var(--text-muted);font-size:11px;font-weight:500;cursor:pointer;transition:all .2s;font-family:inherit;white-space:nowrap}
.refresh-btn:hover:not(.disabled){border-color:var(--border-light);color:var(--text-primary);background:var(--bg-card)}
.refresh-btn:active:not(.disabled){transform:scale(.95)}
.refresh-btn.active{border-color:var(--accent);color:var(--accent);background:rgba(78,205,196,.08)}
.refresh-btn.disabled{opacity:.35;cursor:not-allowed;pointer-events:none}

/* ====== Zoom Bar ====== */
.zoom-bar{display:none;align-items:center;gap:10px;margin-top:8px;padding:6px 14px;background:var(--bg-secondary);border:1px solid var(--border);border-radius:8px;font-size:11px}
.zoom-bar.visible{display:flex}
.zoom-range{color:var(--text-secondary);font-variant-numeric:tabular-nums;letter-spacing:.2px}
.zoom-reset{padding:3px 10px;border:1px solid var(--border);border-radius:6px;background:transparent;color:var(--text-muted);font-size:10px;cursor:pointer;transition:all .2s;font-family:inherit;margin-left:auto;letter-spacing:.3px}
.zoom-reset:hover{border-color:var(--brand);color:var(--brand)}

/* ====== Detail Container ====== */
.detail-container{background:var(--bg-card);border:1px solid var(--border);border-radius:14px;padding:24px;box-shadow:0 4px 28px rgba(0,0,0,.2);position:relative;min-height:200px}
.no-snapshot{text-align:center;padding:56px 20px}
.no-snapshot .ns-box{display:inline-block;background:var(--bg-secondary);border:1px dashed var(--border-light);border-radius:16px;padding:32px 40px;margin-bottom:8px}
.no-snapshot .ns-icon{font-size:36px;margin-bottom:8px;display:block;opacity:.3}
.no-snapshot .ns-text{color:var(--text-muted);font-size:14px}
.no-snapshot .ns-hint{color:var(--text-muted);font-size:12px;margin-top:8px;opacity:.6}

/* ====== Snapshot Info ====== */
.snapshot-info{margin-bottom:20px}
.snap-header{display:flex;align-items:center;gap:12px;margin-bottom:16px}
.snap-header .clock-icon{width:36px;height:36px;border-radius:10px;background:linear-gradient(135deg,var(--bg-surface),#1a3a70);display:flex;align-items:center;justify-content:center;flex-shrink:0;box-shadow:0 2px 8px rgba(78,205,196,.1)}
.snap-header .clock-icon svg{width:18px;height:18px;stroke:var(--accent);fill:none;stroke-width:2;stroke-linecap:round}
.snap-time{font-size:19px;font-weight:700;letter-spacing:-0.3px}
.snap-time-sub{font-size:11px;color:var(--text-muted);margin-left:8px;font-weight:400}
.sys-stats{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:10px}
.stat-card{background:var(--bg-secondary);border:1px solid var(--border);border-radius:10px;padding:12px 16px;display:flex;align-items:center;gap:12px;transition:border-color .2s,box-shadow .2s;position:relative}
.stat-card:hover{border-color:var(--border-light);box-shadow:0 2px 12px rgba(0,0,0,.2)}
.stat-card .sc-icon{width:32px;height:32px;border-radius:8px;display:flex;align-items:center;justify-content:center;font-size:13px;font-weight:700;flex-shrink:0}
.stat-card.cpu-card .sc-icon{background:rgba(78,205,196,.12);color:var(--cpu-blue)}
.stat-card.mem-card .sc-icon{background:rgba(255,230,109,.12);color:var(--mem-green)}
.stat-card.gpu-card .sc-icon{background:rgba(236,72,153,.12);color:var(--gpu-pink)}
.stat-card.dr-card .sc-icon{background:rgba(255,159,67,.12);color:var(--disk-orange)}
.stat-card.dw-card .sc-icon{background:rgba(168,85,247,.12);color:var(--disk-purple)}
.stat-card .sc-body{display:flex;flex-direction:column;min-width:0}
.stat-card .sc-label{font-size:10px;text-transform:uppercase;letter-spacing:.5px;color:var(--text-muted);line-height:1.2;position:relative;cursor:help}
.sc-tip{display:inline-block;position:relative}
.sc-tip::after{content:attr(data-tip);position:absolute;bottom:calc(100% + 6px);left:50%;transform:translateX(-50%);background:rgba(15,14,23,.95);border:1px solid var(--border-light);border-radius:8px;padding:6px 10px;font-size:11px;text-transform:none;letter-spacing:normal;color:var(--text-secondary);white-space:nowrap;pointer-events:none;opacity:0;transition:opacity .2s;z-index:100;box-shadow:0 4px 16px rgba(0,0,0,.4)}
.sc-tip:hover::after{opacity:1}
.stat-card .sc-value{font-size:16px;font-weight:700;font-variant-numeric:tabular-nums;line-height:1.3;transition:color .3s}
.stat-card .sc-bar{height:3px;background:var(--border);border-radius:2px;margin-top:5px;overflow:hidden}
.stat-card .sc-bar-fill{height:100%;border-radius:2px;transition:width .5s ease}
.stat-card.cpu-card .sc-bar-fill{background:linear-gradient(90deg,#4ecdc4,#38b2ac)}
.stat-card.mem-card .sc-bar-fill{background:linear-gradient(90deg,#ffe66d,#fbbf24)}
.stat-card.gpu-card .sc-bar-fill{background:linear-gradient(90deg,#ec4899,#db2777)}
.stat-card.dr-card .sc-bar-fill{background:linear-gradient(90deg,#ff9f43,#fb923c)}
.stat-card.dw-card .sc-bar-fill{background:linear-gradient(90deg,#a855f7,#9333ea)}
.stat-card.nu-card .sc-icon{background:rgba(34,211,238,.12);color:var(--net-up-cyan)}
.stat-card.nd-card .sc-icon{background:rgba(96,165,250,.12);color:var(--net-down-blue)}
.stat-card.nu-card .sc-bar-fill{background:linear-gradient(90deg,#22d3ee,#06b6d4)}
.stat-card.nd-card .sc-bar-fill{background:linear-gradient(90deg,#60a5fa,#3b82f6)}

/* ====== Process Table ====== */
.table-wrap{border:1px solid var(--border);border-radius:10px;overflow:hidden;margin-top:4px}
.table-scroll{max-height:440px;overflow-y:auto;overflow-x:auto}
.table-scroll::-webkit-scrollbar{width:5px;height:5px}
.table-scroll::-webkit-scrollbar-track{background:var(--bg-secondary)}
.table-scroll::-webkit-scrollbar-thumb{background:var(--border-light);border-radius:3px}
.table-scroll::-webkit-scrollbar-thumb:hover{background:#555}
table.process-table{width:100%;border-collapse:collapse}
table.process-table th{background:var(--bg-surface);padding:11px 14px;text-align:left;cursor:pointer;user-select:none;font-size:10px;font-weight:600;color:var(--text-secondary);position:sticky;top:0;z-index:1;text-transform:uppercase;letter-spacing:.6px;border-bottom:1px solid var(--border);transition:background .15s;overflow:visible}
table.process-table th:first-child{border-radius:0}
table.process-table th:last-child{border-radius:0}
table.process-table th:hover{background:#1a3a70;z-index:5}
table.process-table th .sort-arrow{margin-left:4px;font-size:9px;opacity:.3;transition:opacity .2s}
table.process-table th.sorted .sort-arrow{opacity:1;color:var(--accent)}
.th-tip{position:relative;z-index:1;cursor:help;display:inline-block}
.th-tip::after{content:attr(data-tip);position:absolute;top:calc(100% + 4px);left:50%;transform:translateX(-50%);background:rgba(15,14,23,.95);border:1px solid var(--border-light);border-radius:8px;padding:6px 10px;font-size:11px;font-weight:400;text-transform:none;letter-spacing:normal;color:var(--text-secondary);white-space:nowrap;pointer-events:none;opacity:0;transition:opacity .2s;z-index:100;box-shadow:0 4px 16px rgba(0,0,0,.4)}
.th-tip:hover::after{opacity:1}
table.process-table td{padding:10px 14px;border-bottom:1px solid rgba(42,42,74,.4);font-size:13px;transition:background .12s}
table.process-table tbody tr{transition:all .15s ease}
table.process-table tbody tr:nth-child(even){background:var(--row-even)}
table.process-table tbody tr:nth-child(odd){background:var(--row-odd)}
table.process-table tbody tr:hover{background:var(--bg-card-hover)!important}
table.process-table tbody tr.spike-cpu{background:rgba(233,69,96,.06);border-left:3px solid var(--spike-red)}
table.process-table tbody tr.spike-cpu:hover{background:rgba(233,69,96,.12)!important}
table.process-table tbody tr.spike-mem{background:rgba(255,159,67,.06);border-left:3px solid var(--spike-orange)}
table.process-table tbody tr.spike-mem:hover{background:rgba(255,159,67,.12)!important}
table.process-table td.pid-cell{color:var(--text-muted);font-size:11px;font-family:'SF Mono','Consolas','Menlo',monospace}
table.process-table td.name-cell{font-weight:500;max-width:280px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
table.process-table td.disk-cell{font-variant-numeric:tabular-nums;font-size:12px;color:var(--text-secondary);white-space:nowrap}
.cpu-bar-wrap{display:inline-flex;align-items:center;gap:8px;min-width:130px}
.cpu-bar-track{flex:1;height:5px;background:rgba(255,255,255,.06);border-radius:3px;overflow:hidden;position:relative}
.cpu-bar{display:block;height:100%;border-radius:3px;min-width:2px;transition:width .4s ease}
.cpu-bar.low{background:linear-gradient(90deg,#4ecdc4,#38b2ac)}
.cpu-bar.mid{background:linear-gradient(90deg,#ffe66d,#fbbf24)}
.cpu-bar.high{background:linear-gradient(90deg,#ff9f43,#fb923c)}
.cpu-bar.extreme{background:linear-gradient(90deg,#e94560,#f87171)}
.cpu-val{font-variant-numeric:tabular-nums;font-weight:600;min-width:42px;text-align:right}
.badge{font-size:10px;font-weight:600;padding:2px 8px;border-radius:5px;margin-left:4px;letter-spacing:.2px;white-space:nowrap}
.badge.cpu-spike{background:rgba(233,69,96,.15);color:#f87171;border:1px solid rgba(233,69,96,.25)}
.badge.mem-spike{background:rgba(255,159,67,.15);color:#fbbf24;border:1px solid rgba(255,159,67,.25)}
.loading{text-align:center;padding:48px;color:var(--text-muted)}
.loading .spinner{width:28px;height:28px;border:3px solid var(--border);border-top-color:var(--accent);border-radius:50%;animation:spin .7s linear infinite;margin:0 auto 14px}
.loading .spinner-text{font-size:13px;opacity:.7}
@keyframes spin{to{transform:rotate(360deg)}}
.error-box{background:rgba(233,69,96,.08);border:1px solid rgba(233,69,96,.25);border-radius:10px;padding:14px 18px;color:#f87171;font-size:13px;display:flex;align-items:center;gap:10px}
.error-box svg{flex-shrink:0;width:18px;height:18px}

/* ====== Animations ====== */
.fade-in{animation:fadeIn .4s ease}
@keyframes fadeIn{from{opacity:0;transform:translateY(10px)}to{opacity:1;transform:translateY(0)}}

/* ====== Footer ====== */
.footer{text-align:center;padding:28px 0 8px;font-size:11px;color:var(--text-muted);letter-spacing:.3px;opacity:.5}
.footer a{color:var(--text-muted);text-decoration:none;transition:color .2s}
.footer a:hover{color:var(--accent)}

/* ====== Light theme overrides ====== */
html[data-theme="light"] body{background-image:radial-gradient(ellipse at 50% 0%,#e3ecf7 0%,transparent 70%)}
html[data-theme="light"] header{background:var(--bg-secondary);box-shadow:0 2px 12px rgba(20,40,80,.05)}
html[data-theme="light"] header h1{text-shadow:none}
html[data-theme="light"] .rt-card:hover,html[data-theme="light"] .stat-card:hover{box-shadow:0 2px 10px rgba(20,40,80,.08)}
html[data-theme="light"] .heatmap-container{box-shadow:0 2px 12px rgba(20,40,80,.06)}
html[data-theme="light"] .heatmap-container::before{background:linear-gradient(90deg,transparent,rgba(13,148,136,.25),transparent)}
html[data-theme="light"] .heatmap-container::after{box-shadow:none}
html[data-theme="light"] .rt-card .rt-value.warn{color:#ea580c;text-shadow:none}
html[data-theme="light"] .rt-card .rt-value.danger{color:#dc2626;text-shadow:none}
html[data-theme="light"] .tooltip{background:rgba(255,255,255,.98);border-color:var(--border-light);box-shadow:0 8px 28px rgba(20,40,80,.16)}
html[data-theme="light"] .tooltip .tt-time{border-bottom-color:var(--border)}
html[data-theme="light"] .sc-tip::after,html[data-theme="light"] .th-tip::after{background:rgba(255,255,255,.98);border-color:var(--border-light);color:var(--text-secondary);box-shadow:0 4px 16px rgba(20,40,80,.14)}
html[data-theme="light"] table.process-table th{color:var(--text-secondary)}
html[data-theme="light"] table.process-table th:hover{background:var(--bg-surface)}
html[data-theme="light"] table.process-table td{border-bottom-color:var(--border)}
html[data-theme="light"] table.process-table tbody tr.spike-cpu{background:rgba(220,38,38,.05)}
html[data-theme="light"] table.process-table tbody tr.spike-mem{background:rgba(234,88,12,.05)}
html[data-theme="light"] .cpu-bar-track{background:rgba(20,40,80,.08)}
html[data-theme="light"] .skeleton-overlay .skel-bar{background:linear-gradient(90deg,#e8edf4 25%,#f4f7fb 50%,#e8edf4 75%)}
html[data-theme="light"] .preset-btn.active,html[data-theme="light"] .refresh-btn.active,html[data-theme="light"] .metric-tab.active{background:rgba(13,148,136,.1)}
html[data-theme="light"] .no-snapshot .ns-box{background:var(--bg-secondary)}
html[data-theme="light"] .loading .spinner{border-color:var(--border)}

/* ====== Theme toggle button ====== */
.theme-toggle{position:absolute;right:20px;top:50%;transform:translateY(-50%);width:36px;height:36px;border-radius:10px;border:0.5px solid var(--border);background:var(--bg-card);color:var(--text-secondary);cursor:pointer;display:flex;align-items:center;justify-content:center;z-index:3;transition:all .2s}
.theme-toggle:hover{border-color:var(--border-light);color:var(--accent)}
.theme-toggle svg{width:18px;height:18px;stroke:currentColor;fill:none;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}

/* ====== Lag events panel ====== */
.event-list{margin-top:12px}
.event-panel-empty{font-size:12px;color:var(--text-muted);padding:10px 14px;border:0.5px dashed var(--border);border-radius:8px;background:var(--bg-secondary)}
.event-panel-head{display:flex;align-items:baseline;gap:12px;margin-bottom:8px;padding:0 2px}
.event-panel-title{font-size:13px;font-weight:500;color:var(--text-primary)}
.event-panel-hint{font-size:11px;color:var(--text-muted)}
.event-rows{display:flex;flex-direction:column;gap:5px}
.event-row{display:flex;align-items:center;gap:10px;padding:8px 12px;border-radius:8px;border:0.5px solid var(--border);background:var(--bg-secondary);font-size:12px;cursor:pointer;transition:all .18s}
.event-row:hover{border-color:var(--spike-red);background:var(--bg-card-hover)}
.event-row .ev-dot{width:8px;height:8px;border-radius:50%;flex-shrink:0}
.event-row.ev-disk .ev-dot{background:var(--spike-orange)}
.event-row.ev-cpu .ev-dot{background:var(--spike-red)}
.event-row.ev-dpc .ev-dot{background:var(--disk-purple)}
.event-row .ev-time{font-variant-numeric:tabular-nums;color:var(--text-primary);font-weight:500;white-space:nowrap}
.event-row .ev-badge{padding:2px 8px;border-radius:5px;font-size:11px;white-space:nowrap;background:rgba(220,38,38,.12);color:var(--spike-red)}
.event-row.ev-disk .ev-badge{background:rgba(234,88,12,.12);color:var(--spike-orange)}
.event-row.ev-dpc .ev-badge{background:rgba(168,85,247,.12);color:var(--disk-purple)}
.event-row .ev-detail{flex:1;color:var(--text-secondary);overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.event-row .ev-goto{color:var(--accent);font-size:11px;white-space:nowrap}
.event-toggle{display:block;width:100%;margin-top:8px;padding:6px;border:0.5px solid var(--border);border-radius:8px;background:transparent;color:var(--accent);font-size:11px;cursor:pointer;transition:all .18s}
.event-toggle:hover{background:var(--bg-card-hover);border-color:var(--accent)}

/* ====== Spike attribution panel ====== */
.attribution-panel{margin:0 0 16px;padding:14px 16px;border:0.5px solid var(--border);border-radius:10px;background:var(--bg-secondary)}
.attr-head{display:flex;align-items:center;gap:10px;margin-bottom:10px}
.attr-title{font-size:14px;font-weight:600;color:var(--text-primary)}
.attr-sub{font-size:11px;color:var(--text-muted);flex:1}
.attr-close{border:none;background:transparent;color:var(--text-muted);font-size:20px;line-height:1;cursor:pointer;padding:0 4px}
.attr-close:hover{color:var(--spike-red)}
.attr-sys{display:flex;flex-wrap:wrap;gap:8px 18px;padding:8px 10px;margin-bottom:12px;border-radius:8px;background:var(--bg-card)}
.attr-sys-item{display:flex;align-items:baseline;gap:8px;font-size:11px}
.attr-sys-label{color:var(--text-muted);min-width:48px}
.attr-sys-val{color:var(--text-secondary);font-variant-numeric:tabular-nums}
.attr-sys-val b{font-weight:600;color:var(--text-secondary)}
.attr-sys-val b.attr-up{color:var(--spike-red)}
.attr-sys-item.attr-warn .attr-sys-val{color:var(--spike-orange)}
.attr-cards{display:grid;grid-template-columns:repeat(4,1fr);gap:10px}
.attr-card{padding:10px;border-radius:8px;background:var(--bg-card);border-left:3px solid var(--border)}
.attr-card.attr-cpu{border-left-color:var(--cpu-blue)}
.attr-card.attr-mem{border-left-color:var(--mem-green)}
.attr-card.attr-ior{border-left-color:var(--disk-orange)}
.attr-card.attr-iow{border-left-color:var(--disk-purple)}
.attr-card-title{font-size:11px;font-weight:600;color:var(--text-primary);margin-bottom:8px}
.attr-row{display:flex;align-items:center;gap:5px;font-size:10px;margin-bottom:6px;flex-wrap:wrap}
.attr-proc{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;color:var(--text-primary);cursor:pointer}
.attr-proc:hover{color:var(--accent);text-decoration:underline}
.attr-from,.attr-to{color:var(--text-muted);font-variant-numeric:tabular-nums}
.attr-arrow{color:var(--text-muted)}
.attr-delta{color:var(--spike-red);font-weight:600;font-variant-numeric:tabular-nums}
.attr-empty{font-size:10px;color:var(--text-muted);padding:4px 0}
.attr-newtag{display:inline-block;padding:0 5px;border-radius:4px;background:rgba(34,197,94,.16);color:#22c55e;font-size:9px}
.attr-new{margin-top:10px;font-size:11px;display:flex;flex-wrap:wrap;gap:6px;align-items:center}
.attr-new-label{color:var(--text-muted)}
.attr-newchip{padding:2px 8px;border-radius:5px;background:rgba(34,197,94,.12);color:#22c55e;cursor:pointer;font-size:10px}
.attr-newchip:hover{background:rgba(34,197,94,.22)}
.badge.io-spike{background:rgba(168,85,247,.15);color:var(--disk-purple);border:1px solid rgba(168,85,247,.25)}
.badge.new-proc{background:rgba(34,197,94,.15);color:#22c55e;border:1px solid rgba(34,197,94,.25)}
table.process-table tbody tr.spike-io{background:rgba(168,85,247,.06);border-left:3px solid var(--disk-purple)}
table.process-table tbody tr.spike-io:hover{background:rgba(168,85,247,.12)!important}
@media(max-width:900px){.attr-cards{grid-template-columns:repeat(2,1fr)}}

/* ====== Process icons ====== */
.proc-icon-holder{display:inline-flex;align-items:center;justify-content:center;width:20px;height:20px;flex-shrink:0;vertical-align:middle;margin-right:8px}
.proc-icon{width:18px;height:18px;border-radius:4px;object-fit:contain;display:block}
.proc-icon-fallback{display:flex;align-items:center;justify-content:center;color:#fff;font-size:10px;font-weight:700;border-radius:4px;line-height:1}
/* Keep td as a table-cell so border-collapse stays intact. Older revisions set
   display:flex here, which broke the row's bottom border after the Name column. */
table.process-table td.name-cell{white-space:nowrap}
.proc-name-text{display:inline-block;vertical-align:middle;max-width:180px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}

/* ====== Process toolbar ====== */
.proc-toolbar{display:flex;align-items:center;gap:10px;margin:14px 0 8px;flex-wrap:wrap}
.proc-count{font-size:13px;font-weight:500;color:var(--text-secondary);margin-right:auto}
.proc-search{padding:6px 12px;border:0.5px solid var(--border);border-radius:8px;background:var(--bg-secondary);color:var(--text-primary);font-size:12px;font-family:inherit;min-width:200px;outline:none;transition:border-color .2s}
.proc-search:focus{border-color:var(--accent)}
.proc-search::placeholder{color:var(--text-muted)}
.export-btn{padding:6px 14px;border:0.5px solid var(--accent);border-radius:8px;background:rgba(13,148,136,.08);color:var(--accent);font-size:12px;font-weight:500;cursor:pointer;transition:all .2s;font-family:inherit}
.export-btn:hover{background:rgba(13,148,136,.18)}
.export-btn:active{transform:scale(.96)}

/* ====== Responsive ====== */
@media(max-width:768px){
    #app{padding:12px 14px 24px}
    header{flex-direction:column;gap:12px;padding:14px 16px}
    .realtime-cards{width:100%;margin-left:0;flex-wrap:wrap}
    .rt-card{flex:0 0 calc(33.33% - 7px);padding:8px 10px}
    .rt-card .rt-value{font-size:16px}
    .rt-card .rt-icon{width:32px;height:32px;font-size:10px}
    .sys-stats{grid-template-columns:1fr 1fr}
    .section-header{flex-direction:column;gap:8px;align-items:flex-start}
    .time-controls{flex-direction:column;align-items:flex-start}
    .time-right{margin-left:0}
}

/* ====== History analysis modal (in-page, theme-inherited) ====== */
.modal-overlay{position:fixed;inset:0;background:rgba(0,0,0,.55);z-index:100;display:flex;align-items:center;justify-content:center;padding:24px;backdrop-filter:blur(3px)}
html[data-theme="light"] .modal-overlay{background:rgba(30,40,60,.35)}
.modal-win{width:min(1080px,96vw);max-height:92vh;display:flex;flex-direction:column;background:var(--bg-secondary);border:1px solid var(--border);border-radius:16px;box-shadow:0 20px 60px rgba(0,0,0,.4);overflow:hidden}
.modal-head{display:flex;align-items:center;justify-content:space-between;padding:16px 22px;border-bottom:1px solid var(--border);background:var(--bg-card)}
.modal-title{display:flex;align-items:center;gap:10px;font-size:15px;font-weight:600;color:var(--text-primary)}
.modal-title svg{width:19px;height:19px;fill:none;stroke:var(--accent);stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.modal-close{border:none;background:transparent;color:var(--text-muted);font-size:26px;line-height:1;cursor:pointer;padding:0 4px;transition:color .15s}
.modal-close:hover{color:var(--spike-red)}
.modal-toolbar{display:flex;align-items:center;gap:10px;flex-wrap:wrap;padding:12px 22px;border-bottom:1px solid var(--border);background:var(--bg-secondary)}
.modal-toolbar label{font-size:11px;color:var(--text-muted)}
.modal-toolbar select{background:var(--bg-card);border:1px solid var(--border);border-radius:7px;color:var(--text-primary);font-size:12px;padding:7px 10px;outline:none;font-family:inherit}
.modal-toolbar select:focus{border-color:var(--accent)}
.ha-btn{padding:7px 18px;border:none;border-radius:7px;background:var(--accent);color:var(--bg-primary);font-size:12px;font-weight:600;cursor:pointer;transition:filter .15s}
.ha-btn:hover{filter:brightness(1.1)}
html[data-theme="light"] .ha-btn{color:#fff}
.ha-range{font-size:11px;color:var(--text-muted);margin-left:auto}
.modal-body{flex:1;overflow-y:auto;padding:20px 22px}
.ha-placeholder{display:flex;align-items:center;justify-content:center;min-height:320px;color:var(--text-muted);font-size:13px;text-align:center;line-height:1.8}

.ha-section{margin-bottom:22px}
.ha-section-title{display:flex;align-items:center;gap:8px;font-size:13px;font-weight:600;color:var(--text-primary);margin-bottom:12px;padding-bottom:8px;border-bottom:1px solid var(--border)}
.ha-section-title .ha-badge{font-size:10px;font-weight:400;color:var(--text-muted);background:var(--bg-card);padding:2px 8px;border-radius:5px;border:1px solid var(--border)}

.ha-verdict{background:var(--bg-card);border:1px solid var(--border);border-left:3px solid var(--accent);border-radius:10px;padding:16px 18px;line-height:1.9;font-size:13px;color:var(--text-secondary)}
.ha-verdict b{color:var(--text-primary)}
.ha-verdict .hl-red{color:var(--spike-red);font-weight:600}
.ha-verdict .hl-amber{color:var(--spike-orange);font-weight:600}
.ha-verdict ul{margin:6px 0 0 20px}
.ha-verdict li{margin:3px 0}

.ha-cards{display:grid;grid-template-columns:repeat(4,1fr);gap:12px}
@media(max-width:900px){.ha-cards{grid-template-columns:repeat(2,1fr)}}
.ha-kpi{background:var(--bg-card);border:1px solid var(--border);border-radius:10px;padding:14px}
.ha-kpi-label{font-size:11px;color:var(--text-muted);margin-bottom:6px}
.ha-kpi-value{font-size:20px;font-weight:600;color:var(--text-primary);font-variant-numeric:tabular-nums}
.ha-kpi-value.warn{color:var(--spike-red)}
.ha-kpi-sub{font-size:10px;color:var(--text-muted);margin-top:4px}

.ha-cols{display:grid;grid-template-columns:1fr 1fr;gap:14px}
@media(max-width:900px){.ha-cols{grid-template-columns:1fr}}
.ha-panel{background:var(--bg-card);border:1px solid var(--border);border-radius:10px;padding:14px}
.ha-panel h4{font-size:12px;font-weight:600;color:var(--text-primary);margin:0 0 10px}
.ha-bars{display:flex;flex-direction:column;gap:7px}
.ha-bar-row{display:flex;align-items:center;gap:8px;font-size:11px}
.ha-bar-label{width:52px;color:var(--text-secondary);flex-shrink:0}
.ha-bar-track{flex:1;height:9px;border-radius:5px;background:var(--bg-surface);overflow:hidden}
.ha-bar-fill{height:100%;border-radius:5px}
.ha-bar-val{width:56px;text-align:right;color:var(--text-primary);font-variant-numeric:tabular-nums;flex-shrink:0}

.ha-table{width:100%;border-collapse:collapse;font-size:11px}
.ha-table th{text-align:left;padding:8px;color:var(--text-muted);font-weight:500;border-bottom:1px solid var(--border)}
.ha-table td{padding:8px;border-bottom:0.5px solid var(--border);color:var(--text-secondary)}
.ha-table tr:last-child td{border-bottom:none}
.ha-table .rank{color:var(--text-muted);width:24px}
.ha-table .pname{color:var(--text-primary);font-weight:500}
.ha-table .num{font-variant-numeric:tabular-nums;text-align:right}
.ha-table .danger{color:var(--spike-red);font-weight:600}
.ha-table .warn{color:var(--spike-orange)}

.ha-timeline{display:flex;align-items:flex-end;gap:4px;height:110px;padding-top:8px}
.ha-tl-col{flex:1;display:flex;flex-direction:column;align-items:center;justify-content:flex-end;height:100%;gap:4px}
.ha-tl-bar{width:100%;min-height:2px;background:var(--accent);border-radius:3px 3px 0 0;transition:height .3s}
.ha-tl-bar.hot{background:var(--spike-red)}
.ha-tl-num{font-size:9px;color:var(--text-muted)}
.ha-tl-hour{font-size:9px;color:var(--text-muted);white-space:nowrap}

.err-archive-btn{margin-left:auto;padding:6px 12px;border:0.5px solid var(--accent);border-radius:6px;background:transparent;color:var(--accent);font-size:11px;cursor:pointer;white-space:nowrap;transition:all .15s}
.err-archive-btn:hover{background:var(--accent);color:var(--bg-primary)}
html[data-theme="light"] .err-archive-btn:hover{color:#fff}
.ha-empty{color:var(--text-muted);font-size:12px;padding:14px 0}
.ha-note{font-size:11px;color:var(--text-muted);line-height:1.7;margin-top:10px}

</style>
<style>
.hist-top{display:flex;align-items:center;gap:14px;flex-wrap:wrap;margin-bottom:18px}
.hist-back{display:inline-flex;align-items:center;gap:6px;padding:8px 14px;border:0.5px solid var(--border);border-radius:8px;background:var(--bg-secondary);color:var(--text-secondary);font-size:12px;text-decoration:none;cursor:pointer;transition:all .18s}
.hist-back:hover{border-color:var(--accent);color:var(--accent)}
.hist-title{font-size:15px;font-weight:600;color:var(--text-primary)}
.hist-range{font-size:11px;color:var(--text-muted);margin-left:auto}
.hist-bar{display:flex;align-items:center;gap:12px;flex-wrap:wrap;padding:14px 16px;background:var(--bg-card);border:1px solid var(--border);border-radius:12px;margin-bottom:16px}
.hist-bar label{font-size:11px;color:var(--text-muted)}
.hist-bar select,.hist-bar input{background:var(--bg-secondary);border:0.5px solid var(--border);border-radius:7px;color:var(--text-primary);font-size:12px;padding:7px 10px;outline:none;font-family:inherit}
.hist-bar select:focus,.hist-bar input:focus{border-color:var(--accent)}
.hist-bar button{padding:7px 16px;border:none;border-radius:7px;background:var(--accent);color:#04121a;font-size:12px;font-weight:600;cursor:pointer}
.hist-bar button:hover{filter:brightness(1.08)}
.hist-chart-wrap{position:relative;background:var(--bg-card);border:1px solid var(--border);border-radius:14px;padding:18px;margin-bottom:16px}
.hist-chart-wrap canvas{width:100%;height:300px;display:block}
.hist-empty{position:absolute;inset:0;display:flex;align-items:center;justify-content:center;color:var(--text-muted);font-size:13px}
.hist-grid{display:grid;grid-template-columns:1fr 1fr;gap:16px}
@media(max-width:900px){.hist-grid{grid-template-columns:1fr}}
.hist-panel{background:var(--bg-card);border:1px solid var(--border);border-radius:14px;padding:18px}
.hist-panel h3{font-size:13px;font-weight:600;color:var(--text-primary);margin:0 0 14px;display:flex;align-items:center;gap:8px}
.hist-row{display:flex;align-items:center;gap:10px;padding:8px 0;border-bottom:0.5px solid var(--border);font-size:12px}
.hist-row:last-child{border-bottom:none}
.hist-rank{width:22px;height:22px;border-radius:6px;background:var(--bg-secondary);color:var(--text-muted);display:flex;align-items:center;justify-content:center;font-size:11px;font-weight:600;flex-shrink:0}
.hist-proc{flex:1;color:var(--text-primary);overflow:hidden;text-overflow:ellipsis;white-space:nowrap;cursor:pointer}
.hist-proc:hover{color:var(--accent)}
.hist-val{color:var(--accent);font-variant-numeric:tabular-nums;font-weight:600}
.hist-stat{display:flex;flex-direction:column;gap:4px;padding:10px 0;border-bottom:0.5px solid var(--border)}
.hist-stat:last-child{border-bottom:none}
.hist-stat-label{font-size:11px;color:var(--text-muted)}
.hist-stat-value{font-size:16px;font-weight:600;color:var(--text-primary);font-variant-numeric:tabular-nums}
.hist-stat-value.warn{color:var(--spike-red)}
.hist-meta{font-size:11px;color:var(--text-muted);margin-top:10px;line-height:1.7}
.hist-loading{text-align:center;padding:40px;color:var(--text-muted);font-size:13px}
html[data-theme="light"] .hist-bar button{color:#fff}
</style>
</head>
<body>
<div id="app">
  <div class="hist-top">
    <a class="hist-back" href="/">← 返回实时监控</a>
    <span class="hist-title">历史记录与数据分析</span>
    <span class="hist-range" id="hist-range">加载中…</span>
  </div>

  <div class="hist-bar">
    <label>日期</label>
    <select id="hist-date"></select>
    <label>指标</label>
    <select id="hist-metric">
      <option value="cpu">CPU</option>
      <option value="mem">内存</option>
      <option value="gpu">GPU</option>
      <option value="dpc">DPC/中断</option>
      <option value="dr">磁盘读</option>
      <option value="dw">磁盘写</option>
      <option value="drr">磁盘响应</option>
      <option value="nu">上传</option>
      <option value="nd">下载</option>
    </select>
    <label>日期内时段</label>
    <select id="hist-window">
      <option value="0">全天</option>
      <option value="3600">最近1小时</option>
      <option value="10800">最近3小时</option>
      <option value="21600">最近6小时</option>
    </select>
    <button id="hist-load">加载分析</button>
  </div>

  <div class="section">
    <div class="section-header"><div class="section-title">历史曲线</div></div>
    <div class="hist-chart-wrap">
      <canvas id="hist-canvas"></canvas>
      <div class="hist-empty" id="hist-empty">选择日期后点击"加载分析"</div>
    </div>
  </div>

  <div class="hist-grid">
    <div class="hist-panel">
      <h3>TOP 活跃进程 <span style="font-size:10px;color:var(--text-muted);font-weight:400">按该时段平均占用</span></h3>
      <div id="hist-topprocs"><div class="hist-loading">暂无数据</div></div>
    </div>
    <div class="hist-panel">
      <h3>指标统计</h3>
      <div id="hist-stats"><div class="hist-loading">暂无数据</div></div>
    </div>
  </div>

  <div class="hist-panel" style="margin-top:16px">
    <h3>时段内卡顿分布</h3>
    <div id="hist-spikes"><div class="hist-loading">暂无数据</div></div>
    <div class="hist-meta" id="hist-note"></div>
  </div>

  <div class="footer">历史数据存于本地磁盘 · 归档粒度 10 秒 · 数据不出机</div>
</div>
<script>
(function(){
    'use strict';
    const API = '';
    let archRange = null;
    let currentData = [];       // heatmap points for selected day
    let currentMetric = 'cpu';

    const METRICS = {
        cpu:  {label:'CPU', unit:'%', color:'#4ecdc4', scale:100, threshold:80},
        mem:  {label:'内存', unit:'%', color:'#ffe66d', scale:100, threshold:80},
        gpu:  {label:'GPU', unit:'%', color:'#ec4899', scale:100, threshold:80},
        dpc:  {label:'DPC/中断', unit:'%', color:'#a855f7', scale:20, threshold:10},
        dr:   {label:'磁盘读', unit:'B/s', color:'#ff9f43', scale:0, bytes:true},
        dw:   {label:'磁盘写', unit:'B/s', color:'#a855f7', scale:0, bytes:true},
        drr:  {label:'磁盘响应', unit:'ms', color:'#e94560', scale:50, threshold:20},
        nu:   {label:'上传', unit:'B/s', color:'#22d3ee', scale:0, bytes:true},
        nd:   {label:'下载', unit:'B/s', color:'#60a5fa', scale:0, bytes:true}
    };

    function $(id){ return document.getElementById(id); }
    function fmtTime(ts){
        const d=new Date(ts*1000);
        return String(d.getHours()).padStart(2,'0')+':'+String(d.getMinutes()).padStart(2,'0')+':'+String(d.getSeconds()).padStart(2,'0');
    }
    function fmtDate(ts){
        const d=new Date(ts*1000);
        return d.getFullYear()+'-'+String(d.getMonth()+1).padStart(2,'0')+'-'+String(d.getDate()).padStart(2,'0');
    }
    function fmtBytes(b){
        if(b<0)return '—';
        if(b<1024)return b.toFixed(0)+' B';
        if(b<1048576)return (b/1024).toFixed(1)+' KB';
        if(b<1073741824)return (b/1048576).toFixed(1)+' MB';
        return (b/1073741824).toFixed(2)+' GB';
    }
    function metricVal(d, key){
        if(key==='dpc') return (d.dpc>=0||d.irq>=0)?Math.max(d.dpc||0,d.irq||0):-1;
        return d[key];
    }
    function fmtVal(v, key){
        const m=METRICS[key];
        if(v===undefined||v===null||v<0)return '—';
        if(m.bytes)return fmtBytes(v)+'/s';
        return v.toFixed(1)+m.unit;
    }

    async function init(){
        try{
            const r=await fetch(API+'/api/history/range');
            archRange=await r.json();
        }catch(e){ $('hist-range').textContent='无法连接服务'; return; }
        if(archRange.error || !archRange.count){
            $('hist-range').textContent='暂无历史归档数据';
            $('hist-empty').textContent='归档为空，服务运行一会儿后会积累了历史数据';
            return;
        }
        $('hist-range').textContent='归档 '+archRange.count+' 条 · '+fmtDate(archRange.oldest)+' ~ '+fmtDate(archRange.newest)+' · 粒度 '+archRange.interval_seconds+' 秒';
        buildDateOptions();
        $('hist-load').addEventListener('click', loadAnalysis);
        // auto load latest day
        loadAnalysis();
    }

    function buildDateOptions(){
        const sel=$('hist-date');
        sel.innerHTML='';
        const start=new Date(archRange.oldest*1000);
        const end=new Date(archRange.newest*1000);
        start.setHours(0,0,0,0);
        const dates=[];
        let cur=new Date(start);
        while(cur<=end && dates.length<60){
            dates.push(cur.getFullYear()+'-'+String(cur.getMonth()+1).padStart(2,'0')+'-'+String(cur.getDate()).padStart(2,'0'));
            cur.setDate(cur.getDate()+1);
        }
        dates.reverse().forEach(function(ds){
            const opt=document.createElement('option');
            opt.value=ds; opt.textContent=ds;
            sel.appendChild(opt);
        });
    }

    async function loadAnalysis(){
        const dateStr=$('hist-date').value;
        const metric=$('hist-metric').value;
        currentMetric=metric;
        const win=parseInt($('hist-window').value||'0',10);
        if(!dateStr) return;

        // day boundaries
        const [y,m,d]=dateStr.split('-').map(Number);
        let from=new Date(y,m-1,d,0,0,0).getTime()/1000;
        let to=new Date(y,m-1,d,23,59,59).getTime()/1000;
        const now=Math.floor(Date.now()/1000);
        if(to>now) to=now;
        if(win>0) from=Math.max(from, to-win);

        $('hist-empty').style.display='flex';
        $('hist-empty').textContent='加载中…';

        let resp;
        try{
            resp=await fetch(API+'/api/history/heatmap?from='+Math.floor(from)+'&to='+Math.floor(to)+'&points=2000');
        }catch(e){ $('hist-empty').textContent='加载失败'; return; }
        const data=await resp.json();
        currentData=data.data||[];
        if(!currentData.length){
            $('hist-empty').style.display='flex';
            $('hist-empty').textContent='这一天没有归档数据';
            clearAnalysis();
            return;
        }
        $('hist-empty').style.display='none';
        drawChart(currentData, metric);
        renderStats(currentData, metric);
        await renderTopProcesses(from, to);
        renderSpikes(currentData, metric);
    }

    function drawChart(data, metric){
        const cv=$('hist-canvas');
        const dpr=window.devicePixelRatio||1;
        const rect=cv.getBoundingClientRect();
        cv.width=rect.width*dpr; cv.height=rect.height*dpr;
        const ctx=cv.getContext('2d');
        ctx.scale(dpr,dpr);
        const W=rect.width, H=rect.height;
        const padL=54, padR=16, padT=16, padB=34;
        const cw=W-padL-padR, ch=H-padT-padB;
        ctx.clearRect(0,0,W,H);

        // theme colors from CSS vars
        const cs=getComputedStyle(document.body);
        const gridColor=cs.getPropertyValue('--border').trim()||'#333';
        const textColor=cs.getPropertyValue('--text-muted').trim()||'#888';
        const m=METRICS[metric];

        let maxV=0;
        data.forEach(function(d){
            const v=metricVal(d,metric);
            if(v>maxV)maxV=v;
        });
        if(m.scale>0) maxV=Math.max(maxV, m.scale*0.15);
        else maxV=maxV*1.15 || 1;

        // grid + y labels
        ctx.strokeStyle=gridColor; ctx.lineWidth=0.5;
        ctx.fillStyle=textColor; ctx.font='11px sans-serif';
        for(let i=0;i<=4;i++){
            const y=padT+ch-ch*i/4;
            ctx.beginPath(); ctx.moveTo(padL,y); ctx.lineTo(W-padR,y); ctx.stroke();
            const val=maxV*i/4;
            const label=m.bytes?fmtBytes(val):val.toFixed(m.scale>0?0:1);
            ctx.textAlign='right'; ctx.fillText(label, padL-6, y+4);
        }
        // x labels (time)
        ctx.textAlign='center';
        for(let i=0;i<=5;i++){
            const x=padL+cw*i/5;
            const idx=Math.floor((data.length-1)*i/5);
            ctx.fillText(data[idx]?fmtTime(data[idx].t):'', x, H-10);
        }

        // threshold line
        if(m.threshold && m.threshold<maxV){
            const ty=padT+ch-ch*m.threshold/maxV;
            ctx.strokeStyle=m.color; ctx.setLineDash([4,4]); ctx.lineWidth=1;
            ctx.beginPath(); ctx.moveTo(padL,ty); ctx.lineTo(W-padR,ty); ctx.stroke();
            ctx.setLineDash([]);
            ctx.fillStyle=m.color; ctx.textAlign='left';
            ctx.fillText('阈值 '+m.threshold+m.unit, padL+4, ty-4);
        }

        // line
        ctx.strokeStyle=m.color; ctx.lineWidth=1.6; ctx.beginPath();
        let started=false;
        data.forEach(function(d,i){
            const v=metricVal(d,metric);
            if(v<0) return;
            const x=padL+cw*(i/(data.length-1||1));
            const y=padT+ch-ch*(v/maxV);
            if(!started){ctx.moveTo(x,y);started=true;} else ctx.lineTo(x,y);
        });
        ctx.stroke();

        // title
        ctx.fillStyle=cs.getPropertyValue('--text-primary').trim()||'#ddd';
        ctx.font='12px sans-serif'; ctx.textAlign='left';
        ctx.fillText(m.label+' · '+data.length+' 点', padL, padT-2);
    }

    function renderStats(data, metric){
        const vals=data.map(function(d){return metricVal(d,metric);}).filter(function(v){return v>=0;});
        const m=METRICS[metric];
        const box=$('hist-stats');
        if(!vals.length){ box.innerHTML='<div class="hist-loading">无有效数据</div>'; return; }
        const max=Math.max.apply(null,vals);
        const avg=vals.reduce(function(a,b){return a+b;},0)/vals.length;
        const sorted=vals.slice().sort(function(a,b){return a-b;});
        const p95=sorted[Math.floor(sorted.length*0.95)];
        const fmt=function(v){return m.bytes?fmtBytes(v)+'/s':v.toFixed(1)+m.unit;};
        let html='';
        html+='<div class="hist-stat"><span class="hist-stat-label">峰值</span><span class="hist-stat-value'+(m.threshold&&max>m.threshold?' warn':'')+'">'+fmt(max)+'</span></div>';
        html+='<div class="hist-stat"><span class="hist-stat-label">平均</span><span class="hist-stat-value">'+fmt(avg)+'</span></div>';
        html+='<div class="hist-stat"><span class="hist-stat-label">P95</span><span class="hist-stat-value">'+fmt(p95)+'</span></div>';
        // 系统级其他指标峰值
        const drr=Math.max.apply(null,data.map(function(d){return d.drr||0;}));
        const dpc=Math.max.apply(null,data.map(function(d){return Math.max(d.dpc||0,d.irq||0);}));
        html+='<div class="hist-stat"><span class="hist-stat-label">磁盘响应峰值</span><span class="hist-stat-value'+(drr>20?' warn':'')+'">'+drr.toFixed(1)+' ms</span></div>';
        html+='<div class="hist-stat"><span class="hist-stat-label">DPC/中断峰值</span><span class="hist-stat-value'+(dpc>10?' warn':'')+'">'+dpc.toFixed(1)+'%</span></div>';
        box.innerHTML=html;
    }

    async function renderTopProcesses(from, to){
        const box=$('hist-topprocs');
        // sample ~40 snapshots across the day for aggregation
        const step=Math.max(1, Math.floor((to-from)/40));
        const times=[];
        for(let t=from;t<=to;t+=step) times.push(t);
        const agg={}; // key = name -> {cpu sum, count, mem, ior, iow}
        let got=0;
        for(const t of times){
            try{
                const r=await fetch(API+'/api/history/snapshot?time='+t);
                if(!r.ok) continue;
                const d=await r.json();
                (d.processes||[]).forEach(function(p){
                    if(!agg[p.name]) agg[p.name]={cpu:0,mem:0,ior:0,iow:0,n:0};
                    agg[p.name].cpu+=p.cpu||0;
                    agg[p.name].mem+=p.mem||0;
                    agg[p.name].ior+=(p.ior>0?p.ior:0);
                    agg[p.name].iow+=(p.iow>0?p.iow:0);
                    agg[p.name].n++;
                });
                got++;
            }catch(e){}
            if(got>=40) break;
        }
        if(!got){ box.innerHTML='<div class="hist-loading">无进程数据</div>'; return; }
        const list=Object.keys(agg).map(function(name){
            const a=agg[name];
            return {name:name, cpu:a.cpu/a.n, mem:a.mem/a.n, ior:a.ior/a.n, iow:a.iow/a.n, n:a.n};
        });
        const metric=currentMetric;
        const key=metric==='dpc'?'cpu':metric==='drr'?'ior':metric;
        list.sort(function(a,b){return (b[key]||0)-(a[key]||0);});
        let html='';
        list.slice(0,10).forEach(function(p,i){
            const val=key==='ior'||key==='iow'?fmtBytes(p[key])+'/s':(p[key]||0).toFixed(1)+(METRICS[metric]&&!METRICS[metric].bytes?'%':'');
            html+='<div class="hist-row"><span class="hist-rank">'+(i+1)+'</span><span class="hist-proc" title="'+p.name+'">'+p.name+'</span><span class="hist-val">'+val+'</span></div>';
        });
        box.innerHTML=html;
        $('hist-note').textContent='TOP 进程基于 '+got+' 个时间点的归档快照聚合（归档仅保留最活跃的 50 个进程）。';
    }

    function renderSpikes(data, metric){
        const box=$('hist-spikes');
        const m=METRICS[metric];
        const buckets={}; // hour -> count
        data.forEach(function(d){
            const v=metricVal(d,metric);
            if(v<0||!m.threshold||v<m.threshold) return;
            const dt=new Date(d.t*1000);
            const h=String(dt.getHours()).padStart(2,'0')+':00';
            buckets[h]=(buckets[h]||0)+1;
        });
        const keys=Object.keys(buckets).sort();
        if(!keys.length){
            box.innerHTML='<div style="font-size:12px;color:var(--text-muted)">该时段内未出现超过阈值的指标（'+m.label+' 阈值 '+m.threshold+m.unit+'）</div>';
            return;
        }
        let html='<div style="display:flex;flex-wrap:wrap;gap:8px">';
        keys.forEach(function(h){
            html+='<div style="padding:6px 12px;border-radius:7px;background:rgba(233,69,96,.12);color:var(--spike-red);font-size:11px">'+h+' · '+buckets[h]+' 次</div>';
        });
        html+='</div>';
        box.innerHTML=html;
    }

    function clearAnalysis(){
        $('hist-topprocs').innerHTML='<div class="hist-loading">暂无数据</div>';
        $('hist-stats').innerHTML='<div class="hist-loading">暂无数据</div>';
        $('hist-spikes').innerHTML='<div class="hist-loading">暂无数据</div>';
    }

    window.addEventListener('resize', function(){ if(currentData.length) drawChart(currentData,currentMetric); });
    init();
})();

</script>
</body>
</html>
)rawliteral";
