#pragma once

#include "DiagramComponent.h"

/**
 * ActorComponent - a UML actor for Use Case Diagrams.
 *
 * Represents an external actor (user/role/system) interacting with the system.
 * Has no UML-specific data fields beyond the inherited name/comment.
 *
 * Rendering (paint): a hand-drawn stick figure with the name centered beneath
 * it. The figure is laid out for the fixed default size (80x120): a white-filled
 * head circle (radius 10 at y=20), a vertical body line (y=30..60), a horizontal
 * arms line (y=40), two leg lines splaying from y=60 to y=80, and the name drawn
 * centered in the rect (0, 90, width, 30). Border is 2px when selected, else 1px.
 * backgroundColor (#FFF8E8) is set but not used for any fill (only the head is
 * filled, and that is white).
 *
 * Fixed size: 80x120, set in the constructor; there is no auto-resize.
 */
class ActorComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs the actor. Sets backgroundColor to #FFF8E8 and a fixed size of 80x120.
    explicit ActorComponent(QGraphicsItem* parent = nullptr);

    // Identifies this component as a UML Actor for the editor/factory.
    ComponentType componentType() const override { return ComponentType::Actor; }

    // Draws the stick figure and the actor's name (see class comment).
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Serializes to PlantUML as a single line: "actor <Name>\n".
    QString toPlantUML() const override;

    // Serializes to the property-editor text format (round-trips with fromText):
    //   actor <Name>
    //   // <comment>      (only if comment non-empty)
    QString toText() const override;

    // Parses the toText() format, repaints, and emits componentChanged().
    // Line-based on trimmed, non-empty lines:
    //   - line starting "actor " -> name (text after "actor ").
    //   - line starting "//" -> comment (text after "//").
    // Note: does not reset name/comment beforehand and does not resize.
    void fromText(const QString& text) override;
};
