# Cuali

<p align="center">
  <img src="icons/hicolor/scalable/apps/org.cuali.CualiGTK.svg" alt="Cuali Logo" width="128"/>
</p>

<p align="center">
  <a href="https://opensource.org/licenses/BSD-3-Clause"><img src="https://img.shields.io/badge/Licencia-BSD_3--Clause-blue.svg" alt="License"></a>
  <img src="https://img.shields.io/badge/Plataforma-Linux-lightgrey.svg" alt="Platform">
  <img src="https://img.shields.io/badge/GTK-4.0-green.svg" alt="GTK4">
</p>

<p align="center">
  <em>Una herramienta nativa y rápida de análisis cualitativo de datos para el escritorio Linux.</em><br>
  <a href="README.md">Leer en Inglés</a>
</p>

---

Cuali es una herramienta de escritorio para el análisis cualitativo de datos, inspirada en [Taguette](https://www.taguette.org/). Está construida con C y GTK4/libadwaita y trabaja con proyectos SQLite locales en Linux.

## Captura de Pantalla

![Cuali Vista de Resultados](assets/results_dark.png)
*Vista de resultados de Cuali en modo oscuro, mostrando frecuencias de etiquetas y sus resaltados asociados.*

## Características

- **Gestión de Proyectos**: Crea nuevos proyectos o abre archivos `.sqlite3` existentes compatibles con el esquema de Taguette.
- **Historial Reciente**: Acceso rápido a tus últimos trabajos directamente desde la pantalla de bienvenida.
- **Importación de Documentos**: Soporte completo para importar archivos de texto plano, con soporte para PDF mediante Poppler.
- **Edición en Vivo**: Corrige errores de transcripción directamente en la aplicación utilizando el modo de edición integrado.
- **Codificación y Resaltado Avanzado**: Selecciona texto y asigna etiquetas con un sistema de resaltado persistente optimizado para modos claro y oscuro.
- **Popover Interactivo de Etiquetas**: Haz clic en cualquier resaltado para abrir un popover dinámico para:
  - Ver las etiquetas asignadas actualmente.
  - Crear y asignar nuevas etiquetas sobre la marcha.
  - Activar o desactivar etiquetas para resaltados específicos.
- **Análisis de Resultados**: Una interfaz unificada de vista dividida de citas agrupadas por etiqueta, con estadísticas de frecuencia ordenadas automáticamente.
- **Nubes de Palabras y Mapas de Frecuencia**: Generación visual de frecuencias de palabras filtradas por listas de palabras vacías (*stopwords*) estándar y citables académicamente (utilizando los diccionarios oficiales de NLTK para español e inglés).
- **Exportación Temática**: Genera un "Libro de temas" (Codebook) en formato Markdown de manera instantánea utilizando la CLI, ideal para reportes metodológicos.
- **Privacidad Total**: Tus datos te pertenecen. Todo se almacena localmente en una base de datos SQLite sin dependencias en la nube.

## Galería

| Vista de Documentos (Oscuro) | Vista de Documentos (Claro) |
| :---: | :---: |
| ![Documentos Oscuro](assets/docs_dark.png) | ![Documentos Claro](assets/docs_light.png) |

| Vista de Resultados (Claro) |
| :---: |
| ![Resultados Claro](assets/results_light.png) |

## Requisitos

Para compilar y ejecutar Cuali, necesitas tener instaladas las siguientes librerías de desarrollo en tu sistema:

- **GTK 4**
- **Libadwaita 1**
- **SQLite 3**
- **Poppler GLib**

### Instalación por Distribución

**Debian / Ubuntu:**
```bash
sudo apt install libgtk-4-dev libadwaita-1-dev libsqlite3-dev libpoppler-glib-dev
```

**Fedora:**
```bash
sudo dnf install gtk4-devel libadwaita-devel sqlite-devel poppler-glib-devel
```

**Arch Linux:**
```bash
sudo pacman -S gtk4 libadwaita sqlite poppler-glib
```

**Windows / macOS (En prueba):**
Ya están disponibles versiones experimentales para pruebas. Puedes descargar los últimos instaladores desde la página de [Releases](https://github.com/diegoveraniego/cuali-gtk/releases).

## Compilación y Uso

Construir Cuali es sencillo. Clona el repositorio y ejecuta:

```bash
make
```

Esto generará el binario ejecutable `cuali-gtk`. Para iniciar la aplicación:

```bash
./cuali-gtk
```

(Opcional) Para limpiar los archivos compilados, ejecuta `make clean`.

## Cómo Usar

1. **Crear un Nuevo Proyecto**: Haz clic en "Crear nuevo proyecto" en la pantalla de bienvenida y elige una ubicación para guardar tu base de datos `.sqlite3`.
2. **Importar Documentos**: Navega a la pestaña "Documentos", haz clic en el botón "+" (Añadir) y selecciona tus archivos `.txt` o `.pdf`.
3. **Codificar Texto**: Resalta el texto que deseas codificar. Aparecerá un popover que te permitirá seleccionar una etiqueta existente o crear una nueva.
4. **Interactuar con Resaltados**: Haz clic en cualquier fragmento resaltado para ver las etiquetas asignadas, añadir nuevas o eliminar las existentes.
5. **Analizar Resultados**: Ve a la pestaña "Resultados" para ver todas las citas agrupadas por etiquetas, junto con un desglose de frecuencias.

## Arquitectura y Decisiones de Diseño

- **¿Por qué C + GTK4?** Para el análisis de datos, el rendimiento es clave. C proporciona una baja huella de memoria y una ejecución rápida. GTK4 garantiza madurez, fiabilidad e integración nativa con el ecosistema GNOME.
- **¿Por qué SQLite?** Una base de datos embebida y sin servidor es el ajuste perfecto para una aplicación de escritorio que respeta la privacidad.
- **¿Por qué Libadwaita?** Proporciona componentes de interfaz de usuario modernos, accesibles y altamente pulidos que se sienten como en casa en los escritorios Linux modernos.

### Integración con GNOME y Plasma

Cuali detecta Plasma/KDE mediante `XDG_CURRENT_DESKTOP` y solicita la decoración del sistema con `GTK_CSD=0` antes de iniciar GTK. Así, KWin puede dibujar su barra de título. La barra interior de Cuali conserva la navegación y las acciones de investigación, pero oculta los botones de ventana duplicados; la pantalla inicial prescinde de su barra vacía. En GNOME se mantiene la barra integrada de libadwaita. Esto conserva la ventana y los diálogos adaptativos existentes. El resultado final depende de si el gestor de ventanas admite decoraciones del sistema para aplicaciones GTK; es necesario comprobarlo en una sesión Plasma real.

Alacritty negocia las decoraciones directamente con Wayland y dibuja una alternativa cuando el compositor no las ofrece. Cuali usa la opción de GTK para acercarse al mismo comportamiento, porque su ventana y sus diálogos dependen de libadwaita.

Para probar ambos modos: `CUALI_DECORATIONS=system ./cuali-gtk` o `CUALI_DECORATIONS=client ./cuali-gtk`. Una variable `GTK_CSD` ya definida tiene prioridad sobre la detección automática; `CUALI_DECORATIONS` tiene prioridad sobre ambas. Los íconos se incluyen como recursos para que las acciones sigan visibles aunque el tema de Plasma no proporcione alguno de sus nombres.

### Integridad de las citas

Los desplazamientos de los fragmentos se guardan en bytes UTF-8 del texto visible. Si el texto de un documento cambia fuera de Cuali y una cita deja de coincidir con su posición guardada, Cuali no dibuja el resaltado sobre otro texto y muestra el número de fragmentos desalineados en la barra de estado. La cita original sigue disponible en Resultados. Los fragmentos cuyo código ya no existe aparecen allí como **«Sin código asignado»** para que no desaparezcan del análisis.

La estadística **«Texto citado»** suma los bytes UTF-8 de las citas guardadas, incluidos los solapamientos. No representa el porcentaje único de texto codificado.

Las operaciones de borrado y fusión de códigos usan transacciones: un error de SQLite revierte la operación completa. Puedes ejecutar las pruebas con `make test`. Trabaja sobre una copia de tu base si estás ensayando cambios en un proyecto de investigación.

Las exportaciones de citas y libro de códigos conservan el texto literal y las descripciones. La tabla temática se genera como HTML y cuenta cada cita una vez por tema, incluso cuando tiene varios subcódigos de ese tema. Los códigos sin barra `/` cuentan como temas propios.

## Estructura del Proyecto

```plaintext
cuali-gtk/
├── src/
│   ├── main.c           # Punto de entrada de la aplicación
│   ├── window.c         # GUI y lógica principal
│   ├── database.c       # Operaciones de SQLite
│   └── importer.c       # Procesamiento de importación de documentos
├── include/
│   ├── window.h
│   ├── database.h
│   └── importer.h
├── Makefile             # Configuración de construcción
└── README.md
```

## Hoja de Ruta

- [ ] Corregir problemas de UI y mejorar la estabilidad del diseño
- [ ] Implementar sistema de filtrado en la vista de resultados
- [ ] Mejorar el rendimiento al cargar documentos extremadamente largos
- [ ] Añadir soporte para exportación (Excel, CSV)
- [ ] Soporte multi-idioma (i18n)
- [ ] Temas personalizables

## Estado del Proyecto y Pruebas (Beta Testers)

Este proyecto está en **desarrollo activo y experimental**. Si deseas colaborar, nos sería de enorme ayuda contar con **personas que prueben la aplicación** (especialmente en diferentes distribuciones de Linux, Windows y macOS) y reporten cualquier fallo o sugerencia.

Para probar la **compatibilidad con Taguette**:
1. Crea un proyecto en Taguette e impórtale algunos documentos y códigos.
2. Abre la base de datos `.sqlite3` generada directamente en **Cuali** y verifica que las citas y etiquetas se muestren correctamente. También puedes hacerlo a la inversa.

## Declaración del Creador

Cuali no es el trabajo de un programador profesional. Ha sido diseñado y construido con mucho respeto por la comunidad académica y científica, con el único fin de aportar una alternativa libre (FOSS) y ligera para quienes no pueden costear licencias corporativas caras. En un futuro, conforme el creador adquiera mayor dominio en la programación, se contempla realizar una reescritura desde cero para optimizar el rendimiento de la aplicación.

## Contribuciones y Soporte

Las contribuciones son bienvenidas. Si encuentras un error, tienes una solicitud de función o deseas contribuir con código, no dudes en abrir un issue o enviar un Pull Request.

---

Desarrollado por Diego (2026).

Construido con ❤️.

Inspirado en Taguette. Distribuido bajo la Licencia BSD de 3 Cláusulas.
