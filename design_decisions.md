# UML Diagram Tool - Major Design Decisions

## 1. UI Framework: Qt Widgets vs QML
**Decision**: Use Qt Widgets instead of QML
**Rationale**:
- Better control over custom graphics rendering (QGraphicsView/QGraphicsScene)
- More mature ecosystem for complex diagram editing tools
- Easier integration with drag-and-drop, custom painting, and zoom/pan
- QML is better suited for mobile/declarative UIs, not complex desktop diagram editors

## 2. Architecture Pattern
**Decision**: Model-View-Controller with Graphics View Framework
**Components**:
- **Model**: Diagram data structures (components, connections, properties)
- **View**: QGraphicsView with custom QGraphicsItems for visual representation
- **Controller**: Main window, toolbars, and event handlers

**Rationale**: Qt's Graphics View Framework is specifically designed for this use case with built-in support for zoom, pan, selection, and custom items.

## 3. Window Management
**Decision**: MDI (Multiple Document Interface) using QMdiArea
**Rationale**:
- Allows multiple diagrams open simultaneously
- Native window management (cascade, tile, etc.)
- Each diagram can be an independent QMdiSubWindow
- Prompt window can be a permanent rightmost tab

## 4. File Format Design
**Decision**: Hybrid PlantUML subset + YAML
**Structure**:
```
@startuml
' Diagram logic using PlantUML syntax
class MyClass {
  +field: string
  +method(): void
}
@enduml

---STYLE---
components:
  MyClass:
    x: 100
    y: 200
    width: 150
    height: 100
    color: "#FFFFFF"
connections:
  - from: MyClass
    to: OtherClass
    type: association
    points: [[100,200], [150,250], [200,300]]
```

**Rationale**:
- PlantUML syntax is familiar and human-readable
- YAML provides flexible structure for styling/positioning
- Clear separation between logic and presentation
- Easy to parse and generate

## 5. Component System Architecture
**Decision**: Polymorphic base class hierarchy
**Hierarchy**:
- `DiagramComponent` (abstract base)
  - `ClassComponent`
  - `InterfaceComponent`
  - `ActorComponent` (use case)
  - `StateComponent`
  - `ActivityComponent`
  - `GroupComponent` (container for other components)

**Rationale**:
- Each UML diagram type has different component types
- Shared behavior (move, resize, serialize) in base class
- Type-specific rendering and properties in derived classes
- GroupComponent allows hierarchical grouping

## 6. Connection/Link System
**Decision**: Smart auto-routing with A* pathfinding
**Features**:
- Automatic routing using A* algorithm
- Obstacle avoidance (components + margins)
- Horizontal/vertical lines only (orthogonal routing)
- Manual override: user edits become "sticky"
- Dynamic re-routing when connected components move
- Link bundling/spacing for parallel connections

**Rationale**:
- A* provides shortest path with obstacle avoidance
- Orthogonal routing is standard in UML diagrams
- Sticky edits preserve user intent
- Professional appearance with minimal user effort

## 7. Tool System
**Decision**: State machine with tool modes
**Modes**:
- **Selection Mode**: Select, move, resize, edit text
- **Navigation Mode**: Pan canvas (hand tool)
- **Link Mode**: Create connections between components

**Rationale**:
- Clear separation of tool behaviors
- Industry standard (similar to Visio, draw.io)
- Prevents accidental operations

## 8. Property Editing
**Decision**: Text-based editing in right sidebar
**Format**: Direct text input with syntax validation
**Example**:
```
+publicField: string
-privateField: int
+method(param: string): void
```

**Rationale**:
- Faster than form-based editing
- Familiar to developers (similar to code)
- Easy to copy/paste
- Compact representation

## 9. Zoom and Minimap
**Decision**: Transform-based zoom + separate minimap widget
**Implementation**:
- QGraphicsView's built-in transform for zoom
- Custom QWidget for minimap showing entire diagram
- Green rectangle overlay showing viewport
- Synchronized updates between main view and minimap

**Rationale**:
- QGraphicsView has excellent built-in zoom support
- Minimap provides context for large diagrams
- Industry standard feature

## 10. Prompt Generation Strategy
**Decision**: Template-based generation with multiple presets
**Presets**:
1. **Overview-First**: List all classes, then details
2. **Names-First**: Just names, then everything else
3. **Grouped**: Everything about each class together

**Output Format**: Plain text optimized for LLM consumption
**Rationale**:
- Different LLMs may prefer different organizations
- Templates are easy to extend
- Plain text is universally compatible

## 11. UML Diagram Types Supported
**Decision**: Implement 6 primary UML diagram types
1. **Class Diagram** (primary focus)
2. **Use Case Diagram**
3. **Sequence Diagram**
4. **Activity Diagram**
5. **State Machine Diagram**
6. **Component Diagram**

**Rationale**:
- Covers most common use cases
- Incremental implementation (class first)
- Shared infrastructure (canvas, tools, file format)

## 12. Code Organization
**Structure**:
```
src/
  main.cpp
  MainWindow.{h,cpp}
  DiagramCanvas.{h,cpp}
  MiniMap.{h,cpp}
  components/
    DiagramComponent.{h,cpp}
    ClassComponent.{h,cpp}
    ...
  connections/
    Connection.{h,cpp}
    AutoRouter.{h,cpp}
  widgets/
    ComponentPalette.{h,cpp}
    PropertyEditor.{h,cpp}
    ToolBar.{h,cpp}
  serialization/
    DiagramSerializer.{h,cpp}
  prompt/
    PromptGenerator.{h,cpp}
    PromptWindow.{h,cpp}
```

**Rationale**:
- Clear separation of concerns
- Easy to navigate
- Scalable for future additions

## 13. Dependency Management
**Decision**: CMake with Qt6
**Required Qt Modules**:
- Qt6::Core
- Qt6::Gui
- Qt6::Widgets

**Rationale**:
- CMake is industry standard for C++ projects
- Qt6 is current and well-supported
- No need for QML modules (Qt Quick)

## 14. Group Component Implementation
**Decision**: Composite pattern with transform propagation
**Behavior**:
- Group is a container component
- Children move/scale relative to parent
- Bounding box automatically computed
- Can be nested

**Rationale**:
- Natural hierarchical structure
- Simplifies multi-component operations
- Standard design pattern
