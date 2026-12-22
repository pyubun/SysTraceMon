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
