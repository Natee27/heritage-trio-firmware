#pragma once
static const char PAGE[] PROGMEM=R"glow(<!doctype html>
<html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Heritage Trio</title><style>
*{box-sizing:border-box}body{background:#0b2022;color:#faf5e7;margin:0;font:16px system-ui,sans-serif}main{max-width:520px;margin:0 auto;padding:27px 22px 40px}
header,section{display:flex;justify-content:space-between;align-items:center;gap:14px}
h1{font:normal 39px Georgia;margin:4px 0}small,label,output{color:#c5d9d1}small{letter-spacing:.13em;font-weight:bold;font-size:11px}
#lamps{height:146px;display:flex;align-items:flex-end;justify-content:center;gap:38px;border-bottom:2px solid #c4904a;margin:10px 0 18px}
i{position:relative;display:block;width:16px;height:68px;background:linear-gradient(90deg,#8a8477,#fff9de,#a79d86);border-radius:3px}
i:nth-child(2){height:94px}i:before{content:"";position:absolute;top:-29px;left:0;width:15px;height:23px;border-radius:80% 15% 60% 60%;transform:rotate(-16deg);background:#657471}
.lit i:before{background:var(--flame,#ffcf7c);box-shadow:0 0 19px var(--flame,#fbae41)}i:after{content:"";display:block;width:34px;height:12px;position:absolute;bottom:0;left:-9px;border-radius:8px 8px 0 0;background:linear-gradient(90deg,#9b5d1a,#f4ca76,#b7742e)}
button,input,select{font:inherit;accent-color:#f5c275}select,input[type=time],button{background:#153235;color:#fff6e5;border:1px solid #47635f;padding:11px 14px;border-radius:8px}
button{cursor:pointer;font-weight:600}button:active{transform:translateY(1px)}#power,#apply{background:#f6ce87;color:#1a2927;border:none}#apply{margin-top:13px;width:100%}
select{width:100%;margin-top:9px}input[type=range]{width:100%;margin:16px 0}section{margin:12px 0}hr{margin:24px 0;border:0;border-top:1px solid #35514e}p{line-height:1.5;font-size:14px;color:#bdd0cc}
#info{color:#ffda96;min-height:1.35em}input[type=checkbox]{width:22px;height:22px}footer{text-align:center;font-size:13px;opacity:.8}

.quick{display:flex;justify-content:space-between;align-items:center}#shows{font-size:14px;padding:5px 11px;color:#ffd18c}#fest{padding:12px;background:#091f24;border:1px solid #325258;border-radius:12px;margin:3px 0 13px}
#fest .programNav{display:grid;grid-template-columns:33px minmax(0,1fr) 33px;gap:6px;align-items:stretch;margin:4px 0 12px}
#fest .programNav button{padding:0;font:24px/1 Georgia,serif;color:#ffe0ae;background:#143137;border:1px solid #39565b}
#fest .programNav button:hover{border-color:#ffd18c}
#fest #program{width:100%;margin:0;font-weight:600;color:#ffe0ae;background:#1d3b3c;border-color:#54716c}
#fest .progressCaption,#fest .editLine{display:flex;justify-content:space-between;align-items:center;gap:6px}
#fest .progressCaption{font-size:13px;color:#f7e8c9}
#fest #duration{font-variant-numeric:tabular-nums;font-size:12px;color:#bbcecc}
#fest .segments{display:grid;grid-template-columns:repeat(4,1fr);gap:4px;margin:7px 0 3px}
#fest .segments span{height:5px;overflow:hidden;background:#244045;border-radius:5px;position:relative}
#fest .segments span.done{background:#668683}
#fest .segments span.active{background:#625542}
#fest .segments span.active:before{content:"";display:block;height:100%;width:var(--advance,0%);background:#ffce84}
#fest .editLine button{background:transparent;padding:4px 0;color:#ffd18c;border:0;font-size:13px}
#fest #acts{display:grid;grid-template-columns:1fr 1fr;column-gap:9px;margin:7px 0 2px}
#fest #acts select{font-size:13px;min-width:0}
#fest #effectNote{font-size:13px;line-height:1.38;color:#a9c8c3;margin:3px 0 10px}
#fest [hidden]{display:none!important}
#fest .colorRow select{min-width:80px}
#fest .colorRow input{min-width:0}
#fest #fx{margin-bottom:6px}
#fest #play{cursor:pointer;padding:11px 10px;border-radius:7px}
@media(max-width:370px){#fest #acts{grid-template-columns:1fr}#fest #sample{width:76px}#fest .programNav{grid-template-columns:28px minmax(0,1fr) 28px}}
#fest label{min-width:0;display:block;font-size:13px}
#fest select{font-size:14px;padding:8px 5px;width:100%;margin:4px 0 10px}
#fest .colorRow,#fest .beat,#fest .showRow,#sample{display:flex;align-items:center;justify-content:space-between;gap:7px}
#fest input[type=color]{width:48px;min-height:34px;flex:1;padding:1px;border:0;background:transparent;cursor:pointer}
#fest input[type=color]:disabled{opacity:.16;cursor:default}
#fest #span{flex:0 0 89px;margin:0}
#fest .beat{margin-top:10px}#secs{color:#ffd18c;font-size:13px}
#fest #tempo{width:100%;padding:0;margin:6px 0 12px}
#play{color:#152729;background:#ffd18c;border:0;font-weight:600;flex:1}
#sample{width:93px;justify-content:center;gap:13px}
#sample b{display:inline-block;width:11px;height:17px;border-radius:75% 16% 60% 60%;transform:rotate(-17deg);background:currentColor;box-shadow:0 0 13px currentColor}
#sample b:nth-child(2){margin-top:-11px}
#sync{margin:9px 0 0;font-size:12px;line-height:1.35}
#fest[hidden]{display:none}
#flameControl{margin-top:17px}
#flameControl .flameLine{display:flex;align-items:center;justify-content:space-between}
#flameControl .scale{display:grid;grid-template-columns:1fr 1fr 1fr;color:#aac1be;font-size:12px;margin-top:3px}
#flameControl .scale span:nth-child(2){text-align:center}
#flameControl .scale span:last-child{text-align:right}
#flameControl input{width:100%;margin:10px 0 0;accent-color:#ffd18c}
#flamePct{color:#ffd18c;font-variant-numeric:tabular-nums}
</style><main><header><div><small>WINDOW LIGHTS</small><h1>Heritage Trio</h1></div><button id="power">…</button></header>
<div id="lamps"><i></i><i></i><i></i></div>
<section><span id="status">Connecting…</span><button id="test">Test LEDs</button></section>
<form id="form"><div class="quick"><label for="mode">Scene</label><button type="button" id="shows">12 shows</button></div><select id="mode"><option>Hearth flicker</option><option>Steady honey</option><option>Slow breathe</option><option>Holly &amp; gold</option><option>Gentle flicker</option><option>Holiday show</option></select><div id="fest" hidden>
<div class="programPick">
 <label for="program">Show</label>
 <div class="programNav">
  <button type="button" id="backShow" aria-label="Previous show" title="Previous show">&#8249;</button>
  <select id="program"><option value="single">Single pattern</option></select>
  <button type="button" id="nextShow" aria-label="Next show" title="Next show">&#8250;</button>
 </div>
</div>
<div id="patternPick"><label for="fx">Pattern</label><select id="fx"></select></div>
<div id="playlist" hidden>
 <div class="progressCaption"><strong id="partTitle"></strong><span id="duration"></span></div>
 <div class="segments" aria-hidden="true"><span></span><span></span><span></span><span></span></div>
 <div class="editLine"><button type="button" id="editActs" aria-expanded="false" aria-controls="acts">Edit sequence</button><button type="button" id="skipAct" hidden>Next part ›</button></div>
 <div id="acts" hidden>
  <label>Part 1<select id="act0"></select></label><label>Part 2<select id="act1"></select></label>
  <label>Part 3<select id="act2"></select></label><label>Part 4<select id="act3"></select></label>
 </div>
</div>
<p id="effectNote"></p>
<label for="palette">Palette</label><select id="palette"></select>
<div class="colorRow"><select id="span" aria-label="Colors in use"><option value="1">1 color</option><option value="2">2 colors</option><option value="3" selected>3 colors</option></select>
<input type="color" id="c0" aria-label="First color" value="#ff0000"><input type="color" id="c1" aria-label="Second color" value="#00dc00"><input type="color" id="c2" aria-label="Third color" value="#ff9800"></div>
<div class="line beat"><label for="tempo">Time per step</label><output id="secs">1.2 s</output></div>
<input type="range" id="tempo" min="800" max="6000" step="100" value="1200">
<div class="showRow"><div id="sample" aria-label="Color preview"><b></b><b></b><b></b></div><button type="button" id="play">Play now</button></div>
<p id="sync">Play saves these lights.</p>
</div>
<section><label for="val">Brightness</label><output id="pct"></output></section><input type="range" id="val" min="1" max="100">
<div id="flameControl" hidden>
 <div class="flameLine"><label for="flameAmount">Flicker strength</label><output for="flameAmount" id="flamePct">+50%</output></div>
 <input id="flameAmount" type="range" min="-100" max="100" step="5" value="50" aria-describedby="flameScale">
 <div class="scale" id="flameScale"><span>Still</span><span>Original</span><span>Stronger</span></div>
</div>
<div id="timer" hidden><hr><section><label for="auto">Turn on at sunset</label><input id="auto" type="checkbox"></section>
<section><label for="off">Turn off</label><input id="off" type="time" required></section>
</div><p id="clock"></p><button id="apply">Save settings</button></form><p id="info" role="status"></p><footer>Heritage Trio · Local control</footer></main>
<script>
const el=id=>document.getElementById(id);let current=false,ready=false,displayState={};
async function get(path,data){
 let r=await fetch(path,data?{method:'POST',headers:{'X-Trio':'1'},body:new URLSearchParams(data)}:{cache:'no-store'});
 if(!r.ok)throw Error(await r.text());return r.json()
}
function show(s,fill){
 displayState=s;sampleX=s.offset??500;sampleRow=s.row??1;
 el('sync').textContent=s.clock?'Play saves the show.':'Waiting for clock sync. Playback may drift from other windows.';
 current=s.on;el('lamps').classList.toggle('lit',s.on);el('power').textContent=s.on?'Turn off':'Turn on';
 el('status').textContent=s.test?'Red center · green left · blue right':s.on?'Lights on':'Lights off';
 el('timer').hidden=!s.timerAvailable;
 el('off').disabled=!s.timerAvailable;
 el('clock').textContent=s.timerAvailable?(s.clock?'Now '+s.clock+(s.sunset?' · Sunset about '+s.sunset:' · No sunset time today'):'Waiting for network time. Manual control works now.'):'Single window · Local Wi-Fi';
 if(fill||!ready){el('mode').selectedIndex=s.mode;el('val').value=s.level;el('pct').textContent=s.level+'%';el('auto').checked=s.auto;el('off').value=s.off;setHoliday(s);ready=true}
}
async function update(data,msg){
 try{let s=await get(data?(+data.mode===5?'/program':'/save'):'/status',data);show(s,!!data);if(msg)el('info').textContent=msg}
 catch(e){el('info').textContent=e.message||'Connection lost'}
}
el('val').oninput=()=>el('pct').textContent=el('val').value+'%';
el('power').onclick=()=>update({power:current?'0':'1'},'Power changed.');
el('test').onclick=()=>update({test:1},'Test runs for 12 seconds, then the previous scene returns.');
const offlineDemo=false;
const by=id=>document.getElementById(id);
const palettes={
 'Christmas':['ff0000','00dc00','ff9800'],
 'Candy cane':['ff1230','fff1db'],
 'Hanukkah':['166aff','eefaff'],
 'Halloween':['ff5205','9c22ff','68fc1b'],
 'July 4th':['ff1230','ffffff','165aff'],
 'Valentine':['ff2051','ff83ae','ffcbbb'],
 'St. Patrick':['0ed93b','ffdc45','f1ffe6'],
 'New Year':['ffb222','fff0bc','4899ff'],
 'Snow & ice':['d7f8ff','378dff','a2d7ff'],
 'Northern lights':['21ff99','21cafa','aa42ff'],
 'Evergreen':['084a32','48de71','ffce76'],
 'Sugar plum':['dd49fd','ff839d','ffc568'],
 'Harvest':['ff4209','ffba28','b51605'],
 'Easter':['e675ff','71ffce','ffdf64'],
 'Sunset':['ff8527','ff2870','9032ff'],
 'Champagne':['ffae39','fff9dd'],
 'Gingerbread':['ff7d14','ffca72','fff3d4'],
 'Custom':[]
};
const patterns=[
 ['Steady trio','Holds one color per flame, from left to right.'],
 ['Blink together','All flames blink in time and change color on each beat.'],
 ['Change together','All flames switch colors together without going dark.'],
 ['Fade together','All flames drift smoothly from one color to the next.'],
 ['Trio chase','The bright flame steps from left to right in each window.'],
 ['House wave','A wave of light travels across the candles.'],
 ['Twinkle','The flames sparkle with different colors and intensities.'],
 ['Breathing glow','All flames swell and dim together over two beats.'],
 ['Pendulum','Light swings back and forth between the outer candles.'],
 ['Center bloom','The tall candle lights first, then the side candles follow.'],
 ['Comet','A bright head and a fading tail sweep past the windows.'],
 ['Mirror ripple','Two ripples travel outward from the center of the house.'],
 ['Floor duet','The three flames rise and fall in unison.'],
 ['Snowfall','Soft points of light fall from the upper windows to the lower ones.'],
 ['Fireworks','A low spark rises into a burst of color across the house.'],
 ['Aurora','Bands of blended color roll slowly across both floors.'],
 ['Marquee','Rows of bright dots chase one another along the windows.'],
 ['Fireflies','Small pools of light brighten independently and fade away.'],
 ['Heartbeat','A strong pulse and a softer echo repeat every two beats.'],
 ['Color wash','Each new color spreads from the left edge of the house.']
];
// Each show is four two-digit pattern IDs, a palette and milliseconds per step.
const shows={
 'Christmas Parade':['16110614','Christmas',1200],
 'Winter Snowfall':['13150717','Snow & ice',1800],
 'Northern Lights':['15190311','Northern lights',2500],
 'Candy Cane Lane':['04120816','Candy cane',900],
 'Festival of Lights':['09031107','Hanukkah',1700],
 'Haunted House':['17181210','Halloween',1300],
 'Fireworks Finale':['10161114','July 4th',1000],
 'Midnight Sparkle':['06101403','New Year',1100],
 'Love Letters':['07180903','Valentine',1600],
 'Lucky Clover':['08110406','St. Patrick',1000],
 'Harvest Moon':['19071709','Harvest',2300],
 'Spring Garden':['09051506','Easter',1400]
};
const showNames=Object.keys(shows),SHOW=patterns.length;
const actsOf=code=>[0,1,2,3].map(i=>+code.slice(i*2,i*2+2));
let demoOffset=0,sampleX=500,sampleRow=1;
const nowForShow=()=>Date.now()+demoOffset;
for(let k of Object.keys(palettes))by('palette').add(new Option(k,k));
for(let k of showNames)by('program').add(new Option(k,k));
by('program').add(new Option('Build my own','custom'));
for(let id of ['fx','act0','act1','act2','act3']){
 patterns.forEach(([name],i)=>by(id).add(new Option(name,String(i))));
}
by('fx').selectedIndex=1;
function writeActs(code){
 actsOf(code).forEach((fx,i)=>by('act'+i).selectedIndex=fx);
}
writeActs(shows[showNames[0]][0]);
function readHoliday(){
 let acts=[0,1,2,3].map(i=>String(by('act'+i).selectedIndex).padStart(2,'0')).join('');
 return {fx:by('program').value==='single'?by('fx').selectedIndex:SHOW,tempo:+by('tempo').value,span:+by('span').value,acts,
 colors:[0,1,2].map(i=>by('c'+i).value.slice(1)).join('')};
}
function editSequence(open){
 by('acts').hidden=!open;by('editActs').setAttribute('aria-expanded',String(open));
 by('editActs').textContent=open?'Hide sequence':'Edit sequence';
}
function showProgress(s,t){
 if(s.fx!==SHOW)return;
 let duration=s.tempo*6,part=Math.floor(t/duration)%4,f=(t%duration)/duration;
 let label='Part '+(part+1)+' · '+patterns[actsOf(s.acts)[part]][0];
 if(by('partTitle').textContent!==label){
   by('partTitle').textContent=label;
   by('playlist').querySelectorAll('.segments span').forEach((el,i)=>el.className=i===part?'active':i<part?'done':'');
 }
 by('playlist').style.setProperty('--advance',(f*100).toFixed(1)+'%');
}
function flameLabel(value){
 return (value>0?'+':'')+value+'%';
}
function showFlame(){
 const value=+by('flameAmount').value;
 by('flameControl').hidden=by('mode').selectedIndex!==0;
 by('flamePct').textContent=flameLabel(value);
 by('flameAmount').setAttribute('aria-valuetext',value===-100?'Still':value===0?'Original':flameLabel(value)+' from original');
}
function refreshPanel(){
 showFlame();
 by('fest').hidden=by('mode').selectedIndex!==5;
 const s=readHoliday(),suite=s.fx===SHOW;
 by('patternPick').hidden=suite;by('playlist').hidden=!suite;
 by('skipAct').hidden=!offlineDemo;
 by('secs').textContent=(s.tempo/1000).toFixed(1)+' s';
 by('tempo').disabled=s.fx===0;
 by('duration').textContent=(s.tempo*24/1000).toFixed(1)+' s loop';
 by('effectNote').textContent=suite?actsOf(s.acts).map(i=>patterns[i][0]).join(' → '):patterns[s.fx][1];
 for(let i=1;i<3;i++)by('c'+i).disabled=i>=s.span;
 by('palette').value=Object.keys(palettes).find(k=>palettes[k].length===s.span&&s.colors.startsWith(palettes[k].join('')))||'Custom';
 showProgress(s,nowForShow());
}
function setHoliday(s){
 by('flameAmount').value=s.flicker??50;
 if(s.colors&&/^[0-9a-fA-F]{18}$/.test(s.colors)){
  for(let i=0;i<3;i++)by('c'+i).value='#'+s.colors.slice(6*i,6*i+6);
  if(/^(?:[01][0-9]){4}$/.test(s.acts||''))writeActs(s.acts);
  if(s.fx===SHOW){
   by('program').value=showNames.find(k=>shows[k][0]===s.acts&&palettes[shows[k][1]].length===s.span&&s.colors.toLowerCase().startsWith(palettes[shows[k][1]].join('')))||'custom';
  }else{
   by('program').value='single';by('fx').selectedIndex=s.fx;
  }
  by('tempo').value=s.tempo;by('span').value=s.span;
 }
 refreshPanel();
}
function usePalette(name){
 let p=palettes[name];if(!p.length)return;
 by('span').value=p.length;
 p.forEach((c,i)=>by('c'+i).value='#'+c);
}
function chooseProgram(name){
 by('program').value=name;
 if(shows[name]){
   let [code,palette,tempo]=shows[name];
   writeActs(code);usePalette(palette);by('tempo').value=tempo;
   if(offlineDemo)demoOffset=-(Date.now()%(tempo*24));
 }
 editSequence(name==='custom');refreshPanel();holidayEdit();
}
function cycleShow(delta){
 let k=showNames.indexOf(by('program').value);
 if(k<0)k=delta>0?-1:0;
 chooseProgram(showNames[(k+delta+showNames.length)%showNames.length]);
}
by('program').onchange=()=>chooseProgram(by('program').value);
by('nextShow').onclick=()=>cycleShow(1);
by('backShow').onclick=()=>cycleShow(-1);
by('editActs').onclick=()=>editSequence(by('acts').hidden);
by('skipAct').onclick=()=>{
 if(!offlineDemo)return;
 let d=+by('tempo').value*6;
 demoOffset+=d-nowForShow()%d;refreshPanel()
};
by('palette').onchange=()=>{usePalette(by('palette').value);refreshPanel();holidayEdit()};
for(let id of ['fx','span','tempo','c0','c1','c2','act0','act1','act2','act3'])by(id).oninput=()=>{
 if(id.startsWith('act'))by('program').value='custom';
 refreshPanel();holidayEdit()
};
function sampleColor(s,t,lane,x=500,row=1){
 if(s.fx!==20)return renderColor(s,s.fx,t,lane,x,row).map(Math.round);
 const duration=6*s.tempo,part=Math.floor(t/duration)%4,here=t%duration,fade=Math.floor(s.tempo/2);
 const ids=actsOf(s.acts);
 const base=renderColor(s,ids[part],here,lane,x,row);
 if(here<duration-fade)return base.map(Math.round);
 const next=renderColor(s,ids[(part+1)%4],0,lane,x,row);
 const f=ease((here-(duration-fade))/fade);
 return base.map((c,i)=>Math.round(c+(next[i]-c)*f));
}
function ease(v){v=Math.max(0,Math.min(1,v));return v*v*(3-2*v)}
function spot(d,w){return 1-ease(Math.abs(d)/w)}
function wave(v){return .5+.5*Math.cos(2*Math.PI*v)}
function seedFor(tick,offset,lane){
 let seed=(Math.imul(tick,2654435761)+offset*7919+lane*1033)>>>0;
 seed=Math.imul(seed^(seed>>>16),0x7feb352d);
 return (seed^(seed>>>15))>>>0;
}
function renderColor(s,fx,t,lane,offset,row){
 const period=s.tempo,n=s.span;
 if(fx===5)t+=6*period-Math.floor(period*offset*2/1000)-Math.floor(period*lane/6);
 const tick=Math.floor(t/period),p=t%period/period;
 const x=.00094*offset+.03*lane,z=(tick%6+p)/6,q=(tick%3+p)/3,v=(tick%2+p)/2;
 let i=tick%n,f=0,b=1;
 switch(fx){
  case 0:i=lane%n;break;
  case 1:b=p<.64?1:0;break;
  case 2:break;
  case 3:f=ease(p);break;
  case 4:i=(i+n-lane%n)%n;b=tick%3===lane?1:.18;break;
  case 5:f=ease(p);b=.24+.76*Math.sin(Math.PI*p);break;
  case 6:{
    const seed=seedFor(tick,offset,lane);
    i=(lane+seed%n)%n;b=.22+.78*Math.pow(Math.sin(Math.PI*p),2+seed%5);break;
  }
  case 7:i=Math.floor(tick/2)%n;b=.12+.88*wave(v-.5);f=ease(5*v-4);break;
  case 8:i=lane%n;b=.09+.91*spot(1-Math.cos(2*Math.PI*q)-lane,1.16);break;
  case 9:i=Math.floor(tick/2)%n;b=.07+.93*spot(v-(lane===1?.29:.61),.39);break;
  case 10:{
    let d=q*1.56-.14-x;
    i=Math.floor(tick/3)%n;f=ease(d*3);b=.045+.955*spot(d,d<0?.16:.45);break;
  }
  case 11:{
    let d=2*Math.abs(x-.5);
    i=Math.floor(tick/3)%n;f=ease(d);b=.09+.91*spot(1.7*q-.32-d,.39);break;
  }
  case 12:i=(row+1)%n;b=.13+.87*wave(v+(row%2)*.5);break;
  case 13:{
    let delay=(seedFor(1,offset,lane)%1000)*.00052;
    i=lane%n;b=.055+.945*spot(1.66*q-.15-delay-(3-row)*.26,.245);break;
  }
  case 14:{
    let burst=Math.floor(tick/3)%3,dx=Math.abs(x-[.28,.72,.5][burst]);
    let launch=spot(dx,.19)*spot(q-(.07+.135*row),.12);
    let age=q-.32-.49*dx-.055*Math.abs(row-2);
    let spark=spot(age-.106,.205),shimmer=.6+.4*wave(age*3+.23*lane+1.4*x);
    i=(burst+lane)%n;f=ease(age*4);b=.04+.96*Math.max(launch,spark*shimmer);break;
  }
  case 15:{
    let a=(z+1-.7*x+.12*row)*n;
    i=Math.floor(a)%n;f=ease(a-Math.floor(a));
    b=.35+.65*wave(2*z+1.3*x-.18*row);break;
  }
  case 16:{
    let group=Math.floor(offset*.005+.5)+lane;
    i=group%n;b=.14+.86*wave(q-group/3);break;
  }
  case 17:{
    const seed=seedFor(7,offset,lane),a=z+(seed%1000)*.001;
    i=(seed>>>12)%n;b=.035+.965*Math.pow(wave(a),6)*(.6+.4*wave(3*a));break;
  }
  case 18:i=Math.floor(tick/2)%n;b=.12+.88*Math.max(spot(v-.2,.18),.73*spot(v-.51,.17));break;
  case 19:i=Math.floor(tick/2)%n;f=ease((v-.62*x)/.38);
          if(n===1)b=.23+.77*(Math.floor(tick/2)%2?1-f:f);break;
 }
 const ch=(idx,k)=>parseInt(s.colors.slice(idx*6+2*k,idx*6+2*k+2),16);
 return [0,1,2].map(k=>(ch(i,k)*(1-f)+ch((i+1)%n,k)*f)*b);
}
function sampleLamps(t){
 if(by('fest').hidden)return;
 let s=readHoliday();showProgress(s,t);
 by('sample').querySelectorAll('b').forEach((e,i)=>e.style.color='rgb('+sampleColor(s,t,i,sampleX,sampleRow)+')');
}

function holidayEdit(){}
el('shows').onclick=()=>{el('mode').selectedIndex=5;chooseProgram(showNames[0])};
el('flameAmount').oninput=showFlame;
el('mode').onchange=refreshPanel;
el('play').onclick=()=>update({...readHoliday(),mode:5,level:el('val').value,play:1},'Show saved and running.');
setInterval(()=>{
 if(document.hidden)return;
 const t=Date.now();sampleLamps(t);
 const s=displayState;
 el('lamps').querySelectorAll('i').forEach((e,i)=>{
  if(s.test||s.on&&s.mode===5){
   let col=s.test?[[0,235,45],[255,28,18],[27,110,255]][i]:sampleColor(s,t,i,sampleX,sampleRow);
   e.style.setProperty('--flame','rgb('+col+')');
  }else e.style.removeProperty('--flame');
 });
},65);
el('form').onsubmit=e=>{e.preventDefault();update({...readHoliday(),mode:el('mode').selectedIndex,level:el('val').value,flicker:el('flameAmount').value,auto:+el('auto').checked,off:el('off').value},'Settings saved on the controller.')};
update();setInterval(()=>update(),4000);
</script></html>)glow";
