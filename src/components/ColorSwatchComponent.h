#pragma once

#include "DiagramComponent.h"

/**
 * ColorSwatchComponent
 *
 * A single colour swatch on a Style Guide board (the "Colors" column). It is
 * drawn as a rounded square filled with the swatch colour, the colour's hex
 * value written in the centre (in black or white -- whichever contrasts better
 * with the fill, see contrastingTextColor()), and the swatch's display name in
 * a label below the square.
 *
 * Data model: the swatch colour is stored in the base-class background colour
 * (backgroundColor()/setBackgroundColor()), so it is persisted for free by
 * DiagramComponent::toYAML()'s `color:` field. The swatch name is the base-class
 * name (name()/setName()). The base-class comment (comment()/setComment()) holds
 * a free-text DESCRIPTION saying where the colour should be used. toText()/
 * fromText() round-trip all three so a swatch is fully reconstructable from its
 * text alone.
 *
 * Defaults (constructor): name "Colour", colour #4A90D9, size 150x180, empty
 * description.
 *
 * Serialization formats:
 *   - toPlantUML(): a one-line readable comment, e.g.
 *       "' colour <Name>: #RRGGBB\n"   (export only; ignored on load).
 *   - toText():     "color: #rrggbb\nname: <name>\ndescription: <text>" where the
 *                   description is LAST and may span multiple lines.
 *   - fromText():   parses the "color:"/"name:"/"description:" lines (description
 *                   captures the remainder of the text, so it may be multi-line),
 *                   applies them, repaints and emits componentChanged().
 */
class ColorSwatchComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a default swatch (name "Colour", colour #4A90D9, size 150x180).
    explicit ColorSwatchComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::ColorSwatch.
    ComponentType componentType() const override { return ComponentType::ColorSwatch; }

    // The swatch's colour (an alias for backgroundColor()).
    QColor swatchColor() const { return m_backgroundColor; }

    // Draws the rounded colour square, the centred hex value, the name label, and
    // the standard selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns the one-line readable comment (see class comment). Export only.
    QString toPlantUML() const override;

    // Returns "color: #rrggbb\nname: <name>\ndescription: <text>" (description last).
    QString toText() const override;

    // Parses the "color:"/"name:"/"description:" lines and applies them (the
    // description captures the remainder of the text). Repaints + emits.
    void fromText(const QString& text) override;

    // Returns black or white -- whichever has the higher contrast against `bg`
    // (uses the standard perceived-luminance threshold). Used for the hex label.
    static QColor contrastingTextColor(const QColor& bg);
};
