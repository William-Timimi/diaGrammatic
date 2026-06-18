#include "UseCaseComponent.h"
#include <QPainter>

UseCaseComponent::UseCaseComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_backgroundColor = QColor("#E8F8E8");
    setSize(120, 60);
}

void UseCaseComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);

    // Draw ellipse
    painter->drawEllipse(boundingRect());

    // Draw name
    painter->drawText(boundingRect(), Qt::AlignCenter, m_name);

    paintSelectionHighlight(painter);
}

QString UseCaseComponent::toPlantUML() const {
    return QString("usecase %1\n").arg(m_name);
}

QString UseCaseComponent::toText() const {
    QString text = QString("usecase %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void UseCaseComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("usecase ")) {
            m_name = trimmed.mid(8).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
