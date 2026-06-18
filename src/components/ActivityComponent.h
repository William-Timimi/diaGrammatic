#pragma once

#include "DiagramComponent.h"

/**
 * ActivityComponent
 *
 * Represents a single action/activity node in a UML Activity diagram.
 *
 * UML element: an activity action (the rounded "do something" box).
 * Rendering: paint() draws a rounded rectangle (corner radius 20x20) filled
 *   with the background color, with the component's name centered inside.
 *   Pen is black; line width is 2 when selected, 1 otherwise.
 * Defaults (from constructor): background color #E8F8F4 (pale teal),
 *   size 120 x 50.
 *
 * Serialization formats:
 *   - toPlantUML(): PlantUML activity syntax -> ":<name>;\n"
 *   - toText():     "activity <name>\n" optionally followed by "// <comment>\n"
 *   - fromText():   parses the toText() format (see method comments).
 */
class ActivityComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs an activity node. Sets background to #E8F8F4 and size to 120x50.
    explicit ActivityComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::Activity.
    ComponentType componentType() const override { return ComponentType::Activity; }

    // Draws a rounded rectangle (radius 20) with the name centered.
    // Selected items get a thicker (2px) border. option/widget are unused.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns PlantUML activity syntax: ":<name>;\n".
    QString toPlantUML() const override;

    // Returns the editor text representation:
    //   "activity <name>\n" plus "// <comment>\n" if a comment is set.
    QString toText() const override;

    // Parses text in the toText() format. Lines are split on '\n' (empty parts
    // skipped) and trimmed: a line starting with "activity " sets the name
    // (text after the 9-char prefix); a line starting with "//" sets the comment.
    // Side effects: calls update() to repaint and emits componentChanged().
    void fromText(const QString& text) override;
};
