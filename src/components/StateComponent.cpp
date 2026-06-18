#include "StateComponent.h"
#include <QPainter>

StateComponent::StateComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
    , m_isInitial(false)
    , m_isFinal(false)
{
    m_backgroundColor = QColor("#F8F8E8");
    setSize(100, 50);
}

void StateComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);

    if (m_isInitial) {
        // Draw filled circle for initial state
        painter->setBrush(Qt::black);
        painter->drawEllipse(QPointF(m_width / 2, m_height / 2), 10, 10);
    } else if (m_isFinal) {
        // Draw double circle for final state
        painter->drawEllipse(QPointF(m_width / 2, m_height / 2), 15, 15);
        painter->setBrush(Qt::black);
        painter->drawEllipse(QPointF(m_width / 2, m_height / 2), 10, 10);
    } else {
        // Draw rounded rectangle
        painter->drawRoundedRect(boundingRect(), 10, 10);
        painter->drawText(boundingRect(), Qt::AlignCenter, m_name);
    }

    paintSelectionHighlight(painter);
}

void StateComponent::setInitial(bool initial) {
    m_isInitial = initial;
    if (initial) m_isFinal = false;
    update();
    emit componentChanged();
}

void StateComponent::setFinal(bool final) {
    m_isFinal = final;
    if (final) m_isInitial = false;
    update();
    emit componentChanged();
}

QString StateComponent::toPlantUML() const {
    if (m_isInitial) {
        return "[*] --> " + m_name + "\n";
    } else if (m_isFinal) {
        return m_name + " --> [*]\n";
    }
    return QString("state %1\n").arg(m_name);
}

QString StateComponent::toText() const {
    QString text;
    if (m_isInitial) {
        text = "state [initial] " + m_name + "\n";
    } else if (m_isFinal) {
        text = "state [final] " + m_name + "\n";
    } else {
        text = "state " + m_name + "\n";
    }
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void StateComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    m_isInitial = false;
    m_isFinal = false;

    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.contains("[initial]")) {
            m_isInitial = true;
            m_name = trimmed.remove("state").remove("[initial]").trimmed();
        } else if (trimmed.contains("[final]")) {
            m_isFinal = true;
            m_name = trimmed.remove("state").remove("[final]").trimmed();
        } else if (trimmed.startsWith("state ")) {
            m_name = trimmed.mid(6).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
