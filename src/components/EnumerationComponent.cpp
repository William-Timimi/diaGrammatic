#include "EnumerationComponent.h"
#include <QPainter>
#include <QFontMetrics>

EnumerationComponent::EnumerationComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_name = "Enum";
    m_backgroundColor = QColor("#F0EAF8");
    updateSize();
}

void EnumerationComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);
    painter->drawRect(boundingRect());

    QFont font = painter->font();
    qreal y = 8;

    // Stereotype.
    QFont italic = font;
    italic.setItalic(true);
    painter->setFont(italic);
    painter->drawText(QRectF(5, y, m_width - 10, 18), Qt::AlignCenter, "<<enumeration>>");
    y += 18;

    // Name.
    QFont bold = font;
    bold.setBold(true);
    painter->setFont(bold);
    painter->drawText(QRectF(5, y, m_width - 10, 20), Qt::AlignCenter, m_name);
    y += 24;

    painter->drawLine(0, y, m_width, y);
    y += 4;

    // Literals.
    painter->setFont(font);
    for (const QString& value : m_values) {
        painter->drawText(QRectF(8, y, m_width - 12, 18), Qt::AlignLeft, value);
        y += 18;
    }

    paintSelectionHighlight(painter);
}

void EnumerationComponent::setValues(const QStringList& values) {
    m_values = values;
    updateSize();
    update();
    emit componentChanged();
}

QString EnumerationComponent::toPlantUML() const {
    QString result = QString("enum %1 {\n").arg(m_name);
    for (const QString& value : m_values) {
        result += QString("  %1\n").arg(value);
    }
    result += "}\n";
    return result;
}

QString EnumerationComponent::toText() const {
    QString text = QString("enum %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    for (const QString& value : m_values) {
        text += value + "\n";
    }
    return text;
}

void EnumerationComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    m_values.clear();
    m_comment.clear();

    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("enum ")) {
            m_name = trimmed.mid(5).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        } else {
            m_values.append(trimmed);
        }
    }

    updateSize();
    update();
    emit componentChanged();
}

void EnumerationComponent::updateSize() {
    QFont font;
    QFontMetrics fm(font);

    qreal width = qMax(150.0, static_cast<qreal>(fm.horizontalAdvance(m_name)) + 20.0);
    for (const QString& value : m_values) {
        width = qMax(width, static_cast<qreal>(fm.horizontalAdvance(value)) + 24.0);
    }

    qreal height = 58 + m_values.size() * 18 + 6;
    setSize(width, height);
}
