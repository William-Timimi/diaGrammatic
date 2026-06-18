#include "AutoRouter.h"
#include "../components/DiagramComponent.h"
#include <QGraphicsScene>
#include <QtMath>
#include <QSet>
#include <QQueue>

QList<QPointF> AutoRouter::route(DiagramComponent* from, DiagramComponent* to, QGraphicsScene* scene) {
    if (!from || !to) {
        return {};
    }

    QRectF fromRect = from->sceneBoundingRect();
    QRectF toRect = to->sceneBoundingRect();

    // Find connection points (center of edges)
    QPointF start = fromRect.center();
    QPointF end = toRect.center();

    // Simple direct routing for now
    // A full A* implementation would be complex and exceed reasonable length
    // This creates an orthogonal route with simple obstacle avoidance

    QList<QRectF> obstacles = getObstacles(from, to, scene);
    QList<QPointF> waypoints;

    // Determine initial direction
    qreal dx = end.x() - start.x();
    qreal dy = end.y() - start.y();

    // Start from edge of source component
    QPointF startEdge = start;
    if (qAbs(dx) > qAbs(dy)) {
        startEdge.setX(start.x() + (dx > 0 ? fromRect.width() / 2 : -fromRect.width() / 2));
    } else {
        startEdge.setY(start.y() + (dy > 0 ? fromRect.height() / 2 : -fromRect.height() / 2));
    }

    // End at edge of target component
    QPointF endEdge = end;
    if (qAbs(dx) > qAbs(dy)) {
        endEdge.setX(end.x() + (dx > 0 ? -toRect.width() / 2 : toRect.width() / 2));
    } else {
        endEdge.setY(end.y() + (dy > 0 ? -toRect.height() / 2 : toRect.height() / 2));
    }

    waypoints.append(startEdge);

    // Simple orthogonal routing
    if (qAbs(dx) > qAbs(dy)) {
        // Horizontal then vertical
        QPointF mid(endEdge.x(), startEdge.y());
        if (!lineIntersectsObstacles(startEdge, mid, obstacles)) {
            waypoints.append(mid);
        } else {
            // Route around
            qreal midY = (startEdge.y() + endEdge.y()) / 2;
            waypoints.append(QPointF(startEdge.x(), midY));
            waypoints.append(QPointF(endEdge.x(), midY));
        }
    } else {
        // Vertical then horizontal
        QPointF mid(startEdge.x(), endEdge.y());
        if (!lineIntersectsObstacles(startEdge, mid, obstacles)) {
            waypoints.append(mid);
        } else {
            // Route around
            qreal midX = (startEdge.x() + endEdge.x()) / 2;
            waypoints.append(QPointF(midX, startEdge.y()));
            waypoints.append(QPointF(midX, endEdge.y()));
        }
    }

    waypoints.append(endEdge);

    return simplifyPath(waypoints);
}

QList<QRectF> AutoRouter::getObstacles(DiagramComponent* from, DiagramComponent* to, QGraphicsScene* scene) {
    QList<QRectF> obstacles;

    if (!scene) {
        return obstacles;
    }

    for (QGraphicsItem* item : scene->items()) {
        DiagramComponent* comp = dynamic_cast<DiagramComponent*>(item);
        if (comp && comp != from && comp != to) {
            QRectF rect = comp->sceneBoundingRect();
            rect.adjust(-10, -10, 10, 10);  // Add margin
            obstacles.append(rect);
        }
    }

    return obstacles;
}

bool AutoRouter::lineIntersectsObstacles(const QPointF& p1, const QPointF& p2, const QList<QRectF>& obstacles) {
    QLineF line(p1, p2);

    for (const QRectF& obstacle : obstacles) {
        if (obstacle.contains(p1) || obstacle.contains(p2)) {
            return true;
        }

        // Check if line intersects rectangle edges
        QLineF edges[4] = {
            QLineF(obstacle.topLeft(), obstacle.topRight()),
            QLineF(obstacle.topRight(), obstacle.bottomRight()),
            QLineF(obstacle.bottomRight(), obstacle.bottomLeft()),
            QLineF(obstacle.bottomLeft(), obstacle.topLeft())
        };

        for (const QLineF& edge : edges) {
            QPointF intersection;
            if (line.intersects(edge, &intersection) == QLineF::BoundedIntersection) {
                return true;
            }
        }
    }

    return false;
}

qreal AutoRouter::heuristic(const QPointF& p1, const QPointF& p2) {
    // Manhattan distance (orthogonal routing)
    return qAbs(p1.x() - p2.x()) + qAbs(p1.y() - p2.y());
}

QList<QPointF> AutoRouter::simplifyPath(const QList<QPointF>& path) {
    if (path.size() <= 2) {
        return path;
    }

    QList<QPointF> simplified;
    simplified.append(path.first());

    for (int i = 1; i < path.size() - 1; ++i) {
        QPointF prev = path[i - 1];
        QPointF curr = path[i];
        QPointF next = path[i + 1];

        // Check if points are collinear
        bool horizontal1 = qAbs(prev.y() - curr.y()) < 1;
        bool horizontal2 = qAbs(curr.y() - next.y()) < 1;
        bool vertical1 = qAbs(prev.x() - curr.x()) < 1;
        bool vertical2 = qAbs(curr.x() - next.x()) < 1;

        // Only add if direction changes
        if (!((horizontal1 && horizontal2) || (vertical1 && vertical2))) {
            simplified.append(curr);
        }
    }

    simplified.append(path.last());
    return simplified;
}

QList<QPointF> AutoRouter::getNeighbors(const QPointF& point, const QList<QRectF>& obstacles) {
    QList<QPointF> neighbors;
    qreal step = 20;

    QPointF candidates[] = {
        QPointF(point.x() + step, point.y()),
        QPointF(point.x() - step, point.y()),
        QPointF(point.x(), point.y() + step),
        QPointF(point.x(), point.y() - step)
    };

    for (const QPointF& candidate : candidates) {
        bool valid = true;
        for (const QRectF& obstacle : obstacles) {
            if (obstacle.contains(candidate)) {
                valid = false;
                break;
            }
        }
        if (valid) {
            neighbors.append(candidate);
        }
    }

    return neighbors;
}
