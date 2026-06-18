#include "ColorSwatchComponent.h"
#include <QPainter>

ColorSwatchComponent::ColorSwatchComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_name = "Colour";
    m_backgroundColor = QColor("#4A90D9");
    setSize(150, 180);
}

QColor ColorSwatchComponent::contrastingTextColor(const QColor& bg) {
    // Perceived luminance (sRGB weighting). Light fills -> black text, dark -> white.
    const double luminance = (0.299 * bg.red() + 0.587 * bg.green() + 0.114 * bg.blue()) / 255.0;
    return luminance > 0.55 ? QColor(Qt::black) : QColor(Qt::white);
}

void ColorSwatchComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    const QRectF r = boundingRect();
    const qreal labelH = 30.0;
    // Largest centred square that fits above the name label.
    const qreal side = qMax<qreal>(10.0, qMin(r.width(), r.height() - labelH));
    const QRectF square((r.width() - side) / 2.0, 0.0, side, side);

    // The rounded colour square.
    painter->setPen(QPen(QColor(0, 0, 0, 40), 1));
    painter->setBrush(m_backgroundColor);
    painter->drawRoundedRect(square, 16, 16);

    // Centred hex value, in a contrasting colour.
    QFont hexFont = painter->font();
    hexFont.setPointSize(11);
    hexFont.setBold(true);
    painter->setFont(hexFont);
    painter->setPen(contrastingTextColor(m_backgroundColor));
    painter->drawText(square, Qt::AlignCenter, m_backgroundColor.name().toUpper());

    // Name label below the square.
    QFont nameFont = painter->font();
    nameFont.setBold(false);
    nameFont.setPointSize(10);
    painter->setFont(nameFont);
    painter->setPen(Qt::black);
    painter->drawText(QRectF(0, square.bottom() + 2, r.width(), labelH - 2),
                      Qt::AlignHCenter | Qt::AlignTop, m_name);

    paintSelectionHighlight(painter);
}

QString ColorSwatchComponent::toPlantUML() const {
    return QString("' colour %1: %2\n").arg(m_name, m_backgroundColor.name());
}

QString ColorSwatchComponent::toText() const {
    // Description is emitted LAST so it may safely span multiple lines.
    return QString("color: %1\nname: %2\ndescription: %3")
        .arg(m_backgroundColor.name(), m_name, m_comment);
}

void ColorSwatchComponent::fromText(const QString& text) {
    const QStringList lines = text.split('\n');
    for (int i = 0; i < lines.size(); ++i) {
        const QString trimmed = lines[i].trimmed();
        if (trimmed.startsWith("color:")) {
            QColor c(trimmed.mid(QStringLiteral("color:").length()).trimmed());
            if (c.isValid()) {
                m_backgroundColor = c;
            }
        } else if (trimmed.startsWith("name:")) {
            m_name = trimmed.mid(QStringLiteral("name:").length()).trimmed();
        } else if (trimmed.startsWith("description:")) {
            // Capture the remainder of the text verbatim (may be multi-line).
            QStringList desc;
            desc << trimmed.mid(QStringLiteral("description:").length()).trimmed();
            for (int j = i + 1; j < lines.size(); ++j) {
                desc << lines[j];
            }
            m_comment = desc.join('\n');
            break;
        }
    }
    update();
    emit componentChanged();
}
