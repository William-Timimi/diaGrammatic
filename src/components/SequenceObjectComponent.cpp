#include "SequenceObjectComponent.h"
#include <QPainter>

SequenceObjectComponent::SequenceObjectComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_backgroundColor = QColor("#F4F8E8");
    setSize(100, 50);
}

void SequenceObjectComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);

    // Draw rectangle for object
    painter->drawRect(0, 0, m_width, 40);

    // Draw lifeline
    QPen dashedPen(Qt::black, 1, Qt::DashLine);
    painter->setPen(dashedPen);
    painter->drawLine(QPointF(m_width / 2, 40), QPointF(m_width / 2, m_height));

    // Draw name
    painter->setPen(Qt::black);
    QFont font = painter->font();
    font.setUnderline(true);
    painter->setFont(font);
    painter->drawText(QRectF(0, 0, m_width, 40), Qt::AlignCenter, m_name);

    paintSelectionHighlight(painter);
}

QString SequenceObjectComponent::toPlantUML() const {
    return QString("participant %1\n").arg(m_name);
}

QString SequenceObjectComponent::toText() const {
    QString text = QString("participant %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void SequenceObjectComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("participant ")) {
            m_name = trimmed.mid(12).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
