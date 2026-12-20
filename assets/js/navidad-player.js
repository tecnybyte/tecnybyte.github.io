/* TECNYBYTE Christmas Player — simulador web del código del ESP32.
   Las notas y letras vienen de navidad-data.js (extraídas del .ino). */
(function(){
  var songs=window.NAVIDAD_SONGS||[];
  var oledEl=document.getElementById('oled'),lcdEl=document.getElementById('lcd');
  if(!songs.length||!oledEl||!lcdEl)return;
  var ctx2d=oledEl.getContext('2d'),logEl=document.getElementById('serialLog'),stateEl=document.getElementById('deviceState');
  var listEl=document.getElementById('playlist'),volEl=document.getElementById('vol');
  var reduce=window.matchMedia&&matchMedia('(prefers-reduced-motion: reduce)').matches;
  var ICONS=['❄','♣','★','♪','■','♥','¶','▲']; /* iconos del LCD (caracteres 0-7 del .ino) */
  var ac=null,master=null,osc=null,gain=null;
  var playing=false,cur=-1,sel=0,t0=0,timeline=[],total=0,lyric=-1,iconFrame=0,frame=0,lastAnim=0,raf=0;

  /* ---------- Monitor Serial ---------- */
  function log(t){logEl.textContent+=t+'\n';logEl.scrollTop=logEl.scrollHeight}
  function menu(){log('====================================');log('      TECNYBYTE CHRISTMAS PLAYER');log('====================================');songs.forEach(function(s,i){log((i+1)+'. '+s.title)});log('Escribe un numero y pulsa ENTER:')}

  /* ---------- LCD 16x2 ---------- */
  function pad(t){t=String(t).slice(0,15);while(t.length<15)t+=' ';return t}
  function lcd(icon1,l1,icon2,l2){lcdEl.textContent=ICONS[icon1]+pad(l1)+'\n'+ICONS[icon2]+pad(l2)}
  function showLyrics(l1,l2){
    var s=songs[cur],second=s.iconB;
    if(iconFrame%3===1)second=6;if(iconFrame%3===2)second=7;
    lcd(s.iconA,l1,second,l2);iconFrame++;
  }
  function lcdIdle(){lcd(0,' Esperando...',4,' Monitor Serial')}

  /* ---------- OLED 128x64 (port de drawMascot) ---------- */
  function line(x1,y1,x2,y2){ctx2d.beginPath();ctx2d.moveTo(x1+.5,y1+.5);ctx2d.lineTo(x2+.5,y2+.5);ctx2d.stroke()}
  function disc(x,y,r){ctx2d.beginPath();ctx2d.arc(x+.5,y+.5,r,0,6.2832);ctx2d.fill()}
  function ring(x,y,r){ctx2d.beginPath();ctx2d.arc(x+.5,y+.5,r,0,6.2832);ctx2d.stroke()}
  function rrect(x,y,w,h,r){ctx2d.beginPath();ctx2d.roundRect?ctx2d.roundRect(x+.5,y+.5,w-1,h-1,r):ctx2d.rect(x+.5,y+.5,w-1,h-1);ctx2d.stroke()}
  function text(t,x,y){ctx2d.fillText(t,x,y)}
  function drawMascot(){
    var c=ctx2d;c.fillStyle='#000';c.fillRect(0,0,128,64);
    c.strokeStyle=c.fillStyle='#dbe8ff';c.lineWidth=1;c.font='8px "DM Mono",monospace';c.textBaseline='top';
    var b=frame===1?-3:frame===2?2:frame===3?-1:0;
    if(playing){text(frame%2?'*':'~',10,10);text(frame%2?'~':'*',105,15);text('MERRY',14,48);text('XMAS',91,48)}
    else{text('TECNYBYTE',29,5);text('READY!',37,54)}
    rrect(39,15+b,50,43,12);
    if(frame===3){line(49,32+b,57,32+b);line(70,32+b,78,32+b)}else{disc(53,31+b,3);disc(74,31+b,3)}
    if(frame===2)ring(64,43+b,5);else{line(59,43+b,64,46+b);line(64,46+b,69,43+b)}
    if(frame%2===0){line(39,32+b,25,23);line(89,32+b,103,23)}else{line(39,32+b,25,43);line(89,32+b,103,43)}
    line(51,58+b,46,63);line(77,58+b,82,63);
  }

  /* ---------- Audio (buzzer simulado con onda cuadrada) ---------- */
  function setMaster(){if(master)master.gain.value=(volEl.value/100)*0.12}
  function stopAudio(){try{if(osc){osc.stop();osc.disconnect()}if(gain)gain.disconnect()}catch(e){}osc=gain=null}
  function play(i){
    stopAudio();
    var AC=window.AudioContext||window.webkitAudioContext;
    if(AC&&!ac){ac=new AC();master=ac.createGain();master.connect(ac.destination)}
    if(ac){ac.resume();setMaster()}
    cur=i;sel=i;lyric=-1;iconFrame=0;playing=true;
    var s=songs[i],t=ac?ac.currentTime+.08:0;t0=t;timeline=[];
    if(ac){osc=ac.createOscillator();osc.type='square';gain=ac.createGain();gain.gain.value=0;osc.connect(gain);gain.connect(master);osc.start(t)}
    var at=0;
    s.notes.forEach(function(n){
      timeline.push(at);
      if(ac){var ts=t+at/1000;if(n[0]>0){osc.frequency.setValueAtTime(n[0],ts);gain.gain.setValueAtTime(1,ts);gain.gain.setValueAtTime(0,ts+n[1]*.88/1000)}else gain.gain.setValueAtTime(0,ts)}
      at+=n[1];
    });
    total=at;
    if(ac)osc.stop(t+total/1000+.05);
    lcd(s.iconA,'Preparando...',s.iconB,s.title);
    log('Reproduciendo: '+s.title);
    ui();cancelAnimationFrame(raf);raf=requestAnimationFrame(tick);
  }
  function finish(){
    stopAudio();playing=false;cur=-1;
    lcd(2,' Fin de cancion',4,' Elige otra');
    log('\nCancion finalizada.');menu();ui();
  }
  function stop(){if(!playing)return;finish()}

  function tick(now){
    if(playing){
      var el=(ac?ac.currentTime-t0:0)*1000;
      if(el>=total){finish()}
      else{
        var n=0;while(n+1<timeline.length&&timeline[n+1]<=el)n++;
        var s=songs[cur],cue=-1;
        for(var k=0;k<s.lyrics.length;k++)if(n>=s.lyrics[k][0])cue=k;
        if(cue>=0&&cue!==lyric){lyric=cue;showLyrics(s.lyrics[cue][1],s.lyrics[cue][2])}
      }
    }
    var iv=playing?130:550;
    if(now-lastAnim>=iv){lastAnim=now;if(playing||!reduce)frame=(frame+1)%4;drawMascot()}
    raf=requestAnimationFrame(tick);
  }

  /* ---------- UI ---------- */
  function ui(){
    stateEl.textContent=playing?'REPRODUCIENDO':'LISTO';
    Array.prototype.forEach.call(listEl.children,function(b,i){b.classList.toggle('is-playing',playing&&i===cur);b.setAttribute('aria-pressed',String(playing&&i===cur))});
  }
  songs.forEach(function(s,i){
    var b=document.createElement('button');b.type='button';b.className='track';
    b.innerHTML='<small>'+String(i+1).padStart(2,'0')+'</small><span></span><em>▶ SONANDO</em>';
    b.children[1].textContent=s.title;
    b.addEventListener('click',function(){play(i)});listEl.appendChild(b);
  });
  document.getElementById('btnPlay').addEventListener('click',function(){play(sel)});
  document.getElementById('btnStop').addEventListener('click',stop);
  volEl.addEventListener('input',setMaster);
  document.getElementById('serialForm').addEventListener('submit',function(e){
    e.preventDefault();var inp=document.getElementById('serialIn'),v=parseInt(inp.value,10);inp.value='';
    if(v>=1&&v<=songs.length)play(v-1);else{log('Opcion no valida.');menu()}
  });
  document.addEventListener('projectwindow:close',function(){stop()});
  document.addEventListener('visibilitychange',function(){if(document.hidden)stop()});

  log('TECNYBYTE CHRISTMAS PLAYER v2.0');log('Sistema iniciado. Selecciona una cancion.');menu();
  lcd(2,' TECNYBYTE',1,' Christmas v2');
  setTimeout(function(){if(!playing)lcdIdle()},1200);
  ui();drawMascot();raf=requestAnimationFrame(tick);
})();
