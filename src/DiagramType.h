#pragma once

/**
 * DiagramType.h
 *
 * Central, dependency-free header of strongly-typed enums shared across the
 * entire UML editor. It has no .cpp (pure enum declarations) and is included
 * by virtually every model/view class (DiagramComponent, Connection, the
 * various concrete component subclasses, the toolbar/canvas, serializers...).
 *
 * Role in architecture: these enums are the single source of truth for "what
 * kind of diagram / shape / link / tool is this". Concrete component classes
 * report their kind via DiagramComponent::componentType(); connections store a
 * ConnectionType that drives both rendering (arrow vs diamond vs dashed) and
 * PlantUML/YAML export. The numeric value of each enumerator is significant:
 * Connection::toYAML() persists ConnectionType as its raw integer index, so
 * REORDERING existing enumerators would silently break loading of saved files.
 * Append new enumerators at the end of their section instead.
 */

// The six kinds of UML diagram the editor can host. Each diagram restricts
// which ComponentType / ConnectionType values are meaningful (see groupings
// below). Used to drive available tools and validation per diagram.
enum class DiagramType {
    ClassDiagram,     // Classes, interfaces, associations/generalizations etc.
    UseCaseDiagram,   // Actors, use cases, include/extend relationships.
    SequenceDiagram,  // Lifeline objects, messages/returns.
    ActivityDiagram,  // Activities, transitions.
    StateDiagram,     // States, transitions.
    ComponentDiagram, // Components.

    // Appended -- do not reorder above (persisted as a raw int by save files).
    StyleGuide,       // Design style guide: column board of text styles / colour
                      // swatches (NOT a UML diagram; uses StyleGuideCanvas).
    TechStackDiagram, // Tech stack board: technology logos selected from grouped
                      // categories (NOT a UML diagram; no connections/edges).
    DeploymentDiagram // Deployment diagram: nodes/artifacts and their links.
};

// Identifies the concrete kind of a DiagramComponent. Every concrete component
// subclass returns one of these from componentType(). Comments mark which
// DiagramType each value naturally belongs to; Group and Note are common to all.
enum class ComponentType {
    // Class Diagram
    Class,           // A UML class box (name, attributes, methods).
    Interface,       // A UML interface.

    // Use Case Diagram
    Actor,           // Stick-figure actor.
    UseCase,         // Ellipse use case.

    // State Diagram
    State,           // A state node.

    // Activity Diagram
    Activity,        // An activity node.

    // Sequence Diagram
    SequenceObject,  // A lifeline/object participant.

    // Component Diagram
    Component,       // A component box.

    // Common (valid in any diagram)
    Group,           // Visual grouping container.
    Note,            // Free-text annotation note.

    // Activity / State diagram control nodes (appended -- do not reorder above).
    InitialNode,     // Start pseudostate / initial node: a solid filled circle.
    FinalNode,       // Final node / end state: a ringed (bullseye) circle.
    DecisionNode,    // Decision/merge (activity) or choice (state): a diamond.
    ForkJoinNode,    // Fork/join synchronization bar: a thick filled bar.

    // Structural containers / extra class nodes (appended).
    Package,         // A package/namespace box (class & component diagrams).
    Enumeration,     // An enumeration type with a list of literals (class diagram).

    // Style-guide board elements (appended -- do not reorder above). These live
    // only on a StyleGuide diagram (StyleGuideCanvas), not in UML diagrams.
    TextStyle,       // A named typography sample (content + font/size/colour).
    ColorSwatch,     // A named colour swatch (rounded square showing its hex).

    // Tech-stack board element (appended -- do not reorder above). Lives only on
    // a TechStackDiagram (TechStackCanvas): a technology logo placed on the board.
    TechLogo         // A technology logo (SVG) + name label, keyed by manifest id.
};

// Identifies the kind of a Connection. The value selects BOTH the rendered end
// decoration in Connection::paint() and the arrow token in toPlantUML().
// NOTE: persisted as a raw int by Connection::toYAML() -- do not reorder.
//
// Rendering map (see Connection::paint / drawArrowHead / drawDiamond):
//   Open arrowhead : Association, Dependency, Include, Extend, Message,
//                    SimpleArrow (Return / Transition / SimpleLine fall through
//                    to the default case and draw NO end decoration).
//   Hollow (white-filled) arrowhead : Generalization, Realization.
//   Hollow diamond  : Aggregation.
//   Filled diamond  : Composition.
//   Dashed line     : Dependency, Realization, Include, Extend, Return
//                     (all others are solid).
enum class ConnectionType {
    // Class Diagram
    Association,     // " -- "  plain line, open arrowhead.
    Aggregation,     // " o-- " hollow diamond at the 'to' end.
    Composition,     // " *-- " filled diamond at the 'to' end.
    Generalization,  // " <|-- " hollow triangle arrowhead (inheritance).
    Realization,     // " <|.. " hollow triangle arrowhead (interface impl).
    Dependency,      // " ..> " dashed line, open arrowhead.

    // Use Case Diagram
    Include,         // " .> " open arrowhead.
    Extend,          // " .> " open arrowhead.

    // Sequence Diagram
    Message,         // open arrowhead (solid line) -- synchronous call.
    Return,          // dashed line, no end decoration -- reply message.

    // Activity/State Diagram
    Transition,      // no end decoration (default render case).

    // General
    SimpleArrow,     // " --> " open arrowhead (also the default PlantUML arrow).
    SimpleLine,      // no end decoration (default render case).

    // Sequence Diagram (appended -- do not reorder above).
    AsyncMessage     // open arrowhead, solid line -- asynchronous signal.
};

// Current editing tool / interaction mode of the canvas.
enum class ToolMode {
    Selection,   // Select, move and edit existing items.
    Navigation,  // Pan/scroll the view.
    Link,        // Click two components to create a Connection between them.
    Group        // Drag a rectangle to wrap the enclosed components in a Group.
};
