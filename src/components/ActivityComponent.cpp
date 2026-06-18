#include "ActivityComponent.h"
#include <QPainter>

ActivityComponent::ActivityComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_backgroundColor = QColor("#E8F8F4");
    setSize(120, 50);
}

void ActivityComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);

    // Draw rounded rectangle for activity
    painter->drawRoundedRect(boundingRect(), 20, 20);
    painter->drawText(boundingRect(), Qt::AlignCenter, m_name);

    paintSelectionHighlight(painter);
}

QString ActivityComponent::toPlantUML() const {
    return QString(":%1;\n").arg(m_name);
}

QString ActivityComponent::toText() const {
    QString text = QString("activity %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void ActivityComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("activity ")) {
            m_name = trimmed.mid(9).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
