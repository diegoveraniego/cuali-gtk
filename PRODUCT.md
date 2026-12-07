# Cuali — producto

<!-- impeccable:product-schema 1 -->

## Platform

Escritorio Linux nativo (GTK 4 y libadwaita). El esquema de plataformas de Impeccable no contempla Linux de escritorio; se registra la plataforma real para evitar decisiones de diseño equivocadas.

## Users

Investigadores cualitativos que trabajan en español. Su tarea principal es leer documentos, seleccionar fragmentos, asignar códigos y conservar notas analíticas para revisar la evidencia después.

## Product Purpose

Cuali permite organizar y analizar documentos cualitativos en un proyecto local. Una sesión de trabajo debe poder seguir el trayecto documento → cita → código → memo → resultados sin perder el vínculo con el texto original. Cuando haya que elegir entre velocidad y seguridad de los datos, tiene prioridad la fidelidad de citas, códigos y memos.

## Operating Context

- Un proyecto se guarda en un archivo SQLite local.
- La interfaz principal ofrece información del proyecto, documentos, revisión de citas, resultados, gestor de códigos y visualizaciones.
- Se importan archivos de texto y PDF. El contenido de documentos y citas puede incluir información sensible de una investigación.
- La aplicación se usa en escritorios Linux, incluidos GNOME y Plasma. La ventana principal usa `AdwApplicationWindow` y `AdwHeaderBar`. En GNOME se presenta la barra integrada; en Plasma se solicita la decoración del gestor de ventanas y la barra interna conserva las acciones de investigación.

## Capabilities and Constraints

- Una cita conserva su fragmento original, sus posiciones en bytes UTF-8, sus códigos y su memo.
- Los códigos pueden tener rutas jerárquicas y colores. Una cita puede pertenecer a varios códigos.
- La vista de resultados permite recuperar citas y filtrarlas por código o texto.
- Hay una interfaz de línea de comandos para automatización y exportación.
- Las citas cuyos offsets ya no coinciden con el documento requieren revisión humana; no deben reubicarse automáticamente por similitud.
- El repositorio describe compatibilidad con proyectos de Taguette. Su alcance exacto sigue pendiente de verificación sistemática.
- El soporte de interfaz para otros idiomas y la adaptación visual a otros escritorios son decisiones de implementación pendientes.

## Evidence on Hand

- El código de la aplicación, sus capturas y la documentación están en este repositorio.
- Existe una base de demostración de una investigación real fuera del repositorio. Es material privado: no se copia, modifica, publica ni incorpora a pruebas automáticas.
- No hay mediciones de usabilidad, rendimiento o compatibilidad suficientes para hacer promesas cuantitativas.

## Product Principles

1. Preservar la trazabilidad entre documento, cita, código y memo.
2. Mostrar los datos dudosos para revisión en vez de ocultarlos o corregirlos sin aviso.
3. Mantener las tareas de lectura y codificación claras, accesibles y prácticas.
4. Respetar el carácter local y privado de los proyectos de investigación.
