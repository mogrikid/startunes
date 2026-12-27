#pragma once
const char PAGE_MAIN[] PROGMEM = R"HTML(<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><title>StarTunes</title><link rel="icon" type="image/png" href="/favicon.png">
<style>
:root{color-scheme:light dark;--bg:light-dark(#fff,#151412);--ink:light-dark(#1b1813,#f6f1e6);--mut:light-dark(#6a645a,#aca598);--soft:light-dark(#f5f3ee,#211f1b);--line:light-dark(#e4e0d7,#37332c);--sun:light-dark(#ffc933,#3a2d08);--sunink:light-dark(#1b1813,#ffe9ae);--sunmut:light-dark(#5a4300,#d9be78);--star:#ffc107;--bad:light-dark(#b3261e,#ffaba2);--shade:light-dark(#0002,#0008)}
*{box-sizing:border-box;min-width:0}html{-webkit-text-size-adjust:100%}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.5 ui-rounded,"SF Pro Rounded",system-ui,"Segoe UI",Roboto,sans-serif;overflow-x:clip;padding-bottom:120px}
[hidden]{display:none!important}h1,h2,h3,p{margin:0}h2{font-size:24px;line-height:1.2;letter-spacing:-.01em}
button,input,select{font:inherit;color:inherit}
button{cursor:pointer;min-height:44px;padding:0 18px;border:0;border-radius:22px;background:var(--soft);font-weight:600;white-space:nowrap;transition:background .15s,transform .1s}
button:hover{background:var(--line)}button:active{transform:scale(.97)}button:disabled{opacity:.4;cursor:default;transform:none}
button.go{background:var(--ink);color:var(--bg)}button.go:hover{opacity:.88}button.bad{color:var(--bad)}button.ic{width:44px;padding:0;display:inline-grid;place-items:center;flex:none}
:focus-visible{outline:3px solid light-dark(#1b1813,#ffc107);outline-offset:2px}
svg.i{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.w{max-width:1080px;margin:auto;padding-inline:max(20px,env(safe-area-inset-left))}
.mut{color:var(--mut)}.row{display:flex;gap:10px;flex-wrap:wrap;align-items:center}
/* Kopf */
.hero{background:var(--sun);color:var(--sunink)}
.top{display:flex;align-items:center;gap:10px;padding-block:14px}.top b{font-size:19px;letter-spacing:-.01em}.top svg.s{width:26px;fill:var(--ink)}
@media(prefers-color-scheme:dark){.top svg.s{fill:var(--star)}}
.top .pill{margin-left:auto;font-size:14px;font-weight:600;display:flex;gap:8px;align-items:center}.pill::before{content:"";width:9px;height:9px;border-radius:9px;background:#1f8f4e}.pill.off::before{background:#c4342a}
.hero button.ic{background:light-dark(#fff6,#fff1)}
.now{display:grid;grid-template-columns:minmax(0,300px) minmax(0,1fr);gap:clamp(20px,5vw,64px);align-items:end}
.now>svg{width:100%;display:block;margin-bottom:-1px}
.say{padding-block:20px 40px;align-self:center}.say p{color:var(--sunmut);font-weight:600}
.say h1{font-size:clamp(28px,5vw,46px);line-height:1.08;letter-spacing:-.025em;margin:6px 0 8px;overflow-wrap:anywhere;text-wrap:balance;display:-webkit-box;-webkit-line-clamp:3;-webkit-box-orient:vertical;overflow:hidden}
#sub{overflow-wrap:anywhere;font-weight:500}#prob{color:var(--bad);font-weight:600;margin-top:8px}
.vol{display:flex;gap:12px;align-items:center;margin-top:24px;max-width:400px}.vol output{width:1.6em;text-align:right;font-weight:700;font-variant-numeric:tabular-nums}
input[type=range]{flex:1;appearance:none;-webkit-appearance:none;height:44px;background:none;margin:0;cursor:pointer;--p:0%}
input[type=range]::-webkit-slider-runnable-track{height:8px;border-radius:8px;background:linear-gradient(90deg,var(--sunink) var(--p),light-dark(#0002,#fff2) var(--p))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:26px;height:26px;margin-top:-9px;border-radius:50%;background:#fff;border:0;box-shadow:0 1px 5px #0005}
input[type=range]::-moz-range-track{height:8px;border-radius:8px;background:light-dark(#0002,#fff2)}input[type=range]::-moz-range-progress{height:8px;border-radius:8px;background:var(--sunink)}input[type=range]::-moz-range-thumb{width:26px;height:26px;border:0;border-radius:50%;background:#fff;box-shadow:0 1px 5px #0005}
#box .fig,#box .note,#box .lid{opacity:0;transition:opacity .25s,transform .35s}#box .fig{transform:translateY(-26px)}#box.on .fig{opacity:1;transform:none}
#box.off .lid{opacity:1}#box.off .eye{opacity:0}
@media(prefers-reduced-motion:no-preference){#box.play .note{animation:up 2.6s infinite}#box.play .n2{animation-delay:1.3s}#box.play .mouth{animation:hum .7s infinite alternate}#box .eyes{animation:blink 6s infinite;transform-origin:0 150px}@keyframes up{0%{opacity:0;transform:translateY(18px)}30%,60%{opacity:1}100%{opacity:0;transform:translateY(-22px)}}@keyframes hum{to{transform:translateY(3px)}}@keyframes blink{0%,96%,100%{transform:none}98%{transform:scaleY(.1)}}}
/* Ablage */
.drop{border:2px dashed var(--line);border-radius:24px;padding:26px;display:flex;gap:20px;align-items:center;flex-wrap:wrap;transition:.15s}
.drop>div:first-of-type{flex:1 1 260px}.drop>svg{width:52px;height:52px;flex:none;padding:13px;border-radius:50%;background:var(--star);color:#1b1813}
.drag .drop,.drag .drop:hover{border-color:var(--star);background:light-dark(#fff7dc,#2b230d)}.drag .drop.no{border-color:var(--line);background:none}
.touch{display:none}@media(hover:none) and (pointer:coarse){.touch{display:inline}.fine{display:none}}
.seg{border:0;margin:0 0 8px;padding:0;display:flex;background:var(--soft);border-radius:22px;padding:4px}.seg legend{font-weight:700;padding:0 0 8px;font-size:18px}.seg label{flex:1;margin:0;position:relative;text-align:center}.seg input{position:absolute;inset:0;opacity:0;width:100%;height:100%;margin:0;cursor:pointer}.seg span{display:grid;place-items:center;min-height:40px;border-radius:20px;color:var(--mut)}.seg :checked+span{background:var(--bg);color:var(--ink);box-shadow:0 1px 4px var(--shade)}.seg :focus-visible+span{outline:3px solid light-dark(#1b1813,#ffc107)}h3.gap{margin-top:28px}.body:has(+footer[hidden]){padding-bottom:26px}#what{max-width:400px;margin:28px 0 0}.drop{margin-top:20px}#radio{display:grid;grid-template-columns:repeat(auto-fill,minmax(min(168px,44%),1fr));gap:26px 18px;margin-top:18px}.lead{margin-top:20px;max-width:56ch}.art svg.r{inset:auto 12px 12px auto;width:38px;height:38px;opacity:.75}
/* Bibliothek */
.head{display:flex;gap:14px;align-items:center;justify-content:space-between;margin:40px 0 18px;flex-wrap:wrap}
.f{height:44px;padding:0 16px;border:1px solid var(--line);border-radius:14px;background:var(--bg);width:100%}select.f{padding-right:8px}#find{max-width:260px;border-radius:22px;background:var(--soft);border-color:transparent}
#lib{display:grid;grid-template-columns:repeat(auto-fill,minmax(min(168px,44%),1fr));gap:26px 18px}
.card{position:relative;display:flex;flex-direction:column}.card>.open{all:unset;cursor:pointer;display:block;border-radius:20px}.card>.open:focus-visible{outline:3px solid light-dark(#1b1813,#ffc107);outline-offset:3px}
.art{aspect-ratio:1;border-radius:20px;overflow:hidden;position:relative;color:#1b1813;transition:transform .2s;display:block}.art svg{position:absolute;inset:0;width:100%;height:100%}.art b{position:absolute;left:14px;bottom:4px;font-size:54px;line-height:1.1;letter-spacing:-.04em}
.open:hover .art{transform:translateY(-3px)}.card h3{font-size:16px;line-height:1.3;margin-top:10px;overflow-wrap:anywhere;display:-webkit-box;-webkit-line-clamp:2;-webkit-box-orient:vertical;overflow:hidden}.card small{font-size:14px;color:var(--mut);display:block}
.tag{position:absolute;top:10px;right:10px;background:#fff;color:#1b1813;font-size:13px;font-weight:700;border-radius:14px;padding:3px 10px;z-index:1}
.card>button:not(.open){margin-top:10px}
.over .art{outline:4px solid var(--star);outline-offset:3px}.over .art::after{content:"Hier hinzufügen";position:absolute;inset:0;display:grid;place-items:center;background:#1b1813c9;color:#fff;font-weight:700;text-align:center;padding:10px}
.none{padding:40px 0;max-width:46ch}
/* Fenster */
dialog{border:0;border-radius:26px;padding:0;width:min(560px,calc(100vw - 24px));max-height:min(86dvh,760px);background:var(--bg);color:var(--ink);box-shadow:0 20px 70px #0006;overflow:hidden}dialog[open]{display:flex;flex-direction:column}
dialog::backdrop{background:#1b1813a6}dialog header{display:flex;gap:14px;align-items:center;padding:20px 20px 14px 24px}dialog header>div{flex:1}dialog h2{overflow-wrap:anywhere;font-size:22px}
.body{overflow-y:auto;padding:0 24px 8px;overscroll-behavior:contain}dialog footer{padding:16px 24px 20px;display:flex;gap:10px;justify-content:flex-end;flex-wrap:wrap}
dialog ol{list-style:none;margin:0;padding:0}dialog li{display:flex;gap:12px;align-items:center;border-top:1px solid var(--line);padding:6px 0;min-height:56px}li>span:first-child{width:1.6em;color:var(--mut);font-variant-numeric:tabular-nums;flex:none}li>div{flex:1;overflow-wrap:anywhere;line-height:1.35}li button.ic{background:none;color:var(--mut)}
.grp{border-top:1px solid var(--line);padding:16px 0}.grp p{font-size:14px;margin-top:6px}label{display:block;font-weight:600;margin:14px 0 6px}.grp label{margin-top:0}
.info{background:var(--soft);border-radius:16px;padding:12px 16px;margin:12px 0;font-size:15px}.info button:not(.go){background:var(--bg)}
progress{appearance:none;-webkit-appearance:none;width:100%;height:8px;border:0;border-radius:8px;overflow:hidden;background:#8884}progress::-webkit-progress-bar{background:#8884}progress::-webkit-progress-value{background:var(--star);border-radius:8px;transition:width .2s}progress::-moz-progress-bar{background:var(--star)}
#dock,#toast{position:fixed;left:50%;translate:-50% 0;bottom:max(16px,env(safe-area-inset-bottom));z-index:5;background:#1b1813;color:#fff;border-radius:22px;box-shadow:0 8px 34px #0006;width:min(560px,calc(100vw - 24px))}
#dock{padding:16px 18px}#dock .row{flex-wrap:nowrap;margin-bottom:12px}#dock .row>div{flex:1}#dock button{background:#ffffff24;color:#fff}#dock b,#dock small{display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}#dock small{color:#d2ccbf;font-size:14px}
#toast{width:max-content;max-width:calc(100vw - 24px);padding:13px 20px;font-weight:600;border:0;margin:0;inset-block-start:auto;inset-inline-end:auto}#toast.bad{background:#a3241c}#dock:not([hidden])~#toast{bottom:132px}input[type=file]::file-selector-button{font:inherit;font-weight:600;min-height:44px;padding:0 18px;border:0;border-radius:22px;background:var(--soft);color:var(--ink);margin-right:12px;cursor:pointer}
@media(max-width:620px){.now{grid-template-columns:minmax(0,1fr);gap:0}.now>svg{width:190px;margin:auto auto -1px;order:2}.say{padding:10px 0 18px}.vol{margin-top:14px}.drop{padding:20px;gap:16px}.drop>svg{display:none}.drop .row{width:100%}.drop button{flex:1 0 auto}#find{max-width:none}dialog footer button{flex:1 0 auto}}
@media(max-width:340px){.top .pill{font-size:0}#ds,.vol output{display:none}}
</style>
<svg hidden><symbol id="st" viewBox="0 0 24 24"><path d="M12 2.6l2.8 5.9 6.4.8-4.7 4.5 1.2 6.4L12 17.1l-5.7 3.1 1.2-6.4L2.8 9.3l6.4-.8z" stroke-linejoin="round"/></symbol></svg>
<div class="hero"><div class="w"><div class="top"><svg class="s" viewBox="0 0 24 24" aria-hidden="true"><use href="#st"/></svg><b>StarTunes</b><span class="pill off" id="pill" role="status">Verbinde …</span><button class="ic" id="gear" aria-label="Einstellungen" data-ena="aria-label|Settings"><svg class="i" viewBox="0 0 24 24"><path d="M4 7h9M19 7h1M4 17h1M11 17h9"/><circle cx="16" cy="7" r="3"/><circle cx="8" cy="17" r="3"/></svg></button></div>
<div class="now"><svg id="box" viewBox="0 0 300 268" role="img" aria-label="Deine Box" data-ena="aria-label|Your box">
<g class="fig"><path d="M126 62c0-14 10-20 24-20s24 6 24 20z" fill="#3f7fb5"/><path d="M150 42c14 0 24 6 24 20h-14c0-9-3-16-10-20z" fill="#2f6594"/><circle cx="150" cy="28" r="17" fill="#f3c79c"/><path d="M133 27a17 17 0 0134 0c-10-1-24-3-34 0z" fill="#6b3f24"/><circle cx="144" cy="31" r="1.9"/><circle cx="156" cy="31" r="1.9"/></g>
<path d="M62 60h176l24 22H38z" fill="#fbf0d6"/><ellipse cx="150" cy="68" rx="58" ry="8" fill="#c65a33"/><path d="M52 78h196a22 22 0 0122 22v168H30V100a22 22 0 0122-22z" fill="#efdfba"/><path d="M244 78h4a22 22 0 0122 22v168h-26z" fill="#e0cda3"/><path d="M30 254h240v14H30z" fill="#c65a33"/>
<circle cx="104" cy="142" r="30" fill="#c65a33"/><circle cx="196" cy="142" r="30" fill="#c65a33"/><g class="eyes" fill="#f3b61f"><g class="eye"><circle cx="104" cy="142" r="21"/><circle cx="196" cy="142" r="21"/><g fill="#ffd75e"><circle cx="98" cy="135" r="6"/><circle cx="190" cy="135" r="6"/></g></g></g><path class="lid" d="M90 143q14 12 28 0M182 143q14 12 28 0" fill="none" stroke="#fbe3b0" stroke-width="5" stroke-linecap="round"/>
<g class="mouth" fill="#7a5a3a"><circle cx="112" cy="198" r="4.5"/><circle cx="122" cy="212" r="4.5"/><circle cx="135" cy="221" r="4.5"/><circle cx="150" cy="224" r="4.5"/><circle cx="165" cy="221" r="4.5"/><circle cx="178" cy="212" r="4.5"/><circle cx="188" cy="198" r="4.5"/><circle cx="130" cy="201" r="4"/><circle cx="143" cy="207" r="4"/><circle cx="157" cy="207" r="4"/><circle cx="170" cy="201" r="4"/></g>
<g fill="none" stroke="#c65a33" stroke-width="5" stroke-linecap="round" stroke-linejoin="round"><path class="note" d="M218 46V22l18-5v23"/><path class="note n2" d="M76 44V20"/></g><g fill="#c65a33"><g class="note"><circle cx="212" cy="46" r="7"/><circle cx="230" cy="40" r="7"/></g><circle class="note n2" cx="70" cy="44" r="7"/></g></svg>
<div class="say" aria-live="polite"><p id="kind" data-en="One moment">Einen Moment</p><h1 id="title" data-en="Looking for your box">Suche deine Box</h1><div id="sub"></div><div id="prob"></div>
<div class="vol"><button class="ic" id="vd" aria-label="Leiser" data-ena="aria-label|Quieter"><svg class="i" viewBox="0 0 24 24"><path d="M4 10v4h4l5 4V6L8 10zM17 12h4"/></svg></button><input id="vol" type="range" min="0" max="10" value="0" aria-label="Lautstärke" data-ena="aria-label|Volume" disabled><button class="ic" id="vu" aria-label="Lauter" data-ena="aria-label|Louder"><svg class="i" viewBox="0 0 24 24"><path d="M4 10v4h4l5 4V6L8 10zM17 12h5M19.500 9.500v5"/></svg></button><output id="vn" for="vol">–</output></div></div></div></div></div>
<main class="w">
<fieldset class="seg" id="what" aria-label="Was soll der Chip spielen?" data-ena="aria-label|What should the chip play?"><label><input type="radio" name="what" value="songs" checked><span data-en="Songs">Lieder</span></label><label><input type="radio" name="what" value="radio"><span data-en="Radio stations">Radiosender</span></label></fieldset>
<div id="pradio" hidden><p class="mut lead" data-en="Put a chip on the box and choose a station. It plays live over Wi-Fi for as long as the chip is on top.">Leg einen Chip auf die Box und wähle einen Sender. Er läuft live über dein WLAN, solange der Chip aufliegt.</p><div id="radio"></div></div>
<div id="psongs"><section class="drop" id="drop"><svg class="i" viewBox="0 0 24 24" aria-hidden="true"><path d="M12 16V5M7 10l5-5 5 5M5 19h14"/></svg><div><h2><span class="fine" data-en="Drop songs here">Lieder hierher ziehen</span><span class="touch" data-en="Add songs">Lieder hinzufügen</span></h2><p class="mut" data-en="Single MP3s or whole folders, as many as you like.">Einzelne MP3s oder ganze Ordner, auch mehrere auf einmal.</p></div><div class="row"><button class="go" id="pick" data-en="Choose songs">Lieder wählen</button><button id="pickdir" data-en="Choose folder">Ordner wählen</button></div></section>
<input id="files" type="file" accept=".mp3,audio/mpeg" multiple hidden><input id="dirs" type="file" webkitdirectory multiple hidden>
<div class="head"><h2 data-en="On the box">Auf der Box</h2><input id="find" class="f" type="search" placeholder="Suchen" aria-label="Ordner und Lieder suchen" data-ena="placeholder|Search;aria-label|Search folders and songs" hidden></div><div id="lib"></div><p id="none" class="none mut">Lade …</p></div></main>
<dialog id="dlg" aria-labelledby="dt"><header><div><h2 id="dt"></h2><div class="mut" id="ds"></div></div><button class="ic" data-x aria-label="Schließen" data-ena="aria-label|Close"><svg class="i" viewBox="0 0 24 24"><path d="M6 6l12 12M18 6L6 18"/></svg></button></header><div class="body" id="db"></div><footer id="df"></footer></dialog>
<dialog id="ask" aria-labelledby="at"><header><h2 id="at"></h2></header><div class="body mut" id="ab"></div><footer><button id="an">Abbrechen</button><button id="ay" class="go"></button></footer></dialog>
<dialog id="set" aria-labelledby="se"><header><div><h2 id="se" data-en="Settings">Einstellungen</h2><div class="mut" id="ver"></div></div><button class="ic" data-x aria-label="Schließen" data-ena="aria-label|Close"><svg class="i" viewBox="0 0 24 24"><path d="M6 6l12 12M18 6L6 18"/></svg></button></header><div class="body"><fieldset class="seg"><legend data-en="Language">Sprache</legend><label><input type="radio" name="lang" value="de"><span lang="de">Deutsch</span></label><label><input type="radio" name="lang" value="en"><span lang="en">English</span></label></fieldset><p class="mut" data-en="Applies to this page and the display on the box.">Gilt für diese Seite und das Display der Box.</p><h3 class="gap" data-en="Update software">Software aktualisieren</h3><p class="mut" data-en="Keep the box switched on. If something goes wrong, it keeps the old software.">Lass die Box dabei eingeschaltet. Klappt etwas nicht, bleibt die alte Software erhalten.</p>
<label for="fw" data-en="Firmware file (.bin)">Programmdatei (.bin)</label><input id="fw" type="file" accept=".bin"><label for="pw" data-en="Update password">Update-Passwort</label><input id="pw" class="f" type="password" inputmode="numeric" autocomplete="off"><div class="info" id="fwmsg" role="status" hidden></div><progress id="fwbar" max="1" value="0" hidden></progress></div><footer><button class="go" id="fwgo" data-en="Start update">Update starten</button></footer></dialog>
<div id="dock" hidden><div class="row"><div role="status"><b id="d1"></b><small id="d2"></small></div><button id="dx">Abbrechen</button></div><progress id="bar" max="1" value="0"></progress></div>
<div id="toast" popover="manual" role="status"></div>
<script>
const $=i=>document.getElementById(i),H={'X-StarTunes':'1'};
let lang;try{lang=localStorage.lang}catch{}lang=lang||((navigator.language||'').startsWith('de')?'de':'en');const L=(d,e)=>lang=='en'?e:d;
let lib={folders:[],chips:{},radio:[]},stat=null,chip='',busy=false,open=null,ready=false;
const el=(t,p={},...k)=>{const e=document.createElement(t);for(const n in p)n in e?e[n]=p[n]:e.setAttribute(n,p[n]);e.append(...k.filter(x=>x!=null&&x!==false));return e};
const icon=d=>{const t=document.createElement('template');t.innerHTML='<svg class="i" viewBox="0 0 24 24" aria-hidden="true"><path d="'+d+'"/></svg>';return t.content.firstChild};
const TRASH='M4 7h16M9 7V4h6v3M6 7l1 13h10l1-13M10 11v5M14 11v5';
const num=(n,a,b)=>n+' '+(n==1?a:b),songs=n=>num(n,L('Lied','song'),L('Lieder','songs'));
const mb=b=>b<1e6?Math.max(1,Math.round(b/1e3))+' KB':(b/1e6).toLocaleString(lang,{maximumFractionDigits:b<1e7?1:0})+' MB';
const nice=t=>t.replace(/\.mp3$/i,'').replace(/_/g,' ').trim();
const cmp=(a,b)=>a.localeCompare(b,'de',{numeric:true,sensitivity:'base'}),low=s=>s.normalize('NFC').toLowerCase();
const bytes=s=>new TextEncoder().encode(s).length;
function clean(s,max=100){s=s.normalize('NFC').replace(/[\/\\:*?"<>|\x00-\x1f]/g,'_').replace(/^[. ]+/,'');while(bytes(s)>max)s=[...s].slice(0,-1).join('');return s.replace(/[. ]+$/,'')}
const cleanFile=n=>clean(n.replace(/\.mp3$/i,''),92)+'.mp3';
const known=n=>lib.folders.find(f=>low(f.name)==low(n)),chipsOf=n=>Object.keys(lib.chips).filter(c=>lib.chips[c]==n);
const label=v=>v?.startsWith('radio:')?lib.radio?.find(r=>'radio:'+r.id==v)?.name||'Radio':v;
let tt;function toast(t,bad){const e=$('toast');e.textContent=t;e.className=bad?'bad':'';try{e.hidePopover()}catch{}e.showPopover();clearTimeout(tt);tt=setTimeout(()=>e.hidePopover(),bad?7000:3500)}
function ask(t,b,y){return new Promise(ok=>{$('at').textContent=t;$('ab').textContent=b;$('ay').textContent=y;$('an').textContent=L('Abbrechen','Cancel');const d=$('ask');d.returnValue='';$('an').onclick=()=>d.close();$('ay').onclick=()=>d.close('y');d.onclose=()=>ok(d.returnValue=='y');d.showModal()})}
async function post(u,b){let r;try{r=await fetch(u,{method:'POST',headers:H,body:new URLSearchParams(b)})}catch{throw Error(L('Die Box antwortet nicht. Ist sie an?','The box does not answer. Is it on?'))}if(!r.ok)throw Error(await r.text())}
async function act(f,done){if(busy)return toast(L('Warte kurz, bis alles übertragen ist.','Please wait until everything is transferred.'),1);try{await f();await load();done&&toast(done)}catch(e){toast(e.message,1)}}
/* Bibliothek */
const COL=['#ffcf4d','#f59a76','#8fc7e8','#a9d49a','#e7a6c4','#c3b2ec','#7fd0c0'];
const ART=['<circle cx="78" cy="26" r="40" fill="#fff" opacity=".4"/><circle cx="78" cy="26" r="22" fill="#fff" opacity=".5"/>','<path d="M0 62Q25 38 52 58T100 48V100H0z" fill="#fff" opacity=".42"/><circle cx="74" cy="24" r="11" fill="#fff" opacity=".7"/>','<path d="M66 8l9 19 21 3-15 15 4 21-19-10-19 10 4-21-15-15 21-3z" fill="#fff" opacity=".55"/>','<path d="M100 0v70A70 70 0 0130 0z" fill="#fff" opacity=".35"/><path d="M100 0v38A38 38 0 0162 0z" fill="#fff" opacity=".45"/>'];
function art(n){let h=7;for(const c of low(n))h=(h*31+c.codePointAt(0))>>>0;const a=el('span',{className:'art'});a.style.background=COL[h%COL.length];a.innerHTML='<svg viewBox="0 0 100 100" aria-hidden="true">'+ART[(h>>>4)%ART.length]+'</svg>';a.append(el('b',{textContent:([...n.trim()][0]||'?').toUpperCase(),'aria-hidden':'true'}));return a}
const assign=n=>act(()=>post('/api/assign',{uid:chip,folder:n}),L('Der Chip spielt jetzt „'+label(n)+'“.','The chip now plays “'+label(n)+'”.'));
/* Chips eines Ordners oder Senders zuordnen und loesen */
function links(v,none,gone){const c=chipsOf(v),mine=chip&&lib.chips[chip]==v;return el('div',{className:'info row'},el('div',{textContent:c.length?L('Startet mit ','Starts with ')+num(c.length,L('Chip','chip'),L('Chips','chips'))+'.':none,style:'flex:1 1 200px'}),chip&&!mine&&el('button',{className:'go',textContent:L('Aktuellen Chip zuordnen','Assign current chip'),onclick:async()=>{const o=label(lib.chips[chip]);if(!o||await ask(L('Chip umhängen?','Move the chip?'),L('Der zuletzt aufgelegte Chip spielt bisher „'+o+'“.','The last chip on the box currently plays “'+o+'”.'),L('Umhängen','Move')))assign(v)}}),
...c.map((u,i)=>el('button',{textContent:c.length>1?L('Chip '+(i+1)+' lösen','Unlink chip '+(i+1))+(u==chip?L(' (aktuell)',' (current)'):''):L('Chip lösen','Unlink chip'),onclick:()=>act(()=>post('/api/assign',{uid:u,folder:''}),gone)})))}
function station(id){const r=lib.radio.find(x=>x.id==id);if(!r)return;open='radio:'+id;sheet(r.name,L('Radiosender','Radio station'),[links(open,L('Noch kein Chip. Leg einen auf die Box und ordne ihn hier zu.','No chip yet. Put one on the box and assign it here.'),L('Chip gelöst.','Chip unlinked.')),el('p',{className:'mut',textContent:L('Radio braucht WLAN und verbraucht mehr Akku als Lieder von der SD-Karte.','Radio needs Wi-Fi and uses more battery than songs from the SD card.')})],[])}
const WAVE='M12 13v8M8.500 9.500a5 5 0 017 0M5.600 6.600a9 9 0 0112.800 0M12 13h.01';
function stations(fresh){$('radio').replaceChildren(...(lib.radio||[]).map(r=>{const v='radio:'+r.id,c=chipsOf(v),a=art(r.name),w=icon(WAVE);w.classList.add('r');a.append(w);
return el('div',{className:'card'},stat?.chip&&lib.chips[stat.chip]==v&&el('span',{className:'tag',textContent:L('Liegt auf','On top')}),el('button',{className:'open',onclick:()=>station(r.id)},a,el('h3',{textContent:r.name}),el('small',{textContent:c.length?num(c.length,L('Chip','chip'),L('Chips','chips')):L('kein Chip','no chip')})),fresh&&el('button',{textContent:L('Chip zuordnen','Assign chip'),onclick:()=>assign(v)}))}))}
function tab(v){$('pradio').hidden=v!='radio';$('psongs').hidden=v=='radio';document.querySelector('[name=what][value='+v+']').checked=true}
document.querySelectorAll('[name=what]').forEach(r=>r.onchange=()=>tab(r.value));
function show(){const q=low($('find').value.trim()),fresh=chip&&!lib.chips[chip];$('find').hidden=lib.folders.length<9&&!q;
const l=[...lib.folders].sort((a,b)=>cmp(a.name,b.name)).filter(f=>!q||low(f.name).includes(q)||f.tracks.some(t=>low(t).includes(q)));
$('lib').replaceChildren(...l.map(f=>{const c=chipsOf(f.name),on=stat?.chip&&lib.chips[stat.chip]==f.name;
return el('div',{className:'card','data-f':f.name},on&&el('span',{className:'tag',textContent:L('Liegt auf','On top')}),el('button',{className:'open',onclick:()=>detail(f.name)},art(f.name),el('h3',{textContent:f.name}),el('small',{textContent:songs(f.tracks.length)+' · '+(c.length?num(c.length,L('Chip','chip'),L('Chips','chips')):L('kein Chip','no chip'))})),fresh&&el('button',{textContent:L('Chip zuordnen','Assign chip'),onclick:()=>assign(f.name)}))}));
$('none').hidden=!!l.length;$('none').textContent=!ready?L('Lade …','Loading …'):q?L('Nichts gefunden.','Nothing found.'):L('Noch keine Lieder. Zieh deine ersten MP3s auf diese Seite, danach legst du einen Chip auf die Box.','No songs yet. Drop your first MP3s on this page, then put a chip on the box.');
stations(fresh);if(open)open.startsWith('radio:')?station(open.slice(6)):known(open)?detail(open):$('dlg').close();now()}
async function load(){const r=await fetch('/api/library',{signal:AbortSignal.timeout(15000)});lib=await r.json();ready=true;show()}
function sheet(t,s,body,foot){$('dt').textContent=t;$('ds').textContent=s;const y=$('db').scrollTop;$('db').replaceChildren(...body.filter(Boolean));$('df').replaceChildren(...foot.filter(Boolean));$('df').hidden=!foot.length;$('db').scrollTop=y;if(!$('dlg').open)$('dlg').showModal()}
function detail(n){const f=known(n);if(!f)return;open=f.name;
sheet(f.name,songs(f.tracks.length),[
links(f.name,L('Noch kein Chip. Leg einen auf die Box und ordne ihn hier zu.','No chip yet. Put one on the box and assign it here.'),L('Chip gelöst. Die Lieder bleiben auf der Box.','Chip unlinked. The songs stay on the box.')),
el('ol',{},...f.tracks.map((t,i)=>el('li',{},el('span',{textContent:i+1}),el('div',{textContent:nice(t)}),el('button',{className:'ic','aria-label':L(nice(t)+' löschen','Delete '+nice(t)),title:L('Löschen','Delete'),onclick:async()=>{if(await ask(L('Lied löschen?','Delete song?'),L('„'+nice(t)+'“ wird von der SD-Karte gelöscht.','“'+nice(t)+'” will be deleted from the SD card.'),L('Löschen','Delete')))act(()=>post('/api/delete',{folder:f.name,track:t}),L('Lied gelöscht.','Song deleted.'))}},icon(TRASH)))))],
[el('button',{className:'bad',textContent:L('Ordner löschen','Delete folder'),onclick:async()=>{if(await ask(L('Ordner löschen?','Delete folder?'),L('„'+f.name+'“ und '+songs(f.tracks.length)+' werden von der SD-Karte gelöscht.','“'+f.name+'” and '+songs(f.tracks.length)+' will be deleted from the SD card.'),L('Löschen','Delete')))act(()=>post('/api/delete',{folder:f.name}),L('Ordner gelöscht.','Folder deleted.'))}}),el('button',{className:'go',textContent:L('Lieder hinzufügen','Add songs'),onclick:()=>choose('files',f.name)})])}
$('dlg').onclose=()=>{open=null};
/* Auswählen und Ziehen: alles wird zu {file, dir:[Pfad]} */
let into=null;function choose(i,n){into=n||null;$(i).value='';$(i).click()}
$('pick').onclick=()=>choose('files');$('pickdir').onclick=()=>choose('dirs');if(!('webkitdirectory'in $('dirs')))$('pickdir').hidden=true;
$('files').onchange=e=>review([...e.target.files].map(file=>({file,dir:[]})),into);
$('dirs').onchange=e=>review([...e.target.files].map(file=>({file,dir:file.webkitRelativePath.split('/').slice(0,-1)})),null);
async function walk(e,dir){if(e instanceof File)return[{file:e,dir}];if(e.isFile)return[{file:await new Promise((a,b)=>e.file(a,b)),dir}];
const r=e.createReader(),out=[];for(;;){const l=await new Promise((a,b)=>r.readEntries(a,b));if(!l.length)break;for(const x of l)out.push(...await walk(x,[...dir,e.name]))}return out}
const hasFiles=e=>e.dataTransfer&&[...e.dataTransfer.types].includes('Files');
function aim(e){const c=e?.target?.closest?.('.card');document.querySelectorAll('.over').forEach(x=>x!=c&&x.classList.remove('over'));c?.classList.add('over');$('drop').classList.toggle('no',!!c);return c?.dataset.f}
addEventListener('dragover',e=>{if(!hasFiles(e))return;e.preventDefault();e.dataTransfer.dropEffect=busy?'none':'copy';document.body.classList.add('drag');tab('songs');aim(e)});
function calm(){document.body.classList.remove('drag');aim()}
addEventListener('dragleave',e=>{if(!e.relatedTarget)calm()});
addEventListener('drop',async e=>{if(!hasFiles(e))return;e.preventDefault();const to=(open?.startsWith('radio:')?null:open)||aim(e)||null;calm();if($('set').open||$('ask').open||$('dlg').open&&!open)return;
if(busy)return toast(L('Warte kurz, bis alles übertragen ist.','Please wait until everything is transferred.'),1);
const l=[...e.dataTransfer.items].filter(i=>i.kind=='file').map(i=>i.webkitGetAsEntry?.()||i.getAsFile()).filter(Boolean);
try{review((await Promise.all(l.map(x=>walk(x,[])))).flat(),to)}catch{toast(L('Das ließ sich nicht lesen. Versuch es über „Lieder wählen“.','That could not be read. Try “Choose songs”.'),1)}});
/* Prüfen vor dem Übertragen */
function group(list,to){const m=new Map;let skip=0;for(const x of list){if(x.file.name[0]=='.')continue;if(!/\.mp3$/i.test(x.file.name)||!x.file.size){skip++;continue}
const k=to?'':x.dir.join('/');if(!m.has(k))m.set(k,{name:to||x.dir.at(-1)||'',dir:to?[]:x.dir,fixed:!!to,files:[]});m.get(k).files.push(x.file)}
const g=[...m.values()];for(const a of g)if(a.dir.length>1&&(/^(cd|dis[ck]|teil|folge|vol\w*|mp3s?)?[\W_]*\d*$/i.test(a.name)||g.some(b=>b!=a&&low(b.name)==low(a.name))))a.long=a.dir.slice(-2).join(' ');
for(const a of g){if(a.long)a.name=a.long;a.files.sort((x,y)=>cmp(x.name,y.name));if(!a.name&&a.files.length==1)a.name=nice(a.files[0].name);if(!a.fixed)a.name=known(clean(a.name))?.name||clean(a.name)}
return{g:g.sort((a,b)=>cmp(a.name,b.name)),skip}}
function review(list,to){if(busy)return toast(L('Warte kurz, bis alles übertragen ist.','Please wait until everything is transferred.'),1);const{g,skip}=group(list,to);if(!g.length)return toast(skip?L('Keine MP3s gefunden. Die Box spielt nur MP3-Dateien.','No MP3s found. The box only plays MP3 files.'):L('Der Ordner ist leer.','The folder is empty.'),1);
open=null;const all=g.flatMap(x=>x.files),fresh=chip&&!lib.chips[chip];
const sel=el('select',{className:'f',id:'who'});const go=el('button',{className:'go',textContent:L('Auf die Box laden','Send to the box')});
const paint=()=>{const v=sel.value;sel.replaceChildren(new Option(L('Jetzt nicht','Not now'),''),...g.map((x,i)=>new Option(x.name||L('Neuer Ordner','New folder'),i)));sel.value=v;let ok=true;
for(const x of g){const n=clean(x.name),k=known(n);if(!n)ok=false;const r=k?x.files.filter(f=>k.tracks.some(t=>low(t)==low(cleanFile(f.name)))).length:0;
x.note.textContent=songs(x.files.length)+', '+mb(x.files.reduce((a,f)=>a+f.size,0))+(k?L(' · kommt in den vorhandenen Ordner',' · goes into the existing folder')+(r?', '+songs(r)+L((r==1?' wird':' werden')+' ersetzt',' will be replaced'):''):'')}go.disabled=!ok};
const rows=g.map((x,i)=>{x.note=el('p',{className:'mut'});return el('div',{className:'grp'},x.fixed?el('b',{textContent:x.name}):el('div',{},el('label',{htmlFor:'g'+i,textContent:g.length>1?L('Ordner ','Folder ')+(i+1):L('Name des Ordners','Folder name')}),el('input',{id:'g'+i,className:'f',value:x.name,maxLength:60,placeholder:L('z. B. Gute-Nacht-Lieder','e.g. Bedtime songs'),autocomplete:'off',oninput:e=>{x.name=e.target.value;paint()},onkeydown:e=>{if(e.key=='Enter'&&!go.disabled)go.click()}})),x.note)});
sheet(to?L('Lieder hinzufügen','Add songs'):L(num(g.length,'Ordner','Ordner')+' übertragen','Send '+num(g.length,'folder','folders')),songs(all.length)+', '+mb(all.reduce((a,f)=>a+f.size,0)),[...rows,
chip&&el('div',{className:'grp'},el('label',{htmlFor:'who',textContent:fresh?L('Neuen Chip zuordnen','Assign new chip'):L('Zuletzt aufgelegten Chip zuordnen','Assign the last chip on the box')}),sel),
el('p',{className:'info',textContent:(skip?L(num(skip,'andere Datei wird','andere Dateien werden')+' übersprungen. ',num(skip,'other file','other files')+' will be skipped. '):'')+L('Lieder spielen in der Reihenfolge ihrer Namen. Während der Übertragung macht die Box Pause.','Songs play in the order of their names. The box pauses during the transfer.')})],[el('button',{textContent:L('Abbrechen','Cancel'),onclick:()=>$('dlg').close()}),go]);
paint();sel.value=fresh&&g.length==1?'0':'';$('db').scrollTop=0;const first=$('g0');if(first&&!g[0].name)first.focus();
go.onclick=()=>{const used=new Set,jobs=[];for(const x of g){const folder=known(clean(x.name))?.name||clean(x.name);for(const f of x.files){let n=cleanFile(f.name),i=2;while(used.has(low(folder+'/'+n)))n=cleanFile(f.name).slice(0,-4)+' '+i+++'.mp3';used.add(low(folder+'/'+n));jobs.push({folder,name:n,file:f})}}
const who=sel.value===''?null:{uid:chip,folder:known(clean(g[sel.value].name))?.name||clean(g[sel.value].name)};$('dlg').close();run(jobs,who)}}
/* Übertragen */
let xhr=null,stop=false;
function send(j,done){return new Promise((ok,no)=>{const x=xhr=new XMLHttpRequest,d=new FormData;d.append('f',j.file,'a.mp3');x.open('POST','/api/upload?'+new URLSearchParams({folder:j.folder,name:j.name,size:j.file.size}));x.setRequestHeader('X-StarTunes','1');
x.upload.onprogress=e=>done(Math.min(e.loaded,j.file.size));x.onload=()=>x.status==200?ok():no(Error(x.responseText));x.onerror=()=>no(Error(L('Verbindung zur Box abgebrochen','Lost the connection to the box')));x.onabort=()=>no(Error(L('Abgebrochen','Cancelled')));x.send(d)})}
async function run(jobs,who){busy=true;stop=false;const all=jobs.reduce((a,j)=>a+j.file.size,0),t0=Date.now();let sent=0,i=0,err='';$('dock').hidden=false;$('dx').textContent=L('Abbrechen','Cancel');$('dx').onclick=()=>{stop=true;xhr?.abort()};
const say=n=>{const s=(Date.now()-t0)/1000,left=s>4&&n?(all-n)*s/n:0;$('bar').value=n/all;$('d2').textContent=mb(n)+L(' von ',' of ')+mb(all)+(left?left<60?L(', noch unter einer Minute',', less than a minute left'):L(', noch etwa '+num(Math.round(left/60),'Minute','Minuten'),', about '+num(Math.round(left/60),'minute','minutes')+' left'):'')};
try{for(;i<jobs.length&&!stop;i++){const j=jobs[i];$('d1').textContent=(jobs.length>1?L('Lied '+(i+1)+' von ','Song '+(i+1)+' of ')+jobs.length+': ':'')+nice(j.name);say(sent);await send(j,n=>say(sent+n));sent+=j.file.size}if(!stop&&who)await post('/api/assign',who)}catch(e){err=e.message}
xhr=null;busy=false;if(!err&&!stop){$('dock').hidden=true;toast(who?L('Fertig. Der Chip spielt jetzt „'+who.folder+'“.','Done. The chip now plays “'+who.folder+'”.'):songs(jobs.length)+L(' übertragen.',' transferred.'))}
else{$('d1').textContent=stop?L('Übertragung abgebrochen','Transfer cancelled'):err;$('d2').textContent=L(i+' von '+num(jobs.length,'Lied','Liedern')+' angekommen',i+' of '+songs(jobs.length)+' arrived');$('dx').textContent=L('Rest laden','Send the rest');const rest=jobs.slice(i);$('dx').onclick=()=>{if(rest.length||who)run(rest,who)};if(stop)setTimeout(()=>{if(!busy)$('dock').hidden=true},8000)}
load().catch(()=>{})}
addEventListener('beforeunload',e=>{if(busy)e.preventDefault()});
/* Lautstärke */
let want=null,vb=false,hold=0,lhold=0;
function vshow(v,m){const s=$('vol');s.max=m;s.value=v;s.style.setProperty('--p',v/m*100+'%');s.disabled=false;$('vn').textContent=v;$('vd').disabled=v<=0;$('vu').disabled=v>=m}
async function vset(v){const m=+$('vol').max;if($('vol').disabled||busy)return;want=Math.max(0,Math.min(m,v));vshow(want,m);hold=Date.now()+2500;if(vb)return;vb=true;try{while(want!==null){const w=want;want=null;await post('/api/volume',{v:w})}}catch(e){want=null;hold=0;toast(e.message,1)}vb=false}
$('vol').oninput=()=>vset(+$('vol').value);$('vd').onclick=()=>vset(+$('vol').value-1);$('vu').onclick=()=>vset(+$('vol').value+1);$('find').oninput=show;
/* Live-Anzeige */
const put=(i,t)=>{if($(i).textContent!==t)$(i).textContent=t};
function now(){const s=stat,b=$('box').classList,fresh=chip&&!lib.chips[chip];b.toggle('off',!s);b.toggle('on',!!s?.chip);b.toggle('play',!!s?.playing&&!s?.paused&&(!s.radio||s.radio=='play'));put('pill',s?L('Verbunden','Connected'):L('Nicht erreichbar','Not reachable'));$('pill').className='pill'+(s?'':' off');
let k,t,u;if(!s){k=L('Nicht erreichbar','Not reachable');t=L('Die Box schläft oder ist aus','The box is asleep or off');u=L('Drück kurz eine Taste an der Box oder schalte sie ein.','Press a button on the box or switch it on.')}
else if(s.chip&&ready&&!lib.chips[s.chip]){k=L('Neuer Chip','New chip');t=L('Was soll er spielen?','What should it play?');u=L('Zieh Lieder auf diese Seite oder ordne ihm unten einen Ordner oder Radiosender zu.','Drop songs on this page or assign it a folder or radio station below.')}
else if(s.radio){k=s.radio=='play'?L('Radio läuft','Radio playing'):s.radio=='connect'?L('Verbinde …','Connecting …'):s.radio=='nowifi'?L('Kein WLAN','No Wi-Fi'):L('Sender nicht erreichbar','Station not reachable');t=s.folder;u=s.radio=='play'?L('Läuft, bis der Chip wegkommt.','Plays until the chip is removed.'):s.radio=='connect'?'':L('Die Box versucht es weiter.','The box keeps trying.')}
else if(s.playing){k=s.paused?L('Pause','Paused'):L('Spielt gerade','Now playing');t=s.folder;u=nice(s.track||'')}
else if(fresh&&ready){k=L('Zuletzt aufgelegt','Last chip on the box');t=L('Neuer Chip, noch nicht zugeordnet','New chip, not assigned yet');u=L('Zieh Lieder auf diese Seite oder ordne ihm unten einen Ordner oder Radiosender zu.','Drop songs on this page or assign it a folder or radio station below.')}
else{k=L('Bereit','Ready');t=L('Leg einen Chip auf den Stern','Put a chip on the star');u=''}
put('kind',k);put('title',t);put('sub',u);put('prob',!s?'':[!s.sd&&L('Die SD-Karte fehlt.','The SD card is missing.'),!s.nfc&&L('Der NFC-Leser antwortet nicht.','The NFC reader does not answer.')].filter(Boolean).join(' '))}
async function tick(){if(!busy&&!document.hidden){const was=chip+stat?.chip,off=!stat;try{stat=await(await fetch('/api/status',{signal:AbortSignal.timeout(4000)})).json();chip=stat.last;if(!vb&&Date.now()>hold)vshow(stat.volume,stat.volumeMax);if(stat.lang&&stat.lang!=lang&&Date.now()>lhold)speak(stat.lang);put('ver',L('Version vom ','Version of ')+stat.version);
if(off||!ready)await load();else if(was!=chip+stat.chip)$('dlg').open&&!open?now():show();else now()}catch{if(!busy){stat=null;$('vol').disabled=$('vd').disabled=$('vu').disabled=true;now()}}}setTimeout(tick,1500)}
/* Sprache: gilt fuer die ganze Box, der Browser merkt sie sich nur fuer den ersten Moment */
function speak(l){lang=l;try{localStorage.lang=l}catch{}document.documentElement.lang=l;for(const e of document.querySelectorAll('[data-en]')){e.dataset.de??=e.textContent;e.textContent=e.dataset[l]}
for(const e of document.querySelectorAll('[data-ena]')){e.dataset.dea??=e.dataset.ena.split(';').map(x=>x.split('|')[0]).map(a=>a+'|'+e.getAttribute(a)).join(';');for(const x of e.dataset[l+'a'].split(';'))e.setAttribute(...x.split('|'))}
document.querySelector('[name=lang][value='+l+']').checked=true;if(ready)show()}
document.querySelectorAll('[name=lang]').forEach(r=>r.onchange=async()=>{const o=lang;if(busy){speak(o);return toast(L('Warte kurz, bis alles übertragen ist.','Please wait until everything is transferred.'),1)}lhold=Date.now()+4000;speak(r.value);try{await post('/api/lang',{l:r.value})}catch(e){lhold=0;speak(o);toast(e.message,1)}});
/* Einstellungen */
$('gear').onclick=()=>$('set').showModal();document.querySelectorAll('[data-x]').forEach(b=>b.onclick=()=>b.closest('dialog').close());
document.querySelectorAll('dialog').forEach(d=>d.addEventListener('mousedown',e=>{if(e.target==d&&d.id!='set'){const r=d.getBoundingClientRect();if(e.clientX<r.left||e.clientX>r.right||e.clientY<r.top||e.clientY>r.bottom)d.close()}}));
function fsay(t,bad){const m=$('fwmsg');m.hidden=false;m.textContent=t;m.style.color=bad?'var(--bad)':''}
$('fwgo').onclick=()=>{const f=$('fw').files[0];if(busy)return fsay(L('Warte kurz, bis alles übertragen ist.','Please wait until everything is transferred.'),1);if(!f||!$('pw').value)return fsay(L('Wähle die Datei aus und gib das Passwort ein.','Choose the file and enter the password.'),1);
const x=new XMLHttpRequest,d=new FormData;d.append('f',f,'fw.bin');busy=true;$('fwgo').disabled=true;$('fwbar').hidden=false;fsay(L('Update läuft. Schalte die Box nicht aus.','Updating. Do not switch the box off.'));
const end=(t,bad)=>{fsay(t,bad);busy=false;$('fwgo').disabled=false;$('fwbar').hidden=true};
x.open('POST','/api/firmware?size='+f.size);x.setRequestHeader('X-StarTunes','1');x.setRequestHeader('X-Pass',$('pw').value);x.upload.onprogress=e=>$('fwbar').value=e.loaded/e.total;x.onerror=()=>end(L('Verbindung abgebrochen. Die alte Software ist noch da.','Connection lost. The old software is still there.'),1);
x.onload=()=>x.status==200?(fsay(L('Übertragen. Die Box startet neu …','Transferred. The box is restarting …')),setTimeout(()=>end(L('Fertig. Lass die Box noch eine Minute an. Oben steht dann die neue Version.','Done. Leave the box on for one more minute. The new version then shows above.')),20000)):end(x.responseText,1);x.send(d)};
speak(lang);tick();
</script></html>)HTML";

const char PAGE_WIFI[] PROGMEM = R"HTML(<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>StarTunes einrichten</title><link rel="icon" type="image/png" href="/favicon.png">
<style>*{box-sizing:border-box}body{margin:0;min-height:100vh;background:#ffc933;color:#1b1813;font:17px/1.5 ui-rounded,system-ui,Roboto,sans-serif;display:grid;place-items:center;padding:20px}main{width:100%;max-width:420px;background:#fff;border-radius:26px;padding:28px 24px}
svg{width:44px;fill:#ffc107}h1{font-size:28px;line-height:1.15;letter-spacing:-.02em;margin:8px 0 6px}p{margin:0;color:#6a645a}label{display:block;margin:18px 0 6px;font-weight:600}
select,input,button{width:100%;height:52px;font:inherit;padding:0 16px;border-radius:14px;border:1px solid #d5d0c5;background:#fff;color:inherit}button{margin-top:24px;background:#1b1813;color:#fff;border:0;border-radius:26px;font-weight:600}button:disabled{opacity:.5}:focus-visible{outline:3px solid #ffc107;outline-offset:2px}#m:not(:empty){margin-top:18px;color:#1b1813;font-weight:600}</style>
<main><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 2.6l2.800 5.900 6.400.800-4.700 4.500 1.200 6.400L12 17.100l-5.700 3.100 1.200-6.400L2.800 9.300l6.400-.800z"/></svg><h1 data-en="Set up Wi-Fi">WLAN einrichten</h1><p data-en="Choose your home Wi-Fi. After that, you can reach the box at startunes.local.">Wähle dein WLAN zu Hause. Danach erreichst du die Box unter startunes.local.</p><form id="f"><label for="s" data-en="Wi-Fi">WLAN</label><select id="s"><option value="" data-en="Searching …">Suche …</option></select>
<label for="p" data-en="Wi-Fi password">WLAN-Passwort</label><input id="p" type="password" autocomplete="off"><button id="b" data-en="Save">Speichern</button></form><p id="m" role="status"></p></main>
<script>const $=i=>document.getElementById(i),lang=(navigator.language||'').startsWith('de')?'de':'en',L=(d,e)=>lang=='en'?e:d;
document.documentElement.lang=lang;document.title=L('StarTunes einrichten','Set up StarTunes');if(lang=='en')for(const e of document.querySelectorAll('[data-en]'))e.textContent=e.dataset.en;
fetch('/api/networks').then(r=>r.json()).then(l=>{$('s').replaceChildren(...l.map(n=>new Option(n,n)));if(!l.length)$('m').textContent=L('Kein WLAN gefunden. Lade die Seite neu.','No Wi-Fi found. Reload the page.')}).catch(()=>$('m').textContent=L('Die Suche hat nicht geklappt. Lade die Seite neu.','The search failed. Reload the page.'));
$('f').onsubmit=async e=>{e.preventDefault();$('b').disabled=true;try{const r=await fetch('/api/wifi',{method:'POST',headers:{'X-StarTunes':'1'},body:new URLSearchParams({ssid:$('s').value,pass:$('p').value,lang})});
$('m').textContent=r.ok?L('Gespeichert. Die Box startet neu. Geh zurück in dein WLAN und öffne http://startunes.local','Saved. The box is restarting. Go back to your Wi-Fi and open http://startunes.local'):await r.text();if(!r.ok)$('b').disabled=false}catch(e){$('m').textContent=L('Verbindung verloren. Versuch es noch einmal.','Connection lost. Please try again.');$('b').disabled=false}}</script></html>)HTML";
