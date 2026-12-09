document.addEventListener('DOMContentLoaded',()=>{
 const menu=document.getElementById('menuToggle'),nav=document.getElementById('navMenu');
 if(menu&&nav){menu.addEventListener('click',()=>{const open=nav.classList.toggle('open');menu.setAttribute('aria-expanded',String(open));menu.setAttribute('aria-label',open?'Cerrar menú':'Abrir menú')});nav.querySelectorAll('a').forEach(a=>a.addEventListener('click',()=>{nav.classList.remove('open');menu.setAttribute('aria-expanded','false')}))}
 const progress=document.getElementById('scroll-progress');
 const update=()=>{if(!progress)return;const max=document.documentElement.scrollHeight-innerHeight;progress.style.width=(max>0?scrollY/max*100:0)+'%'};
 addEventListener('scroll',update,{passive:true});update();
 const reveal=document.querySelectorAll('.reveal');
 if('IntersectionObserver'in window){const io=new IntersectionObserver(entries=>entries.forEach(e=>{if(e.isIntersecting){e.target.classList.add('in');io.unobserve(e.target)}}),{threshold:.12});reveal.forEach(el=>io.observe(el))}else reveal.forEach(el=>el.classList.add('in'));
 const counters=document.querySelectorAll('[data-count]');
 if('IntersectionObserver'in window){const co=new IntersectionObserver(entries=>entries.forEach(e=>{if(!e.isIntersecting)return;const el=e.target,end=Number(el.dataset.count)||0;if(el.dataset.plain){el.textContent=end;co.unobserve(el);return}const start=performance.now(),duration=1100;function tick(now){const p=Math.min((now-start)/duration,1);el.textContent=Math.round(end*(1-Math.pow(1-p,3))).toLocaleString('es-MX');if(p<1)requestAnimationFrame(tick)}requestAnimationFrame(tick);co.unobserve(el)}),{threshold:.5});counters.forEach(el=>co.observe(el))}

 // Portfolio filters: accessible, client-side and dependency-free.
 const filterButtons=document.querySelectorAll('.filter-chip');
 const projectCards=document.querySelectorAll('.maker-project-card');
 filterButtons.forEach(button=>button.addEventListener('click',()=>{
   const selected=button.dataset.filter;
   filterButtons.forEach(item=>{const active=item===button;item.classList.toggle('active',active);item.setAttribute('aria-pressed',String(active))});
   projectCards.forEach(card=>{card.hidden=selected!=='all'&&card.dataset.category!==selected});
 }));
 filterButtons.forEach(button=>button.setAttribute('aria-pressed',String(button.classList.contains('active'))));

});
let inputA=0,inputB=0;
function toggleInput(channel){if(channel==='A')inputA=1-inputA;else if(channel==='B')inputB=1-inputB;const a=document.getElementById('val-a'),b=document.getElementById('val-b');if(a)a.textContent=inputA;if(b)b.textContent=inputB;updateGate('not-output',1-inputA,'led-not');updateGate('and-output',inputA&&inputB?1:0,'led-and');updateGate('or-output',inputA||inputB?1:0,'led-or')}
function updateGate(output,value,led){const box=document.getElementById(output);if(box){const strong=box.querySelector('strong,span');if(strong)strong.textContent=value}const light=document.getElementById(led);if(light)light.classList.toggle('active',!!value)}
