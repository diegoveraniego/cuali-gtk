---
name: Cuali
description: Interfaz de escritorio para análisis cualitativo
colors:
  blue-code: "#3584e4"
  code-fallback: "#77767b"
  memo-amber: "#e5a50a"
typography:
  body:
    fontFamily: "Inter, sans-serif"
    fontSize: "11pt"
    fontWeight: 400
    letterSpacing: "0.01em"
  quote:
    fontFamily: "Inter, sans-serif"
    fontSize: "1.1rem"
    lineHeight: 1.6
  label:
    fontFamily: "Inter, sans-serif"
    fontSize: "0.85rem"
rounded:
  small: "4px"
  badge: "6px"
  card: "12px"
spacing:
  compact: "8px"
  regular: "12px"
  card-inner: "20px"
  results-gutter: "24px"
components:
  result-card:
    rounded: "{rounded.card}"
    padding: "{spacing.card-inner}"
  code-badge:
    rounded: "{rounded.badge}"
    padding: "2px 10px"
  memo:
    rounded: "{rounded.small}"
    padding: "10px 14px"
---

# Design System: Cuali

## Overview

**Creative North Star: "Mesa de análisis clara"**

Cuali se usa para leer, codificar y revisar evidencia. Su interfaz debe dejar que el texto y las relaciones entre cita, código y memo sean fáciles de seguir. El tono elegido para el proyecto es el de una herramienta académica clara y práctica.

La estructura existente de GTK/libadwaita define la navegación y los controles. El refinamiento mantiene ese lenguaje nativo: superficies planas, separadores suaves y color reservado para selección, códigos y estados con significado. Los nombres de color de un código pertenecen a los datos del investigador y pueden variar entre proyectos.

**Key Characteristics:**

- Texto del documento como centro de la tarea.
- Navegación estable entre documentos, revisión, resultados y códigos.
- Estados visibles cuando una cita necesita revisión o hay cambios sin guardar.
- Integración con los colores semánticos del tema GTK en claro y oscuro.

## Colors

El carácter confirmado es azul funcional y colores de códigos. `blue-code` es el primer color de la paleta de códigos; `code-fallback` representa códigos sin color válido y `memo-amber` marca notas analíticas. No se aplican estos valores a todos los códigos: el color guardado en cada proyecto tiene prioridad.

Las superficies, el texto, la selección y los controles usan colores semánticos de GTK/libadwaita (`@window_bg_color`, `@view_bg_color`, `@accent_bg_color`, `@accent_fg_color`). Así conservan su contraste según el tema. Las insignias de código calculan texto negro o blanco según la luminosidad del color almacenado.

**The Evidence Color Rule.** El color identifica códigos y estados; nunca sustituye el texto del código ni su frecuencia.

## Typography

La interfaz usa Inter con respaldo sans-serif; el cuerpo del documento usa el tamaño `body`. Las citas en Resultados tienen un paso mayor y cursiva para distinguir el fragmento citado de sus metadatos. Los rótulos secundarios usan `label`. La fuente depende de su disponibilidad en el sistema; GTK emplea el respaldo cuando Inter no está instalada.

**The Reading Rule.** El fragmento citado conserva legibilidad y prioridad sobre las etiquetas y metadatos que lo acompañan.

## Layout

La ventana principal usa una barra de cabecera, navegación por vistas y paneles laterales para documentos, revisión y resultados. El área de lectura y la lista de citas se desplazan de forma independiente de sus filtros. `AdwOverlaySplitView` permite que el panel lateral se oculte cuando falta ancho; `AdwViewSwitcherBar` recibe la navegación cuando el título no tiene espacio.

En GNOME, la cabecera integrada contiene los controles de ventana. En Plasma, Cuali solicita la barra de título del gestor de ventanas: la cabecera interior conserva la navegación y las acciones, sin repetir los controles de ventana. La pantalla inicial omite su cabecera vacía en ese modo.

El ritmo observado es compacto en controles y listas, regular entre elementos relacionados, y amplio dentro de tarjetas de resultados y en los márgenes de esa lista. Los valores normativos reutilizados están en `spacing`.

## Elevation & Depth

La preferencia confirmada es una interfaz plana y ordenada con separadores suaves. Las tarjetas de resultados usan una superficie de lectura y un borde tenue; los memos usan un tinte ámbar y un borde completo. La profundidad no depende de sombras decorativas.

**The Quiet Surface Rule.** Un borde o cambio tonal basta para separar una cita del fondo; el contenido aporta la jerarquía.

## Shapes

Las citas usan esquinas suaves (`card`), los códigos un radio menor (`badge`) y las notas un radio discreto (`small`). Los controles principales conservan las formas y estados de libadwaita. El círculo de color junto a cada código es una pista adicional, no una sustitución del nombre.

## Components

### Cabecera y botones de icono

Los iconos simbólicos se incluyen en los recursos de la aplicación para que estén disponibles en GNOME y Plasma. Cada acción de icono debe tener nombre accesible y ayuda visible. El botón de edición cambia su nombre cuando pasa de editar a guardar y salir.

### Lista de documentos y códigos

El panel lateral agrupa búsqueda, documentos y códigos. Las rutas jerárquicas siguen siendo texto legible; el color es un indicador secundario. Los nombres largos se acortan visualmente sin alterar el valor almacenado.

### Tarjeta de resultado

El fragmento citado es el primer elemento. Código, documento y memo aparecen después. La tarjeta usa `result-card` y separación regular, sin elevarse visualmente sobre otras citas.

### Insignia de código

La insignia usa el color del código guardado, valida ese color antes de construir CSS y elige texto negro o blanco para mantener contraste. Su forma y relleno siguen `code-badge`.

### Memo

La nota analítica se presenta con tinte ámbar y borde completo. El contenido se muestra literalmente; ningún texto del investigador se interpreta como marcado.

## Do's and Don'ts

### Do:

- **Do** mantener visibles las citas desalineadas para revisión humana.
- **Do** usar nombres de acción claros en español junto a los iconos.
- **Do** respetar el tema claro u oscuro del escritorio mediante colores semánticos GTK.

### Don't:

- **Don't** tratar el color de un código como su único identificador.
- **Don't** ocultar cambios sin guardar durante la edición.
- **Don't** presentar la suma de bytes citados como porcentaje de cobertura del documento.
