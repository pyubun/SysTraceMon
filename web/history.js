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
