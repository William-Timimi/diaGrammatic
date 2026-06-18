#pragma once

#include "DiagramComponent.h"

/**
 * SequenceObjectComponent
 *
 * Represents a participant/object in a UML Sequence diagram.
 *
 * UML element: a sequence participant, i.e. the object header box at the top
 *   plus the vertical dashed lifeline descending beneath it.
 * Rendering: paint() draws a solid rectangle for the head occupying the full
 *   width and a fixed height of 40px (0,0,m_width,40), with the name centered
 *   and underlined inside it. Below the head it draws a vertical dashed black
 *   lifeline from (m_width/2, 40) down to (m_width/2, m_height); so the
 *   component's height controls the lifeline length. Pen is black, width 2
 *   when selected else 1.
 * Defaults (from constructor): background color #F4F8E8 (pale yellow-green),
 *   size 100 x 50 (head 40px tall, leaving 10px of lifeline by default).
 *
 * Serialization formats:
 *   - toPlantUML(): "participant <name>\n"
 *   - toText():     "participant <name>\n" optionally + "// <comment>\n"
 *   - fromText():   parses the toText() format (see method comments).
 */
class SequenceObjectComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a sequence participant. Sets background to #F4F8E8 and size to 100x50.
    explicit SequenceObjectComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::SequenceObject.
    ComponentType componentType() const override { return ComponentType::SequenceObject; }

    // Draws the object head rectangle (fixed 40px tall) with an underlined,
    // centered name, plus a vertical dashed lifeline down to m_height.
    // Selected items get a thicker (2px) border. option/widget are unused.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns PlantUML participant syntax: "participant <name>\n".
    QString toPlantUML() const override;

    // Returns the editor text representation:
    //   "participant <name>\n" plus "// <comment>\n" if a comment is set.
    QString toText() const override;

    // Parses text in the toText() format. Lines are split on '\n' (empty parts
    // skipped) and trimmed: a line starting with "participant " sets the name
    // (text after the 12-char prefix); a line starting with "//" sets the comment.
    // Side effects: calls update() to repaint and emits componentChanged().
    void fromText(const QString& text) override;
};
