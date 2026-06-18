# UML Prompt Generator

A comprehensive Qt/C++ application for creating UML diagrams and generating LLM-optimized prompts from them. This tool helps you design software architecture visually and then convert it into text prompts suitable for feeding to Large Language Models.

## Features

### Diagram Types Supported
Every diagram type implements its standard UML elements, and a free-text **Note**
is available in all of them:
- **Class Diagram** - Classes (fields/methods), interfaces, enumerations,
  packages; association/aggregation/composition/generalization/realization/dependency
- **Use Case Diagram** - Actors, use cases; association/include/extend/generalization
- **Sequence Diagram** - Lifeline objects, actors; message/async message/return
- **Activity Diagram** - Activities, initial/final nodes, decision/merge,
  fork/join; transitions
- **State Diagram** - States, initial/final states, choice; transitions
- **Component Diagram** - Components, interfaces, packages;
  association/dependency/realization/simple line
- **Notes** - free-text annotation boxes, in any diagram
- **Groups** - spatial grouping frames created with the Group tool (below)

The **Style Guide** is also available from the New-Diagram dialog / Diagram menu.
It is not a UML diagram but a design board (see [Style Guide](#style-guide-board)).

### Style Guide board

A **Style Guide** is a special board (not a UML diagram) for capturing a design
system. Create one via **Diagram → New Style Guide** or the New-Diagram dialog.
It is organized into fixed **columns**; you cannot move elements freely — the
only gesture is dragging an element **up/down to reorder it within its column**,
and horizontal alignment (which column, centred) is automatic.

Columns (left → right):
- **Typography** — add **Text Style** elements. Select one and use the right
  panel to set its content, style name, **font**, point size, and colour. The
  **font** is chosen from a drop-down listing every font on the machine, with an
  **"All Fonts"** tab and a **"User Installed"** tab (fonts you installed yourself);
  start typing while the drop-down is open to jump to a font by name (the font list
  is pre-loaded at startup so the drop-down opens instantly). Variants that the system
  lists as separate fonts — weights/widths (*Arial Black*, *Calibri Light*), optical
  sizes (*Sitka Text*, *Sitka Heading*), UI/abbreviated cuts (*Yu Gothic UI*,
  *SimSun-ExtB*), and trial-font instances — are **grouped under one name** in the
  list, and you pick the specific variant in the **style** drop-down below the font.
  That style drop-down lists every variant the chosen font offers (Bold, Light,
  Italic, Semibold, ExtB, …); fonts with only one variant just show "Normal". The colour
  can be set with a colour picker, by typing a `#rrggbb` hex value, or by **picking
  one of the swatches** defined in the Colours column — the pick-from-palette
  dropdown shows each swatch's colour as a small white-bordered square on the right
  of its row. The picker updates the sample text **live** as you move around it. A
  checkbox marks the colour as used *only* for this text style.
- **Colours** — add **Colour Swatch** elements. Each swatch is a rounded square
  filled with its colour, the hex value written in the centre in black or white
  (whichever contrasts best), and the colour's name below it. The right panel
  edits the swatch's colour, name, and a **usage description** saying where the
  colour should be used. Changing a swatch's colour updates **in real time** (as
  you drag the picker) and automatically **recolours every text style that was
  using that colour**, so your typography samples stay in sync with the palette.
- **Assets** — a reserved column, not implemented yet.

### Tech Stack board

A **Tech Stack diagram** is a special board (not a UML diagram, no connections)
for showing the technologies a project uses. Create one via **Diagram → New Tech
Stack Diagram** or the New-Diagram dialog. The left palette lists technologies
grouped into categories (Frontend, Backend, Languages, Databases, AWS, …), each
with a **checkbox**. Ticking a technology places its **logo** (a local SVG from
`assets/tech_logos/`, looked up in `assets/tech_manifest.json`) on the canvas
with the technology's name beneath it; logos are laid out in a simple grid and
can be moved freely. Unticking a technology removes its logo from the board. The
technology catalogue and logo paths are fully data-driven by the manifest.

### Core Functionality

#### Multi-Diagram Workspace
- Open multiple diagrams simultaneously in tabbed interface
- Each diagram type has its own specific components and connections
- Automatic component palette updates based on current diagram type

#### Visual Editing
- **Zoom Controls**: Ctrl+Mouse Wheel to zoom in/out, or the zoom buttons
  (− / % / + / Reset) in the **top-right corner** of the diagram tabs
- **Minimap**: Real-time overview of entire diagram in top-right corner
  - Green rectangle shows currently visible area
  - Click to navigate to different parts of large diagrams
- **Tool Modes** (icon + label buttons on the bottom toolbar):
  - **Selection Tool (S)**: Select, move, resize, and edit components — pointer icon
  - **Navigation Tool (N)**: Pan across the canvas (hand tool) — grab-hand icon
  - **Link Tool (L)**: Create connections between components — two-node link icon
  - **Group Tool (G)**: Drag a rectangle to wrap the enclosed components in a
    Group (see **Groups** below) — folder icon
  - Icons are bundled SVGs (see `assets/`) rendered through `SvgIconLoader` so
    they take on the widget palette colour.
  - **Hold Ctrl to temporarily swap Select <-> Pan**: while either tool is active,
    holding Ctrl switches to the other one until you release it. The temporarily
    active tool's button is tinted **green** and the original **grey-blue**. Only a
    plain Ctrl hold swaps — using Ctrl in a shortcut (e.g. `Ctrl+Z`, or `Ctrl`+mouse
    wheel to zoom) does not swap the tool.
  - Zoom controls live in the top-right corner of the diagram tabs (not on the
    bottom toolbar).
- **Selection highlight**: every selected component is drawn with a **blue frame**
  and selected connections turn blue, so the current selection is always obvious.
- **Undo / Redo** (Edit menu): `Ctrl+Z` undoes and `Ctrl+Y` (or `Ctrl+Shift+Z`)
  redoes the last change on the active diagram. History is per-diagram and covers
  adding/deleting components and connections, moving/resizing, property edits, and
  grouping. A continuous drag or a run of edits collapses into a single step.

#### Component Management
- **Left Sidebar**: Component palette
  - Shows only components relevant to current diagram type
  - Click to add component to canvas, or drag a component tile onto the canvas
  - Switches to connection (link) types when the Link tool is active; the panel
    heading changes from **Components** to **Links** to match
  - In Link mode the active link type always shows a **blue** border (the last
    one you clicked, or the first available), so you can see which link the Link
    tool will create; hovering a different link type shows a **white** border
  - Link-type tiles are click-only (you can't drag them — there's nowhere to drop
    a link); component tiles remain draggable
  - Each component tile uses a modern SVG glyph from the bundled Lucide set
    (`assets/`), tinted in that component's signature colour
- **Right Sidebar**: Form-based property editor
  - **Class components**: Structured form with sections
    - Class Name section (with abstract checkbox)
    - Comment section (optional description)
    - Fields section (add/delete individual fields)
    - Methods section (add/delete individual methods)
    - Each field: visibility dropdown, name, type (optional), comment (optional)
    - Each method: visibility dropdown, name, parameters (optional), return type (optional), comment (optional)
  - **Group components**: a name field, a description, a "Represents a system
    boundary" checkbox, and — shown only when that box is ticked — a system
    boundary description field
  - **Other components**: Simple text editor
  - **All changes apply instantly** - no Apply button needed!

#### Groups (the Group tool)
- Pick the **Group tool** and **drag a rectangle** across the canvas.
- While dragging, every component whose centre falls inside the rectangle gets the
  blue selection highlight — a live preview of what the group will contain.
- On release the group frame is **enlarged to enclose all highlighted items with a
  margin**, and any component that was *not* highlighted but overlaps the new frame
  is **pushed outward** so a margin gap remains between it and the group.
- **Moving the group moves all of its members** with it.
- A group has a name, a description, and an optional **system boundary** flag (see
  the property editor below). Membership and these fields survive save → reopen.

#### Smart Auto-Routing
- Connections automatically route around obstacles
- Orthogonal (horizontal/vertical) routing
- Once manually edited, connections become "sticky"
- Dynamic re-routing when components move

### File Format

A `.uml` file has two sections separated by a `---STYLE---` line:

```
@startuml
class MyClass {
  +field: string
  +method(): void
}
MyClass ..|> IMyInterface
@enduml

---STYLE---
diagram_type: 0
zoom: 1.0

components:
  <id>:
    type: 0                 # ComponentType enum value
    text: Y2xhc3MgTXlD…     # base64 of the component's text form (toText)
    x: 100
    y: 200
    width: 150
    height: 100
    color: "#E8F4F8"
connections:
  - from: <id>
    to: <id>
    type: 4
    auto_routed: true
```

**Logic Section (`@startuml … @enduml`)**: a human-/LLM-readable PlantUML export.
It is written on save but **ignored on load**.

**Style Section (YAML)**: the **authoritative, round-trippable** data and the
only part read on load. Each component is keyed by a stable `id` and is
self-describing — `type` selects the subclass, `text` (base64 of `toText()`)
restores its content via `fromText()`, then geometry/color are applied.
Connections reference component `id`s. This is what makes positions, sizes,
colors, fields/methods, and connections survive save → reopen.

### Prompt Generation

Generate LLM-optimized prompts with three preset formats:

1. **Overview First**
   - Lists all component names and descriptions
   - Shows all relationships
   - Then detailed specifications for each component

2. **Names First**
   - Just lists component names at top
   - Everything else follows below
   - Compact initial view

3. **Grouped by Component**
   - Everything about each component together
   - Includes incoming/outgoing relationships per component
   - Good for focused code generation

Features:
- Live preview as you edit diagrams
- Copy to clipboard functionality
- Always accessible in rightmost tab
- Updates automatically when you switch diagrams

## Building

### Requirements
- CMake 3.23+ and Ninja
- Qt 6.5+ (Widgets + Svg + Test modules). Developed/tested with **Qt 6.11.1, MinGW kit**
  (`C:\Qt\6.11.1\mingw_64`, toolchain `C:\Qt\Tools\mingw1310_64`).
- C++17 compiler (the MinGW g++ from the Qt kit).

> **Icon library is fetched on first build.** The Lucide icon set
> (`assets/lucide/`, ~4 MB) is **not** checked into git. The build runs
> `scripts/fetch_icons.cmake` (CMake-only, no extra tooling) to download
> `lucide-static@1.20.0` from npm, then touches `.lucide.stamp` so it is skipped
> on subsequent builds. To fetch it yourself: `mingw32-make icons` or
> `cmake -P scripts/fetch_icons.cmake` (add `-DFORCE=ON` to re-download).
> Without it, `resources.qrc` cannot compile the toolbar/component glyphs.

### Option A — Makefile (simplest)
Using the MinGW kit's make (`C:\Qt\Tools\mingw1310_64\bin\mingw32-make.exe`):

```sh
mingw32-make           # configure + build into build_app/
mingw32-make run       # build, bundle Qt DLLs (windeployqt), then launch
mingw32-make test      # build + run the unit tests via ctest
mingw32-make deploy    # bundle the Qt runtime next to the executables
mingw32-make clean     # remove build_app/
```

Override toolchain locations if yours differ:
`mingw32-make QT_PREFIX=C:/Qt/6.8.0/mingw_64 CXX_COMPILER=C:/path/to/g++.exe`

### Option B — CMake presets
```sh
cmake --preset default          # configure (-> build_app/)
cmake --build --preset default  # build
```

### Option C — raw CMake
```sh
cmake -S . -B build_app -G Ninja ^
  -DCMAKE_PREFIX_PATH="C:/Qt/6.11.1/mingw_64" ^
  -DCMAKE_CXX_COMPILER="C:/Qt/Tools/mingw1310_64/bin/g++.exe"
cmake --build build_app
```

### Running the app
Bundle the Qt runtime once so the exe runs without Qt on PATH, then launch:
```sh
C:\Qt\6.11.1\mingw_64\bin\windeployqt.exe build_app\uml_prompt_generator.exe --no-translations
build_app\uml_prompt_generator.exe
```
(`mingw32-make run` does both.)

> **Startup behavior — where you launch from matters.** On startup the app looks
> for a `designs/` folder in the **current working directory**. If it exists, it
> opens every `*.uml` file inside it. If not, it shows a landing page where the
> right button creates the `designs/` folder and a new diagram. All saves default
> into `designs/`. Double-clicking the exe uses the exe's folder as the cwd.

## Running Tests

```sh
mingw32-make test
```

This builds the `uml_tests` target, bundles its Qt DLLs with `windeployqt`, and
runs the suite via `ctest --test-dir build_app --output-on-failure` (8 fixtures —
components, serializer, property editor, designs, SVG icons, palette, link tool,
group tool — all should pass). To run the test exe directly:

```sh
windeployqt build_app\uml_tests.exe --no-translations
build_app\uml_tests.exe
```

> For a headless/offscreen run, put `C:\Qt\6.11.1\mingw_64\bin` on PATH (so all
> platform plugins are visible) and set `QT_QPA_PLATFORM=offscreen`. Do not use
> `offscreen` against the deployed folder — `windeployqt` does not bundle that
> plugin.

> **Contributors / AI agents:** read `CLAUDE.md` and `claude-summary.md` first.
> Header files are kept documented well enough to call any function without
> opening its `.cpp`; `claude-summary.md` is the brief project map. Keep both up
> to date when behavior changes.

## Usage

### Creating a New Diagram

1. **File → New Diagram** or press Ctrl+N
2. Select diagram type from dropdown
3. Start adding components from left sidebar

### Adding Components

**Method 1: Single-click** (recommended)
- Click component in left sidebar
- Component appears at the center of your current view
- Newly created component is automatically selected

**Method 2: Double-click**
- Double-click component in left sidebar
- Same result as single-click

### Editing Components

#### For Class Components

1. Click Selection Tool (or press S)
2. Select a class component
3. Right sidebar shows a structured form:

   **Class Name Section:**
   - Enter class name
   - Check "Abstract class" if applicable

   **Comment Section:**
   - Optional description of the class

   **Fields Section:**
   - Click "+ Add Field" to add a new field
   - For each field, set:
     - Visibility: `+` (public), `-` (private), `#` (protected), `~` (package)
     - Name: Field name
     - Type: Data type (optional)
     - Comment: Field description (optional)
   - Click × button to delete a field

   **Methods Section:**
   - Click "+ Add Method" to add a new method
   - For each method, set:
     - Visibility: `+`, `-`, `#`, or `~`
     - Name: Method name
     - Parameters: Parameter list (optional)
     - Return Type: Return type (optional, defaults to void)
     - Comment: Method description (optional)
   - Click × button to delete a method

4. Changes apply **instantly as you type** - no Apply button needed!

#### For Other Components

1. Select the component
2. Right sidebar shows text editor
3. Edit text representation
4. Changes apply **instantly as you type**

### Creating Connections

1. Click Link Tool (or press L)
2. Left sidebar shows connection types
3. Click first component
4. Click second component
5. Connection is created with auto-routing

### Undoing and Redoing

- **Undo**: `Ctrl+Z` (or Edit → Undo) reverts the last change.
- **Redo**: `Ctrl+Y` or `Ctrl+Shift+Z` (or Edit → Redo) reapplies it.
- History is tracked separately for each open diagram and is reset to the
  loaded/saved state when a diagram is opened.

### Connection Types by Diagram

**Class Diagram**:
- Association (simple line with arrow)
- Aggregation (hollow diamond)
- Composition (filled diamond)
- Generalization (hollow triangle)
- Realization (dashed line with hollow triangle)
- Dependency (dashed arrow)

**Use Case Diagram**:
- Association
- Include
- Extend
- Generalization

**Sequence Diagram**:
- Message
- Async Message
- Return

**Activity / State Diagrams**:
- Transition

**Component Diagram**:
- Association
- Dependency
- Realization
- Simple Line

### Saving and Loading

- **File → Save** (Ctrl+S): Save current diagram
- **File → Save As** (Ctrl+Shift+S): Save with new name
- **File → Open** (Ctrl+O): Load existing diagram
- File extension: `.uml`

### Generating Prompts

1. Switch to "Prompt Generator" tab (rightmost)
2. Select preset from dropdown
3. Click "Generate Prompt"
4. Review generated text
5. Click "Copy to Clipboard"
6. Paste into your LLM interface

### Zoom and Navigation

- **Ctrl + Mouse Wheel**: Zoom in/out
- **Ctrl + +**: Zoom in
- **Ctrl + -**: Zoom out
- **Ctrl + 0**: Reset zoom to 100%
- **Navigation Tool**: Click and drag to pan

### Keyboard Shortcuts

- **Ctrl+N**: New diagram
- **Ctrl+O**: Open diagram
- **Ctrl+S**: Save diagram
- **Ctrl+Shift+S**: Save as
- **Ctrl+W**: Close current diagram
- **Ctrl+Q**: Quit application
- **Delete**: Delete selected items
- **S**: Switch to Selection tool
- **N**: Switch to Navigation tool
- **L**: Switch to Link tool
- **G**: Switch to Group tool

## Architecture

See [design_decisions.md](design_decisions.md) for detailed architectural documentation.

### Key Design Patterns

- **Model-View-Controller**: Separation of diagram data from visual representation
- **Composite Pattern**: GroupComponent for hierarchical component organization
- **Strategy Pattern**: Different routing strategies for connections
- **Template Method**: Base DiagramComponent with type-specific implementations

### Project Structure

```
src/
├── main.cpp                    # Application entry point
├── MainWindow.{h,cpp}          # Main application window
├── DiagramCanvas.{h,cpp}       # Diagram editing canvas
├── StyleGuideCanvas.{h,cpp}    # Style Guide column board (DiagramCanvas subclass)
├── MiniMap.{h,cpp}             # Minimap widget
├── DiagramType.h               # Enums and type definitions
├── components/                 # Diagram components
│   ├── DiagramComponent.{h,cpp}       # Base component class
│   ├── ClassComponent.{h,cpp}         # Class diagram components
│   ├── InterfaceComponent.{h,cpp}
│   ├── ActorComponent.{h,cpp}         # Use case components
│   ├── UseCaseComponent.{h,cpp}
│   ├── StateComponent.{h,cpp}         # State diagram
│   ├── ActivityComponent.{h,cpp}      # Activity diagram
│   ├── SequenceObjectComponent.{h,cpp}# Sequence diagram
│   ├── ComponentComponent.{h,cpp}     # Component diagram
│   ├── GroupComponent.{h,cpp}         # Grouping frame (Group tool); members + system boundary
│   ├── NoteComponent.{h,cpp}          # Free-text note (any diagram)
│   ├── ControlNodeComponent.{h,cpp}   # Initial/final/decision/fork-join nodes
│   ├── PackageComponent.{h,cpp}       # Package/namespace box
│   ├── EnumerationComponent.{h,cpp}   # Enumeration type with literals
│   ├── TextStyleComponent.{h,cpp}     # Style Guide: typography sample
│   ├── ColorSwatchComponent.{h,cpp}   # Style Guide: colour swatch
│   └── TechLogoComponent.{h,cpp}      # Tech Stack: technology logo (SVG) + label
├── connections/                # Connection/link system
│   ├── Connection.{h,cpp}             # Connection visual representation
│   └── AutoRouter.{h,cpp}             # Intelligent path routing
├── widgets/                    # UI widgets
│   ├── ComponentPalette.{h,cpp}       # Left sidebar
│   ├── PropertyEditor.{h,cpp}         # Right sidebar
│   ├── ToolBar.{h,cpp}                # Bottom toolbar
│   └── SvgIconLoader.{h,cpp}          # Renders bundled SVGs to palette-coloured QIcons
├── serialization/              # File I/O
│   └── DiagramSerializer.{h,cpp}      # Save/load implementation
└── prompt/                     # Prompt generation
    ├── PromptGenerator.{h,cpp}        # Prompt generation logic
    └── PromptWindow.{h,cpp}           # Prompt display window

resources.qrc                   # Compiled-in toolbar icons (Qt AUTORCC)
assets/                         # Bundled visual assets
├── lucide/                     # Lucide icon library (ISC) — fetched on demand, git-ignored
└── custom/link-nodes.svg       # Custom two-node "link" glyph
scripts/fetch_icons.cmake       # Downloads assets/lucide/ (run by the build)
```

## Future Enhancements (Not Implemented)

The following features are marked as "future" in the requirements:

- Class diagram: Database persistence annotations
- Class diagram: Memory management annotations for pointers
- Open existing codebase and create UML from it
- Prompt breakdown into simpler steps
- Layout editor for HTML mockups
- QML layout support
