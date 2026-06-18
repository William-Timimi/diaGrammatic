#pragma once

#include <QString>
#include "../DiagramType.h"

class DiagramCanvas;
class DiagramComponent;

/**
 * DiagramSerializer
 *
 * Stateless utility (all methods static) that persists a DiagramCanvas to disk
 * and reconstructs it again. It is the bridge between the in-memory model
 * (DiagramCanvas + its DiagramComponent list + its Connection list) and the
 * saved-file representation.
 *
 * Role in architecture:
 *   - save(): walks the canvas and serializes every component/connection.
 *   - load(): reads a file and repopulates a (typically empty) canvas.
 * It delegates the actual per-item text generation/parsing to the model
 * classes: DiagramComponent::toPlantUML()/toYAML()/fromText() and
 * Connection::toPlantUML()/toYAML(). DiagramSerializer itself only owns the
 * overall file layout and the component-type dispatch.
 *
 * Ownership/lifetime: holds no state and owns nothing. On load it news up
 * concrete DiagramComponent subclasses and hands them to
 * DiagramCanvas::addComponent(), transferring ownership to the canvas.
 *
 * ----------------------------------------------------------------------------
 * ON-DISK FILE FORMAT (single plain-text/UTF-8 file; the app's project files)
 * ----------------------------------------------------------------------------
 * The file is split into TWO sections separated by the literal line
 * "---STYLE---". Layout written by save():
 *
 *     @startuml
 *     <PlantUML for every component, then every connection>
 *     @enduml
 *
 *     ---STYLE---
 *
 *     diagram_type: <int>        # DiagramType enum value as integer
 *     zoom: <double>             # canvas zoom level
 *
 *     components:
 *       <component YAML blocks>  # produced by DiagramComponent::toYAML()
 *
 *     connections:
 *       <connection YAML blocks> # produced by Connection::toYAML()
 *
 * Section 1 (PlantUML) is a human-/LLM-readable export only. It is written on
 *   save but IGNORED on load.
 * Section 2 (YAML) is the AUTHORITATIVE, round-trippable representation and the
 *   only thing load() reads. Each component block is self-describing:
 *       <id>:
 *         type: <int>            # ComponentType; selects the subclass to create
 *         text: <base64>         # base64(toText()); replayed via fromText()
 *         x/y/width/height       # geometry (applied after text)
 *         color: "#rrggbb"
 *   Connection blocks carry from/to (component ids), type, label, auto_routed,
 *   and optional explicit points. On load: each component is created by `type`,
 *   reconstructed via fromText(decoded text), then geometry/color are applied
 *   (after text, so the saved size/color win); connections are rebuilt by
 *   looking their endpoints up by id; `zoom` is applied to the canvas.
 *   The desired DiagramType is read up-front via diagramTypeOf() so the caller
 *   can construct the canvas with the correct type before loading.
 *
 * Note: parsing is intentionally simple (no real YAML library) and matches the
 * exact shape the generate-side methods (toYAML) emit. There is no enforced
 * file extension; callers choose it.
 */
class DiagramSerializer {
public:
    // Serialize `canvas` to `filePath`, overwriting any existing file.
    // Writes the two-section PlantUML + "---STYLE---" + YAML layout described
    // above. On success clears the canvas modified flag (setModified(false)).
    // Returns false if the file cannot be opened for writing; true otherwise.
    static bool save(DiagramCanvas* canvas, const QString& filePath);

    // Read `filePath` and rebuild its contents into `canvas` from the YAML
    // section: components (type, text, geometry, color), connections, and zoom.
    // Expects the two-section layout produced by save().
    // Returns false if the file cannot be opened OR the content does not split
    // into exactly two sections around "---STYLE---". On success clears the
    // canvas modified flag.
    // Side effect: adds new components/connections to the canvas (does not clear
    // existing ones first -- callers should load into a fresh canvas). The canvas
    // should be created with the type returned by diagramTypeOf(filePath).
    static bool load(DiagramCanvas* canvas, const QString& filePath);

    // Peek at a saved file and return its DiagramType (from the "diagram_type:"
    // line), or DiagramType::ClassDiagram if the file is unreadable / missing it.
    // Lets callers construct the canvas with the right type before load().
    static DiagramType diagramTypeOf(const QString& filePath);

    // Return the suggested default save filename (base name + extension) for a
    // new, never-saved document of the given diagram type, e.g.
    // ClassDiagram -> "class_diagram.uml", UseCaseDiagram -> "use_case_diagram.uml".
    // Used by "Save As" to pre-fill a meaningful name. The returned value is a
    // bare filename (no directory); the caller is responsible for joining it to a
    // folder and de-duplicating against existing files. UML diagram types use the
    // ".uml" extension (including TechStackDiagram -> "tech_stack_diagram.uml"
    // and DeploymentDiagram -> "deployment_diagram.uml"); StyleGuide uses
    // ".umlstyle". Unknown types fall back to "diagram.uml".
    static QString defaultFileName(DiagramType type);

    // Return a filename, based on `desiredName`, that does not already exist in
    // the folder `dirPath`. If `desiredName` (e.g. "class_diagram.uml") is not
    // present in the folder it is returned unchanged. Otherwise a number is
    // appended to the base name, before the extension, starting at 1 and
    // incrementing until a free name is found:
    //   class_diagram.uml -> class_diagram1.uml -> class_diagram2.uml -> ...
    // The number is inserted before the (last) extension, so a multi-part
    // extension like "style_guide.umlstyle" becomes "style_guide1.umlstyle".
    // The returned value is a bare filename (no directory); join it to `dirPath`
    // to build the full path. Used by "Save As" to avoid overwriting existing
    // files. If `dirPath` does not exist, `desiredName` is returned unchanged.
    static QString nextAvailableFileName(const QString& dirPath, const QString& desiredName);

    // Serialize `canvas` to the exact two-section string written to disk by
    // save() (PlantUML + "---STYLE---" + authoritative YAML). This is the
    // in-memory equivalent of save() with no file I/O and no modified-flag
    // change, used by the undo/redo system to snapshot a canvas. save() is
    // implemented in terms of this.
    static QString serialize(DiagramCanvas* canvas);

    // Rebuild `content` (a string in the two-section layout produced by
    // serialize()/save()) into `canvas` from its YAML section, exactly as load()
    // does for a file. Does NOT clear the canvas first and does NOT touch the
    // modified flag. Returns false if `content` does not split into exactly two
    // sections around "---STYLE---". Used to restore undo/redo snapshots.
    static bool deserialize(DiagramCanvas* canvas, const QString& content);

private:
    // Build the PlantUML body (no @startuml/@enduml markers): concatenates
    // every component's toPlantUML(), a blank line, then every connection's
    // toPlantUML(), in canvas order.
    static QString generatePlantUML(DiagramCanvas* canvas);

    // Build the YAML body: "diagram_type"/"zoom" metadata, then a "components:"
    // block of each component's toYAML(), then a "connections:" block of each
    // connection's toYAML().
    static QString generateYAML(DiagramCanvas* canvas);

    // Parse the authoritative YAML section and populate the canvas. Walks the
    // "components:" then "connections:" subsections: for each component creates
    // the subclass by `type`, assigns its id, replays `text` via fromText(), and
    // applies geometry/color; for each connection looks its endpoints up by id
    // and rebuilds it. Also applies "zoom:". Returns true (best-effort parse).
    static bool parseYAML(DiagramCanvas* canvas, const QString& yaml);

    // Factory: new a concrete DiagramComponent subclass for the given
    // ComponentType (all ComponentType values are supported; the four control
    // nodes map to ControlNodeComponent(type)). Returns nullptr only for an
    // unrecognized value. Used by parseYAML() to reconstruct components from
    // their saved `type`.
    static DiagramComponent* createComponent(ComponentType type);
};
