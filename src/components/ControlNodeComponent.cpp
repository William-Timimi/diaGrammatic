#include "ControlNodeComponent.h"
#include <QPainter>

ControlNodeComponent::ControlNodeComponent(ComponentType kind, QGraphicsItem* parent)
    : DiagramComponent(parent)
    , m_kind(kind)
{
    switch (kind) {
        case ComponentType::DecisionNode:
            m_backgroundColor = QColor("#FBF6D5");
            setSize(90, 60);
            break;
        case ComponentType::ForkJoinNode:
            m_backgroundColor = Qt::black;
            setSize(120, 30);
            break;
        case ComponentType::InitialNode:
        case ComponentType::FinalNode:
        default:
            m_backgroundColor = Qt::white;
            setSize(50, 50);
            break;
    }
}

void ControlNodeComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));

    const QRectF r = boundingRect();
    const QPointF c = r.center();

    switch (m_kind) {
        case ComponentType::InitialNode: {
            const qreal radius = qMin(r.width(), r.height()) / 2.0 - 4.0;
            painter->setBrush(Qt::black);
            painter->drawEllipse(c, radius, radius);
            break;
        }
        case ComponentType::FinalNode: {
            const qreal outer = qMin(r.width(), r.height()) / 2.0 - 4.0;
            painter->setBrush(Qt::white);
            painter->drawEllipse(c, outer, outer);
            painter->setBrush(Qt::black);
            painter->drawEllipse(c, outer - 5.0, outer - 5.0);
            break;
        }
        case ComponentType::ForkJoinNode: {
            // A solid filled bar fills the whole node box.
            painter->setBrush(Qt::black);
            painter->drawRect(r);
            break;
        }
        case ComponentType::DecisionNode:
        default: {
            painter->setBrush(m_backgroundColor);
            QPolygonF diamond;
            diamond << QPointF(c.x(), r.top())
                    << QPointF(r.right(), c.y())
                    << QPointF(c.x(), r.bottom())
                    << QPointF(r.left(), c.y());
            painter->drawPolygon(diamond);
            if (!m_name.isEmpty()) {
                painter->drawText(r, Qt::AlignCenter, m_name);
            }
            break;
        }
    }

    paintSelectionHighlight(painter);
}

QString ControlNodeComponent::keywordFor(ComponentType kind) {
    switch (kind) {
        case ComponentType::InitialNode:  return "initial";
        case ComponentType::FinalNode:    return "final";
        case ComponentType::DecisionNode: return "decision";
        case ComponentType::ForkJoinNode: return "fork";
        default:                          return "node";
    }
}

QString ControlNodeComponent::toPlantUML() const {
    switch (m_kind) {
        case ComponentType::InitialNode:  return "start\n";
        case ComponentType::FinalNode:    return "stop\n";
        case ComponentType::ForkJoinNode: return "fork\n";
        case ComponentType::DecisionNode:
            return m_name.isEmpty() ? QString()
                                    : QString("if (%1) then\n").arg(m_name);
        default:
            return QString();
    }
}

QString ControlNodeComponent::toText() const {
    QString text = keywordFor(m_kind);
    if (!m_name.isEmpty()) {
        text += " " + m_name;
    }
    text += "\n";
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void ControlNodeComponent::fromText(const QString& text) {
    const QString keyword = keywordFor(m_kind);
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        } else if (trimmed.startsWith(keyword)) {
            m_name = trimmed.mid(keyword.length()).trimmed();
        }
    }
    update();
    emit componentChanged();
}
