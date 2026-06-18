# UML Prompt Generator — Project Overview

A broad, stable map of the project. **This file changes only for big/architectural
changes** — a new subsystem or major component, a change to the on-disk file
format, new build/run/test commands, or a structural shift in how the app is
wired. It is NOT a changelog: routine features and fixes are captured by the source
itself. For current, detailed behavior, read the headers (per-function docs live in
`src/**/*.h`), `README.md` (user-facing features), and `tests/test_main.cpp`
(behavior contracts).

A Qt 6 Widgets (C++17) desktop app for drawing UML diagrams (and a Style Guide
board) and generating LLM prompts / PlantUML from them.

## Build, run & test (Windows, Qt 6 MinGW kit)
- `mingw32-make` — configure + build into `build_app/`.
- `mingw32-make run` — build, bundle Qt DLLs (windeployqt), launch.
- `mingw32-make test` — build + run the unit tests (ctest).
- App exe: `build_app/uml_prompt_generator.exe`; tests: `build_app/uml_tests.exe`.
- Raw commands, prerequisites, and toolchain overrides are in `README.md`.

## Layout
- `src/` — all source: `components/` (node shapes), `connections/` (edges +
  routing), `widgets/` (docks/toolbar/palette/property editor), `serialization/`,
  `prompt/`; plus the top-level `MainWindow`, `DiagramCanvas`, `StyleGuideCanvas`,
  `MiniMap`, and shared enums (`DiagramType.h`).
- `assets/` — bundled SVG icons; a subset is compiled into the binary via
  `resources.qrc` (`:/icons/…`).
- `tests/test_main.cpp` — Qt Test suite (one executable, multiple fixtures).
- `CMakeLists.txt` — builds a `uml_core` static lib (everything but `main.cpp`),
  the app, and the test executable; links Qt6 Core/Gui/Widgets/Svg.

## Architecture
- **MainWindow** — top-level shell: a `QStackedWidget` flips between a landing page
  and the editor. The editor is a `QTabWidget` (one `DiagramCanvas` per diagram +
  a permanent "Prompt Generator" tab), a bottom ToolBar (Select/Pan/Link/Group), a
  left `ComponentPalette` dock, and a right dock that swaps between `PropertyEditor`
  (diagram tabs) and `OptionsPanel` (prompt tab).
- **DiagramCanvas** — a `QGraphicsView`/`QGraphicsScene` owning the components and
  connections of one diagram. Handles tool modes, zoom, drag-drop creation, a
  `MiniMap` overlay, and per-canvas snapshot undo/redo.
- **DiagramComponent** — abstract base (QObject + QGraphicsItem) for every node
  shape; concrete subclasses live in `src/components/`. Each implements
  `componentType()`, `toPlantUML()`, `toText()`, `fromText()`. The scene owns them.
- **StyleGuideCanvas** — a `DiagramCanvas` subclass for the Style Guide board,
  laying its elements out in fixed columns instead of free placement.
- **Connection / AutoRouter** — an edge between two components, and a static
  orthogonal router.
- **DiagramSerializer** — static save/load plus string serialize/deserialize
  (undo/redo snapshots reuse the string form).
- **PromptGenerator / PromptWindow** — turn a diagram into a Markdown prompt.
- **Widgets** (`src/widgets/`) — the dockable UI (`ComponentPalette`, `ToolBar`,
  `PropertyEditor`, `OptionsPanel`); `SvgIconLoader` rasterises `:/icons/*.svg`
  with palette colours.
- Shared enums live in `DiagramType.h` (DiagramType, ComponentType, ConnectionType,
  ToolMode).

## On-disk file format (`*.uml`)
Two sections split by a literal `---STYLE---` line:
1. `@startuml … @enduml` — human/LLM-readable PlantUML. **Written only; ignored on load.**
2. YAML — the **authoritative, round-trippable** representation that `load()` reads:
   diagram type + zoom, then `components:` (per id: type, base64 `toText()`,
   geometry, colour) and `connections:` (endpoint ids, type, label, routing).
   `load()` creates each component by type, calls `fromText()`, then applies
   geometry and colour. Reconstruction is driven entirely by this section.

## Conventions
- **Header docs are the API reference** (enforced — see `CLAUDE.md`): every public
  function in a header must be documented well enough to call it without opening
  the `.cpp`. Keep header comments in sync when behavior changes.
- **Enum values are persisted as raw ints** — never reorder existing
  `ComponentType`/`ConnectionType`/`DiagramType` entries (it breaks old files).
- The **YAML section is authoritative**; the PlantUML section is export-only.
- Detailed, current behavior lives in the headers, `README.md`, and the tests —
  prefer those over expanding this overview.
