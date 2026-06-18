#pragma once

#include <QWidget>
#include <QLabel>
#include <QMouseEvent>
#include "../DiagramType.h"

/**
 * ComponentButton
 *
 * A single clickable/draggable tile in the ComponentPalette, showing a
 * generated icon (64x64) above a wrapped text label. Fixed size 120x110.
 *
 * Each button represents EITHER a component type (Class, Actor, ...) OR a
 * connection type (Association, Generalization, ...); which one is selected by
 * the constructor used. isConnectionButton() distinguishes the two; the unused
 * type member is set to a harmless default (Association / Class).
 *
 * Interaction:
 *   - Click: emits clicked() (ComponentPalette translates this into
 *     componentRequested/connectionRequested).
 *   - Selection: setSelected(true) gives the tile a persistent BLUE highlight
 *     border (drawn in paintEvent). ComponentPalette uses this to keep the
 *     currently-active link type visibly marked while the Link tool is active.
 *   - Hover: draws a WHITE rounded highlight border via paintEvent (m_isHovered)
 *     when the tile is not selected; a selected tile keeps its blue border even
 *     while hovered.
 *   - Drag: only COMPONENT buttons are draggable. A left-press records the start
 *     point; once the pointer moves past QApplication::startDragDistance() with
 *     the left button held, a QDrag is started carrying MIME data
 *     "application/x-uml-component". The payload bytes are the integer
 *     ComponentType value as ASCII. The drag pixmap is the icon at 70% opacity
 *     with hotspot at its center; the drag uses Qt::CopyAction. DiagramCanvas
 *     decodes this MIME data on drop to create the corresponding component.
 *     CONNECTION buttons are intentionally NOT draggable (there is nowhere to
 *     drop a link type) - they are click-only.
 *
 * Ownership/lifetime: child labels are parented to this widget. Buttons are
 * created and owned by ComponentPalette, which deletes/rebuilds them when the
 * diagram type or tool mode changes.
 */
class ComponentButton : public QWidget {
    Q_OBJECT

public:
    // Construct a component-creating button (isConnectionButton() == false).
    // name = label text, type = component represented, icon = pre-rendered pixmap.
    explicit ComponentButton(const QString& name, ComponentType type, const QPixmap& icon, QWidget* parent = nullptr);
    // Construct a connection-creating button (isConnectionButton() == true).
    // name = label text, type = connection represented, icon = pre-rendered pixmap.
    explicit ComponentButton(const QString& name, ConnectionType type, const QPixmap& icon, QWidget* parent = nullptr);

    // The component type this button creates. Meaningful only when
    // isConnectionButton() == false (otherwise returns the default Class).
    ComponentType componentType() const { return m_componentType; }
    // The connection type this button creates. Meaningful only when
    // isConnectionButton() == true (otherwise returns the default Association).
    ConnectionType connectionType() const { return m_connectionType; }
    // True if this button represents a connection; false if a component.
    bool isConnectionButton() const { return m_isConnectionButton; }

    // Sets the persistent "selected" state. When true the tile draws a blue
    // highlight border that stays visible regardless of hover; when false it
    // shows the white hover border only while the pointer is over it. Repaints
    // on change.
    void setSelected(bool selected);
    // Whether this tile currently has the persistent blue selection border.
    bool isSelected() const { return m_isSelected; }

signals:
    // Emitted on a left-button click/release (a press that does not turn into a
    // drag). ComponentPalette uses it to emit componentRequested/connectionRequested.
    void clicked();

protected:
    // Records the drag start position on a left press.
    void mousePressEvent(QMouseEvent* event) override;
    // Emits clicked() on a left-button release inside the tile (a press that did
    // not turn into a drag).
    void mouseReleaseEvent(QMouseEvent* event) override;
    // Starts a QDrag once movement exceeds the drag threshold (see class notes
    // for the MIME format carried). No-op for connection buttons, which are not
    // draggable.
    void mouseMoveEvent(QMouseEvent* event) override;
    // Sets hover state on and repaints (highlight border).
    void enterEvent(QEnterEvent* event) override;
    // Clears hover state and repaints.
    void leaveEvent(QEvent* event) override;
    // Draws the rounded highlight border: blue when selected, otherwise white
    // while hovered.
    void paintEvent(QPaintEvent* event) override;

private:
    QLabel* m_iconLabel;              // Shows the 64x64 icon (also used as the drag pixmap source)
    QLabel* m_textLabel;              // Shows the button name (word-wrapped)
    ComponentType m_componentType;    // Valid when !m_isConnectionButton
    ConnectionType m_connectionType;  // Valid when m_isConnectionButton
    bool m_isConnectionButton;        // Selects which of the two type members is meaningful
    bool m_isHovered;                 // Drives the white hover highlight in paintEvent
    bool m_isSelected;                // Drives the persistent blue selection highlight
    QPoint m_dragStartPosition;       // Left-press origin used for the drag-distance test
};
