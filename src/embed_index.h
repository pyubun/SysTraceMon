// embed_index.h - Auto-generated from web/index.html by scripts/embed_index.py
// DO NOT EDIT MANUALLY - modify web/index.html, style.css, app.js instead and re-run the script

#pragma once

constexpr const char* INDEX_HTML = R"rawliteral(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>SysTrace</title>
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
</head>
<body>
<div id="app">
<header>
  <div class="logo">
    <img class="logo-icon" src="/logo.svg" alt="SysTrace">
    <h1>Sys<span>Trace</span></h1>
    <button class="hist-entry" id="hist-open" title="查看7天历史记录与数据分析">历史分析</button>
  </div>
  <button class="theme-toggle" id="theme-toggle" title="切换明暗主题" aria-label="切换明暗主题"></button>
  <div class="realtime-cards" id="realtime">
    <div class="rt-card cpu-card">
      <div class="rt-icon">C</div>
      <div class="rt-body">
        <div class="rt-label">CPU</div>
        <div class="rt-value" id="rt-cpu">--</div>
        <div class="rt-mini"><div class="rt-fill" id="rt-cpu-fill" style="width:0%"></div></div>
      </div>
    </div>
    <div class="rt-card mem-card">
      <div class="rt-icon">存</div>
      <div class="rt-body">
        <div class="rt-label">内存</div>
        <div class="rt-value" id="rt-mem">--</div>
        <div class="rt-mini"><div class="rt-fill" id="rt-mem-fill" style="width:0%"></div></div>
      </div>
    </div>
    <div class="rt-card gpu-card">
      <div class="rt-icon">G</div>
      <div class="rt-body">
        <div class="rt-label">GPU</div>
        <div class="rt-value" id="rt-gpu">--</div>
        <div class="rt-mini"><div class="rt-fill" id="rt-gpu-fill" style="width:0%"></div></div>
      </div>
    </div>
    <div class="rt-card dr-card">
      <div class="rt-icon">读</div>
      <div class="rt-body">
        <div class="rt-label">磁盘读</div>
        <div class="rt-value" id="rt-dr">--</div>
        <div class="rt-sub" id="rt-dr-resp" title="磁盘响应时间">响应 --</div>
      </div>
    </div>
    <div class="rt-card dw-card">
      <div class="rt-icon">写</div>
      <div class="rt-body">
        <div class="rt-label">磁盘写</div>
        <div class="rt-value" id="rt-dw">--</div>
      </div>
    </div>
    <div class="rt-card nu-card">
      <div class="rt-icon">&#8593;</div>
      <div class="rt-body">
        <div class="rt-label">上传</div>
        <div class="rt-value" id="rt-nu">--</div>
      </div>
    </div>
    <div class="rt-card nd-card">
      <div class="rt-icon">&#8595;</div>
      <div class="rt-body">
        <div class="rt-label">下载</div>
        <div class="rt-value" id="rt-nd">--</div>
      </div>
    </div>
  </div>
</header>

<div class="section">
  <div class="section-header">
    <div class="section-title">
      <svg viewBox="0 0 16 16" fill="none" stroke="currentColor" stroke-width="1.5"><rect x="1" y="1" width="14" height="14" rx="2"/><rect x="3" y="4" width="2" height="8" rx="1"/><rect x="6.5" y="3" width="2" height="9" rx="1"/><rect x="10" y="5" width="2" height="7" rx="1"/></svg>
      资源热力图
    </div>
    <div class="metric-tabs" id="metric-tabs">
      <button class="metric-tab active" data-metric="cpu">CPU</button>
      <button class="metric-tab" data-metric="mem">内存</button>
      <button class="metric-tab" data-metric="gpu">GPU</button>
      <button class="metric-tab" data-metric="dpc">DPC/中断</button>
      <button class="metric-tab" data-metric="dr">磁盘读</button>
      <button class="metric-tab" data-metric="dw">磁盘写</button>
      <button class="metric-tab" data-metric="drsp">磁盘响应</button>
      <button class="metric-tab" data-metric="nu">上传</button>
      <button class="metric-tab" data-metric="nd">下载</button>
    </div>
  </div>
  <div class="heatmap-container">
    <div class="skeleton-overlay" id="skeleton">
      <div class="skel-bar"></div><div class="skel-bar"></div><div class="skel-bar"></div><div class="skel-bar"></div><div class="skel-bar"></div><div class="skel-bar"></div>
    </div>
    <canvas id="heatmap" tabindex="0"></canvas>
    <div class="tooltip" id="tooltip"></div>
    <div class="legend">
      <div class="legend-item"><div class="swatch" style="background:linear-gradient(90deg,#4ecdc4,#38b2ac)"></div>低</div>
      <div class="legend-item"><div class="swatch" style="background:linear-gradient(90deg,#ffe66d,#fbbf24)"></div>中</div>
      <div class="legend-item"><div class="swatch" style="background:linear-gradient(90deg,#ff9f43,#fb923c)"></div>高</div>
      <div class="legend-item"><div class="swatch" style="background:linear-gradient(90deg,#e94560,#f87171)"></div>极高</div>
      <div class="legend-item"><div class="swatch" style="background:#2a2a3a"></div>无数据</div>
    </div>
  </div>
  <div class="event-list" id="event-list"></div>
  <div class="zoom-bar" id="zoom-bar">
    <span class="zoom-range" id="zoom-range"></span>
    <button class="zoom-reset" id="zoom-reset">重置缩放</button>
  </div>
  <div class="time-controls" id="time-controls">
    <div class="time-left">
      <div class="quick-presets">
        <button class="preset-btn" data-offset="0">现在</button>
        <button class="preset-btn" data-offset="60">1分钟</button>
        <button class="preset-btn" data-offset="300">5分钟</button>
        <button class="preset-btn" data-offset="1800">30分钟</button>
        <button class="preset-btn" data-offset="3600">1小时</button>
        <button class="preset-btn" data-offset="21600">6小时</button>
      </div>
      <div class="time-input-group">
        <input type="datetime-local" id="time-input" step="1" placeholder="年/月/日 时:分:秒">
        <button class="go-btn" id="go-btn">跳转</button>
      </div>
    </div>
    <div class="time-right">
      <span class="refresh-label">刷新</span>
      <div class="refresh-btns">
        <button class="refresh-btn" data-interval="1">1秒</button>
        <button class="refresh-btn" data-interval="2">2秒</button>
        <button class="refresh-btn" data-interval="5">5秒</button>
        <button class="refresh-btn" data-interval="60">1分</button>
        <button class="refresh-btn" data-interval="300">5分</button>
        <button class="refresh-btn" data-interval="600">10分</button>
      </div>
    </div>
  </div>
</div>

<div class="section">
  <div class="detail-container" id="detail-container">
    <div class="no-snapshot" id="no-snapshot">
      <div class="ns-box">
        <div class="ns-icon">&#128202;</div>
        <div class="ns-text">点击热力图查看当时的进程详情</div>
        <div class="ns-hint">拖拽缩放、方向键移动，或在下方选择时间点</div>
      </div>
    </div>
    <div id="snapshot-content" style="display:none" class="fade-in">
      <div class="snapshot-info">
        <div class="snap-header">
          <div class="clock-icon">
            <svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="10"/><polyline points="12 6 12 12 16 14"/></svg>
          </div>
          <div>
            <div class="snap-time" id="snap-time"></div>
          </div>
        </div>
        <div class="sys-stats">
          <div class="stat-card cpu-card">
            <div class="sc-icon">C</div>
            <div class="sc-body"><div class="sc-label">CPU</div><div class="sc-value" id="snap-cpu"></div><div class="sc-bar"><div class="sc-bar-fill" id="snap-cpu-bar"></div></div></div>
          </div>
          <div class="stat-card mem-card">
            <div class="sc-icon">存</div>
            <div class="sc-body"><div class="sc-label">内存</div><div class="sc-value" id="snap-mem"></div><div class="sc-bar"><div class="sc-bar-fill" id="snap-mem-bar"></div></div></div>
          </div>
          <div class="stat-card gpu-card">
            <div class="sc-icon">G</div>
            <div class="sc-body"><div class="sc-label"><span class="sc-tip" data-tip="最忙 GPU 引擎的利用率（按引擎类型聚合，与任务管理器口径一致）">GPU</span></div><div class="sc-value" id="snap-gpu"></div><div class="sc-bar"><div class="sc-bar-fill" id="snap-gpu-bar"></div></div></div>
          </div>
          <div class="stat-card dr-card">
            <div class="sc-icon">读</div>
            <div class="sc-body"><div class="sc-label"><span class="sc-tip" data-tip="物理磁盘读取速度（不含缓存命中）">磁盘读</span></div><div class="sc-value" id="snap-dr"></div></div>
          </div>
          <div class="stat-card dw-card">
            <div class="sc-icon">写</div>
            <div class="sc-body"><div class="sc-label"><span class="sc-tip" data-tip="物理磁盘写入速度（不含缓存命中）">磁盘写</span></div><div class="sc-value" id="snap-dw"></div></div>
          </div>
          <div class="stat-card nu-card">
            <div class="sc-icon">&#8593;</div>
            <div class="sc-body"><div class="sc-label"><span class="sc-tip" data-tip="上传速度（所有网卡合计，不含回环）">上传</span></div><div class="sc-value" id="snap-nu"></div></div>
          </div>
          <div class="stat-card nd-card">
            <div class="sc-icon">&#8595;</div>
            <div class="sc-body"><div class="sc-label"><span class="sc-tip" data-tip="下载速度（所有网卡合计，不含回环）">下载</span></div><div class="sc-value" id="snap-nd"></div></div>
          </div>
        </div>
      </div>
      <div class="attribution-panel" id="attribution-panel" style="display:none">
        <div class="attr-head">
          <span class="attr-title">飙升归因</span>
          <span class="attr-sub" id="attr-sub"></span>
          <button class="attr-close" id="attr-close" title="关闭归因面板">×</button>
        </div>
        <div class="attr-sys" id="attr-sys"></div>
        <div class="attr-cards" id="attr-cards"></div>
        <div class="attr-new" id="attr-new"></div>
      </div>
      <div class="proc-toolbar">
        <span class="proc-count" id="proc-count">进程列表</span>
        <input type="text" class="proc-search" id="proc-search" placeholder="搜索进程名或 PID...">
        <button class="export-btn" id="export-csv" title="导出当前时间范围的数据为 CSV">导出 CSV</button>
      </div>
      <div class="table-wrap">
        <div class="table-scroll">
          <table class="process-table">
            <thead>
              <tr>
                <th data-sort="cpu">CPU% <span class="sort-arrow">&#9660;</span></th>
                <th data-sort="mem">内存 <span class="sort-arrow">&#9650;</span></th>
                <th data-sort="ior"><span class="th-tip" data-tip="总 I/O：磁盘 + 网络 + 缓存 + 管道">IO 读</span> <span class="sort-arrow">&#9650;</span></th>
                <th data-sort="iow"><span class="th-tip" data-tip="总 I/O：磁盘 + 网络 + 缓存 + 管道">IO 写</span> <span class="sort-arrow">&#9650;</span></th>
                <th data-sort="pid">PID <span class="sort-arrow">&#9650;</span></th>
                <th data-sort="name">名称 <span class="sort-arrow">&#9650;</span></th>
                <th style="min-width:160px">状态</th>
              </tr>
            </thead>
            <tbody id="process-tbody"></tbody>
          </table>
        </div>
      </div>
    </div>
    <div class="loading" id="snap-loading" style="display:none"><div class="spinner"></div><div class="spinner-text">正在加载快照...</div></div>
    <div class="error-box" id="snap-error" style="display:none">
      <svg viewBox="0 0 20 20" fill="currentColor"><path fill-rule="evenodd" d="M18 10a8 8 0 11-16 0 8 8 0 0116 0zm-7 4a1 1 0 11-2 0 1 1 0 012 0zm-1-9a1 1 0 00-1 1v4a1 1 0 102 0V6a1 1 0 00-1-1z" clip-rule="evenodd"/></svg>
      <span id="error-text"></span>
      <button class="err-archive-btn" id="err-to-archive" style="display:none">去历史分析 →</button>
    </div>
  </div>
</div>

<div class="modal-overlay" id="hist-modal" style="display:none">
  <div class="modal-win">
    <div class="modal-head">
      <div class="modal-title">
        <svg viewBox="0 0 24 24"><path d="M3 3v18h18"/><path d="M7 12l4-5 3 4 5-6"/></svg>
        <span>历史记录与系统分析</span>
      </div>
      <button class="modal-close" id="hist-close" title="关闭">×</button>
    </div>
    <div class="modal-toolbar">
      <label>日期</label>
      <select id="ha-date"></select>
      <label>时段</label>
      <select id="ha-window">
        <option value="0">全天</option>
        <option value="3600">最近 1 小时</option>
        <option value="10800">最近 3 小时</option>
        <option value="21600">最近 6 小时</option>
      </select>
      <button class="ha-btn" id="ha-load">分析</button>
      <span class="ha-range" id="ha-range"></span>
    </div>
    <div class="modal-body" id="ha-body">
      <div class="ha-placeholder" id="ha-placeholder">选择日期后点击"分析"，系统会统计该时段的卡顿情况、定位元凶指标与高频进程</div>
      <div id="ha-content" style="display:none"></div>
    </div>
  </div>
</div>

<div class="footer">SysTraceMon v1.2.0 &middot; 轻量系统性能历史监控 &middot; 本地运行，数据不出机</div>
</div>

<script>
(function(){
    'use strict';
    const API = '';
    const TH = { drr:20, dpc:10, cpu:80, mem:90 };  // 卡顿阈值

    function $(id){ return document.getElementById(id); }
    function fmtTime(ts){ const d=new Date(ts*1000); return String(d.getHours()).padStart(2,'0')+':'+String(d.getMinutes()).padStart(2,'0')+':'+String(d.getSeconds()).padStart(2,'0'); }
    function fmtDate(ts){ const d=new Date(ts*1000); return d.getFullYear()+'-'+String(d.getMonth()+1).padStart(2,'0')+'-'+String(d.getDate()).padStart(2,'0'); }
    function fmtBytes(b){ if(b<0)return '—'; if(b<1024)return b.toFixed(0)+' B'; if(b<1048576)return (b/1024).toFixed(1)+' KB'; if(b<1073741824)return (b/1048576).toFixed(1)+' MB'; return (b/1073741824).toFixed(2)+' GB'; }
    function esc(s){ return String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;'); }
    function pct(vals, p){ if(!vals.length) return 0; const s=vals.slice().sort((a,b)=>a-b); return s[Math.min(s.length-1,Math.floor(s.length*p))]; }
    function maxOf(data,key){ let m=0; for(const d of data){ const v=(key==='dpc')?Math.max(d.dpc||0,d.irq||0):(d[key]||0); if(v>m)m=v; } return m; }
    function metricVal(d,key){ if(key==='dpc') return Math.max(d.dpc||-1,d.irq||-1); return d[key]; }

    let archRange=null, curData=[], curFrom=0, curTo=0;

    // ---------- open / close ----------
    function openModal(){
        const m=$('hist-modal'); if(!m) return;
        m.style.display='flex';
        if(!archRange) loadDates();
    }
    function closeModal(){ const m=$('hist-modal'); if(m) m.style.display='none'; }

    // Open the modal with a specific timestamp preselected (called from error card).
    function openAt(t){
        openModal();
        if(!archRange) return;
        const ds=fmtDate(t);
        const sel=$('ha-date');
        if(sel){
            for(let i=0;i<sel.options.length;i++){
                if(sel.options[i].value===ds){ sel.selectedIndex=i; break; }
            }
        }
        const load=$('ha-load'); if(load) load.click();
    }

    // ---------- dates ----------
    async function loadDates(){
        const rangeEl=$('ha-range');
        try{
            const r=await fetch(API+'/api/history/range'); archRange=await r.json();
        }catch(e){ rangeEl.textContent='无法连接服务'; return; }
        if(archRange.error||!archRange.count){
            rangeEl.textContent='暂无归档数据';
            $('ha-placeholder').textContent='归档为空，服务运行一会儿后就会积累历史数据';
            return;
        }
        rangeEl.textContent='归档 '+archRange.count+' 条 · '+fmtDate(archRange.oldest)+' ~ '+fmtDate(archRange.newest)+' · 粒度 '+archRange.interval_seconds+' 秒';
        const sel=$('ha-date'); sel.innerHTML='';
        const start=new Date(archRange.oldest*1000), end=new Date(archRange.newest*1000);
        start.setHours(0,0,0,0);
        const dates=[]; let cur=new Date(start);
        while(cur<=end && dates.length<60){
            dates.push(cur.getFullYear()+'-'+String(cur.getMonth()+1).padStart(2,'0')+'-'+String(cur.getDate()).padStart(2,'0'));
            cur.setDate(cur.getDate()+1);
        }
        dates.reverse().forEach(function(ds){ const o=document.createElement('option'); o.value=ds; o.textContent=ds; sel.appendChild(o); });
    }

    // ---------- main analysis ----------
    async function analyze(){
        const ds=$('ha-date').value; if(!ds) return;
        const win=parseInt($('ha-window').value||'0',10);
        const [y,m,d]=ds.split('-').map(Number);
        let from=new Date(y,m-1,d,0,0,0).getTime()/1000;
        let to=new Date(y,m-1,d,23,59,59).getTime()/1000;
        const now=Math.floor(Date.now()/1000); if(to>now)to=now;
        if(win>0) from=Math.max(from,to-win);
        curFrom=from; curTo=to;

        $('ha-placeholder').style.display='flex'; $('ha-placeholder').textContent='正在分析归档数据…';
        $('ha-content').style.display='none';
        let resp;
        try{ resp=await fetch(API+'/api/history/heatmap?from='+Math.floor(from)+'&to='+Math.floor(to)+'&points=4000'); }
        catch(e){ $('ha-placeholder').textContent='加载失败'; return; }
        const data=await resp.json(); curData=data.data||[];
        if(!curData.length){ $('ha-placeholder').style.display='flex'; $('ha-placeholder').textContent='该时段没有归档数据'; return; }
        $('ha-placeholder').style.display='none';
        $('ha-content').style.display='block';

        renderAll(curData);
        loadTopProcesses(from,to);  // async, fills in later
    }

    function renderAll(data){
        const spikes=detectSpikes(data);
        let html='';
        html+=verdictHtml(data,spikes);
        html+=kpiHtml(data,spikes);
        html+=timelineHtml(data);
        html+=metricsHtml(data,spikes);
        html+='<div class="ha-section"><div class="ha-section-title">高频进程 <span class="ha-badge">卡顿时刻谁在捣乱</span></div><div id="ha-topprocs"><div class="ha-empty">分析中…</div></div></div>';
        html+=spikeListHtml(spikes);
        $('ha-content').innerHTML=html;
        bindSpikeJumps();
    }

    // One data point counts as a "stutter" if any metric crosses threshold.
    function detectSpikes(data){
        const out=[];
        for(const d of data){
            const reasons=[];
            if((d.drr||0)>TH.drr || (d.drw||0)>TH.drr) reasons.push({k:'磁盘响应',v:Math.max(d.drr||0,d.drw||0),th:TH.drr,u:'ms'});
            if(Math.max(d.dpc||0,d.irq||0)>TH.dpc) reasons.push({k:'DPC/中断',v:Math.max(d.dpc||0,d.irq||0),th:TH.dpc,u:'%'});
            if((d.cpu||0)>TH.cpu) reasons.push({k:'CPU',v:d.cpu,th:TH.cpu,u:'%'});
            if((d.mem||0)>TH.mem) reasons.push({k:'内存',v:d.mem,th:TH.mem,u:'%'});
            if(reasons.length) out.push({t:d.t, reasons:reasons, d:d});
        }
        return out;
    }

    function verdictHtml(data,spikes){
        if(!spikes.length){
            return '<div class="ha-section"><div class="ha-section-title">分析结论</div><div class="ha-verdict">该时段共 '+data.length+' 个采样点，<b>未检测到卡顿</b>（所有指标均在阈值内）。系统运行平稳，无需进一步排查。</div></div>';
        }
        // Count reason kinds
        const kindCount={};
        spikes.forEach(function(s){ s.reasons.forEach(function(r){ kindCount[r.k]=(kindCount[r.k]||0)+1; }); });
        const topKinds=Object.keys(kindCount).sort((a,b)=>kindCount[b]-kindCount[a]);
        const primary=topKinds[0];
        const ratio=Math.round(spikes.length/data.length*100);
        // time concentration
        const hours={}; spikes.forEach(function(s){ const h=new Date(s.t*1000).getHours(); hours[h]=(hours[h]||0)+1; });
        const peakHour=Object.keys(hours).sort((a,b)=>hours[b]-hours[a])[0];

        let advice='';
        if(primary==='磁盘响应') advice='磁盘响应是主要元凶——优先排查是哪个物理盘（见下方"元凶指标"的最忙磁盘），检查该盘是否有坏道、是否机械盘在跑大量随机 IO、或是否有程序在狂写日志。';
        else if(primary==='DPC/中断') advice='DPC/中断占用偏高——典型是驱动问题（网卡/显卡/杀软），建议更新或回滚相关驱动，特别是网卡驱动；也可用任务管理器的"DPC 时间"列交叉验证。';
        else if(primary==='CPU') advice='CPU 是主要瓶颈——看下方"高频进程"找出是谁在吃满 CPU，检查是否有异常进程、死循环或编译/索引类任务。';
        else advice='内存压力偏高——检查是否有进程内存泄漏，或物理内存不足导致换页（配合磁盘响应一起看）。';

        return '<div class="ha-section"><div class="ha-section-title">分析结论 <span class="ha-badge">自动归纳</span></div>'+
            '<div class="ha-verdict">'+
            '该时段共 <b>'+data.length+'</b> 个采样点，其中 <span class="hl-red">'+spikes.length+'</span> 个出现卡顿（占比 '+ratio+'%）。'+
            '<ul>'+
            '<li>主要元凶指标：<span class="hl-red">'+esc(primary)+'</span>（触发 '+kindCount[primary]+' 次）'+(topKinds.length>1?'，其次 '+esc(topKinds[1])+'（'+kindCount[topKinds[1]]+' 次）':'')+'</li>'+
            '<li>卡顿最集中的时段：<span class="hl-amber">'+String(peakHour).padStart(2,'0')+':00~'+String((parseInt(peakHour)+1)%24).padStart(2,'0')+':00</span>（'+hours[peakHour]+' 次）</li>'+
            '<li>排查建议：'+advice+'</li>'+
            '</ul></div></div>';
    }

    function kpiHtml(data,spikes){
        const drr=maxOf(data,'drr'), dpc=maxOf(data,'dpc'), cpu=maxOf(data,'cpu'), mem=maxOf(data,'mem');
        const diskSpikes=spikes.filter(s=>s.reasons.some(r=>r.k==='磁盘响应')).length;
        const dpcSpikes=spikes.filter(s=>s.reasons.some(r=>r.k==='DPC/中断')).length;
        function kpi(label,val,sub,warn){ return '<div class="ha-kpi"><div class="ha-kpi-label">'+label+'</div><div class="ha-kpi-value'+(warn?' warn':'')+'">'+val+'</div><div class="ha-kpi-sub">'+sub+'</div></div>'; }
        return '<div class="ha-section"><div class="ha-section-title">关键指标</div><div class="ha-cards">'+
            kpi('卡顿采样点', spikes.length, '共 '+data.length+' 点', spikes.length>0)+
            kpi('磁盘响应峰值', drr.toFixed(1)+'ms', diskSpikes+' 次超限', drr>TH.drr)+
            kpi('DPC/中断峰值', dpc.toFixed(1)+'%', dpcSpikes+' 次超限', dpc>TH.dpc)+
            kpi('CPU 峰值', cpu.toFixed(1)+'%', '阈值 '+TH.cpu+'%', cpu>TH.cpu)+
            '</div></div>';
    }

    function timelineHtml(data){
        // 24 hourly buckets
        const buckets=new Array(24).fill(0);
        data.forEach(function(d){
            if((d.drr||0)>TH.drr||(d.drw||0)>TH.drr||Math.max(d.dpc||0,d.irq||0)>TH.dpc||(d.cpu||0)>TH.cpu||(d.mem||0)>TH.mem){
                buckets[new Date(d.t*1000).getHours()]++;
            }
        });
        const mx=Math.max.apply(null,buckets)||1;
        let cols='';
        for(let h=0;h<24;h++){
            const pctH=Math.round(buckets[h]/mx*100);
            cols+='<div class="ha-tl-col"><div class="ha-tl-num">'+(buckets[h]||'')+'</div><div class="ha-tl-bar'+(buckets[h]>0?' hot':'')+'" style="height:'+Math.max(2,pctH)+'%"></div><div class="ha-tl-hour">'+(h%3===0?String(h).padStart(2,'0'):'')+'</div></div>';
        }
        return '<div class="ha-section"><div class="ha-section-title">卡顿时间分布 <span class="ha-badge">按小时统计，找出高发时段</span></div><div class="ha-panel"><div class="ha-timeline">'+cols+'</div></div></div>';
    }

    function metricsHtml(data,spikes){
        const defs=[
            {k:'drr', label:'磁盘响应', u:'ms', th:TH.drr, color:'var(--spike-red)'},
            {k:'dpc', label:'DPC/中断', u:'%', th:TH.dpc, color:'var(--disk-purple)'},
            {k:'cpu', label:'CPU', u:'%', th:TH.cpu, color:'var(--cpu-blue)'},
            {k:'mem', label:'内存', u:'%', th:TH.mem, color:'var(--mem-green)'},
            {k:'dr',  label:'磁盘读', u:'B/s', th:0, color:'var(--disk-orange)', bytes:true},
            {k:'dw',  label:'磁盘写', u:'B/s', th:0, color:'var(--disk-purple)', bytes:true}
        ];
        // most-busy disk
        const diskCount={};
        data.forEach(function(d){ if(d.bd && (d.bdms||0)>10) diskCount[d.bd]=(diskCount[d.bd]||0)+1; });
        const topDisk=Object.keys(diskCount).sort((a,b)=>diskCount[b]-diskCount[a])[0];

        let rows='';
        defs.forEach(function(def){
            const vals=data.map(function(d){ const v=metricVal(d,def.k); return v>=0?v:0; });
            const mx=Math.max.apply(null,vals), av=vals.reduce((a,b)=>a+b,0)/vals.length, p95=pct(vals,0.95);
            const over=def.th?vals.filter(v=>v>def.th).length:0;
            const fmtV=def.bytes?fmtBytes:(v=>v.toFixed(1)+def.u);
            const overCls=over>0?'danger':'';
            rows+='<tr><td>'+def.label+'</td><td class="num">'+fmtV(mx)+'</td><td class="num">'+fmtV(av)+'</td><td class="num">'+fmtV(p95)+'</td><td class="num '+overCls+'">'+(def.th?over+' 次':'—')+'</td>'+
                '<td><div class="ha-bar-track" style="width:90px"><div class="ha-bar-fill" style="width:'+Math.min(100,mx/(def.th||mx)*100)+'%;background:'+def.color+'"></div></div></td></tr>';
        });
        let html='<div class="ha-section"><div class="ha-section-title">元凶指标分析 <span class="ha-badge">峰值 / 均值 / P95 / 超阈值次数</span></div>'+
            '<div class="ha-panel"><table class="ha-table"><thead><tr><th>指标</th><th class="num">峰值</th><th class="num">均值</th><th class="num">P95</th><th class="num">超限</th><th>相对阈值</th></tr></thead><tbody>'+rows+'</tbody></table>'+
            (topDisk?'<div class="ha-note">最忙磁盘：<b style="color:var(--text-primary)">'+esc(topDisk)+'</b>（响应 >10ms 出现 '+diskCount[topDisk]+' 次）——卡顿排查时优先看这块盘。</div>':'')+
            '</div></div>';
        return html;
    }

    async function loadTopProcesses(from,to){
        const box=$('ha-topprocs'); if(!box) return;
        // sample ~40 snapshots, focus on spike times + regular interval
        const spikeTimes=[];
        for(const s of curData){
            if((s.drr||0)>TH.drr||Math.max(s.dpc||0,s.irq||0)>TH.dpc||(s.cpu||0)>TH.cpu){ spikeTimes.push(s.t); }
        }
        const times=[];
        // half from spike moments, half regular
        if(spikeTimes.length){
            const step=Math.max(1,Math.floor(spikeTimes.length/20));
            for(let i=0;i<spikeTimes.length;i+=step) times.push(spikeTimes[i]);
        }
        const step2=Math.max(1,Math.floor((to-from)/20));
        for(let t=from;t<=to;t+=step2) times.push(Math.floor(t));
        const uniq=[...new Set(times)].slice(0,45);

        const agg={}; let got=0;
        for(const t of uniq){
            try{
                const r=await fetch(API+'/api/history/snapshot?time='+t);
                if(!r.ok) continue;
                const d=await r.json();
                (d.processes||[]).forEach(function(p){
                    const key=p.name||('pid:'+p.pid);
                    if(!agg[key]) agg[key]={name:key,cpu:0,mem:0,ior:0,iow:0,n:0};
                    agg[key].cpu+=p.cpu||0; agg[key].mem+=p.mem||0;
                    agg[key].ior+=p.ior>0?p.ior:0; agg[key].iow+=p.iow>0?p.iow:0;
                    agg[key].n++;
                });
                got++;
            }catch(e){}
        }
        if(!got){ box.innerHTML='<div class="ha-empty">无进程数据</div>'; return; }
        // rank by composite: cpu + IO MB/s
        const list=Object.keys(agg).map(function(k){
            const a=agg[k];
            return {name:a.name, cpu:a.cpu/a.n, mem:a.mem/a.n, ior:a.ior/a.n, iow:a.iow/a.n,
                    score:a.cpu/a.n + (a.ior/a.n+a.iow/a.n)/1048576*8};
        }).sort((a,b)=>b.score-a.score).slice(0,12);
        let rows='';
        list.forEach(function(p,i){
            const io=(p.ior+p.iow)>0?fmtBytes(p.ior+p.iow)+'/s':'—';
            rows+='<tr><td class="rank">'+(i+1)+'</td><td class="pname">'+esc(p.name)+'</td><td class="num">'+p.cpu.toFixed(1)+'%</td><td class="num">'+p.mem.toFixed(0)+'MB</td><td class="num">'+io+'</td><td class="num">'+p.n+'</td></tr>';
        });
        box.innerHTML='<div class="ha-panel"><table class="ha-table"><thead><tr><th>#</th><th>进程</th><th class="num">平均CPU</th><th class="num">平均内存</th><th class="num">平均IO</th><th class="num">出现</th></tr></thead><tbody>'+rows+'</tbody></table>'+
            '<div class="ha-note">基于 '+got+' 个归档快照（卡顿时刻优先采样）聚合。归档仅保留最活跃的 50 个进程，"出现"表示该进程被采样到的次数。</div></div>';
    }

    function spikeListHtml(spikes){
        if(!spikes.length) return '';
        let rows='';
        spikes.slice(0,30).forEach(function(s){
            const tags=s.reasons.map(function(r){ return '<span class="ha-badge" style="margin-right:6px">'+esc(r.k)+' '+r.v.toFixed(1)+r.u+'</span>'; }).join('');
            rows+='<tr><td class="num">'+fmtTime(s.t)+'</td><td>'+tags+'</td><td class="num"><button class="ha-jump" data-t="'+s.t+'" style="background:transparent;border:0.5px solid var(--border);border-radius:5px;color:var(--accent);font-size:10px;padding:3px 8px;cursor:pointer">查看进程</button></td></tr>';
        });
        return '<div class="ha-section"><div class="ha-section-title">卡顿采样点明细 <span class="ha-badge">最多 30 条 · 点击回主面板看当时进程</span></div>'+
            '<div class="ha-panel"><table class="ha-table"><thead><tr><th>时间</th><th>超限指标</th><th class="num">操作</th></tr></thead><tbody>'+rows+'</tbody></table></div></div>';
    }

    function bindSpikeJumps(){
        document.querySelectorAll('.ha-jump').forEach(function(btn){
            btn.addEventListener('click', function(){
                const t=parseInt(btn.getAttribute('data-t'),10);
                closeModal();
                if(typeof window.haJumpTo==='function') window.haJumpTo(t);
            });
        });
    }

    // ---------- wire up ----------
    function init(){
        const open=$('hist-open'); if(open) open.addEventListener('click', openModal);
        const close=$('hist-close'); if(close) close.addEventListener('click', closeModal);
        const overlay=$('hist-modal');
        if(overlay) overlay.addEventListener('click', function(e){ if(e.target===overlay) closeModal(); });
        const load=$('ha-load'); if(load) load.addEventListener('click', analyze);
        document.addEventListener('keydown', function(e){ if(e.key==='Escape') closeModal(); });
    }
    window.HA = { init:init, openAt:openAt };
})();

</script>
<script>
(function(){
    const API_BASE = '';
    let heatmapData = [];
    let currentMetric = 'cpu';
    let lastTimestamp = 0;
    let attribution = null;          // spike attribution data for the current snapshot
    let attrMoversByPid = {};        // pid -> {dcpu,dmem,dior,diow} for table badges
    let sortKey = 'cpu';
    let sortDesc = true;
    let currentSnapshotData = null;
    let hoveredIdx = -1;
    let selectedIdx = -1;
    let zoomFrom = null;
    let zoomTo = null;
    let isDragging = false;
    let dragStartX = 0;
    let dragCurrentX = 0;
    let hasDragged = false;
    const DRAG_THRESHOLD = 5;
    const CLICK_TOLERANCE = 10;
    const MIN_ZOOM_SECONDS = 30;

    let currentViewMode = 'now';
    let currentOffset = 0;
    let refreshInterval = 0;
    let refreshTimer = null;

    const canvas = document.getElementById('heatmap');
    const ctx = canvas.getContext('2d');
    const tooltip = document.getElementById('tooltip');
    const zoomBar = document.getElementById('zoom-bar');
    const zoomRangeEl = document.getElementById('zoom-range');
    const timeInput = document.getElementById('time-input');

    function getVisibleData() {
        if (zoomFrom === null || zoomTo === null) return heatmapData;
        return heatmapData.filter(d => d.t >= zoomFrom && d.t <= zoomTo);
    }

    function metricValue(d) {
        if (currentMetric === 'cpu') return d.cpu;
        if (currentMetric === 'mem') return d.mem;
        if (currentMetric === 'gpu') return d.gpu;
        // DPC tab shows the worse of deferred-procedure time and ISR time.
        if (currentMetric === 'dpc') return (d.dpc >= 0 || d.irq >= 0) ? Math.max(d.dpc || 0, d.irq || 0) : -1;
        if (currentMetric === 'dr') return d.dr;
        if (currentMetric === 'dw') return d.dw;
        if (currentMetric === 'drsp') return (d.drr >= 0 || d.drw >= 0) ? Math.max(d.drr || 0, d.drw || 0) : -1;
        if (currentMetric === 'nu') return d.nu;
        if (currentMetric === 'nd') return d.nd;
        return d.cpu;
    }

    function metricLabel(v) {
        if (v < 0) return '—';
        if (currentMetric === 'drsp') return v.toFixed(1) + ' 毫秒';
        if (currentMetric === 'dr' || currentMetric === 'dw' || currentMetric === 'nu' || currentMetric === 'nd') return diskLabel(v);
        return v.toFixed(1) + '%';
    }

    function diskLabel(v) {
        if (v < 0) return '—';
        if (v < 1024) return v.toFixed(0) + ' B/s';
        if (v < 1048576) return (v/1024).toFixed(1) + ' KB/s';
        return (v/1048576).toFixed(2) + ' MB/s';
    }

    function metricColor(v) {
        if (v < 0) return 'hsl(0,0%,22%)';
        // DPC/ISR use a 0-20% scale so driver trouble (10%+) is visible, not a flat dark strip.
        const maxVal = currentMetric === 'dpc' ? 20 : currentMetric === 'drsp' ? 50 : (currentMetric === 'cpu' || currentMetric === 'mem' || currentMetric === 'gpu') ? 100 : 104857600;
        const pct = Math.min(v / maxVal, 1.0) * 100;
        const h = Math.round(120 * (1 - pct / 100));
        const s = 70 + pct * 0.3;
        const l = 35 + pct * 0.2;
        return 'hsl(' + h + ',' + s + '%,' + l + '%)';
    }

    function cpuBarClass(v) {
        if (v < 25) return 'low';
        if (v < 50) return 'mid';
        if (v < 75) return 'high';
        return 'extreme';
    }

    function calculateStep(count) {
        const w = Math.max(canvas.clientWidth - 60, 100);
        let step = Math.ceil((count || 86400) / w);
        step = Math.ceil(step / 5) * 5;
        return Math.max(step, 1);
    }

    function findNearestBar(mx) {
        const vd = getVisibleData();
        if (vd.length === 0) return -1;
        const cw = canvas.clientWidth;
        const ml = 10, mr = 10;
        const dw = cw - ml - mr;
        const bw = dw / vd.length;
        const directIdx = Math.floor((mx - ml) / bw);
        if (directIdx >= 0 && directIdx < vd.length) {
            const barCenter = ml + directIdx * bw + bw / 2;
            if (Math.abs(mx - barCenter) <= Math.max(bw / 2, CLICK_TOLERANCE)) return directIdx;
        }
        let bestIdx = 0, bestDist = Infinity;
        for (let i = 0; i < vd.length; i++) {
            const cx = ml + i * bw + bw / 2;
            const dist = Math.abs(mx - cx);
            if (dist < bestDist) { bestDist = dist; bestIdx = i; }
        }
        return bestIdx;
    }

    function formatTimeShort(t) {
        const d = new Date(t * 1000);
        return String(d.getHours()).padStart(2,'0') + ':' + String(d.getMinutes()).padStart(2,'0') + ':' + String(d.getSeconds()).padStart(2,'0');
    }

    function formatDateTime(t) {
        const d = new Date(t * 1000);
        const mo = String(d.getMonth() + 1).padStart(2,'0');
        const da = String(d.getDate()).padStart(2,'0');
        const h = String(d.getHours()).padStart(2,'0');
        const mi = String(d.getMinutes()).padStart(2,'0');
        const s = String(d.getSeconds()).padStart(2,'0');
        return mo + '/' + da + ' ' + h + ':' + mi + ':' + s;
    }

    function timestampToInputVal(t) {
        const d = new Date(t * 1000);
        return d.getFullYear() + '-' + String(d.getMonth()+1).padStart(2,'0') + '-' + String(d.getDate()).padStart(2,'0') +
            'T' + String(d.getHours()).padStart(2,'0') + ':' + String(d.getMinutes()).padStart(2,'0') + ':' + String(d.getSeconds()).padStart(2,'0');
    }

    function inputValToTimestamp(val) {
        return Math.floor(new Date(val).getTime() / 1000);
    }

    function findNearestIdxInData(t) {
        const vd = getVisibleData();
        if (vd.length === 0) return -1;
        let bestIdx = 0, bestDist = Infinity;
        for (let i = 0; i < vd.length; i++) {
            const dist = Math.abs(vd[i].t - t);
            if (dist < bestDist) { bestDist = dist; bestIdx = i; }
        }
        return bestIdx;
    }

    function getCurrentTimestamp() {
        return Math.floor(Date.now() / 1000) - currentOffset;
    }

    let activePresetOffset = 0;

    function setViewMode(mode, offset) {
        currentViewMode = mode;
        currentOffset = offset || 0;
        updatePresetHighlight();
        updateRefreshBtnsState();
        if (currentViewMode === 'now') {
            timeInput.value = '';
        }
    }

    function updatePresetHighlight() {
        document.querySelectorAll('.preset-btn').forEach(function(btn) {
            if (currentViewMode === 'now' && parseInt(btn.dataset.offset) === currentOffset) {
                btn.classList.add('active');
            } else {
                btn.classList.remove('active');
            }
        });
    }

    function updateRefreshBtnsState() {
        const isNow = (currentViewMode === 'now');
        document.querySelectorAll('.refresh-btn').forEach(function(btn) {
            if (isNow) {
                btn.classList.remove('disabled');
            } else {
                btn.classList.add('disabled');
            }
        });
        if (!isNow) {
            clearRefresh();
        }
    }

    function setRefresh(seconds) {
        clearRefresh();
        if (seconds <= 0 || currentViewMode !== 'now') return;
        refreshInterval = seconds;
        document.querySelectorAll('.refresh-btn').forEach(function(btn) {
            btn.classList.toggle('active', parseInt(btn.dataset.interval) === seconds);
        });
        refreshTimer = setInterval(function() {
            if (currentViewMode !== 'now') { clearRefresh(); return; }
            const t = getCurrentTimestamp();
            const idx = findNearestIdxInData(t);
            selectedIdx = (idx >= 0) ? idx : 0;
            drawHeatmap();
            loadSnapshot(t, true);
        }, seconds * 1000);
    }

    function clearRefresh() {
        refreshInterval = 0;
        if (refreshTimer) { clearInterval(refreshTimer); refreshTimer = null; }
        document.querySelectorAll('.refresh-btn').forEach(function(btn) {
            btn.classList.remove('active');
        });
    }

    function drawHeatmap() {
        const dpr = window.devicePixelRatio || 1;
        const cw = canvas.clientWidth;
        const ch = canvas.clientHeight;
        canvas.width = cw * dpr;
        canvas.height = ch * dpr;
        ctx.scale(dpr, dpr);

        const ml = 10, mr = 10, mt = 10, mb = 30;
        const dw = cw - ml - mr;
        const dh = ch - mt - mb;

        const bgGrad = ctx.createLinearGradient(0, 0, 0, ch);
        bgGrad.addColorStop(0, '#14132a');
        bgGrad.addColorStop(1, '#0a0a18');
        ctx.fillStyle = bgGrad;
        ctx.fillRect(0, 0, cw, ch);

        ctx.save();
        ctx.beginPath();
        ctx.roundRect(ml, mt, dw, dh, 4);
        ctx.clip();

        ctx.fillStyle = '#0d0d1a';
        ctx.fillRect(ml, mt, dw, dh);

        const vd = getVisibleData();

        if (vd.length === 0) {
            ctx.restore();
            ctx.fillStyle = '#5a5a7a';
            ctx.font = '13px -apple-system, BlinkMacSystemFont, sans-serif';
            ctx.textAlign = 'center';
            ctx.fillText('正在采集数据，请稍候...', cw / 2, ch / 2);
            return;
        }

        const bw = dw / vd.length;

        if (hoveredIdx >= 0 && hoveredIdx < vd.length) {
            ctx.fillStyle = 'rgba(255,255,255,0.03)';
            ctx.fillRect(ml + hoveredIdx * bw, mt, bw, dh);
        }

        for (let i = 0; i < vd.length; i++) {
            const x = ml + i * bw;
            const v = metricValue(vd[i]);
            ctx.fillStyle = metricColor(v);
            ctx.fillRect(x, mt, Math.max(bw + 0.5, 1), dh);
        }

        if (hoveredIdx >= 0 && hoveredIdx < vd.length) {
            ctx.fillStyle = 'rgba(255,255,255,0.06)';
            ctx.fillRect(ml + hoveredIdx * bw, mt, Math.max(bw + 0.5, 1), dh);
        }

        if (selectedIdx >= 0 && selectedIdx < vd.length) {
            const sx = ml + selectedIdx * bw;
            const sw = Math.max(bw, 2);
            ctx.fillStyle = 'rgba(78,205,196,0.15)';
            ctx.fillRect(sx - 1, mt, sw + 2, dh);
            ctx.strokeStyle = 'rgba(78,205,196,0.8)';
            ctx.lineWidth = Math.max(1, Math.min(bw, 3));
            ctx.beginPath();
            ctx.moveTo(sx + sw / 2, mt);
            ctx.lineTo(sx + sw / 2, mt + dh);
            ctx.stroke();
            ctx.fillStyle = '#4ecdc4';
            ctx.beginPath();
            const triY = mt + dh - 1;
            const triSz = Math.max(4, Math.min(bw * 0.6, 6));
            ctx.moveTo(sx + sw / 2 - triSz, triY + triSz + 2);
            ctx.lineTo(sx + sw / 2 + triSz, triY + triSz + 2);
            ctx.lineTo(sx + sw / 2, triY);
            ctx.closePath();
            ctx.fill();
        }

        if (isDragging && hasDragged) {
            const x1 = Math.max(Math.min(dragStartX, dragCurrentX), ml);
            const x2 = Math.min(Math.max(dragStartX, dragCurrentX), ml + dw);
            if (x2 - x1 > 2) {
                ctx.fillStyle = 'rgba(78,205,196,0.12)';
                ctx.fillRect(x1, mt, x2 - x1, dh);
                ctx.strokeStyle = 'rgba(78,205,196,0.5)';
                ctx.lineWidth = 1;
                ctx.setLineDash([4, 3]);
                ctx.strokeRect(x1, mt, x2 - x1, dh);
                ctx.setLineDash([]);
                ctx.fillStyle = '#4ecdc4';
                ctx.font = 'bold 10px -apple-system, BlinkMacSystemFont, sans-serif';
                ctx.textAlign = 'center';
                const labelY = mt + dh / 2;
                const t1 = vd[Math.max(0, Math.min(Math.floor((x1 - ml) / bw), vd.length - 1))].t;
                const t2 = vd[Math.max(0, Math.min(Math.floor((x2 - ml) / bw), vd.length - 1))].t;
                const dur = t2 - t1;
                let durStr = dur >= 3600 ? (dur / 3600).toFixed(1) + 'h' : dur >= 60 ? Math.ceil(dur / 60) + 'm' : dur + 's';
                ctx.fillText(durStr, (x1 + x2) / 2, labelY);
            }
        }

        const lineGrad = ctx.createLinearGradient(ml, 0, ml + dw, 0);
        lineGrad.addColorStop(0, 'rgba(78,205,196,0)');
        lineGrad.addColorStop(0.5, 'rgba(78,205,196,0.15)');
        lineGrad.addColorStop(1, 'rgba(78,205,196,0)');
        ctx.strokeStyle = lineGrad;
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(ml, mt);
        ctx.lineTo(ml + dw, mt);
        ctx.stroke();

        ctx.restore();

        ctx.fillStyle = '#5a5a7a';
        ctx.font = '10px -apple-system, BlinkMacSystemFont, sans-serif';
        ctx.textAlign = 'center';
        const labelCount = Math.min(20, Math.floor(dw / 70));
        const labelStep = Math.max(1, Math.floor(vd.length / labelCount));
        for (let i = 0; i < vd.length; i += labelStep) {
            const x = ml + i * bw + bw / 2;
            ctx.fillText(formatTimeShort(vd[i].t), x, ch - 6);
        }
        if (vd.length > 0) {
            const x = ml + (vd.length - 1) * bw + bw / 2;
            ctx.font = 'bold 10px -apple-system, BlinkMacSystemFont, sans-serif';
            ctx.fillStyle = '#4ecdc4';
            ctx.fillText('现在', x, ch - 6);
        }
        if (vd.length > 0 && zoomFrom !== null) {
            ctx.font = '10px -apple-system, BlinkMacSystemFont, sans-serif';
            ctx.fillStyle = '#6c6c8a';
            ctx.textAlign = 'left';
            const d0 = new Date(vd[0].t * 1000);
            ctx.fillText((d0.getMonth()+1) + '/' + d0.getDate(), ml, ch - 18);
        }
    }

    function showTooltip(e) {
        const vd = getVisibleData();
        if (vd.length === 0) { tooltip.style.display = 'none'; return; }
        const rect = canvas.getBoundingClientRect();
        const mx = e.clientX - rect.left;
        const cw = canvas.clientWidth;
        const ml = 10, mr = 10;
        const dw = cw - ml - mr;
        const bw = dw / vd.length;
        const idx = Math.floor((mx - ml) / bw);
        if (idx < 0 || idx >= vd.length) {
            tooltip.style.display = 'none';
            hoveredIdx = -1;
            drawHeatmap();
            return;
        }

        hoveredIdx = idx;
        drawHeatmap();

        const d = vd[idx];
        const cpuV = d.cpu >= 0 ? d.cpu : -1;
        const memV = d.mem >= 0 ? d.mem : -1;
        const gpuV = d.gpu >= 0 ? d.gpu : -1;
        const cpuPct = cpuV >= 0 ? Math.min(cpuV, 100) : 0;
        const memPct = memV >= 0 ? Math.min(memV, 100) : 0;
        const gpuPct = gpuV >= 0 ? Math.min(gpuV, 100) : 0;
        const cpuColor = cpuV >= 0 ? (cpuV > 75 ? '#f87171' : cpuV > 50 ? '#ff9f43' : '#4ecdc4') : '#6c6c8a';
        const memColor = memV >= 0 ? (memV > 80 ? '#f87171' : '#ffe66d') : '#6c6c8a';
        const gpuColor = gpuV >= 0 ? (gpuV > 80 ? '#f87171' : '#ec4899') : '#6c6c8a';

        let html = '<div class="tt-time">' + new Date(d.t * 1000).toLocaleString() + '</div>';
        html += '<div class="tt-row"><span class="tt-label">CPU</span><span class="tt-val" style="color:' + cpuColor + '">' + (cpuV >= 0 ? cpuV.toFixed(1) + '%' : '—') + '</span>';
        html += '<div class="tt-bar-wrap"><div class="tt-bar" style="width:' + cpuPct + '%;background:' + cpuColor + '"></div></div></div>';
        html += '<div class="tt-row"><span class="tt-label">内存</span><span class="tt-val" style="color:' + memColor + '">' + (memV >= 0 ? memV.toFixed(1) + '%' : '—') + '</span>';
        html += '<div class="tt-bar-wrap"><div class="tt-bar" style="width:' + memPct + '%;background:' + memColor + '"></div></div></div>';
        html += '<div class="tt-row"><span class="tt-label">GPU</span><span class="tt-val" style="color:' + gpuColor + '">' + (gpuV >= 0 ? gpuV.toFixed(1) + '%' : '—') + '</span>';
        html += '<div class="tt-bar-wrap"><div class="tt-bar" style="width:' + gpuPct + '%;background:' + gpuColor + '"></div></div></div>';
        var dpcV = d.dpc >= 0 ? d.dpc : -1, irqV = d.irq >= 0 ? d.irq : -1;
        if (dpcV >= 0 || irqV >= 0) {
            var dpcWorst = Math.max(dpcV, irqV);
            var dpcColor = dpcWorst > 10 ? '#dc2626' : dpcWorst > 5 ? '#ea580c' : '#0d9488';
            html += '<div class="tt-row"><span class="tt-label">DPC/中断</span><span class="tt-val" style="color:' + dpcColor + '">DPC ' + (dpcV >= 0 ? dpcV.toFixed(1) : '—') + '% · 中断 ' + (irqV >= 0 ? irqV.toFixed(1) : '—') + '%' + (dpcWorst > 10 ? '（驱动占用高）' : '') + '</span></div>';
        }
        html += '<div class="tt-row"><span class="tt-label">磁盘读</span><span class="tt-val">' + diskLabel(d.dr) + '</span></div>';
        html += '<div class="tt-row"><span class="tt-label">磁盘写</span><span class="tt-val">' + diskLabel(d.dw) + '</span></div>';
        var dresp = Math.max(d.drr || -1, d.drw || -1);
        if (dresp >= 0) {
            var respColor = dresp > 20 ? '#dc2626' : dresp > 10 ? '#ea580c' : '#0d9488';
            html += '<div class="tt-row"><span class="tt-label">磁盘响应</span><span class="tt-val" style="color:' + respColor + '">' + dresp.toFixed(1) + ' 毫秒' + (dresp > 20 ? '（卡顿）' : '') + '</span></div>';
        }
        if (d.bd && d.bdms >= 0) {
            var bdColor = d.bdms > 20 ? '#dc2626' : d.bdms > 10 ? '#ea580c' : 'var(--muted-foreground)';
            html += '<div class="tt-row"><span class="tt-label">最忙磁盘</span><span class="tt-val" style="color:' + bdColor + '">' + d.bd + ' · ' + d.bdms.toFixed(1) + ' 毫秒</span></div>';
        }
        html += '<div class="tt-row"><span class="tt-label">上传</span><span class="tt-val" style="color:#22d3ee">' + diskLabel(d.nu) + '</span></div>';
        html += '<div class="tt-row"><span class="tt-label">下载</span><span class="tt-val" style="color:#60a5fa">' + diskLabel(d.nd) + '</span></div>';

        tooltip.innerHTML = html;
        tooltip.style.display = 'block';
        let tx = e.clientX + 16, ty = e.clientY + 16;
        const tw = tooltip.offsetWidth, th = tooltip.offsetHeight;
        if (tx + tw > window.innerWidth - 12) tx = e.clientX - tw - 16;
        if (ty + th > window.innerHeight - 12) ty = e.clientY - th - 16;
        tooltip.style.left = tx + 'px';
        tooltip.style.top = ty + 'px';
    }

    canvas.addEventListener('mousedown', function(e) {
        if (e.button !== 0) return;
        const rect = canvas.getBoundingClientRect();
        isDragging = true;
        hasDragged = false;
        dragStartX = e.clientX - rect.left;
        dragCurrentX = dragStartX;
    });

    canvas.addEventListener('mousemove', function(e) {
        if (isDragging && hasDragged) {
            const rect = canvas.getBoundingClientRect();
            dragCurrentX = e.clientX - rect.left;
            tooltip.style.display = 'none';
            hoveredIdx = -1;
            drawHeatmap();
            return;
        }
        if (isDragging) {
            const rect = canvas.getBoundingClientRect();
            const cx = e.clientX - rect.left;
            if (Math.abs(cx - dragStartX) > DRAG_THRESHOLD) {
                hasDragged = true;
                dragCurrentX = cx;
                tooltip.style.display = 'none';
                hoveredIdx = -1;
                drawHeatmap();
                return;
            }
            return;
        }
        showTooltip(e);
    });

    canvas.addEventListener('mouseup', function(e) {
        if (e.button !== 0) return;
        if (!isDragging) return;
        isDragging = false;

        if (hasDragged) {
            const vd = getVisibleData();
            if (vd.length === 0) { hasDragged = false; drawHeatmap(); return; }
            const cw = canvas.clientWidth;
            const ml = 10, mr = 10;
            const dw = cw - ml - mr;
            const bw = dw / vd.length;

            let x1 = Math.min(dragStartX, dragCurrentX);
            let x2 = Math.max(dragStartX, dragCurrentX);
            x1 = Math.max(x1, ml);
            x2 = Math.min(x2, ml + dw);

            if (x2 - x1 < 5) { hasDragged = false; drawHeatmap(); return; }

            let idx1 = Math.floor((x1 - ml) / bw);
            let idx2 = Math.ceil((x2 - ml) / bw) - 1;
            idx1 = Math.max(0, Math.min(idx1, vd.length - 1));
            idx2 = Math.max(0, Math.min(idx2, vd.length - 1));

            let from = vd[idx1].t;
            let to = vd[idx2].t;
            if (to - from < MIN_ZOOM_SECONDS) {
                const mid = Math.floor((from + to) / 2);
                from = mid - Math.floor(MIN_ZOOM_SECONDS / 2);
                to = mid + Math.ceil(MIN_ZOOM_SECONDS / 2);
            }
            zoomFrom = from;
            zoomTo = to;
            selectedIdx = -1;
            hasDragged = false;
            updateZoomBar();
            drawHeatmap();
            return;
        }

        hasDragged = false;
        const rect = canvas.getBoundingClientRect();
        const mx = e.clientX - rect.left;
        const idx = findNearestBar(mx);
        if (idx < 0) return;

        selectedIdx = idx;
        canvas.focus();
        const vd = getVisibleData();
        const t = vd[idx].t;
        setViewMode('fixed');
        timeInput.value = timestampToInputVal(t);
        loadSnapshot(t);
        drawHeatmap();
    });

    canvas.addEventListener('mouseleave', function() {
        if (isDragging) {
            isDragging = false;
            hasDragged = false;
        }
        tooltip.style.display = 'none';
        hoveredIdx = -1;
        drawHeatmap();
    });

    canvas.addEventListener('wheel', function(e) {
        e.preventDefault();
        const vd = getVisibleData();
        if (vd.length === 0) return;

        const rect = canvas.getBoundingClientRect();
        const mx = e.clientX - rect.left;
        const cw = canvas.clientWidth;
        const ml = 10, mr = 10;
        const dw = cw - ml - mr;
        const bw = dw / vd.length;
        let cursorIdx = Math.floor((mx - ml) / bw);
        cursorIdx = Math.max(0, Math.min(cursorIdx, vd.length - 1));
        const cursorTime = vd[cursorIdx].t;

        const currentFrom = (zoomFrom !== null) ? zoomFrom : vd[0].t;
        const currentTo = (zoomTo !== null) ? zoomTo : vd[vd.length - 1].t;
        let currentRange = currentTo - currentFrom;
        if (currentRange <= 0) currentRange = 86400;

        const factor = e.deltaY > 0 ? 1.5 : 1 / 1.5;
        let newRange = currentRange * factor;

        const fullFrom = heatmapData.length > 0 ? heatmapData[0].t : 0;
        const fullTo = heatmapData.length > 0 ? heatmapData[heatmapData.length - 1].t : 0;
        const fullRange = fullTo - fullFrom;
        if (fullRange <= 0) return;

        if (newRange >= fullRange) {
            zoomFrom = null;
            zoomTo = null;
            selectedIdx = -1;
            updateZoomBar();
            drawHeatmap();
            return;
        }

        if (newRange < MIN_ZOOM_SECONDS) newRange = MIN_ZOOM_SECONDS;

        const ratio = currentRange > 0 ? (cursorTime - currentFrom) / currentRange : 0.5;
        let newFrom = Math.floor(cursorTime - ratio * newRange);
        let newTo = Math.floor(cursorTime + (1 - ratio) * newRange);

        if (newFrom < fullFrom) { newTo += (fullFrom - newFrom); newFrom = fullFrom; }
        if (newTo > fullTo) { newFrom -= (newTo - fullTo); newTo = fullTo; }
        newFrom = Math.max(newFrom, fullFrom);

        zoomFrom = newFrom;
        zoomTo = newTo;
        selectedIdx = -1;
        updateZoomBar();
        drawHeatmap();
    }, { passive: false });

    canvas.addEventListener('keydown', function(e) {
        const vd = getVisibleData();
        if (vd.length === 0) return;

        let handled = true;
        if (e.key === 'ArrowLeft' || e.key === 'ArrowRight') {
            const dir = (e.key === 'ArrowLeft') ? -1 : 1;
            const step = e.shiftKey ? 10 : 1;
            if (selectedIdx < 0) selectedIdx = 0;
            selectedIdx = Math.max(0, Math.min(selectedIdx + dir * step, vd.length - 1));
            const t = vd[selectedIdx].t;
            setViewMode('fixed');
            timeInput.value = timestampToInputVal(t);
            loadSnapshot(t);
            drawHeatmap();
        } else if (e.key === 'Home') {
            selectedIdx = 0;
            const t = vd[0].t;
            setViewMode('fixed');
            timeInput.value = timestampToInputVal(t);
            loadSnapshot(t);
            drawHeatmap();
        } else if (e.key === 'End') {
            selectedIdx = vd.length - 1;
            const t = vd[vd.length - 1].t;
            setViewMode('fixed');
            timeInput.value = timestampToInputVal(t);
            loadSnapshot(t);
            drawHeatmap();
        } else {
            handled = false;
        }
        if (handled) e.preventDefault();
    });

    function updateZoomBar() {
        if (zoomFrom !== null && zoomTo !== null) {
            zoomBar.classList.add('visible');
            zoomRangeEl.textContent = formatDateTime(zoomFrom) + '  —  ' + formatDateTime(zoomTo);
        } else {
            zoomBar.classList.remove('visible');
        }
    }

    document.getElementById('zoom-reset').addEventListener('click', function() {
        zoomFrom = null;
        zoomTo = null;
        selectedIdx = -1;
        updateZoomBar();
        drawHeatmap();
    });

    document.querySelectorAll('.preset-btn').forEach(function(btn) {
        btn.addEventListener('click', function() {
            const offset = parseInt(this.dataset.offset);
            setViewMode('now', offset);
            const t = getCurrentTimestamp();

            if (zoomFrom !== null && zoomTo !== null) {
                if (t < zoomFrom || t > zoomTo) {
                    zoomFrom = null;
                    zoomTo = null;
                    updateZoomBar();
                }
            }

            const idx = findNearestIdxInData(t);
            selectedIdx = (idx >= 0) ? idx : 0;
            canvas.focus();
            loadSnapshot(t);
            drawHeatmap();

            if (refreshInterval > 0) {
                setRefresh(refreshInterval);
            }
        });
    });

    document.querySelectorAll('.refresh-btn').forEach(function(btn) {
        btn.addEventListener('click', function() {
            if (this.classList.contains('disabled')) return;
            const seconds = parseInt(this.dataset.interval);
            if (refreshInterval === seconds) {
                clearRefresh();
                return;
            }
            setRefresh(seconds);
        });
    });

    function handleTimeInput() {
        const val = timeInput.value;
        if (!val) return;
        const t = inputValToTimestamp(val);

        const fullFrom = heatmapData.length > 0 ? heatmapData[0].t : 0;
        const fullTo = heatmapData.length > 0 ? heatmapData[heatmapData.length - 1].t : 0;
        if (t > fullTo && fullTo > 0) {
            timeInput.classList.add('input-error');
            setTimeout(() => timeInput.classList.remove('input-error'), 2000);
            return;
        }

        setViewMode('fixed');

        if (zoomFrom !== null && zoomTo !== null) {
            if (t < zoomFrom || t > zoomTo) {
                zoomFrom = null;
                zoomTo = null;
                updateZoomBar();
            }
        }

        const idx = findNearestIdxInData(t);
        selectedIdx = (idx >= 0) ? idx : 0;
        canvas.focus();
        loadSnapshot(t);
        drawHeatmap();
    }

    document.getElementById('go-btn').addEventListener('click', handleTimeInput);
    timeInput.addEventListener('keydown', function(e) {
        if (e.key === 'Enter') handleTimeInput();
    });

    function updateTimeInputRange() {
        if (heatmapData.length === 0) return;
        timeInput.min = timestampToInputVal(heatmapData[0].t);
        timeInput.max = timestampToInputVal(heatmapData[heatmapData.length - 1].t);
    }

    async function loadHeatmap() {
        try {
            let count = 86400;
            try {
                const sr = await fetch(API_BASE + '/api/status');
                if (sr.ok) {
                    const sj = await sr.json();
                    count = sj.heatmap_count || 86400;
                }
            } catch(e2) {}
            const step = calculateStep(count);
            const resp = await fetch(API_BASE + '/api/heatmap?step=' + step);
            if (!resp.ok) return;
            const json = await resp.json();
            heatmapData = json.data || [];
            if (heatmapData.length > 0) {
                lastTimestamp = heatmapData[heatmapData.length - 1].t;
            }
            zoomFrom = null;
            zoomTo = null;
            selectedIdx = -1;
            updateZoomBar();
            updateTimeInputRange();
            drawHeatmap();
            if (heatmapData.length > 0) {
                document.getElementById('skeleton').classList.add('hidden');
            }
        } catch(e) {}
    }

    async function incrementalUpdate() {
        if (lastTimestamp === 0) return;
        try {
            const resp = await fetch(API_BASE + '/api/heatmap?from=' + (lastTimestamp + 1) + '&step=1');
            if (!resp.ok) return;
            const json = await resp.json();
            const newData = json.data || [];
            if (newData.length > 0) {
                heatmapData.push(...newData);
                const cutoff = Math.floor(Date.now() / 1000) - 86400;
                heatmapData = heatmapData.filter(d => d.t >= cutoff);
                lastTimestamp = heatmapData[heatmapData.length - 1].t;
                updateTimeInputRange();
                drawHeatmap();
            }
        } catch(e) {}
    }

    async function loadSnapshot(t, silent) {
        const loading = document.getElementById('snap-loading');
        const error = document.getElementById('snap-error');
        const content = document.getElementById('snapshot-content');
        const noSnap = document.getElementById('no-snapshot');
        const container = document.getElementById('detail-container');

        if (silent) {
            try {
                const resp = await fetch(API_BASE + '/api/snapshot?time=' + t);
                if (!resp.ok) return;
                const json = await resp.json();
                renderSnapshot(json, t);
            } catch(e) {}
            return;
        }

        // Any ordinary time navigation discards the previous spike attribution;
        // event clicks re-establish it right after via loadAttribution().
        clearAttribution();

        const prevHeight = container.offsetHeight;
        if (prevHeight > 200) container.style.minHeight = prevHeight + 'px';

        loading.style.display = 'block';
        error.style.display = 'none';
        const toArchiveBtn = document.getElementById('err-to-archive');
        if (toArchiveBtn) toArchiveBtn.style.display = 'none';
        content.style.display = 'none';
        noSnap.style.display = 'none';

        try {
            const resp = await fetch(API_BASE + '/api/snapshot?time=' + t);
            if (!resp.ok) {
                let msg = '加载快照失败';
                try { const err = await resp.json(); msg = err.message || msg; } catch(e2) {}
                document.getElementById('error-text').textContent = msg;
                // Offer a direct path to the archive when the point is outside RAM window.
                const toArchive = document.getElementById('err-to-archive');
                if (toArchive) {
                    toArchive.style.display = 'inline-block';
                    toArchive.dataset.t = t;
                }
                error.style.display = 'flex';
                loading.style.display = 'none';
                return;
            }
            const json = await resp.json();
            renderSnapshot(json, t);
            loading.style.display = 'none';
        } catch(e) {
            document.getElementById('error-text').textContent = '网络错误，请检查服务是否运行';
            error.style.display = 'flex';
            loading.style.display = 'none';
        } finally {
            container.style.minHeight = '';
        }
    }

    function renderSnapshot(data, reqTime) {
        const content = document.getElementById('snapshot-content');
        const noSnap = document.getElementById('no-snapshot');
        content.style.display = 'block';
        noSnap.style.display = 'none';
        content.className = 'fade-in';

        const dt = new Date(data.timestamp * 1000);
        let timeStr = dt.toLocaleString();
        if (data.meta && data.meta.aggregated) {
            const fromStr = formatDateTime(data.meta.aggregated_from);
            timeStr += ' <span class="snap-time-sub">(自 ' + fromStr + ' 的平均值)</span>';
        } else if (data.meta && data.meta.delta_seconds > 0) {
            timeStr += ' <span class="snap-time-sub">(早于所查时刻 ' + data.meta.delta_seconds + ' 秒)</span>';
        }
        document.getElementById('snap-time').innerHTML = timeStr;

        const cpuEl = document.getElementById('snap-cpu');
        const memEl = document.getElementById('snap-mem');
        const cpuVal = data.system.cpu;
        const memVal = data.system.mem;

        cpuEl.textContent = cpuVal >= 0 ? cpuVal.toFixed(1) + '%' : '—';
        cpuEl.style.color = cpuVal >= 0 ? (cpuVal > 75 ? '#f87171' : cpuVal > 50 ? '#ff9f43' : '#4ecdc4') : '';
        memEl.textContent = memVal >= 0 ? memVal.toFixed(1) + '%' : '—';
        memEl.style.color = memVal >= 0 ? (memVal > 80 ? '#f87171' : '#ffe66d') : '';

        const cpuBar = document.getElementById('snap-cpu-bar');
        const memBar = document.getElementById('snap-mem-bar');
        if (cpuVal >= 0) { cpuBar.style.width = Math.min(cpuVal, 100) + '%'; cpuBar.style.background = cpuVal > 75 ? 'linear-gradient(90deg,#e94560,#f87171)' : cpuVal > 50 ? 'linear-gradient(90deg,#ff9f43,#fb923c)' : 'linear-gradient(90deg,#4ecdc4,#38b2ac)'; }
        else { cpuBar.style.width = '0%'; }
        if (memVal >= 0) { memBar.style.width = Math.min(memVal, 100) + '%'; memBar.style.background = memVal > 80 ? 'linear-gradient(90deg,#e94560,#f87171)' : 'linear-gradient(90deg,#ffe66d,#fbbf24)'; }
        else { memBar.style.width = '0%'; }

        const gpuVal = data.system.gpu;
        const gpuEl = document.getElementById('snap-gpu');
        if (gpuEl) {
            gpuEl.textContent = gpuVal >= 0 ? gpuVal.toFixed(1) + '%' : '—';
            gpuEl.style.color = gpuVal >= 0 ? (gpuVal > 80 ? '#f87171' : '#ec4899') : '';
            const gpuBar = document.getElementById('snap-gpu-bar');
            if (gpuBar) { if (gpuVal >= 0) { gpuBar.style.width = Math.min(gpuVal, 100) + '%'; gpuBar.style.background = gpuVal > 80 ? 'linear-gradient(90deg,#e94560,#f87171)' : 'linear-gradient(90deg,#ec4899,#db2777)'; } else { gpuBar.style.width = '0%'; } }
        }

        document.getElementById('snap-dr').textContent = data.system.disk_read_bps >= 0 ? formatBytes(data.system.disk_read_bps) + '/s' : '—';
        document.getElementById('snap-dw').textContent = data.system.disk_write_bps >= 0 ? formatBytes(data.system.disk_write_bps) + '/s' : '—';
        // Reflect disk latency in the tooltip of the disk cards so a stall is visible on drill-down.
        var drr = data.system.disk_resp_read_ms, drw = data.system.disk_resp_write_ms;
        if (drr >= 0 || drw >= 0) {
            var drTip = document.querySelector('#snap-dr .sc-tip');
            var dwTip = document.querySelector('#snap-dw .sc-tip');
            var worst = Math.max(drr || -1, drw || -1);
            var lat = ' · 总响应 ' + (worst >= 0 ? worst.toFixed(1) + 'ms' : '—');
            if (data.system.busy_disk && data.system.busy_disk_ms >= 0) {
                lat += ' · 最忙 ' + data.system.busy_disk + ' (' + data.system.busy_disk_ms.toFixed(1) + 'ms)';
            }
            if (drTip) drTip.setAttribute('data-tip', '物理磁盘读取速度' + lat);
            if (dwTip) dwTip.setAttribute('data-tip', '物理磁盘写入速度' + lat);
        }
        document.getElementById('snap-nu').textContent = data.system.net_up_bps >= 0 ? formatBytes(data.system.net_up_bps) + '/s' : '—';
        document.getElementById('snap-nd').textContent = data.system.net_down_bps >= 0 ? formatBytes(data.system.net_down_bps) + '/s' : '—';

        currentSnapshotData = data.processes;
        renderTable();
    }

    function formatBytes(b) {
        if (b < 1024) return b.toFixed(0) + ' B';
        if (b < 1048576) return (b/1024).toFixed(1) + ' KB';
        return (b/1048576).toFixed(1) + ' MB';
    }

    // ====== Process icons (cached, loaded on demand) ======
    const iconStore = {};   // name -> data URI ('' means unavailable)
    const iconPending = {};
    function iconFallback(name) {
        // Deterministic color from the name, first alphanumeric char as glyph.
        let h = 0;
        for (let i = 0; i < name.length; i++) h = (h * 31 + name.charCodeAt(i)) >>> 0;
        const hues = [174, 38, 262, 24, 200, 320, 90, 150];
        const hue = hues[h % hues.length];
        const glyph = (name.replace(/^[^A-Za-z0-9\u4e00-\u9fa5]/, '').charAt(0) || '?').toUpperCase();
        return '<span class="proc-icon proc-icon-fallback" style="background:hsl(' + hue + ',45%,32%)">' + glyph + '</span>';
    }
    function loadProcIcon(name, holder) {
        if (!holder) return;
        const apply = function(uri) {
            if (uri) holder.innerHTML = '<img class="proc-icon" src="' + uri + '" alt="">';
            else holder.innerHTML = iconFallback(name);
        };
        if (Object.prototype.hasOwnProperty.call(iconStore, name)) { apply(iconStore[name]); return; }
        holder.innerHTML = iconFallback(name);  // show placeholder immediately
        if (iconPending[name]) return;
        iconPending[name] = true;
        fetch(API_BASE + '/api/icon?name=' + encodeURIComponent(name))
            .then(function(r) { return r.json(); })
            .then(function(d) {
                iconStore[name] = d.icon || '';
                // Update all cells currently showing this process.
                document.querySelectorAll('.proc-icon-holder[data-name]').forEach(function(h) {
                    if (h.dataset.name === name) {
                        h.innerHTML = iconStore[name]
                            ? '<img class="proc-icon" src="' + iconStore[name] + '" alt="">'
                            : iconFallback(name);
                    }
                });
            })
            .catch(function() { iconStore[name] = ''; iconPending[name] = false; });
    }

    function renderTable() {
        if (!currentSnapshotData) return;
        const tbody = document.getElementById('process-tbody');
        let procs = [...currentSnapshotData];
        const searchEl = document.getElementById('proc-search');
        const kw = searchEl ? searchEl.value.trim().toLowerCase() : '';
        if (kw) procs = procs.filter(p => p.name.toLowerCase().indexOf(kw) >= 0 || String(p.pid).indexOf(kw) >= 0);
        const countEl = document.getElementById('proc-count');
        if (countEl) countEl.textContent = '进程列表 · ' + procs.length + ' / ' + currentSnapshotData.length + ' 个';

        procs.sort((a, b) => {
            if (sortKey === 'cpu') return sortDesc ? b.cpu - a.cpu : a.cpu - b.cpu;
            if (sortKey === 'mem') return sortDesc ? b.mem - a.mem : a.mem - b.mem;
            if (sortKey === 'ior') {
                const ad = a.ior >= 0 ? a.ior : -1e18, bd = b.ior >= 0 ? b.ior : -1e18;
                return sortDesc ? bd - ad : ad - bd;
            }
            if (sortKey === 'iow') {
                const ad = a.iow >= 0 ? a.iow : -1e18, bd = b.iow >= 0 ? b.iow : -1e18;
                return sortDesc ? bd - ad : ad - bd;
            }
            if (sortKey === 'name') return sortDesc ? b.name.localeCompare(a.name) : a.name.localeCompare(b.name);
            return sortDesc ? b.pid - a.pid : a.pid - b.pid;
        });

        let html = '';
        for (const p of procs) {
            let spikeClass = '';
            let badge = '';
            const d = attrMoversByPid[p.pid];
            if (d) {
                if (d.dcpu > 3) { spikeClass = 'spike-cpu'; badge += '<span class="badge cpu-spike">▲ CPU +' + d.dcpu.toFixed(1) + '%</span>'; }
                if (d.dmem > 10) { if (!spikeClass) spikeClass = 'spike-mem'; badge += '<span class="badge mem-spike">▲ 内存 +' + d.dmem.toFixed(0) + 'MB</span>'; }
                if (d.dior > 1048576) { if (!spikeClass) spikeClass = 'spike-io'; badge += '<span class="badge io-spike">▲ 读 +' + formatBytes(d.dior) + '</span>'; }
                if (d.diow > 1048576) { if (!spikeClass) spikeClass = 'spike-io'; badge += '<span class="badge io-spike">▲ 写 +' + formatBytes(d.diow) + '</span>'; }
                if (d.isnew) badge += '<span class="badge new-proc">新进程</span>';
            }

            const barW = Math.min(p.cpu, 100);
            const barClass = cpuBarClass(p.cpu);

            html += '<tr class="' + spikeClass + '">' +
                '<td><div class="cpu-bar-wrap"><span class="cpu-val">' + p.cpu.toFixed(1) + '%</span><div class="cpu-bar-track"><div class="cpu-bar ' + barClass + '" style="width:' + barW + '%"></div></div></div></td>' +
                '<td>' + p.mem.toFixed(1) + ' MB</td>' +
                '<td class="disk-cell">' + diskLabel(p.ior) + '</td>' +
                '<td class="disk-cell">' + diskLabel(p.iow) + '</td>' +
                '<td class="pid-cell">' + p.pid + '</td>' +
                '<td class="name-cell" title="' + escapeHtml(p.name) + '"><span class="proc-icon-holder" data-name="' + escapeHtml(p.name) + '"></span><span class="proc-name-text">' + escapeHtml(p.name) + '</span></td>' +
                '<td>' + badge + '</td></tr>';
        }
        tbody.innerHTML = html;
        // Load icons for visible rows only (lazy, cached).
        tbody.querySelectorAll('.proc-icon-holder').forEach(function(holder) {
            loadProcIcon(holder.dataset.name, holder);
        });
    }

    function escapeHtml(s) {
        return s.replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;');
    }

    document.getElementById('metric-tabs').addEventListener('click', function(e) {
        if (!e.target.classList.contains('metric-tab')) return;
        document.querySelectorAll('.metric-tab').forEach(t => t.classList.remove('active'));
        e.target.classList.add('active');
        currentMetric = e.target.dataset.metric;
        drawHeatmap();
    });

    document.querySelectorAll('.process-table th[data-sort]').forEach(th => {
        th.addEventListener('click', function() {
            const key = this.dataset.sort;
            if (sortKey === key) { sortDesc = !sortDesc; }
            else { sortKey = key; sortDesc = (key === 'cpu' || key === 'mem' || key === 'ior' || key === 'iow'); }
            document.querySelectorAll('.process-table th').forEach(t => t.classList.remove('sorted'));
            this.classList.add('sorted');
            this.querySelector('.sort-arrow').innerHTML = sortDesc ? '&#9660;' : '&#9650;';
            renderTable();
        });
    });

    async function updateRealtime() {
        try {
            if (heatmapData.length > 0) {
                const last = heatmapData[heatmapData.length - 1];
                const cpuEl = document.getElementById('rt-cpu');
                const memEl = document.getElementById('rt-mem');
                const gpuEl = document.getElementById('rt-gpu');
                const cpuFill = document.getElementById('rt-cpu-fill');
                const memFill = document.getElementById('rt-mem-fill');
                const gpuFill = document.getElementById('rt-gpu-fill');
                const drEl = document.getElementById('rt-dr');
                const dwEl = document.getElementById('rt-dw');
                const nuEl = document.getElementById('rt-nu');
                const ndEl = document.getElementById('rt-nd');

                if (last.cpu >= 0) {
                    cpuEl.textContent = last.cpu.toFixed(1) + '%';
                    cpuEl.className = 'rt-value' + (last.cpu > 75 ? ' danger' : last.cpu > 50 ? ' warn' : '');
                    cpuFill.style.width = Math.min(last.cpu, 100) + '%';
                } else { cpuEl.textContent = '--'; cpuFill.style.width = '0%'; }

                if (last.mem >= 0) {
                    memEl.textContent = last.mem.toFixed(1) + '%';
                    memEl.className = 'rt-value' + (last.mem > 80 ? ' danger' : '');
                    memFill.style.width = Math.min(last.mem, 100) + '%';
                } else { memEl.textContent = '--'; memFill.style.width = '0%'; }

                if (gpuEl) {
                    if (last.gpu >= 0) {
                        gpuEl.textContent = last.gpu.toFixed(1) + '%';
                        gpuEl.className = 'rt-value' + (last.gpu > 80 ? ' danger' : '');
                        gpuFill.style.width = Math.min(last.gpu, 100) + '%';
                    } else { gpuEl.textContent = '--'; gpuEl.className = 'rt-value'; gpuFill.style.width = '0%'; }
                }

                drEl.textContent = (last.dr >= 0) ? formatBytes(last.dr) + '/s' : '--';
                dwEl.textContent = (last.dw >= 0) ? formatBytes(last.dw) + '/s' : '--';
                var respEl = document.getElementById('rt-dr-resp');
                if (respEl) {
                    var worstResp = Math.max(last.drr || -1, last.drw || -1);
                    if (worstResp >= 0) {
                        respEl.textContent = '响应 ' + worstResp.toFixed(1) + 'ms';
                        respEl.className = 'rt-sub' + (worstResp > 20 ? ' hot' : worstResp > 10 ? ' warm' : '');
                    } else { respEl.textContent = '响应 --'; respEl.className = 'rt-sub'; }
                }
                nuEl.textContent = (last.nu >= 0) ? formatBytes(last.nu) + '/s' : '--';
                ndEl.textContent = (last.nd >= 0) ? formatBytes(last.nd) + '/s' : '--';
            }
        } catch(e) {}
    }

    // ====== Theme toggle (light/dark, remembered in localStorage) ======
    const SUN_SVG = '<svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="4"/><path d="M12 2v2M12 20v2M4.9 4.9l1.4 1.4M17.7 17.7l1.4 1.4M2 12h2M20 12h2M4.9 19.1l1.4-1.4M17.7 6.3l1.4-1.4"/></svg>';
    const MOON_SVG = '<svg viewBox="0 0 24 24"><path d="M21 12.8A9 9 0 1 1 11.2 3a7 7 0 0 0 9.8 9.8z"/></svg>';
    function applyTheme(theme) {
        document.documentElement.setAttribute('data-theme', theme);
        const btn = document.getElementById('theme-toggle');
        if (btn) btn.innerHTML = (theme === 'light') ? MOON_SVG : SUN_SVG;
    }
    function initTheme() {
        let saved = null;
        try { saved = localStorage.getItem('systrace-theme'); } catch(e) {}
        applyTheme(saved === 'dark' ? 'dark' : 'light'); // default light
        const btn = document.getElementById('theme-toggle');
        if (btn) btn.addEventListener('click', function() {
            const cur = document.documentElement.getAttribute('data-theme');
            const next = (cur === 'light') ? 'dark' : 'light';
            applyTheme(next);
            try { localStorage.setItem('systrace-theme', next); } catch(e) {}
        });
    }

    // ====== Spike attribution ======
    function clearAttribution() {
        attribution = null;
        attrMoversByPid = {};
        const panel = document.getElementById('attribution-panel');
        if (panel) panel.style.display = 'none';
    }

    function attrFmt(v, kind) {
        if (v === undefined || v === null || v < 0) return '—';
        if (kind === 'cpu') return v.toFixed(1) + '%';
        if (kind === 'mem') return v >= 1024 ? (v/1024).toFixed(1) + ' GB' : v.toFixed(0) + ' MB';
        return formatBytes(v) + '/s';
    }

    function attrDelta(v, kind) {
        const sign = v > 0 ? '+' : '';
        return sign + attrFmt(v, kind);
    }

    async function loadAttribution(t, windowSec) {
        const panel = document.getElementById('attribution-panel');
        if (!panel) return;
        windowSec = windowSec || 10;
        try {
            const resp = await fetch(API_BASE + '/api/attribution?time=' + t + '&window=' + windowSec);
            if (!resp.ok) { clearAttribution(); return; }
            const data = await resp.json();
            if (data.error) { clearAttribution(); return; }
            attribution = data;

            // Build pid -> deltas map for table badges.
            attrMoversByPid = {};
            ['cpu','mem','ior','iow'].forEach(function(k) {
                (data.top[k] || []).forEach(function(m) {
                    if (!attrMoversByPid[m.pid]) attrMoversByPid[m.pid] = {dcpu:0,dmem:0,dior:0,diow:0,isnew:false};
                    attrMoversByPid[m.pid]['d'+k] = m.delta;
                    if (m.new) attrMoversByPid[m.pid].isnew = true;
                });
            });
            (data.new_processes || []).forEach(function(p) {
                if (!attrMoversByPid[p.pid]) attrMoversByPid[p.pid] = {dcpu:0,dmem:0,dior:0,diow:0,isnew:true};
                attrMoversByPid[p.pid].dcpu = p.cpu;
                attrMoversByPid[p.pid].dmem = p.mem;
                attrMoversByPid[p.pid].dior = p.ior;
                attrMoversByPid[p.pid].diow = p.iow;
            });

            renderAttribution(data);
            renderTable();
            panel.style.display = 'block';
        } catch(e) { clearAttribution(); }
    }

    function renderAttribution(data) {
        const sub = document.getElementById('attr-sub');
        const sys = document.getElementById('attr-sys');
        const cards = document.getElementById('attr-cards');
        const newBox = document.getElementById('attr-new');

        const evTime = formatDateTime(data.time);
        const baseTime = formatDateTime(data.baseline_time);
        sub.textContent = evTime + ' 对比 ' + data.window_seconds + ' 秒前（' + baseTime + '）';

        const s = data.system || {};
        const cpuD = ((s.cpu&&s.cpu.to)||0) - ((s.cpu&&s.cpu.from)||0);
        const memD = ((s.mem&&s.mem.to)||0) - ((s.mem&&s.mem.from)||0);
        const respFrom = (s.disk_resp&&s.disk_resp.from)||0, respTo = (s.disk_resp&&s.disk_resp.to)||0;
        const respD = respTo - respFrom;
        const respWarn = respTo > 20 ? ' attr-warn' : '';
        sys.innerHTML =
            '<div class="attr-sys-item"><span class="attr-sys-label">CPU</span><span class="attr-sys-val">' + attrFmt(s.cpu&&s.cpu.from,'cpu') + ' → ' + attrFmt(s.cpu&&s.cpu.to,'cpu') + ' <b class="' + (cpuD>10?'attr-up':'') + '">' + attrDelta(cpuD,'cpu') + '</b></span></div>' +
            '<div class="attr-sys-item"><span class="attr-sys-label">内存</span><span class="attr-sys-val">' + attrFmt(s.mem&&s.mem.from,'mem') + ' → ' + attrFmt(s.mem&&s.mem.to,'mem') + ' <b class="' + (memD>5?'attr-up':'') + '">' + attrDelta(memD,'mem') + '</b></span></div>' +
            '<div class="attr-sys-item' + respWarn + '"><span class="attr-sys-label">磁盘响应</span><span class="attr-sys-val">' + respFrom.toFixed(1) + ' → ' + respTo.toFixed(1) + ' ms <b class="' + (respD>5?'attr-up':'') + '">' + (respD>0?'+':'') + respD.toFixed(1) + 'ms</b></span></div>' +
            (s.dpc ? (function(){
                var df = s.dpc.from, dt = s.dpc.to, dd = dt - df;
                if (df < 0 && dt < 0) return '';
                var warn = dt > 10 ? ' attr-warn' : '';
                return '<div class="attr-sys-item' + warn + '"><span class="attr-sys-label">DPC/中断</span><span class="attr-sys-val">' + (df>=0?df.toFixed(1):'—') + '% → ' + (dt>=0?dt.toFixed(1):'—') + '% <b class="' + (dd>2?'attr-up':'') + '">' + (dd>0?'+':'') + dd.toFixed(1) + '%</b>' + (dt>10?' 驱动占用高':'') + '</span></div>';
            })() : '') +
            (s.busy_disk ? '<div class="attr-sys-item"><span class="attr-sys-label">最忙磁盘</span><span class="attr-sys-val">' + escapeHtml(s.busy_disk) + '</span></div>' : '');

        const dims = [
            {key:'cpu', label:'CPU 占用', cls:'cpu'},
            {key:'mem', label:'内存', cls:'mem'},
            {key:'ior', label:'磁盘/IO 读', cls:'ior'},
            {key:'iow', label:'磁盘/IO 写', cls:'iow'}
        ];
        let chtml = '';
        dims.forEach(function(dim) {
            const list = data.top[dim.key] || [];
            let rows = '';
            if (!list.length) {
                rows = '<div class="attr-empty">无明显增长</div>';
            } else {
                list.slice(0,3).forEach(function(m) {
                    rows += '<div class="attr-row" data-pid="' + m.pid + '">' +
                        '<span class="attr-proc">' + escapeHtml(m.name) + (m.new?' <span class="attr-newtag">新</span>':'') + '</span>' +
                        '<span class="attr-from">' + attrFmt(m.from,dim.key) + '</span>' +
                        '<span class="attr-arrow">→</span>' +
                        '<span class="attr-to">' + attrFmt(m.to,dim.key) + '</span>' +
                        '<span class="attr-delta">+' + attrFmt(m.delta,dim.key) + '</span>' +
                        '</div>';
                });
            }
            chtml += '<div class="attr-card attr-' + dim.cls + '"><div class="attr-card-title">' + dim.label + '</div>' + rows + '</div>';
        });
        cards.innerHTML = chtml;

        const news = data.new_processes || [];
        if (news.length) {
            let nh = '<span class="attr-new-label">新出现进程：</span>';
            news.slice(0,6).forEach(function(p) {
                nh += '<span class="attr-newchip" data-pid="' + p.pid + '">' + escapeHtml(p.name) + '</span>';
            });
            newBox.innerHTML = nh;
            newBox.style.display = 'block';
        } else {
            newBox.innerHTML = '';
            newBox.style.display = 'none';
        }

        // Click a process entry -> filter the process table to it (real action).
        [cards, newBox].forEach(function(root) {
            root.querySelectorAll('[data-pid]').forEach(function(el) {
                el.addEventListener('click', function() {
                    const pid = el.getAttribute('data-pid');
                    const ps = document.getElementById('proc-search');
                    if (ps) { ps.value = pid; renderTable(); }
                    const tbl = document.querySelector('.table-wrap');
                    if (tbl) tbl.scrollIntoView({ behavior:'smooth', block:'start' });
                });
            });
        });
    }

    // ====== Lag events panel ======
    let eventsExpanded = false;
    const EVENT_COLLAPSED = 6;

    async function loadEvents() {
        const box = document.getElementById('event-list');
        if (!box) return;
        try {
            const resp = await fetch(API_BASE + '/api/events');
            const data = await resp.json();
            if (!data.events || !data.events.length) {
                box.innerHTML = '<div class="event-panel-empty">未检测到卡顿事件 · 系统运行平稳</div>';
                return;
            }
            const events = data.events;
            const shown = eventsExpanded ? events : events.slice(0, EVENT_COLLAPSED);
            let html = '<div class="event-panel-head"><span class="event-panel-title">卡顿事件</span>'
                     + '<span class="event-panel-hint">共 ' + data.count + ' 条 · 点击任意一条查看飙升归因</span></div>';
            html += '<div class="event-rows">';
            shown.forEach(function(ev) {
                const d = new Date(ev.t * 1000);
                const hms = String(d.getHours()).padStart(2,'0') + ':' + String(d.getMinutes()).padStart(2,'0') + ':' + String(d.getSeconds()).padStart(2,'0');
                const date = (d.getMonth()+1) + '/' + d.getDate();
                const label = ev.kind === 'disk' ? '磁盘卡顿' : ev.kind === 'cpu' ? 'CPU 飙升' : ev.kind === 'dpc' ? 'DPC 驱动占用' : '卡顿';
                const detail = (ev.detail || '').replace(/</g,'&lt;').replace(/>/g,'&gt;');
                html += '<div class="event-row ev-' + ev.kind + '" data-t="' + ev.t + '">'
                     + '<span class="ev-dot"></span>'
                     + '<span class="ev-time">' + date + ' ' + hms + '</span>'
                     + '<span class="ev-badge">' + label + '</span>'
                     + '<span class="ev-detail">' + detail + '</span>'
                     + '<span class="ev-goto">查看归因 →</span>'
                     + '</div>';
            });
            html += '</div>';
            if (events.length > EVENT_COLLAPSED) {
                html += '<button class="event-toggle" id="event-toggle">' +
                    (eventsExpanded ? '收起 ▲' : '展开全部 ' + events.length + ' 条 ▼') + '</button>';
            }
            box.innerHTML = html;

            const toggle = document.getElementById('event-toggle');
            if (toggle) toggle.addEventListener('click', function() {
                eventsExpanded = !eventsExpanded;
                loadEvents();
            });

            box.querySelectorAll('.event-row').forEach(function(row) {
                row.addEventListener('click', function() {
                    const t = parseInt(row.dataset.t, 10);
                    timeInput.value = timestampToInputVal(t);
                    loadSnapshot(t, false);
                    loadAttribution(t, 10);
                    const detail = document.querySelector('.detail-container');
                    if (detail) detail.scrollIntoView({ behavior: 'smooth', block: 'start' });
                });
            });
        } catch(e) {}
    }

    // ====== Export CSV ======
    function exportCSV() {
        if (!heatmapData || !heatmapData.length) { alert('当前没有可导出的数据，请稍后再试'); return; }
        const header = '时间,CPU(%),内存(%),GPU(%),DPC(%),中断(%),磁盘读(B/s),磁盘写(B/s),磁盘响应读(ms),磁盘响应写(ms),最忙磁盘,最忙盘响应(ms),上传(B/s),下载(B/s)';
        const lines = [header];
        heatmapData.forEach(function(d) {
            function nz(v) { return (v === undefined || v === null || v < 0) ? '' : Number(v).toFixed(1); }
            const t = new Date(d.t * 1000);
            const ts = t.getFullYear() + '-' + String(t.getMonth()+1).padStart(2,'0') + '-' + String(t.getDate()).padStart(2,'0')
                    + ' ' + String(t.getHours()).padStart(2,'0') + ':' + String(t.getMinutes()).padStart(2,'0') + ':' + String(t.getSeconds()).padStart(2,'0');
            var bd = (d.bd || '').replace(/,/g, ' ');
            lines.push([ts, nz(d.cpu), nz(d.mem), nz(d.gpu), nz(d.dpc), nz(d.irq), nz(d.dr), nz(d.dw), nz(d.drr), nz(d.drw), bd, nz(d.bdms), nz(d.nu), nz(d.nd)].join(','));
        });
        const blob = new Blob(['\ufeff' + lines.join('\r\n')], { type: 'text/csv;charset=utf-8;' });
        const url = URL.createObjectURL(blob);
        const a = document.createElement('a');
        a.href = url;
        a.download = '性能监控_' + new Date().toISOString().slice(0,10) + '.csv';
        document.body.appendChild(a);
        a.click();
        document.body.removeChild(a);
        URL.revokeObjectURL(url);
    }

    function bindTableControls() {
        const search = document.getElementById('proc-search');
        if (search) search.addEventListener('input', function() { renderTable(); });
        const exp = document.getElementById('export-csv');
        if (exp) exp.addEventListener('click', exportCSV);
        const attrClose = document.getElementById('attr-close');
        if (attrClose) attrClose.addEventListener('click', function() {
            clearAttribution();
            renderTable();
        });
    }

    // Called by the history-analysis modal when user clicks "查看进程" on a spike.
    window.haJumpTo = function(t) {
        timeInput.value = timestampToInputVal(t);
        loadSnapshot(t, false);
        const detail = document.querySelector('.detail-container');
        if (detail) detail.scrollIntoView({ behavior: 'smooth', block: 'start' });
    };

    async function init() {
        initTheme();
        bindTableControls();
        if (window.HA && typeof window.HA.init === 'function') window.HA.init();
        const errArchive = document.getElementById('err-to-archive');
        if (errArchive) errArchive.addEventListener('click', function() {
            const t = parseInt(errArchive.dataset.t || '0', 10);
            if (window.HA && typeof window.HA.openAt === 'function') window.HA.openAt(t);
        });
        await loadHeatmap();
        loadEvents();
        setInterval(incrementalUpdate, 5000);
        setInterval(updateRealtime, 2000);
        setInterval(loadEvents, 10000);
        updateRealtime();
        setViewMode('now', 0);
    }

    window.addEventListener('resize', function() { drawHeatmap(); });
    init();
})();

</script>
</body>
</html>
)rawliteral";
