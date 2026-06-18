#pragma once

#include "DiagramComponent.h"

/**
 * ComponentComponent
 *
 * Represents a component box in a UML Component diagram.
 *
 * UML element: a UML component (the rectangle bearing the classic component
 *   "plug" icon of two small rectangles protruding from its left edge).
 * Rendering: paint() draws the main body rectangle offset 20px to the right
 *   (20,0,m_width-20,m_height) to leave room for the icon, then two small
 *   rectangles (0,15,20,10) and (0,30,20,10) forming the component symbol on
 *   the left edge. The name is centered inside the main body rectangle. Pen is
 *   black, width 2 when selected else 1.
 * Defaults (from constructor): background color #F8F4E8 (pale cream),
 *   size 120 x 80.
 *
 * Serialization formats:
 *   - toPlantUML(): "component <name>\n"
 *   - toText():     "component <name>\n" optionally + "// <comment>\n"
 *   - fromText():   parses the toText() format (see method comments).
 */
class ComponentComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a component box. Sets background to #F8F4E8 and size to 120x80.
    explicit ComponentComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::Component.
    ComponentType componentType() const override { return ComponentType::Component; }

    // Draws the body rectangle (offset 20px right), the two-rectangle component
    // symbol on the left edge, and the centered name.
    // Selected items get a thicker (2px) border. option/widget are unused.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns PlantUML component syntax: "component <name>\n".
    QString toPlantUML() const override;

    // Returns the editor text representation:
    //   "component <name>\n" plus "// <comment>\n" if a comment is set.
    QString toText() const override;

    // Parses text in the toText() format. Lines are split on '\n' (empty parts
    // skipped) and trimmed: a line starting with "component " sets the name
    // (text after the 10-char prefix); a line starting with "//" sets the comment.
    // Side effects: calls update() to repaint and emits componentChanged().
    void fromText(const QString& text) override;
};
