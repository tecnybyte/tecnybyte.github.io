/* TECNYBYTE — ventanas de proyecto dentro de proyectos.html.
   Tarjeta: data-open="id"  ·  Ventana: <div class="pw" id="id" hidden>. La URL #id abre esa ventana. */
(function(){
  var cur=null,lastFocus=null,root=document.documentElement;
  function find(id){var el=id&&document.getElementById(id);return el&&el.classList.contains('pw')?el:null}
  function show(w){
    if(cur===w)return;if(cur)hide(true);
    lastFocus=document.activeElement;cur=w;w.hidden=false;root.classList.add('pw-lock');
    w.querySelector('.pw-panel').scrollTop=0;var c=w.querySelector('.pw-close');if(c)c.focus({preventScroll:true});
  }
  function hide(silent){
    if(!cur)return;var w=cur;cur=null;w.hidden=true;root.classList.remove('pw-lock');
    document.dispatchEvent(new CustomEvent('projectwindow:close',{detail:{id:w.id}}));
    if(!silent&&lastFocus&&lastFocus.focus)lastFocus.focus({preventScroll:true});
  }
  function open(id){var w=find(id);if(!w)return;show(w);if(location.hash!=='#'+id)history.pushState(null,'','#'+id)}
  function close(){if(!cur)return;hide();if(location.hash)history.pushState(null,'',location.pathname+location.search)}
  document.addEventListener('click',function(e){
    var o=e.target.closest('[data-open]');
    if(o){if(e.target.closest('a')&&!e.target.closest('a[data-open]'))return;e.preventDefault();open(o.dataset.open);return}
    if(e.target.closest('[data-close]'))close();
  });
  document.addEventListener('keydown',function(e){
    if(e.key==='Escape')close();
    if(e.key==='Tab'&&cur){var f=cur.querySelectorAll('a[href],button,input,select,textarea,[tabindex]:not([tabindex="-1"])');f=Array.prototype.filter.call(f,function(x){return !x.disabled&&x.offsetParent!==null});if(!f.length)return;var a=f[0],z=f[f.length-1];if(e.shiftKey&&document.activeElement===a){e.preventDefault();z.focus()}else if(!e.shiftKey&&document.activeElement===z){e.preventDefault();a.focus()}}
  });
  function fromHash(){var w=find(location.hash.slice(1));if(w)show(w);else hide(true)}
  window.addEventListener('hashchange',fromHash);fromHash();
})();
