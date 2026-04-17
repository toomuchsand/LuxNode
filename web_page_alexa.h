/*
 * web_page_alexa.h
 * Embedded dashboard HTML for LuxNode-Alexa (ESP8266)
 * Stored in flash (PROGMEM) — does not consume heap RAM
 */
#pragma once
#include <pgmspace.h>

const char DASHBOARD_HTML[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>LuxNode · Light Sensor</title>
<link href="https://fonts.googleapis.com/css2?family=IBM+Plex+Mono:wght@300;400;600&family=Righteous&display=swap" rel="stylesheet">
<style>
:root{
  --bg:#0d1117;--s1:#161b22;--s2:#1c2128;
  --border:#30363d;--text:#e6edf3;--muted:#6e7681;
  --alexa:#00caff;--alexa2:#0090cc;--warm:#ff9500;
  --green:#3fb950;--red:#f85149;
}
*{box-sizing:border-box;margin:0;padding:0}
body{
  background:var(--bg);color:var(--text);
  font-family:'IBM Plex Mono',monospace;min-height:100vh;
}

/* subtle dot-grid */
body::before{
  content:'';position:fixed;inset:0;z-index:0;
  background-image:radial-gradient(circle,rgba(0,202,255,.07) 1px,transparent 1px);
  background-size:28px 28px;pointer-events:none;
}

.wrap{position:relative;z-index:1;max-width:820px;margin:0 auto;padding:2rem 1.5rem 5rem}

/* ── header ── */
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:2.5rem}
.logo{display:flex;align-items:center;gap:.8rem}
.logo-ring{
  width:42px;height:42px;border-radius:50%;
  border:2px solid var(--alexa);display:grid;place-items:center;
  font-size:1.3rem;position:relative;
  box-shadow:0 0 16px rgba(0,202,255,.3),inset 0 0 12px rgba(0,202,255,.1);
}
.logo-ring::after{
  content:'';position:absolute;inset:-5px;border-radius:50%;
  border:1px solid rgba(0,202,255,.2);
}
.logo h1{font-family:'Righteous',sans-serif;font-size:1.5rem;letter-spacing:.06em}
.logo h1 span{color:var(--alexa)}
.logo sub{font-size:.6rem;color:var(--muted);display:block;letter-spacing:.1em;text-transform:uppercase;margin-top:1px}

.pill{
  display:flex;align-items:center;gap:.4rem;
  background:var(--s1);border:1px solid var(--border);
  padding:.3rem .7rem;border-radius:999px;font-size:.65rem;
  color:var(--muted);letter-spacing:.08em;text-transform:uppercase;
}
.dot{
  width:7px;height:7px;border-radius:50%;background:var(--green);
  box-shadow:0 0 6px var(--green);animation:pulse 2s infinite;
}
@keyframes pulse{0%,100%{opacity:1}50%{opacity:.3}}

/* ── hero ── */
.hero{
  background:var(--s1);border:1px solid var(--border);border-radius:16px;
  padding:2.5rem 2rem;margin-bottom:1rem;
  display:grid;grid-template-columns:1fr auto;gap:2rem;align-items:center;
  position:relative;overflow:hidden;
}
.hero::before{
  content:'';position:absolute;top:-60px;right:-60px;
  width:220px;height:220px;border-radius:50%;
  background:radial-gradient(circle,rgba(0,202,255,.1),transparent 70%);
  pointer-events:none;
}

.lux-num{
  font-family:'Righteous',sans-serif;
  font-size:clamp(3.5rem,10vw,6rem);
  color:var(--alexa);line-height:1;letter-spacing:-.02em;
  text-shadow:0 0 40px rgba(0,202,255,.35);
  transition:all .5s ease;
}
.lux-num sup{font-size:.28em;color:var(--muted);vertical-align:super;font-family:'IBM Plex Mono',monospace;font-weight:300}
.lux-desc{font-size:.65rem;color:var(--muted);letter-spacing:.12em;text-transform:uppercase;margin-bottom:.4rem}
.cat{
  display:inline-block;margin-top:.6rem;
  padding:.25rem .75rem;border-radius:6px;
  border:1px solid rgba(0,202,255,.35);
  background:rgba(0,202,255,.08);
  color:var(--alexa);font-size:.68rem;letter-spacing:.09em;text-transform:uppercase;
}

/* Alexa ring graphic */
.alexa-ring{
  width:100px;height:100px;border-radius:50%;
  border:3px solid var(--alexa);
  display:grid;place-items:center;
  box-shadow:0 0 0 8px rgba(0,202,255,.06),0 0 30px rgba(0,202,255,.2);
  position:relative;flex-shrink:0;
}
.alexa-ring::before{
  content:'';position:absolute;inset:8px;border-radius:50%;
  border:1px solid rgba(0,202,255,.3);
  animation:spin 8s linear infinite;
  border-top-color:var(--alexa);
}
@keyframes spin{to{transform:rotate(360deg)}}
.alexa-ring-inner{font-size:2.2rem;z-index:1}
.alexa-label{text-align:center;font-size:.6rem;color:var(--muted);margin-top:.5rem;letter-spacing:.08em;text-transform:uppercase}

/* ── stats ── */
.stats{
  display:grid;grid-template-columns:repeat(auto-fit,minmax(130px,1fr));
  gap:1px;background:var(--border);border:1px solid var(--border);
  border-radius:12px;overflow:hidden;margin-bottom:1rem;
}
.stat{background:var(--s1);padding:1rem 1.2rem}
.stat .sl{font-size:.6rem;color:var(--muted);letter-spacing:.1em;text-transform:uppercase}
.stat .sv{font-family:'Righteous',sans-serif;font-size:1.5rem;color:var(--text);line-height:1.1;margin-top:.25rem}
.stat .ss{font-size:.6rem;color:var(--muted);margin-top:.15rem}

/* ── chart ── */
.card{
  background:var(--s1);border:1px solid var(--border);
  border-radius:16px;padding:1.5rem;margin-bottom:1rem;
}
.card-hdr{display:flex;align-items:center;justify-content:space-between;margin-bottom:1.2rem}
.card-title{font-family:'Righteous',sans-serif;font-size:1rem;letter-spacing:.04em}
.card-sub{font-size:.6rem;color:var(--muted);letter-spacing:.07em;margin-top:2px}
.btns{display:flex;gap:.4rem}
.btn{
  padding:.28rem .65rem;border:1px solid var(--border);border-radius:6px;
  background:transparent;color:var(--muted);cursor:pointer;
  font-family:'IBM Plex Mono',monospace;font-size:.65rem;letter-spacing:.06em;
  transition:all .15s;
}
.btn:hover,.btn.on{background:var(--alexa);border-color:var(--alexa);color:#000}
.btn-r{border-color:var(--red);color:var(--red)}
.btn-r:hover{background:var(--red);color:#fff;border-color:var(--red)}
canvas{width:100%!important;height:200px!important}

/* ── alexa tips ── */
.tips{display:grid;grid-template-columns:repeat(auto-fill,minmax(220px,1fr));gap:.75rem}
.tip{
  background:var(--s2);border:1px solid var(--border);border-radius:10px;
  padding:.9rem 1rem;display:flex;gap:.7rem;align-items:flex-start;
}
.tip-icon{font-size:1.1rem;flex-shrink:0;margin-top:.1rem}
.tip-cmd{color:var(--alexa);font-size:.78rem;font-style:italic}
.tip-desc{color:var(--muted);font-size:.68rem;margin-top:.2rem}

/* ── api ── */
.ep{
  display:flex;align-items:center;gap:.6rem;padding:.6rem 0;
  border-bottom:1px solid var(--border);
}
.ep:last-child{border:none}
.mth{font-size:.6rem;padding:.15rem .4rem;border-radius:4px;letter-spacing:.06em;flex-shrink:0}
.g{background:rgba(63,185,80,.1);color:var(--green);border:1px solid rgba(63,185,80,.3)}
.d{background:rgba(248,81,73,.1);color:var(--red);border:1px solid rgba(248,81,73,.25)}
.ep-p{color:var(--alexa);font-size:.78rem;flex:1}
.ep-d{color:var(--muted);font-size:.68rem}

footer{text-align:center;color:var(--border);font-size:.6rem;letter-spacing:.1em;text-transform:uppercase;margin-top:3rem}

@media(max-width:540px){
  .hero{grid-template-columns:1fr}
  .alexa-ring,.alexa-label{display:none}
}
</style>
</head>
<body>
<div class="wrap">

<header>
  <div class="logo">
    <div class="logo-ring">☀</div>
    <div>
      <h1>Lux<span>Node</span></h1>
      <sub id="d-ip">connecting…</sub>
    </div>
  </div>
  <div class="pill"><div class="dot" id="d-dot"></div><span id="d-st">live</span></div>
</header>

<!-- Hero -->
<div class="hero">
  <div>
    <div class="lux-desc">Ambient Light Level</div>
    <div class="lux-num" id="d-lux">—<sup>lx</sup></div>
    <div class="cat" id="d-cat">—</div>
  </div>
  <div>
    <div class="alexa-ring"><div class="alexa-ring-inner">☁</div></div>
    <div class="alexa-label" id="d-sinric">Sinric Pro</div>
  </div>
</div>

<!-- Stats -->
<div class="stats">
  <div class="stat"><div class="sl">Uptime</div><div class="sv" id="d-up">—</div><div class="ss">hh:mm:ss</div></div>
  <div class="stat"><div class="sl">Samples</div><div class="sv" id="d-samp">—</div><div class="ss">stored</div></div>
  <div class="stat"><div class="sl">Min</div><div class="sv" id="d-min">—</div><div class="ss">lux (history)</div></div>
  <div class="stat"><div class="sl">Max</div><div class="sv" id="d-max">—</div><div class="ss">lux (history)</div></div>
  <div class="stat"><div class="sl">Average</div><div class="sv" id="d-avg">—</div><div class="ss">lux (history)</div></div>
  <div class="stat"><div class="sl">WiFi</div><div class="sv" id="d-rssi">—</div><div class="ss">dBm</div></div>
</div>

<!-- Chart -->
<div class="card">
  <div class="card-hdr">
    <div><div class="card-title">Light History</div><div class="card-sub">5-minute averages · up to 12 h</div></div>
    <div class="btns">
      <button class="btn on" onclick="setScale('linear',this)">Linear</button>
      <button class="btn"    onclick="setScale('logarithmic',this)">Log</button>
      <button class="btn btn-r" onclick="clearHist()">Clear</button>
    </div>
  </div>
  <canvas id="chart"></canvas>
</div>

<!-- Sinric / Alexa tips -->
<div class="card">
  <div class="card-hdr"><div><div class="card-title">Alexa · Sinric Pro</div><div class="card-sub">Via Sinric Pro skill — proper illuminance sensor</div></div></div>
  <div class="tips">
    <div class="tip"><div class="tip-icon">☁</div><div><div class="tip-cmd">Sinric Pro cloud</div><div class="tip-desc">Device connects outbound to sinric.pro — no port forwarding needed</div></div></div>
    <div class="tip"><div class="tip-icon">💡</div><div><div class="tip-cmd">"Alexa, what's the brightness of Light Sensor?"</div><div class="tip-desc">Returns current lux as a percentage — always live</div></div></div>
    <div class="tip"><div class="tip-icon">⚡</div><div><div class="tip-cmd">Routines → Smart Home → Brightness</div><div class="tip-desc">Trigger lights on/off when lux crosses a threshold</div></div></div>
    <div class="tip"><div class="tip-icon">↕</div><div><div class="tip-cmd">Use hysteresis in Routines</div><div class="tip-desc">Turn on at &lt;10%, turn off at &gt;30% to avoid flickering</div></div></div>
  </div>
</div>

<!-- REST API -->
<div class="card">
  <div class="card-hdr"><div><div class="card-title">REST API</div><div class="card-sub">Access from any device on the same network</div></div></div>
  <div class="ep"><span class="mth g">GET</span><span class="ep-p">/api/current</span><span class="ep-d">Live lux reading + metadata</span></div>
  <div class="ep"><span class="mth g">GET</span><span class="ep-p">/api/history</span><span class="ep-d">5-min average history (JSON array)</span></div>
  <div class="ep"><span class="mth d">DEL</span><span class="ep-p">/api/history/clear</span><span class="ep-d">Erase all stored history</span></div>
</div>

<footer>LuxNode · ESP8266 + BH1750 · Sinric Pro Edition</footer>
</div>

<script src="https://cdnjs.cloudflare.com/ajax/libs/Chart.js/4.4.1/chart.umd.min.js"></script>
<script>
const chart = new Chart(document.getElementById('chart').getContext('2d'),{
  type:'line',
  data:{labels:[],datasets:[{
    label:'Lux',data:[],
    borderColor:'#00caff',backgroundColor:'rgba(0,202,255,.06)',
    borderWidth:2,pointRadius:2,pointHoverRadius:5,tension:.4,fill:true
  }]},
  options:{
    responsive:true,maintainAspectRatio:false,animation:{duration:300},
    scales:{
      x:{grid:{color:'#30363d'},ticks:{color:'#6e7681',font:{family:'IBM Plex Mono',size:10},maxTicksLimit:7}},
      y:{type:'linear',grid:{color:'#30363d'},
         ticks:{color:'#6e7681',font:{family:'IBM Plex Mono',size:10}},
         title:{display:true,text:'lux',color:'#6e7681',font:{family:'IBM Plex Mono',size:10}}}
    },
    plugins:{
      legend:{display:false},
      tooltip:{
        backgroundColor:'#161b22',borderColor:'#30363d',borderWidth:1,
        titleColor:'#00caff',bodyColor:'#e6edf3',
        titleFont:{family:'Righteous',size:13},bodyFont:{family:'IBM Plex Mono',size:11},
        callbacks:{label:c=>` ${c.parsed.y.toFixed(1)} lx`}
      }
    }
  }
});

function setScale(t,btn){
  chart.options.scales.y.type=t;chart.update();
  document.querySelectorAll('.btns .btn:not(.btn-r)').forEach(b=>b.classList.remove('on'));
  btn.classList.add('on');
}

function fmt(s){
  const h=Math.floor(s/3600),m=Math.floor((s%3600)/60),ss=s%60;
  return`${String(h).padStart(2,'0')}:${String(m).padStart(2,'0')}:${String(ss).padStart(2,'0')}`;
}
function fmtTs(s){return`${Math.floor(s/3600)}:${String(Math.floor((s%3600)/60)).padStart(2,'0')}`}

async function poll(){
  try{
    const d=await(await fetch('/api/current')).json();
    document.getElementById('d-lux').innerHTML=`${parseFloat(d.lux).toFixed(1)}<sup>lx</sup>`;
    document.getElementById('d-cat').textContent=d.category;
    document.getElementById('d-up').textContent=fmt(d.uptime);
    document.getElementById('d-samp').textContent=d.samples;
    document.getElementById('d-rssi').textContent=d.rssi;
    document.getElementById('d-ip').textContent=d.ip;
    document.getElementById('d-dot').style.background='#3fb950';
    document.getElementById('d-st').textContent='live';
  }catch{
    document.getElementById('d-dot').style.background='#f85149';
    document.getElementById('d-st').textContent='offline';
  }
}

async function pollHistory(){
  try{
    const d=await(await fetch('/api/history')).json();
    const a=d.history;if(!a||!a.length)return;
    chart.data.labels=a.map(e=>fmtTs(e.ts));
    chart.data.datasets[0].data=a.map(e=>e.lux);
    chart.update();
    const v=a.map(e=>e.lux);
    document.getElementById('d-min').textContent=Math.min(...v).toFixed(1);
    document.getElementById('d-max').textContent=Math.max(...v).toFixed(1);
    document.getElementById('d-avg').textContent=(v.reduce((a,b)=>a+b,0)/v.length).toFixed(1);
  }catch{}
}

async function clearHist(){
  if(!confirm('Clear all history?'))return;
  await fetch('/api/history/clear',{method:'DELETE'});
  chart.data.labels=[];chart.data.datasets[0].data=[];chart.update();
}

poll();pollHistory();
setInterval(poll,5000);
setInterval(pollHistory,30000);
</script>
</body>
</html>
)rawhtml";
