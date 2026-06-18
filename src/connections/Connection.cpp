#include "Connection.h"
#include "../components/DiagramComponent.h"
#include <QPainter>
#include <QPainterPath>
#include <QGraphicsSceneMouseEvent>
#include <QtMath>

Connection::Connection(DiagramComponent* from, DiagramComponent* to, ConnectionType type)
    : m_from(from)
    , m_to(to)
    , m_type(type)
    , m_autoRouted(true)
{
    setFlag(QGraphicsItem::ItemIsSelectable);
    setZValue(-1);  // Draw connections behind components
}

QRectF Connection::boundingRect() const {
    if (m_waypoints.isEmpty()) {
        return QRectF();
    }

    QRectF rect;
    for (const QPointF& p : m_waypoints) {
        rect = rect.united(QRectF(p.x() - 5, p.y() - 5, 10, 10));
    }
    return rect.adjusted(-20, -20, 20, 20);
}

QPainterPath Connection::shape() const {
    QPainterPath path;
    if (m_waypoints.size() >= 2) {
        path.moveTo(m_waypoints.first());
        for (int i = 1; i < m_waypoints.size(); ++i) {
            path.lineTo(m_waypoints[i]);
        }

        QPainterPathStroker stroker;
        stroker.setWidth(10);
        return stroker.createStroke(path);
    }
    return path;
}

void Connection::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    if (m_waypoints.size() < 2) {
        return;
    }

    painter->setRenderHint(QPainter::Antialiasing);

    // Determine pen style. A selected connection is drawn thicker and in the
    // shared selection blue so it stands out the same way selected components do.
    const QColor lineColor = isSelected() ? selectionColor() : QColor(Qt::black);
    QPen pen(lineColor, isSelected() ? 3 : 1);
    if (m_type == ConnectionType::Dependency || m_type == ConnectionType::Realization
        || m_type == ConnectionType::Include || m_type == ConnectionType::Extend
        || m_type == ConnectionType::Return) {
        pen.setStyle(Qt::DashLine);
    }
    painter->setPen(pen);

    // Draw path with rounded corners
    QPainterPath path;
    path.moveTo(m_waypoints[0]);

    for (int i = 1; i < m_waypoints.size(); ++i) {
        QPointF p1 = m_waypoints[i - 1];
        QPointF p2 = m_waypoints[i];

        if (i < m_waypoints.size() - 1) {
            QPointF p3 = m_waypoints[i + 1];
            qreal cornerRadius = 10;

            // Calculate corner points
            QLineF line1(p1, p2);
            QLineF line2(p2, p3);

            qreal len1 = qMin(line1.length() / 2, cornerRadius);
            qreal len2 = qMin(line2.length() / 2, cornerRadius);

            QPointF corner1 = p2 - QPointF((p2.x() - p1.x()) * len1 / line1.length(),
                                           (p2.y() - p1.y()) * len1 / line1.length());
            QPointF corner2 = p2 + QPointF((p3.x() - p2.x()) * len2 / line2.length(),
                                           (p3.y() - p2.y()) * len2 / line2.length());

            path.lineTo(corner1);
            path.quadTo(p2, corner2);
        } else {
            path.lineTo(p2);
        }
    }

    painter->drawPath(path);

    // Draw arrow head or other decorations
    QPointF p1 = m_waypoints[m_waypoints.size() - 2];
    QPointF p2 = m_waypoints.last();

    switch (m_type) {
        case ConnectionType::Association:
        case ConnectionType::Dependency:
        case ConnectionType::Include:
        case ConnectionType::Extend:
        case ConnectionType::Message:
        case ConnectionType::SimpleArrow:
            drawArrowHead(painter, p1, p2);
            break;

        case ConnectionType::Generalization:
        case ConnectionType::Realization:
            painter->setBrush(Qt::white);
            drawArrowHead(painter, p1, p2);
            break;

        case ConnectionType::Aggregation:
            drawDiamond(painter, p1, p2, false);
            break;

        case ConnectionType::Composition:
            drawDiamond(painter, p1, p2, true);
            break;

        default:
            break;
    }

    // Draw label
    if (!m_label.isEmpty() && m_waypoints.size() >= 2) {
        QPointF midPoint = (m_waypoints[m_waypoints.size() / 2] + m_waypoints[m_waypoints.size() / 2 - 1]) / 2;
        painter->drawText(QRectF(midPoint.x() - 50, midPoint.y() - 20, 100, 20), Qt::AlignCenter, m_label);
    }
}

void Connection::setConnectionType(ConnectionType type) {
    m_type = type;
    update();
}

void Connection::setLabel(const QString& label) {
    m_label = label;
    update();
}

void Connection::setWaypoints(const QList<QPointF>& waypoints) {
    prepareGeometryChange();
    m_waypoints = waypoints;
    update();
}

void Connection::setAutoRouted(bool autoRouted) {
    m_autoRouted = autoRouted;
}

void Connection::updatePath() {
    // This will be called by AutoRouter
    prepareGeometryChange();
    update();
}

QString Connection::toPlantUML() const {
    if (!m_from || !m_to) {
        return "";
    }

    QString arrow;
    switch (m_type) {
        case ConnectionType::Association:
            arrow = " -- ";
            break;
        case ConnectionType::Aggregation:
            arrow = " o-- ";
            break;
        case ConnectionType::Composition:
            arrow = " *-- ";
            break;
        case ConnectionType::Generalization:
            arrow = " <|-- ";
            break;
        case ConnectionType::Realization:
            arrow = " <|.. ";
            break;
        case ConnectionType::Dependency:
            arrow = " ..> ";
            break;
        case ConnectionType::Include:
            arrow = " .> ";
            break;
        case ConnectionType::Extend:
            arrow = " .> ";
            break;
        default:
            arrow = " --> ";
            break;
    }

    QString result = m_from->name() + arrow + m_to->name();
    if (!m_label.isEmpty()) {
        result += QString(" : %1").arg(m_label);
    }
    result += "\n";
    return result;
}

QString Connection::toYAML() const {
    QString yaml;
    yaml += "  - from: " + (m_from ? m_from->id() : QString("null")) + "\n";
    yaml += "    to: " + (m_to ? m_to->id() : QString("null")) + "\n";
    yaml += "    type: " + QString::number(static_cast<int>(m_type)) + "\n";
    yaml += "    label: \"" + m_label + "\"\n";
    yaml += "    auto_routed: " + QString(m_autoRouted ? "true" : "false") + "\n";

    if (!m_autoRouted && !m_waypoints.isEmpty()) {
        yaml += "    points:\n";
        for (const QPointF& p : m_waypoints) {
            yaml += QString("      - [%1, %2]\n").arg(p.x()).arg(p.y());
        }
    }

    return yaml;
}

void Connection::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    m_autoRouted = false;  // Manual edit disables auto-routing
    QGraphicsItem::mousePressEvent(event);
}

void Connection::drawArrowHead(QPainter* painter, const QPointF& p1, const QPointF& p2) {
    qreal arrowSize = 10;
    QLineF line(p1, p2);
    qreal angle = line.angle() * M_PI / 180.0;

    QPointF arrowP1 = p2 - QPointF(sin(angle + M_PI / 3) * arrowSize,
                                    cos(angle + M_PI / 3) * arrowSize);
    QPointF arrowP2 = p2 - QPointF(sin(angle + M_PI - M_PI / 3) * arrowSize,
                                    cos(angle + M_PI - M_PI / 3) * arrowSize);

    QPolygonF arrowHead;
    arrowHead << p2 << arrowP1 << arrowP2;
    painter->drawPolygon(arrowHead);
}

void Connection::drawDiamond(QPainter* painter, const QPointF& p1, const QPointF& p2, bool filled) {
    qreal size = 10;
    QLineF line(p1, p2);
    qreal angle = line.angle() * M_PI / 180.0;

    QPointF d1 = p2 - QPointF(sin(angle) * size, cos(angle) * size);
    QPointF d2 = d1 - QPointF(sin(angle + M_PI / 2) * size / 2, cos(angle + M_PI / 2) * size / 2);
    QPointF d3 = d1 - QPointF(sin(angle - M_PI / 2) * size / 2, cos(angle - M_PI / 2) * size / 2);
    QPointF d4 = d1 - QPointF(sin(angle) * size, cos(angle) * size);

    QPolygonF diamond;
    diamond << p2 << d2 << d4 << d3;

    if (filled) {
        painter->setBrush(Qt::black);
    } else {
        painter->setBrush(Qt::white);
    }
    painter->drawPolygon(diamond);
}
