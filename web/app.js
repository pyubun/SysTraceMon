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
