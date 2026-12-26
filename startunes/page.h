#pragma once
const char PAGE_MAIN[] PROGMEM = R"HTML(<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>StarTunes</title><link rel="icon" type="image/png" href="/favicon.png">
<style>
:root{color-scheme:light dark;--bg:#f4f5f2;--card:#fff;--fg:#1d2420;--mut:#5d6861;--line:#d9ded9;--acc:#176b4d;--on:#fff;--bad:#b3261e}
@media(prefers-color-scheme:dark){:root{--bg:#141815;--card:#1e2420;--fg:#e8ede9;--mut:#a0aca4;--line:#36403a;--acc:#6fd3a8;--on:#0d2019;--bad:#ff9a8f}}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--fg);font:16px/1.45 system-ui,sans-serif}
main{max-width:640px;margin:auto;padding:16px}h1{font-size:22px;margin:4px 0}h2{font-size:18px;margin:0 0 8px}
section{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:16px;margin:14px 0}
.mut{color:var(--mut);font-size:14px}.bad{color:var(--bad)}label{display:block;margin:10px 0 4px;font-weight:600}
input{width:100%;padding:10px;font:inherit;border:1px solid var(--line);border-radius:8px;background:var(--bg);color:inherit}
button{font:inherit;padding:10px 14px;min-height:44px;border-radius:8px;border:1px solid var(--line);background:none;color:inherit;cursor:pointer}
button.main{background:var(--acc);color:var(--on);border:0;font-weight:600;width:100%;margin-top:14px}button:disabled{opacity:.45;cursor:default}
.item{border-top:1px solid var(--line);padding:12px 0}.item b{overflow-wrap:anywhere}.row{display:flex;gap:8px;flex-wrap:wrap;margin-top:8px}
progress{width:100%;margin-top:12px;accent-color:var(--acc)}li{overflow-wrap:anywhere;margin:4px 0}li button{padding:2px 8px;min-height:32px;margin-left:8px}
.vol{display:flex;gap:12px;align-items:center}.vol input{flex:1;min-width:0;padding:0;height:44px;border:0;background:none;accent-color:var(--acc)}.vol button{width:52px;font-size:22px;padding:0}
</style><main><h1>StarTunes</h1><div id="state" class="mut" role="status">Verbinde …</div>
<section><h2 id="vl">Lautstärke <span id="vn"></span></h2><div class="vol"><button id="vd" aria-label="Leiser">−</button><input id="vol" type="range" min="0" max="10" step="1" value="0" aria-labelledby="vl" disabled><button id="vu" aria-label="Lauter">+</button></div><div id="vmsg" class="bad" role="status"></div></section>
<section><h2>1. Chip</h2><div id="chip">Halte einen Chip kurz an die Box.</div><div class="row"><button id="unlink" hidden>Zuordnung lösen</button></div></section>
<section><h2>2. Audiodateien aufspielen</h2>
<label for="name">Name</label><input id="name" maxlength="60" placeholder="z. B. Bobo Siebenschläfer">
<label for="files">MP3-Dateien</label><input id="files" type="file" accept=".mp3,audio/mpeg" multiple>
<button class="main" id="go">Hochladen</button><progress id="bar" max="1" value="0" hidden></progress><div id="msg" role="status"></div></section>
<section><h2>Auf der Box</h2><div id="lib" class="mut">Lade …</div></section>
<section><h2>Software</h2><div class="mut" id="ver"></div><details><summary>Update einspielen</summary>
<label for="fw">Programmdatei (.bin)</label><input id="fw" type="file" accept=".bin"><label for="pw">Update-Passwort</label><input id="pw" type="password" inputmode="numeric" autocomplete="off">
<button class="main" id="fwgo">Update starten</button><progress id="fwbar" max="1" value="0" hidden></progress><div id="fwmsg" role="status"></div></details></section></main>
<script>
const $=i=>document.getElementById(i),H={'X-StarTunes':'1'};let chip='',seen='',busy=false,lib={folders:[],chips:{}};
const el=(t,p={},...k)=>{const e=Object.assign(document.createElement(t),p);e.append(...k);return e};
const nice=u=>u.match(/../g).join(':');
const clean=s=>s.normalize('NFC').replace(/[\/\\:*?"<>|\x00-\x1f]/g,'_').replace(/^[. ]+|[. ]+$/g,'');
function say(t,bad){$('msg').textContent=t;$('msg').className=bad?'bad':''}
async function post(u,b){const r=await fetch(u,{method:'POST',headers:H,body:new URLSearchParams(b)});if(!r.ok)throw Error(await r.text())}
async function act(f){try{await f();await load()}catch(e){say(e.message,1)}}
function showChip(){const f=lib.chips[chip];$('chip').textContent=!chip?'Halte einen Chip kurz an die Box.':'Chip '+nice(chip)+(f?' spielt „'+f+'“.':' ist neu. Lade Dateien hoch oder wähle unten etwas aus.');
$('unlink').hidden=!f;$('go').textContent=chip&&!f?'Hochladen und Chip zuordnen':'Hochladen'}
function show(){showChip();const L=$('lib');L.className='';L.replaceChildren(...lib.folders.map(f=>{const n=Object.values(lib.chips).filter(x=>x==f.name).length;
return el('div',{className:'item'},el('b',{textContent:f.name}),el('div',{className:'mut',textContent:f.tracks.length+(f.tracks.length==1?' Titel, ':' Titel, ')+(n?n+(n==1?' Chip':' Chips'):'kein Chip')}),
el('details',{},el('summary',{textContent:'Titel anzeigen'}),el('ol',{},...f.tracks.map(t=>el('li',{},t,el('button',{textContent:'Löschen',onclick:()=>confirm('„'+t+'“ löschen?')&&act(()=>post('/api/delete',{folder:f.name,track:t}))}))))),
el('div',{className:'row'},el('button',{textContent:'Chip zuordnen',disabled:!chip||lib.chips[chip]==f.name,onclick:()=>act(()=>post('/api/assign',{uid:chip,folder:f.name}))}),
el('button',{textContent:'Alles löschen',onclick:()=>confirm('„'+f.name+'“ mit allen Titeln löschen?')&&act(()=>post('/api/delete',{folder:f.name}))})))}));
if(!lib.folders.length)L.textContent='Noch nichts aufgespielt.'}
async function load(){lib=await(await fetch('/api/library')).json();show()}
$('unlink').onclick=()=>act(()=>post('/api/assign',{uid:chip,folder:''}));
function send(folder,file,done){return new Promise((ok,no)=>{const x=new XMLHttpRequest,d=new FormData;d.append('f',file,'a.mp3');
x.open('POST','/api/upload?'+new URLSearchParams({folder,name:clean(file.name),size:file.size}));x.setRequestHeader('X-StarTunes','1');
x.upload.onprogress=e=>done(Math.min(e.loaded,file.size));x.onload=()=>x.status==200?ok():no(Error(x.responseText));x.onerror=()=>no(Error('Verbindung abgebrochen'));x.send(d)})}
$('go').onclick=async()=>{const fs=[...$('files').files],folder=clean($('name').value),target=chip&&!lib.chips[chip]?chip:'';
if(!folder)return say('Bitte einen Namen eingeben.',1);if(!fs.length)return say('Bitte MP3-Dateien auswählen.',1);
if(fs.some(f=>!/\.mp3$/i.test(f.name)))return say('Es gehen nur MP3-Dateien.',1);
busy=true;$('go').disabled=true;$('bar').hidden=false;const all=fs.reduce((a,f)=>a+f.size,0);let sent=0;
try{for(const[i,f]of fs.entries()){say('Datei '+(i+1)+' von '+fs.length+': '+f.name);await send(folder,f,n=>$('bar').value=(sent+n)/all);sent+=f.size}
if(target)await post('/api/assign',{uid:target,folder});say(target?'Fertig. Der Chip spielt jetzt „'+folder+'“.':'Fertig.');$('files').value='';$('name').value=''}
catch(e){say('Fehler: '+e.message,1)}busy=false;$('go').disabled=false;$('bar').hidden=true;load().catch(()=>{})};
let volWant=null,volBusy=false,volHold=0;
function volShow(v,m){$('vol').max=m;$('vol').value=v;$('vol').disabled=false;$('vn').textContent=v+' von '+m;$('vd').disabled=v<=0;$('vu').disabled=v>=m}
async function volSet(v){const m=+$('vol').max;if($('vol').disabled)return;volWant=Math.max(0,Math.min(m,v));volShow(volWant,m);volHold=Date.now()+2500;if(volBusy)return;volBusy=true;
try{while(volWant!==null){const w=volWant;volWant=null;await post('/api/volume',{v:w})}$('vmsg').textContent=''}catch(e){volWant=null;volHold=0;$('vmsg').textContent='Lautstärke nicht geändert. Ist die Box an?'}volBusy=false}
$('vol').oninput=()=>volSet(+$('vol').value);$('vd').onclick=()=>volSet(+$('vol').value-1);$('vu').onclick=()=>volSet(+$('vol').value+1);
function fsay(t,bad){$('fwmsg').textContent=t;$('fwmsg').className=bad?'bad':''}
$('fwgo').onclick=()=>{const f=$('fw').files[0];if(!f||!$('pw').value)return fsay('Bitte Datei auswählen und Passwort eingeben.',1);
const old=$('ver').textContent,x=new XMLHttpRequest,d=new FormData;d.append('f',f,'fw.bin');busy=true;$('fwgo').disabled=true;$('fwbar').hidden=false;fsay('Update läuft. Box nicht ausschalten.');
const end=(t,bad)=>{fsay(t,bad);busy=false;$('fwgo').disabled=false;$('fwbar').hidden=true};
x.open('POST','/api/firmware?size='+f.size);x.setRequestHeader('X-StarTunes','1');x.setRequestHeader('X-Pass',$('pw').value);x.upload.onprogress=e=>$('fwbar').value=e.loaded/e.total;
x.onerror=()=>end('Verbindung abgebrochen. Die alte Software ist noch da.',1);
x.onload=()=>x.status==200?(fsay('Übertragen. Die Box startet neu …'),setTimeout(()=>end('Fertig. Lass die Box noch eine Minute an und prüfe oben die Version.'),20000)):end(x.responseText,1);x.send(d)};
async function tick(){if(!busy&&!document.hidden)try{const s=await(await fetch('/api/status',{signal:AbortSignal.timeout(4000)})).json();
const p=[];if(!s.sd)p.push('SD-Karte fehlt');if(!s.nfc)p.push('NFC-Leser nicht gefunden');
$('state').textContent=(s.playing?(s.paused?'Pause: ':'Spielt: ')+s.folder+' – '+s.track:'Bereit')+(p.length?' · '+p.join(', '):'');
if(!volBusy&&Date.now()>volHold)volShow(s.volume,s.volumeMax);$('state').className=p.length?'bad':'mut';$('ver').textContent='Version vom '+s.version;if(s.last!=seen){seen=chip=s.last;show()}}
catch(e){$('state').textContent='Box nicht erreichbar. Schläft sie? Kurz einen Taster drücken.';$('state').className='bad'}setTimeout(tick,1500)}
load().catch(()=>{}).then(tick);
</script></html>)HTML";

const char PAGE_WIFI[] PROGMEM = R"HTML(<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>StarTunes einrichten</title><link rel="icon" type="image/png" href="/favicon.png">
<style>:root{color-scheme:light dark}*{box-sizing:border-box}body{font:17px/1.45 system-ui,sans-serif;max-width:420px;margin:auto;padding:20px}label{display:block;margin:16px 0 4px;font-weight:600}
select,input,button{width:100%;font:inherit;padding:12px;border-radius:8px;border:1px solid #8a948e}button{margin-top:20px;background:#176b4d;color:#fff;border:0;font-weight:600}</style>
<h1>WLAN einrichten</h1><form id="f"><label for="s">WLAN</label><select id="s"><option value="">Suche …</option></select>
<label for="p">Passwort</label><input id="p" type="password" autocomplete="off"><button>Speichern</button></form><p id="m" role="status"></p>
<script>const $=i=>document.getElementById(i);
fetch('/api/networks').then(r=>r.json()).then(l=>{$('s').replaceChildren(...l.map(n=>new Option(n,n)));if(!l.length)$('m').textContent='Kein WLAN gefunden. Seite neu laden.'}).catch(()=>$('m').textContent='Suche fehlgeschlagen. Seite neu laden.');
$('f').onsubmit=async e=>{e.preventDefault();try{const r=await fetch('/api/wifi',{method:'POST',headers:{'X-StarTunes':'1'},body:new URLSearchParams({ssid:$('s').value,pass:$('p').value})});
$('m').textContent=r.ok?'Gespeichert. Die Box startet neu. Geh zurück in dein WLAN und öffne http://startunes.local':await r.text()}catch(e){$('m').textContent='Verbindung verloren. Bitte noch einmal versuchen.'}}</script></html>)HTML";
