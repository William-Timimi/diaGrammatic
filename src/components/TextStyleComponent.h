#pragma once

#include "DiagramComponent.h"
#include <QString>

/**
 * TextStyleComponent
 *
 * A named typography sample on a Style Guide board (the "Typography" column). It
 * shows a small style-name label on top and, below it, the sample content text
 * rendered in the style's chosen font family, point size and colour.
 *
 * Data model:
 *   - name()/setName()                 -> the style's NAME (e.g. "Heading 1").
 *   - content()/setContent()           -> the sample text that is drawn.
 *   - fontFamily()/setFontFamily()     -> the font family (any family installed
 *                                          on the machine; the property editor
 *                                          lists them via FontSelector).
 *   - fontStyle()/setFontStyle()       -> the font STYLE/variant name within the
 *                                          family as reported by
 *                                          QFontDatabase::styles() (e.g. "Bold",
 *                                          "Light", "Italic", "Semibold"). Empty
 *                                          means the family's default ("normal").
 *                                          Resolved to a real QFont via
 *                                          QFontDatabase::font(family, style, size).
 *   - fontSize()/setFontSize()         -> the point size of the sample text.
 *   - backgroundColor()/setBackgroundColor() -> reused as the TEXT COLOUR (so the
 *                                          colour is persisted for free by
 *                                          DiagramComponent::toYAML()'s `color:`).
 *   - exclusiveColor()/setExclusiveColor() -> a flag meaning "only use this colour
 *                                          for this text style" (a hint for prompt
 *                                          generation / downstream consumers).
 *
 * The bounding box is sized automatically from the font metrics of the content
 * (updateSize()), so a Style Guide column can stack styles without overlap.
 *
 * Defaults (constructor): name "New Text Style", content "The quick brown fox",
 * font = the application default family at 18pt, colour black, exclusive false.
 *
 * Serialization formats:
 *   - toPlantUML(): a one-line readable comment, e.g.
 *       "' text style <Name>: <family> <size>pt <#colour>\n" (export only).
 *   - toText():     a key/value block, one per line (order-independent on read):
 *         style: <name>
 *         content: <sample text>
 *         font: <family>
 *         fontstyle: <style/variant name; may be empty>
 *         size: <point size int>
 *         color: <#rrggbb>
 *         exclusive: <0|1>
 *   - fromText():   parses those lines, applies them, recomputes the size,
 *                   repaints and emits componentChanged().
 */
class TextStyleComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a default style (see "Defaults" above).
    explicit TextStyleComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::TextStyle.
    ComponentType componentType() const override { return ComponentType::TextStyle; }

    // The sample text drawn in this style.
    QString content() const { return m_content; }
    // Sets the sample text, recomputes the box size, repaints and emits
    // componentChanged(). No-op if unchanged.
    void setContent(const QString& content);

    // The font family used to render the sample text.
    QString fontFamily() const { return m_fontFamily; }
    // Sets the font family, recomputes size, repaints and emits. No-op if unchanged.
    void setFontFamily(const QString& family);

    // The font style/variant name within the family (e.g. "Bold", "Light",
    // "Italic"); empty means the family default ("normal").
    QString fontStyle() const { return m_fontStyle; }
    // Sets the style/variant name, recomputes size, repaints and emits. No-op if
    // unchanged. The name should be one reported by QFontDatabase::styles(family);
    // an unknown name falls back to the family default when rendered.
    void setFontStyle(const QString& style);

    // The point size used to render the sample text.
    int fontSize() const { return m_fontSize; }
    // Sets the point size (clamped to >= 1), recomputes size, repaints and emits.
    void setFontSize(int size);

    // Whether this colour should be used ONLY for this text style.
    bool exclusiveColor() const { return m_exclusiveColor; }
    // Sets the exclusive-colour flag and emits componentChanged(). No-op if unchanged.
    void setExclusiveColor(bool exclusive);

    // Draws the style-name label and the sample content, then the selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns the one-line readable comment (see class comment). Export only.
    QString toPlantUML() const override;

    // Returns the key/value block documented in the class comment.
    QString toText() const override;

    // Parses the key/value block, applies it, recomputes size, repaints + emits.
    void fromText(const QString& text) override;

private:
    // Recompute width/height from the content's font metrics (called whenever the
    // content/font/style/size change) so the style box always fits its sample text.
    void updateSize();
    // Build the QFont for the sample text honouring family/style/size. Uses
    // QFontDatabase::font(family, style, size) when a style is set, else
    // QFont(family, size).
    QFont sampleFont() const;

    QString m_content;       // The sample text rendered in this style.
    QString m_fontFamily;    // Font family for the sample text.
    QString m_fontStyle;     // Style/variant within the family ("" = normal).
    int m_fontSize;          // Point size for the sample text.
    bool m_exclusiveColor;   // "Only use this colour for this text style" flag.
};
