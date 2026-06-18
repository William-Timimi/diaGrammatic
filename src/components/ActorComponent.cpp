#include "ActorComponent.h"
#include <QPainter>

ActorComponent::ActorComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_backgroundColor = QColor("#FFF8E8");
    setSize(80, 120);
}

void ActorComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));

    // Draw stick figure
    qreal centerX = m_width / 2;

    // Head
    painter->setBrush(Qt::white);
    painter->drawEllipse(QPointF(centerX, 20), 10, 10);

    // Body
    painter->drawLine(QPointF(centerX, 30), QPointF(centerX, 60));

    // Arms
    painter->drawLine(QPointF(centerX - 15, 40), QPointF(centerX + 15, 40));

    // Legs
    painter->drawLine(QPointF(centerX, 60), QPointF(centerX - 10, 80));
    painter->drawLine(QPointF(centerX, 60), QPointF(centerX + 10, 80));

    // Name
    painter->drawText(QRectF(0, 90, m_width, 30), Qt::AlignCenter, m_name);

    paintSelectionHighlight(painter);
}

QString ActorComponent::toPlantUML() const {
    return QString("actor %1\n").arg(m_name);
}

QString ActorComponent::toText() const {
    QString text = QString("actor %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void ActorComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("actor ")) {
            m_name = trimmed.mid(6).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
