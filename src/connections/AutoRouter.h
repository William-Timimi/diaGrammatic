#pragma once

#include <QPointF>
#include <QList>
#include <QRectF>

class DiagramComponent;
class QGraphicsScene;

/**
 * AutoRouter
 *
 * Stateless utility (all members static; never instantiated) that computes an
 * orthogonal waypoint polyline connecting two DiagramComponents, with simple
 * obstacle avoidance. The result is handed to Connection::setWaypoints().
 *
 * Role / collaborators:
 *   - route() is the only public entry point. The editor/canvas calls it for
 *     each auto-routed Connection (those whose isAutoRouted() is true) and
 *     pushes the returned points into the Connection.
 *   - Reads geometry from DiagramComponent::sceneBoundingRect() and enumerates
 *     other components in the QGraphicsScene as obstacles.
 *
 * Algorithm (despite the A*-style Node struct, the current implementation is
 * NOT a full A* search): route() picks the dominant axis between the two
 * centers, exits the source edge and enters the target edge on that axis, and
 * builds a 1- or 2-bend orthogonal (right-angle) path. If the first straight
 * leg would cross an obstacle, it instead routes via the midpoint of the two
 * edges. The path is then run through simplifyPath() to drop collinear points.
 * All coordinates are in SCENE space. The Node struct, heuristic() and
 * getNeighbors() are scaffolding for a grid A* that is not yet wired in.
 */
class AutoRouter {
public:
    // Computes an orthogonal waypoint list (scene coords) from 'from' to 'to',
    // avoiding other components in 'scene'. Returns an empty list if either
    // endpoint is null. The first/last points sit on the source/target edges;
    // intermediate points form right-angle bends. Side-effect free (does not
    // mutate the components, scene, or any connection).
    static QList<QPointF> route(DiagramComponent* from, DiagramComponent* to, QGraphicsScene* scene);

private:
    // A* search node (currently unused by route()). Cost-from-start g, heuristic
    // h, total f()=g+h, and a parent link for path reconstruction.
    struct Node {
        QPointF point;
        qreal g;  // Cost from start
        qreal h;  // Heuristic to end
        qreal f() const { return g + h; }
        Node* parent;

        Node(const QPointF& p, qreal g_ = 0, qreal h_ = 0, Node* parent_ = nullptr)
            : point(p), g(g_), h(h_), parent(parent_) {}
    };

    // Collects scene-bounding rects of every DiagramComponent in 'scene' EXCEPT
    // the two endpoints, each inflated by a 10px margin, to use as obstacles.
    static QList<QRectF> getObstacles(DiagramComponent* from, DiagramComponent* to, QGraphicsScene* scene);
    // True if segment p1->p2 touches any obstacle: either endpoint inside a
    // rect, or the segment crosses any rect edge (bounded intersection).
    static bool lineIntersectsObstacles(const QPointF& p1, const QPointF& p2, const QList<QRectF>& obstacles);
    // Manhattan distance |dx|+|dy| (orthogonal heuristic). A* scaffolding.
    static qreal heuristic(const QPointF& p1, const QPointF& p2);
    // Removes intermediate points that lie on a straight horizontal/vertical run
    // (collinear within 1px), keeping only direction-change corners. Returns the
    // input unchanged if it has <= 2 points.
    static QList<QPointF> simplifyPath(const QList<QPointF>& path);
    // Returns the 4 orthogonal neighbors of 'point' at a fixed 20px step that do
    // not fall inside an obstacle. A* scaffolding (unused by route()).
    static QList<QPointF> getNeighbors(const QPointF& point, const QList<QRectF>& obstacles);
};
