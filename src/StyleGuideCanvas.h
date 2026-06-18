#pragma once

/**
 * StyleGuideCanvas
 * ----------------
 * A specialized DiagramCanvas for the Style Guide "board" (DiagramType::
 * StyleGuide). Instead of free-form UML placement, elements are organized into
 * fixed vertical COLUMNS and cannot be moved freely: the only movement allowed
 * is reordering elements WITHIN their column by dragging them up/down. Horizontal
 * placement (which column, and centring within it) is fully automatic.
 *
 * Columns (left -> right), see columnTitle()/columnCount():
 *   0 "Typography" - holds TextStyleComponent items (added from the palette).
 *   1 "Colours"    - holds ColorSwatchComponent items.
 *   2 "Assets"     - reserved/placeholder (no add support yet).
 * A component's column is determined purely by its ComponentType
 * (columnForType()); a component never changes columns.
 *
 * Layout (relayout()): for each column, its components are stable-sorted by their
 * current y, then re-stacked top-to-bottom at a fixed column-centre x with a
 * uniform gap. relayout() uses setPos() only (which does not emit
 * componentChanged), so it never feeds back into the undo history or recurses.
 * It runs:
 *   - after addComponent()/removeComponent() (new item appended to the bottom of
 *     its column);
 *   - on mouse release (snaps a just-dragged item into its new sorted slot);
 *   - when a component reports a change that is NOT an in-progress drag (e.g. a
 *     font-size edit grew a text style) -- see scheduleRelayout();
 *   - on showEvent (normalizes a freshly-loaded board to the current geometry).
 *
 * Column headers are drawn in drawBackground() as labelled pills along the top;
 * they are painted, not scene items, so they are never selectable or movable.
 *
 * Everything else (selection, the property editor wiring, zoom, save/load via
 * DiagramSerializer, undo/redo) is inherited unchanged from DiagramCanvas.
 */

#include "DiagramCanvas.h"

class QPainter;
class QShowEvent;
class QMouseEvent;

class StyleGuideCanvas : public DiagramCanvas {
    Q_OBJECT

public:
    // Builds a Style Guide canvas (diagramType() == DiagramType::StyleGuide).
    explicit StyleGuideCanvas(QWidget* parent = nullptr);

    // Number of columns on the board (3: Typography / Colours / Assets).
    static int columnCount() { return 3; }
    // Human-readable title for column `col` (0..columnCount()-1), or "" if out of
    // range. Drawn as the column header.
    static QString columnTitle(int col);
    // The column a component of `type` belongs to: TextStyle -> 0, ColorSwatch -> 1,
    // anything else -> -1 (not placed). Used by relayout() to bucket components.
    static int columnForType(ComponentType type);
    // The scene x-coordinate of the centre of column `col`. Public so tests can
    // assert that a component is centred in the right column.
    static qreal columnCenterX(int col);

    // Adds `component`, parks it at the bottom of its column, then relayout()s.
    void addComponent(DiagramComponent* component) override;
    // Removes `component`, then relayout()s the remaining items.
    void removeComponent(DiagramComponent* component) override;

    // Re-stack every column: sort each column's components by current y and lay
    // them out at the column centre with a uniform vertical gap. Idempotent;
    // safe to call at any time. setPos() only (no modified/undo side effects).
    void relayout();

protected:
    // Draw the column header pills/labels behind the items.
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    // Snap a just-dragged element into its sorted column slot after a drag.
    void mouseReleaseEvent(QMouseEvent* event) override;
    // Normalize the board layout once it becomes visible (e.g. after load).
    void showEvent(QShowEvent* event) override;

private slots:
    // A component reported a change. Relayout UNLESS the left mouse button is held
    // (an in-progress drag), in which case the snap is deferred to mouseRelease so
    // the item can follow the cursor while being dragged to reorder.
    void scheduleRelayout();

private:
    bool m_inRelayout;   // Reentrancy guard for relayout().
};
