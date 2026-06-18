#pragma once

#include "DiagramComponent.h"

/**
 * UseCaseComponent - a UML use case for Use Case Diagrams.
 *
 * Represents a single use case (a unit of system functionality), drawn as the
 * classic ellipse with the use-case name inside. Has no UML-specific data
 * fields beyond the inherited name/comment.
 *
 * Rendering (paint): an ellipse filling boundingRect(), filled with
 * backgroundColor (default #E8F8E8, light green) and a black border (2px when
 * selected, else 1px), with the name drawn centered inside.
 *
 * Fixed size: 120x60, set in the constructor; there is no auto-resize, so long
 * names may overflow the ellipse.
 */
class UseCaseComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs the use case. Sets backgroundColor to #E8F8E8 and a fixed size of 120x60.
    explicit UseCaseComponent(QGraphicsItem* parent = nullptr);

    // Identifies this component as a UML Use Case for the editor/factory.
    ComponentType componentType() const override { return ComponentType::UseCase; }

    // Draws the ellipse with the name centered inside (see class comment).
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Serializes to PlantUML as a single line: "usecase <Name>\n".
    QString toPlantUML() const override;

    // Serializes to the property-editor text format (round-trips with fromText):
    //   usecase <Name>
    //   // <comment>       (only if comment non-empty)
    QString toText() const override;

    // Parses the toText() format, repaints, and emits componentChanged().
    // Line-based on trimmed, non-empty lines:
    //   - line starting "usecase " -> name (text after "usecase ").
    //   - line starting "//" -> comment (text after "//").
    // Note: does not reset name/comment beforehand and does not resize.
    void fromText(const QString& text) override;
};
