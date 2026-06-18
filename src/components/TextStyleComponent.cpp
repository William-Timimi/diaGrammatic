#include "TextStyleComponent.h"
#include <QPainter>
#include <QFont>
#include <QFontMetrics>
#include <QFontDatabase>
#include <QApplication>

namespace {
// Height of the small style-name label drawn above the sample text.
constexpr int kLabelHeight = 18;
// Inner padding around the content.
constexpr int kPadding = 10;
}

TextStyleComponent::TextStyleComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
    , m_content("The quick brown fox")
    , m_fontFamily(QApplication::font().family())
    , m_fontSize(18)
    , m_exclusiveColor(false)
{
    m_name = "New Text Style";
    m_backgroundColor = QColor(Qt::black);   // reused as the text colour
    updateSize();
}

QFont TextStyleComponent::sampleFont() const {
    if (!m_fontStyle.isEmpty()) {
        // Resolve the named style/variant (weight + italic) for this family.
        QFont f = QFontDatabase::font(m_fontFamily, m_fontStyle, m_fontSize);
        f.setPointSize(m_fontSize);   // ensure the requested point size is honoured
        return f;
    }
    return QFont(m_fontFamily, m_fontSize);
}

void TextStyleComponent::updateSize() {
    QFont f = sampleFont();
    QFontMetrics fm(f);
    const int contentW = fm.horizontalAdvance(m_content.isEmpty() ? m_name : m_content);
    const int w = qMax(220, contentW + 2 * kPadding);
    const int h = kLabelHeight + fm.height() + 2 * kPadding;
    setSize(w, h);
}

void TextStyleComponent::setContent(const QString& content) {
    if (m_content == content) {
        return;
    }
    m_content = content;
    updateSize();   // updateSize() repaints and emits componentChanged()
}

void TextStyleComponent::setFontFamily(const QString& family) {
    if (m_fontFamily == family) {
        return;
    }
    m_fontFamily = family;
    updateSize();
}

void TextStyleComponent::setFontStyle(const QString& style) {
    if (m_fontStyle == style) {
        return;
    }
    m_fontStyle = style;
    updateSize();
}

void TextStyleComponent::setFontSize(int size) {
    size = qMax(1, size);
    if (m_fontSize == size) {
        return;
    }
    m_fontSize = size;
    updateSize();
}

void TextStyleComponent::setExclusiveColor(bool exclusive) {
    if (m_exclusiveColor == exclusive) {
        return;
    }
    m_exclusiveColor = exclusive;
    emit componentChanged();
}

void TextStyleComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setRenderHint(QPainter::TextAntialiasing);

    const QRectF r = boundingRect();

    // Style-name label (small, muted), with an exclusive-colour marker if set.
    QFont labelFont = painter->font();
    labelFont.setPointSize(9);
    painter->setFont(labelFont);
    painter->setPen(QColor(120, 120, 120));
    QString label = m_name;
    if (m_exclusiveColor) {
        label += "  ●";   // ● marker = colour locked to this style
    }
    painter->drawText(QRectF(kPadding, 2, r.width() - 2 * kPadding, kLabelHeight),
                      Qt::AlignLeft | Qt::AlignVCenter, label);

    // Sample content in the chosen font / style / size / colour.
    QFont contentFont = sampleFont();
    painter->setFont(contentFont);
    painter->setPen(m_backgroundColor);
    painter->drawText(QRectF(kPadding, kLabelHeight + kPadding / 2.0,
                             r.width() - 2 * kPadding, r.height() - kLabelHeight - kPadding),
                      Qt::AlignLeft | Qt::AlignVCenter, m_content);

    paintSelectionHighlight(painter);
}

QString TextStyleComponent::toPlantUML() const {
    const QString styleSuffix = m_fontStyle.isEmpty() ? QString() : (" " + m_fontStyle);
    return QString("' text style %1: %2%3 %4pt %5\n")
        .arg(m_name, m_fontFamily, styleSuffix, QString::number(m_fontSize), m_backgroundColor.name());
}

QString TextStyleComponent::toText() const {
    return QString("style: %1\ncontent: %2\nfont: %3\nfontstyle: %4\nsize: %5\ncolor: %6\nexclusive: %7")
        .arg(m_name,
             m_content,
             m_fontFamily,
             m_fontStyle,
             QString::number(m_fontSize),
             m_backgroundColor.name(),
             m_exclusiveColor ? "1" : "0");
}

void TextStyleComponent::fromText(const QString& text) {
    const QStringList lines = text.split('\n');
    for (const QString& line : lines) {
        // Match on the first ": " so values may themselves contain colons.
        const int sep = line.indexOf(':');
        if (sep < 0) {
            continue;
        }
        const QString key = line.left(sep).trimmed();
        const QString value = line.mid(sep + 1).trimmed();
        if (key == "style") {
            m_name = value;
        } else if (key == "content") {
            m_content = value;
        } else if (key == "font") {
            m_fontFamily = value;
        } else if (key == "fontstyle") {
            m_fontStyle = value;
        } else if (key == "size") {
            const int s = value.toInt();
            if (s > 0) {
                m_fontSize = s;
            }
        } else if (key == "color") {
            QColor c(value);
            if (c.isValid()) {
                m_backgroundColor = c;
            }
        } else if (key == "exclusive") {
            m_exclusiveColor = (value == "1" || value.toLower() == "true");
        }
    }
    updateSize();   // repaints + emits componentChanged()
}
