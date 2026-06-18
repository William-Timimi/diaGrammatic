#include "ComponentComponent.h"
#include <QPainter>

ComponentComponent::ComponentComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_backgroundColor = QColor("#F8F4E8");
    setSize(120, 80);
}

void ComponentComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);

    // Draw main rectangle
    painter->drawRect(20, 0, m_width - 20, m_height);

    // Draw component symbol (two small rectangles on left)
    painter->drawRect(0, 15, 20, 10);
    painter->drawRect(0, 30, 20, 10);

    // Draw name
    painter->drawText(QRectF(20, 0, m_width - 20, m_height), Qt::AlignCenter, m_name);

    paintSelectionHighlight(painter);
}

QString ComponentComponent::toPlantUML() const {
    return QString("component %1\n").arg(m_name);
}

QString ComponentComponent::toText() const {
    QString text = QString("component %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void ComponentComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("component ")) {
            m_name = trimmed.mid(10).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
