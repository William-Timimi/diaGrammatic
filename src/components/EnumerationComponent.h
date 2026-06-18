#pragma once

#include "DiagramComponent.h"
#include <QStringList>

/**
 * EnumerationComponent
 *
 * A UML enumeration type for class diagrams: a box stereotyped
 * "<<enumeration>>" with the type name and a list of enumeration literals
 * (values), one per line, below a separator.
 *
 * Defaults (constructor): name "Enum", background #F0EAF8 (pale violet), no
 *   literals; size computed by updateSize().
 *
 * Auto-sizing: updateSize() widens the box to fit the longest of the name /
 *   literals (min width 150) and sets the height from the literal count, the
 *   same approach InterfaceComponent uses. Called on construction and whenever
 *   the name or value list changes.
 *
 * Rendering: paint() draws the box, the "<<enumeration>>" stereotype, the bold
 *   name, a separator, then each literal, and finally the blue selection frame.
 *
 * Serialization formats:
 *   - toPlantUML(): "enum <name> {\n  <literal>\n ...}\n".
 *   - toText():     "enum <name>\n" + "// <comment>\n" (if set) + one literal per line.
 *   - fromText():   an "enum " line sets the name; a "//" line sets the comment;
 *                   every other non-empty line is taken as a literal (in order).
 */
class EnumerationComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs an empty enumeration. Sets name "Enum", background #F0EAF8, and
    // an auto-computed size.
    explicit EnumerationComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::Enumeration.
    ComponentType componentType() const override { return ComponentType::Enumeration; }

    // Draws the stereotyped enumeration box with its literals, then the selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // The enumeration literals (values), in display order.
    QStringList values() const { return m_values; }
    // Replaces the literal list, re-sizes to fit, repaints and emits componentChanged().
    void setValues(const QStringList& values);

    // Returns "enum <name> {\n  <literal>\n ...}\n".
    QString toPlantUML() const override;

    // Returns "enum <name>\n" (+ "// <comment>\n") followed by one literal per line.
    QString toText() const override;

    // Parses the toText() format (see class comment), re-sizes, repaints and
    // emits componentChanged(). Clears the previous literals/comment first.
    void fromText(const QString& text) override;

private:
    // Recomputes width/height from the name and literals (see class comment).
    void updateSize();

    QStringList m_values;   // Enumeration literals, in display order.
};
