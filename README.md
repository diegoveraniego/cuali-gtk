# Cuali

<p align="center">
  <img src="icons/hicolor/scalable/apps/org.cuali.CualiGTK.svg" alt="Cuali Logo" width="128"/>
</p>

<p align="center">
  <a href="https://opensource.org/licenses/BSD-3-Clause"><img src="https://img.shields.io/badge/License-BSD_3--Clause-blue.svg" alt="License"></a>
  <img src="https://img.shields.io/badge/Platform-Linux-lightgrey.svg" alt="Platform">
  <img src="https://img.shields.io/badge/GTK-4.0-green.svg" alt="GTK4">
</p>

<p align="center">
  <em>A fast, native qualitative data analysis tool for the Linux desktop.</em><br>
  <a href="README.es.md">Read in Spanish</a>
</p>

---

Cuali is a desktop tool for qualitative data analysis, inspired by [Taguette](https://www.taguette.org/). It is built with C and GTK4/libadwaita and works with local SQLite projects on Linux.

## Snapshot

![Cuali Results View](assets/results_dark.png)
*Cuali's results view in dark mode, displaying tag frequencies and their associated highlights.*

## Features

- **Project Management**: Create new projects or open existing `.sqlite3` files compatible with the Taguette schema.
- **Recent History**: Quick access to your latest work right from the welcome screen.
- **Document Import**: Full support for importing plain text files, with PDF support powered by Poppler.
- **Live Editing**: Correct transcription errors directly within the application using the integrated editing mode.
- **Advanced Coding & Highlighting**: Select text and assign tags with a persistent highlighting system perfectly optimized for both light and dark modes.
- **Interactive Tag Popover**: Click on any highlight to open a dynamic popover to:
  - View currently assigned tags.
  - Create and assign new tags on the fly.
  - Toggle tags on or off for specific highlights.
- **Automation & Scripting**: Includes `cuali-cli`, a headless CLI wrapper designed for shell scripts, external tools, and advanced workflows to automate tagging, append memos, and interact with your project seamlessly.
- **Results Analysis**: A unified, split-view interface of quotes grouped by tag, featuring frequency statistics sorted automatically.
- **Word Clouds & Frequency Maps**: Generate visual word frequencies filtered by standard, academically citable stopword lists (using official NLTK dictionaries for Spanish and English).
- **Thematic Export**: Generate a "Libro de temas" (Codebook) in Markdown instantly using the CLI, perfect for methodology reports.
- **Total Privacy**: Your data belongs to you. Everything is stored locally in an SQLite database with no cloud dependencies.

## Gallery

| Documents View (Dark) | Documents View (Light) |
| :---: | :---: |
| ![Documents Dark](assets/docs_dark.png) | ![Documents Light](assets/docs_light.png) |

| Results View (Light) |
| :---: |
| ![Results Light](assets/results_light.png) |

## Requirements

To compile and run Cuali, you need the following development libraries installed on your system:

- **GTK 4**
- **Libadwaita 1**
- **SQLite 3**
- **Poppler GLib**

### Installation by Distribution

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

**Windows / macOS (Testing):**
Experimental builds are now available for testing. You can download the latest installers from the [Releases](https://github.com/diegoveraniego/cuali-gtk/releases) page.

## Compilation & Usage

Building Cuali is straightforward. Clone the repository and run:

```bash
make
```

This will generate both the `cuali-gtk` GUI executable and the `cuali-cli` backend wrapper.

To start the graphical application:
```bash
./cuali-gtk
```

To use the CLI (useful for automation or custom scripting):
```bash
# Get project info
./cuali-cli info my_project.sqlite3

# Export a Markdown Codebook (Libro de temas)
./cuali-cli export-book my_project.sqlite3 > libro_de_temas.md
```

(Optional) To clean the compiled files, run `make clean`.

## How to Use

1. **Create a New Project**: Click on "Create new project" on the welcome screen and choose a location to save your `.sqlite3` database.
2. **Import Documents**: Navigate to the "Documents" tab, click the "+" (Add) button, and select your `.txt` or `.pdf` files.
3. **Code Text**: Highlight the text you want to code. A popover will appear allowing you to select an existing tag or create a new one.
4. **Interact with Highlights**: Click any highlighted snippet to see assigned tags, add new ones, or remove existing ones.
5. **Analyze Results**: Go to the "Results" tab to view all quotes grouped by tags, alongside a frequency breakdown.

## Architecture & Design Decisions

- **Why C + GTK4?** For data analysis, performance is key. C provides a low memory footprint and rapid execution. GTK4 ensures maturity, reliability, and native integration with the GNOME ecosystem.
- **Why SQLite?** An embedded, serverless database is the perfect fit for a privacy-respecting desktop application.
- **Why Libadwaita?** It provides modern, accessible, and highly polished UI components that feel right at home on modern Linux desktops.

### GNOME and Plasma integration

Cuali detects Plasma/KDE through `XDG_CURRENT_DESKTOP` and requests system decorations with `GTK_CSD=0` before GTK starts. KWin can then draw its own title bar. Cuali keeps its navigation and research actions in the inner toolbar, while hiding duplicate window controls; the welcome screen omits its empty toolbar. GNOME retains libadwaita's integrated title bar. This keeps the existing window and adaptive dialogs. The final appearance depends on the window manager's support for system decorations on GTK windows and should be checked in a real Plasma session.

Alacritty negotiates decorations directly with Wayland and draws a fallback when the compositor does not provide them. Cuali uses GTK's setting for a similar result because its window and dialogs depend on libadwaita.

To try either mode, run `CUALI_DECORATIONS=system ./cuali-gtk` or `CUALI_DECORATIONS=client ./cuali-gtk`. An existing `GTK_CSD` setting takes precedence over automatic desktop detection; `CUALI_DECORATIONS` takes precedence over both. Icon names have bundled fallbacks so actions remain visible when the Plasma icon theme lacks them.

### Quote integrity

Highlight offsets are UTF-8 byte positions in rendered text. If a document is changed outside Cuali and a saved quote no longer matches its stored position, Cuali does not draw the highlight over different text; the status bar shows the number of misaligned highlights. The saved quote remains available in Results. Highlights whose code no longer exists appear there as **“Sin código asignado”** instead of disappearing.

The **“Texto citado”** statistic sums UTF-8 bytes across saved quotes, including overlaps. It is not a unique coded-text coverage percentage.

Code deletion and merging use transactions, so a SQLite error rolls back the entire operation. Run `make test` for database tests. Use a copy of your research database when experimenting.

Quote and codebook exports preserve literal text and code descriptions. The thematic table is HTML and counts each quote once per theme, including when it has multiple subcodes in that theme. Codes without `/` count as themes of their own.

## Project Structure

```plaintext
cuali-gtk/
├── src/
│   ├── main.c           # Application entry point
│   ├── window.c         # GUI and main logic
│   ├── cli.c            # CLI backend and automation wrapper
│   ├── database.c       # SQLite operations
│   └── importer.c       # Document import processing
├── prompts/             # Example automation prompts and scripts
├── include/
│   ├── window.h
│   ├── database.h
│   └── importer.h
├── Makefile             # Build configuration
└── README.md
```

## Roadmap

- [x] Co-occurrence: Real Sankey engine with barycenter relaxation
- [x] Code-Document Matrix: Interactive heatmap view
- [x] Word Cloud: Frequency spiral with HTML cleaning
- [ ] NLP improvements: Add stemming and lemmatization for more accurate word frequencies (currently using raw word counts)
- [ ] Networks view: Missing icon and functionality (deferred)
- [ ] Multi-language support (i18n)
- [ ] Make demo project for people testing
      
## Project Status & Testing (Beta Testers)

This project is under **active, experimental development**. We are looking for **beta testers** to run the app (especially across different Linux distros, Windows, and macOS) and report any issues or improvements.

To test **Taguette compatibility**:
1. Create a project in Taguette, import some documents, and apply some tags.
2. Open the resulting `.sqlite3` file directly in **Cuali** and verify that your highlights and tags load correctly (and vice-versa).

## Creator's Note

Cuali is not the work of a professional programmer. It has been designed and built with deep respect for the research community, aiming to provide a lightweight, open alternative (FOSS) for those who cannot afford expensive proprietary licenses. In the future, as the creator's coding skills grow, a full rewrite from scratch is planned to optimize the architecture and performance.

## Contributing & Support

Contributions are welcome. If you find a bug, have a feature request, or want to contribute code, please feel free to open an issue or submit a Pull Request.

---

Developed by Diego (2026).

Built with ❤️.

Inspired by Taguette. Distributed under the BSD 3-Clause License.
