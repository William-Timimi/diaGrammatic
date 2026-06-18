#pragma once

#include "DiagramComponent.h"

/**
 * StateComponent - a UML state for State (Machine) Diagrams.
 *
 * Represents a state, which may be a normal named state, the initial
 * pseudostate, or a final state. The two boolean flags isInitial/isFinal are
 * mutually exclusive (setting one true clears the other).
 *
 * Rendering (paint) depends on the flags:
 *   - initial: a solid black filled circle (radius 10) centered in the box.
 *   - final:   a double circle (outer radius 15 outline, inner radius 10 black
 *              fill) centered in the box.
 *   - normal:  a rounded rectangle (10px corner radii) filled with
 *              backgroundColor (#F8F8E8, pale yellow), with the name centered
 *              inside. (The name is drawn only in the normal case.)
 * Border is 2px when selected, else 1px.
 *
 * Fixed size: 100x50, set in the constructor; there is no auto-resize.
 */
class StateComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a normal state. Sets backgroundColor to #F8F8E8, isInitial=false,
    // isFinal=false, and a fixed size of 100x50.
    explicit StateComponent(QGraphicsItem* parent = nullptr);

    // Identifies this component as a UML State for the editor/factory.
    ComponentType componentType() const override { return ComponentType::State; }

    // Draws the state per its initial/final/normal mode (see class comment).
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Serializes to PlantUML, depending on flags:
    //   - initial: "[*] --> <Name>\n"   (transition from start pseudostate)
    //   - final:   "<Name> --> [*]\n"   (transition to end pseudostate)
    //   - normal:  "state <Name>\n"
    QString toPlantUML() const override;

    // Serializes to the property-editor text format (round-trips with fromText):
    //   - initial: "state [initial] <Name>\n"
    //   - final:   "state [final] <Name>\n"
    //   - normal:  "state <Name>\n"
    //   then "// <comment>\n" if comment is non-empty.
    QString toText() const override;

    // Parses the toText() format, repaints, and emits componentChanged().
    // Resets isInitial/isFinal to false first. Line-based on trimmed, non-empty lines:
    //   - line containing "[initial]" -> isInitial=true; name = line minus "state"/"[initial]".
    //   - line containing "[final]"   -> isFinal=true;   name = line minus "state"/"[final]".
    //   - line starting "state "      -> normal; name = text after "state ".
    //   - line starting "//"          -> comment (text after "//").
    // Note: does not reset name/comment beforehand and does not resize.
    void fromText(const QString& text) override;

    // Whether this is the initial pseudostate (rendered as a solid dot).
    bool isInitial() const { return m_isInitial; }
    // Sets initial; if true, clears isFinal. Repaints and emits componentChanged().
    void setInitial(bool initial);

    // Whether this is a final state (rendered as a double circle).
    bool isFinal() const { return m_isFinal; }
    // Sets final; if true, clears isInitial. Repaints and emits componentChanged().
    void setFinal(bool final);

private:
    bool m_isInitial;  // true => initial pseudostate (mutually exclusive with m_isFinal)
    bool m_isFinal;    // true => final state (mutually exclusive with m_isInitial)
};
