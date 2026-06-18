#pragma once

/**
 * MiniMap
 * -------
 * Small translucent overview widget overlaid on the top-right corner of a
 * DiagramCanvas. Renders a simplified bird's-eye view of the diagram and lets
 * the user click/drag to recenter the main view.
 *
 * Role / collaborators:
 *  - Constructed by DiagramCanvas (as its child) and holds a back-pointer to
 *    that canvas (m_canvas). It reads the canvas's component bounding rects and
 *    current viewport to draw, and calls canvas->centerOn() to navigate.
 *  - DiagramCanvas calls update()/repositionMiniMap() to keep it painted and
 *    pinned to the corner.
 *
 * Ownership / lifetime:
 *  - A child widget of the DiagramCanvas (Qt parent ownership). Does NOT own the
 *    canvas it points to.
 *
 * Non-obvious behavior (verified in .cpp):
 *  - Fixed size 250x200, translucent / no system background.
 *  - The drawn region is getSceneRect() (all components, padded) united with the
 *    current viewport rect, centered and uniformly scaled to fit -- so the whole
 *    diagram plus the current view is always visible.
 *  - Only components intersecting (roughly) the visible region are drawn, each
 *    as a filled grey rect; the viewport itself is drawn as a green rectangle.
 *  - paintEvent and mouseMoveEvent compute the same scene rect so click-to-recenter
 *    maps cursor positions back to the correct scene coordinates.
 */

#include <QWidget>

class DiagramCanvas;

class MiniMap : public QWidget {
    Q_OBJECT

public:
    // Creates the minimap for the given canvas (typically passed as parent too).
    // Sets fixed size and translucent background attributes.
    explicit MiniMap(DiagramCanvas* canvas, QWidget* parent = nullptr);

protected:
    // Paints the overview: background+border, simplified component rectangles,
    // and the current viewport rectangle, all scaled to fit the widget.
    void paintEvent(QPaintEvent* event) override;
    // Treats a press as a move so a single click recenters immediately.
    void mousePressEvent(QMouseEvent* event) override;
    // Maps the cursor position to scene coordinates (inverse of the paint
    // transform) and calls canvas->centerOn() to scroll the main view there,
    // then repaints.
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    // Bounding union of all components (padded by 50px), or a default 200x200
    // fallback when the diagram is empty. Used (united with the viewport) as the
    // region the minimap renders.
    QRectF getSceneRect() const;
    // The canvas's current viewport mapped into scene coordinates.
    QRectF getViewportRect() const;

    DiagramCanvas* m_canvas; // Back-pointer to the owning canvas (not owned)
};
