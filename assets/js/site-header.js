/* TECNYBYTE — menú del encabezado (hamburguesa en móvil). Se carga en todas las páginas. */
(function(){
  function init(){
    var btn=document.getElementById('menuToggle'),nav=document.getElementById('navMenu');
    if(!btn||!nav||btn.dataset.bound)return;btn.dataset.bound='1';
    function set(open){nav.classList.toggle('open',open);btn.setAttribute('aria-expanded',String(open));btn.setAttribute('aria-label',open?'Cerrar menú':'Abrir menú')}
    btn.addEventListener('click',function(e){e.stopPropagation();set(!nav.classList.contains('open'))});
    nav.addEventListener('click',function(e){if(e.target.closest('a'))set(false)});
    document.addEventListener('click',function(e){if(!nav.contains(e.target)&&!btn.contains(e.target))set(false)});
    document.addEventListener('keydown',function(e){if(e.key==='Escape')set(false)});
    window.addEventListener('resize',function(){if(window.innerWidth>980)set(false)});
  }
  if(document.readyState==='loading')document.addEventListener('DOMContentLoaded',init);else init();
})();
