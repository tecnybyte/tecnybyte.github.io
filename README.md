

## Proyectos (proyectos.html)

- El catálogo está en `proyectos.html`. Cada proyecto se abre como una ventana dentro de la misma página (tarjeta con `data-open="id"` y ventana `<div class="pw" id="id">`). La URL `proyectos.html#id` abre esa ventana directamente.
- Para agregar uno: abre `plantilla-proyecto.html`, copia la tarjeta al catálogo y la ventana dentro de `<main>`, y cambia `mi-proyecto` por tu id. El archivo `assets/js/project-windows.js` hace el resto.
- Archivos del Christmas Player: `assets/proyectos/navidad-reproductor/` (código), `assets/img/proyectos/` (diagrama), `assets/js/navidad-player.js` y `navidad-data.js` (simulador).
- El menú de todas las páginas vive en `assets/css/site-header.css` y `assets/js/site-header.js`. Si agregas una página, copia el bloque `<header class="site-header">` de otra.
