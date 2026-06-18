#pragma once

#include <QGraphicsItem>
#include <QList>
#include <QPointF>
#include "../DiagramType.h"

class DiagramComponent;

/**
 * Connection
 *
 * A QGraphicsItem representing a directed link (edge) between two
 * DiagramComponents -- association, generalization, dependency, message, etc.
 * The exact ConnectionType determines how it renders (line style + end
 * decoration) and how it exports to PlantUML/YAML.
 *
 * Role / collaborators:
 *   - Holds NON-OWNING pointers to its two endpoint components (m_from, m_to).
 *     It does not delete them; they outlive or are managed by the scene. The
 *     pointers may be null in serialization paths (toPlantUML returns ""/empty,
 *     toYAML writes "null") -- callers must keep them valid for rendering.
 *   - AutoRouter::route(from, to, scene) computes the polyline; the caller then
 *     feeds the result to setWaypoints(). Connection itself does NOT call the
 *     router -- it only stores and draws the waypoints handed to it.
 *
 * Ownership & lifetime: added to a QGraphicsScene which then owns/deletes it.
 * NOT a QObject (no signals); pure QGraphicsItem.
 *
 * Z-order: setZValue(-1) in the constructor so connections always draw BEHIND
 * components.
 *
 * Coordinate system: m_waypoints are in SCENE coordinates (AutoRouter works in
 * scene coords via sceneBoundingRect). Because this item is added at the
 * default position, item-local and scene coords coincide for drawing.
 *
 * Auto-routing invariant: m_autoRouted defaults to true. Clicking the
 * connection (mousePressEvent) flips it to false -- "manual edit disables
 * auto-routing" -- which is the signal to the owner that it should stop
 * re-routing this edge and preserve the user's waypoints. toYAML() only
 * persists explicit points when NOT auto-routed.
 *
 * Rendering notes (paint): requires >= 2 waypoints or it draws nothing. Corners
 * are rounded with a quadratic curve (radius ~10). The end decoration is chosen
 * by ConnectionType (open arrow / hollow arrow / hollow or filled diamond). The
 * line is DASHED for Dependency, Realization, Include, Extend and Return; solid
 * otherwise. The label, if any, is centered near the middle waypoint. A SELECTED
 * connection is drawn thicker (3px vs 1px) and in selectionColor() (blue) so it
 * is highlighted the same way selected components are.
 */
class Connection : public QGraphicsItem {
public:
    // from/to: the endpoint components (stored as non-owning pointers; may be
    // null only in non-render code paths). type: initial ConnectionType.
    // Starts auto-routed (m_autoRouted = true) with no waypoints yet -- the
    // owner must call setWaypoints() (typically via AutoRouter) before it draws.
    explicit Connection(DiagramComponent* from, DiagramComponent* to, ConnectionType type);

    // Bounding box of the waypoint polyline expanded by a 20px margin (to cover
    // arrowheads/curves). Empty rect when there are no waypoints.
    QRectF boundingRect() const override;
    // Filled with the route's contents.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    // Hit-test shape: a 10px-wide stroke around the waypoint polyline (so the
    // thin line is easily clickable). Empty when fewer than 2 waypoints.
    QPainterPath shape() const override;

    DiagramComponent* from() const { return m_from; }
    DiagramComponent* to() const { return m_to; }

    ConnectionType connectionType() const { return m_type; }
    // Changes the link type and repaints (update()). Does not re-route.
    void setConnectionType(ConnectionType type);

    QString label() const { return m_label; }
    // Sets the text drawn at the midpoint and repaints (update()).
    void setLabel(const QString& label);

    QList<QPointF> waypoints() const { return m_waypoints; }
    // Replaces the routed polyline (scene coords). Calls prepareGeometryChange()
    // then update(). Does NOT change m_autoRouted.
    void setWaypoints(const QList<QPointF>& waypoints);

    bool isAutoRouted() const { return m_autoRouted; }
    // Explicitly sets the auto-routed flag (no repaint, no geometry change).
    void setAutoRouted(bool autoRouted);

    // Notifies the scene of a pending geometry change and requests a repaint.
    // Intended to be called after the AutoRouter has updated routing. Does not
    // itself recompute waypoints.
    void updatePath();

    // PlantUML fragment "<from.name> <arrow> <to.name>[ : label]\n". Arrow token
    // is chosen from m_type (see DiagramType.h map; default is " --> ").
    // Returns "" if either endpoint is null.
    QString toPlantUML() const;
    // YAML list entry with from/to ids (or "null"), type as a raw int,
    // label, and auto_routed flag. Explicit points are emitted ONLY when the
    // connection is not auto-routed and has waypoints.
    QString toYAML() const;

protected:
    // On press, sets m_autoRouted = false: a manual interaction pins the route.
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

private:
    // Draws a solid open/filled arrowhead at p2, oriented along p1->p2.
    void drawArrowHead(QPainter* painter, const QPointF& p1, const QPointF& p2);
    // Draws a diamond at p2 oriented along p1->p2; filled black if 'filled',
    // else white (used for composition vs aggregation).
    void drawDiamond(QPainter* painter, const QPointF& p1, const QPointF& p2, bool filled);

    DiagramComponent* m_from;       // Source endpoint (non-owning).
    DiagramComponent* m_to;         // Target endpoint (non-owning); arrow/decoration points here.
    ConnectionType m_type;          // Drives rendering and PlantUML arrow token.
    QString m_label;                // Optional midpoint label.
    QList<QPointF> m_waypoints;     // Polyline in scene coords; needs >=2 to render.
    bool m_autoRouted;              // True until a manual click; gates re-routing & YAML points.
    QPainterPath m_path;            // (Reserved) cached path; not currently populated by paint.
};
