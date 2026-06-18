#include "DiagramCanvas.h"
#include "MiniMap.h"
#include "components/DiagramComponent.h"
#include "components/GroupComponent.h"
#include "connections/Connection.h"
#include "connections/AutoRouter.h"
#include "serialization/DiagramSerializer.h"
#include <QWheelEvent>
#include <QScrollBar>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QResizeEvent>
#include <QShowEvent>
#include <QKeyEvent>
#include <QFocusEvent>
#include <QGraphicsRectItem>
#include <QUuid>
#include <QTimer>
#include <QApplication>
#include <cmath>
#include <limits>

DiagramCanvas::DiagramCanvas(DiagramType type, QWidget* parent)
    : QGraphicsView(parent)
    , m_diagramType(type)
    , m_scene(new QGraphicsScene(this))
    , m_currentTool(ToolMode::Selection)
    , m_activeConnectionType(ConnectionType::Association)
    , m_zoomLevel(1.0)
    , m_isPanning(false)
    , m_linkStart(nullptr)
    , m_isGrouping(false)
    , m_groupRectItem(nullptr)
    , m_isModified(false)
    , m_miniMap(nullptr)
    , m_historyIndex(0)
    , m_savedHistoryIndex(0)
    , m_restoringHistory(false)
    , m_historyCommitTimer(nullptr)
    , m_ctrlSwapActive(false)
    , m_ctrlSwapBaseTool(ToolMode::Selection)
    , m_ctrlSwapSuppressed(false)
{
    setScene(m_scene);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::RubberBandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setAcceptDrops(true);
    // Receive key events so holding Ctrl can temporarily swap Select<->Pan.
    setFocusPolicy(Qt::StrongFocus);

    m_scene->setSceneRect(-2000, -2000, 4000, 4000);

    connect(m_scene, &QGraphicsScene::selectionChanged, this, &DiagramCanvas::onSceneSelectionChanged);

    m_miniMap = new MiniMap(this, this);
    repositionMiniMap();

    // Coalesce bursts of componentChanged (a drag, or a run of property-panel
    // edits) into a single committed undo snapshot once activity settles.
    m_historyCommitTimer = new QTimer(this);
    m_historyCommitTimer->setSingleShot(true);
    m_historyCommitTimer->setInterval(250);
    connect(m_historyCommitTimer, &QTimer::timeout, this, [this]() {
        // Don't snapshot mid-gesture (e.g. a paused drag with the button held);
        // wait until the mouse is released.
        if (QApplication::mouseButtons() != Qt::NoButton) {
            m_historyCommitTimer->start();
            return;
        }
        commitUndoState();
    });

    // Baseline snapshot: the empty canvas.
    resetHistory();
}

void DiagramCanvas::addComponent(DiagramComponent* component) {
    m_components.append(component);
    m_scene->addItem(component);

    connect(component, &DiagramComponent::componentChanged, this, &DiagramCanvas::onComponentChanged);

    setModified(true);
}

void DiagramCanvas::removeComponent(DiagramComponent* component) {
    if (!component) {
        return;
    }

    // Clear selection in property editor BEFORE deleting
    // This prevents instant-apply from trying to update a deleted component
    emit selectionChanged(DiagramComponentList());

    // Remove all connections attached to this component
    QList<Connection*> connectionsToRemove;
    for (Connection* conn : m_connections) {
        if (conn->from() == component || conn->to() == component) {
            connectionsToRemove.append(conn);
        }
    }

    for (Connection* conn : connectionsToRemove) {
        removeConnection(conn);
    }

    // Drop this component from any group that holds it as a member, so the group
    // does not keep a dangling pointer.
    for (DiagramComponent* other : m_components) {
        if (GroupComponent* group = dynamic_cast<GroupComponent*>(other)) {
            group->removeMember(component);
        }
    }

    // Remove from component list
    m_components.removeAll(component);

    // Remove from scene (this also deselects it)
    m_scene->removeItem(component);

    // Delete the component
    delete component;

    setModified(true);
}

void DiagramCanvas::addConnection(Connection* connection) {
    m_connections.append(connection);
    m_scene->addItem(connection);

    // Auto-route if needed
    if (connection->isAutoRouted()) {
        QList<QPointF> waypoints = AutoRouter::route(connection->from(), connection->to(), m_scene);
        connection->setWaypoints(waypoints);
    }

    setModified(true);
}

void DiagramCanvas::removeConnection(Connection* connection) {
    if (!connection) {
        return;
    }

    // Remove from connection list
    m_connections.removeAll(connection);

    // Remove from scene
    m_scene->removeItem(connection);

    // Delete the connection
    delete connection;

    setModified(true);
}

void DiagramCanvas::setCurrentTool(ToolMode tool) {
    m_currentTool = tool;

    // Abandon any in-progress group rubber band when the tool changes.
    if (m_groupRectItem) {
        m_scene->removeItem(m_groupRectItem);
        delete m_groupRectItem;
        m_groupRectItem = nullptr;
    }
    m_isGrouping = false;

    switch (tool) {
        case ToolMode::Selection:
            setDragMode(QGraphicsView::RubberBandDrag);
            setCursor(Qt::ArrowCursor);
            break;
        case ToolMode::Navigation:
            setDragMode(QGraphicsView::ScrollHandDrag);
            setCursor(Qt::OpenHandCursor);
            break;
        case ToolMode::Link:
            setDragMode(QGraphicsView::NoDrag);
            setCursor(Qt::CrossCursor);
            m_linkStart = nullptr;
            break;
        case ToolMode::Group:
            setDragMode(QGraphicsView::NoDrag);
            setCursor(Qt::CrossCursor);
            break;
    }
}

void DiagramCanvas::setZoomLevel(qreal level) {
    level = qBound(0.1, level, 5.0);
    qreal factor = level / m_zoomLevel;
    scale(factor, factor);
    m_zoomLevel = level;
    emit zoomChanged(m_zoomLevel);

    if (m_miniMap) {
        m_miniMap->update();
    }
}

void DiagramCanvas::setModified(bool modified) {
    if (m_isModified != modified) {
        m_isModified = modified;
        emit modifiedChanged(modified);
    }
}

void DiagramCanvas::wheelEvent(QWheelEvent* event) {
    if (event->modifiers() & Qt::ControlModifier) {
        // Ctrl+wheel is a shortcut combo (zoom), not a bare Ctrl hold: cancel and
        // suppress the temporary tool swap so zooming never leaves the tool/toolbar
        // swapped, and doesn't re-toggle on each scroll tick.
        m_ctrlSwapSuppressed = true;
        deactivateCtrlToolSwap();

        // Zoom with Ctrl + wheel
        qreal delta = event->angleDelta().y() > 0 ? 1.1 : 0.9;
        setZoomLevel(m_zoomLevel * delta);
        event->accept();
    } else {
        QGraphicsView::wheelEvent(event);
    }
}

void DiagramCanvas::mousePressEvent(QMouseEvent* event) {
    if (m_currentTool == ToolMode::Link) {
        // The tech stack board has no connections/edges between technologies, so
        // the Link tool is inert here (the palette also offers no connection
        // types). Swallow the click without ever starting/creating a link.
        if (m_diagramType == DiagramType::TechStackDiagram) {
            m_linkStart = nullptr;
            event->accept();
            return;
        }

        QGraphicsItem* item = itemAt(event->pos());
        DiagramComponent* component = dynamic_cast<DiagramComponent*>(item);

        if (component) {
            if (!m_linkStart) {
                m_linkStart = component;
            } else {
                // Create connection of the active link type.
                Connection* conn = new Connection(m_linkStart, component, m_activeConnectionType);
                addConnection(conn);
                m_linkStart = nullptr;
                commitUndoState();   // a completed link is one undo step
            }
        }
        event->accept();
        return;
    }

    if (m_currentTool == ToolMode::Navigation) {
        m_isPanning = true;
        m_lastPanPoint = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    if (m_currentTool == ToolMode::Group) {
        // Begin dragging out a group rectangle.
        m_isGrouping = true;
        m_groupStartScene = mapToScene(event->pos());

        m_scene->clearSelection();

        m_groupRectItem = new QGraphicsRectItem();
        m_groupRectItem->setPen(QPen(selectionColor(), 1, Qt::DashLine));
        m_groupRectItem->setBrush(QColor(33, 150, 243, 30));
        m_groupRectItem->setZValue(1000);   // On top of everything while dragging.
        m_groupRectItem->setRect(QRectF(m_groupStartScene, m_groupStartScene));
        m_scene->addItem(m_groupRectItem);

        event->accept();
        return;
    }

    QGraphicsView::mousePressEvent(event);
}

void DiagramCanvas::mouseMoveEvent(QMouseEvent* event) {
    if (m_isPanning) {
        QPoint delta = event->pos() - m_lastPanPoint;
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        m_lastPanPoint = event->pos();
        event->accept();
        return;
    }

    if (m_isGrouping && m_groupRectItem) {
        const QPointF cur = mapToScene(event->pos());
        const QRectF rect = QRectF(m_groupStartScene, cur).normalized();
        m_groupRectItem->setRect(rect);

        // Preview which components would become members by giving them the
        // standard blue selection highlight (onSceneSelectionChanged suppresses
        // the property-panel churn while m_isGrouping is true).
        const QList<DiagramComponent*> inside = componentsInside(rect);
        for (DiagramComponent* comp : m_components) {
            if (comp->componentType() != ComponentType::Group) {
                comp->setSelected(inside.contains(comp));
            }
        }

        event->accept();
        return;
    }

    QGraphicsView::mouseMoveEvent(event);

    if (m_miniMap) {
        m_miniMap->update();
    }
}

void DiagramCanvas::mouseReleaseEvent(QMouseEvent* event) {
    if (m_isPanning) {
        m_isPanning = false;
        setCursor(Qt::OpenHandCursor);
        event->accept();
        return;
    }

    if (m_isGrouping) {
        QRectF drawnRect;
        if (m_groupRectItem) {
            drawnRect = m_groupRectItem->rect();
            m_scene->removeItem(m_groupRectItem);
            delete m_groupRectItem;
            m_groupRectItem = nullptr;
        }

        const QList<DiagramComponent*> members = componentsInside(drawnRect);

        // Clear the preview highlight before creating/selecting the group.
        m_scene->clearSelection();
        m_isGrouping = false;

        finalizeGroup(drawnRect, members);

        event->accept();
        return;
    }

    QGraphicsView::mouseReleaseEvent(event);

    // A drag-move (or any selection-mode interaction) just ended: capture it as
    // one undo step now. commitUndoState() is a no-op if nothing actually
    // changed (e.g. a plain selection click), so this is safe to call on every
    // release.
    m_historyCommitTimer->stop();
    commitUndoState();
}

void DiagramCanvas::onSceneSelectionChanged() {
    // While dragging out a group, selection is used only as a live "will be a
    // member" preview highlight -- don't push that churn to the property panel.
    if (m_isGrouping) {
        return;
    }

    // While restoring an undo/redo snapshot the scene is being torn down and
    // rebuilt; ignore the transient selection signals (we emit a single empty
    // selectionChanged at the end of the restore instead).
    if (m_restoringHistory) {
        return;
    }

    DiagramComponentList selected;
    for (QGraphicsItem* item : m_scene->selectedItems()) {
        DiagramComponent* comp = dynamic_cast<DiagramComponent*>(item);
        if (comp) {
            selected.append(comp);
        }
    }
    emit selectionChanged(selected);
}

void DiagramCanvas::onComponentChanged() {
    setModified(true);

    // Update connections
    for (Connection* conn : m_connections) {
        if (conn->isAutoRouted()) {
            QList<QPointF> waypoints = AutoRouter::route(conn->from(), conn->to(), m_scene);
            conn->setWaypoints(waypoints);
        }
    }

    if (m_miniMap) {
        repositionMiniMap();
        m_miniMap->update();
    }

    // A move/resize/property edit happened: schedule a coalesced undo snapshot
    // (suppressed while a snapshot is itself being restored).
    if (!m_restoringHistory) {
        scheduleHistoryCommit();
    }
}

void DiagramCanvas::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasFormat("application/x-uml-component")) {
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void DiagramCanvas::dragMoveEvent(QDragMoveEvent* event) {
    if (event->mimeData()->hasFormat("application/x-uml-component")) {
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void DiagramCanvas::dropEvent(QDropEvent* event) {
    if (event->mimeData()->hasFormat("application/x-uml-component")) {
        QByteArray mimeData = event->mimeData()->data("application/x-uml-component");
        int typeInt = mimeData.toInt();
        ComponentType type = static_cast<ComponentType>(typeInt);

        // Convert drop position to scene coordinates
        QPointF scenePos = mapToScene(event->position().toPoint());

        // Emit signal to create component at drop location
        emit componentDropped(type, scenePos);

        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void DiagramCanvas::resizeEvent(QResizeEvent* event) {
    QGraphicsView::resizeEvent(event);
    repositionMiniMap();
}

void DiagramCanvas::showEvent(QShowEvent* event) {
    QGraphicsView::showEvent(event);
    repositionMiniMap();
}

void DiagramCanvas::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Control && !event->isAutoRepeat()) {
        // A fresh, bare Ctrl press starts (or re-arms) the temporary swap.
        m_ctrlSwapSuppressed = false;
        activateCtrlToolSwap();
    } else if (event->modifiers() & Qt::ControlModifier) {
        // Another key while Ctrl is held -> this Ctrl-hold is a shortcut combo
        // (e.g. Ctrl+Z), not a bare hold. Cancel the swap and keep it suppressed
        // until Ctrl is released.
        m_ctrlSwapSuppressed = true;
        deactivateCtrlToolSwap();
    }
    QGraphicsView::keyPressEvent(event);
}

void DiagramCanvas::keyReleaseEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Control && !event->isAutoRepeat()) {
        deactivateCtrlToolSwap();
        m_ctrlSwapSuppressed = false;   // next Ctrl-hold starts fresh
    }
    QGraphicsView::keyReleaseEvent(event);
}

void DiagramCanvas::focusOutEvent(QFocusEvent* event) {
    // A held Ctrl produces no key-release if focus leaves the view first; end the
    // swap so the tool and toolbar highlight don't get stranded.
    deactivateCtrlToolSwap();
    m_ctrlSwapSuppressed = false;
    QGraphicsView::focusOutEvent(event);
}

void DiagramCanvas::activateCtrlToolSwap() {
    if (m_ctrlSwapActive || m_ctrlSwapSuppressed) {
        return;
    }
    // Only Select and Pan participate in the swap.
    if (m_currentTool != ToolMode::Selection && m_currentTool != ToolMode::Navigation) {
        return;
    }

    m_ctrlSwapActive = true;
    m_ctrlSwapBaseTool = m_currentTool;
    const ToolMode temporary = (m_currentTool == ToolMode::Selection)
                                   ? ToolMode::Navigation
                                   : ToolMode::Selection;
    setCurrentTool(temporary);   // applies the temporary tool's drag mode + cursor
    emit temporaryToolActivated(temporary, m_ctrlSwapBaseTool);
}

void DiagramCanvas::deactivateCtrlToolSwap() {
    if (!m_ctrlSwapActive) {
        return;
    }
    m_ctrlSwapActive = false;
    setCurrentTool(m_ctrlSwapBaseTool);
    emit temporaryToolDeactivated(m_ctrlSwapBaseTool);
}

void DiagramCanvas::repositionMiniMap() {
    if (m_miniMap && width() > 0 && height() > 0) {
        // Position in top-right corner with margin
        int margin = 10;
        int x = qMax(margin, width() - m_miniMap->width() - margin);
        int y = margin;
        m_miniMap->move(x, y);
        m_miniMap->raise();
        m_miniMap->show();
    }
}

QList<DiagramComponent*> DiagramCanvas::componentsInside(const QRectF& sceneRect) const {
    QList<DiagramComponent*> inside;
    for (DiagramComponent* comp : m_components) {
        // Groups never become members of another group (avoids nested-move loops).
        if (comp->componentType() == ComponentType::Group) {
            continue;
        }
        if (sceneRect.contains(comp->sceneBoundingRect().center())) {
            inside.append(comp);
        }
    }
    return inside;
}

void DiagramCanvas::finalizeGroup(const QRectF& drawnRect, const QList<DiagramComponent*>& members) {
    // Ignore an accidental tiny click that grabbed nothing.
    if (members.isEmpty() && (drawnRect.width() < 20.0 || drawnRect.height() < 20.0)) {
        emit toolModeChanged(ToolMode::Selection);
        setCurrentTool(ToolMode::Selection);
        return;
    }

    // Size the group to enclose all members (their bounding union) plus a margin;
    // fall back to the drawn rectangle when there are no members.
    QRectF groupRect;
    if (members.isEmpty()) {
        groupRect = drawnRect;
    } else {
        for (DiagramComponent* m : members) {
            groupRect = groupRect.isNull() ? m->sceneBoundingRect()
                                           : groupRect.united(m->sceneBoundingRect());
        }
        groupRect.adjust(-GROUP_MARGIN, -GROUP_MARGIN, GROUP_MARGIN, GROUP_MARGIN);
    }

    GroupComponent* group = new GroupComponent();
    group->setId(QUuid::createUuid().toString());
    group->setName("Group");
    group->setPos(groupRect.topLeft());
    group->setSize(groupRect.width(), groupRect.height());
    group->setMembers(members);
    addComponent(group);

    // Move non-members out of the way so a margin gap remains around the group.
    pushOutNonMembers(group, members);

    // Select the new group so the property panel shows its editor.
    m_scene->clearSelection();
    group->setSelected(true);

    // Grouping is a one-shot gesture: return to Selection so the user can move/edit.
    emit toolModeChanged(ToolMode::Selection);
    setCurrentTool(ToolMode::Selection);

    // Creating a group (plus the nudges to non-members) is one undo step.
    commitUndoState();
}

void DiagramCanvas::pushOutNonMembers(GroupComponent* group, const QList<DiagramComponent*>& members) {
    // The group must clear non-members by GROUP_MARGIN on every side.
    const QRectF keepClear = group->sceneBoundingRect().adjusted(
        -GROUP_MARGIN, -GROUP_MARGIN, GROUP_MARGIN, GROUP_MARGIN);

    for (DiagramComponent* comp : m_components) {
        if (comp == group || members.contains(comp)) {
            continue;
        }
        if (comp->componentType() == ComponentType::Group) {
            continue;
        }

        const QRectF c = comp->sceneBoundingRect();
        if (!c.intersects(keepClear)) {
            continue;
        }

        // Smallest single-axis move that clears the keep-clear rect.
        const qreal pushLeft  = keepClear.left()   - c.right();   // <= 0 (move left)
        const qreal pushRight = keepClear.right()  - c.left();    // >= 0 (move right)
        const qreal pushUp    = keepClear.top()    - c.bottom();  // <= 0 (move up)
        const qreal pushDown  = keepClear.bottom() - c.top();     // >= 0 (move down)

        qreal dx = 0.0, dy = 0.0;
        qreal best = std::numeric_limits<qreal>::max();
        if (std::abs(pushLeft)  < best) { best = std::abs(pushLeft);  dx = pushLeft;  dy = 0.0; }
        if (std::abs(pushRight) < best) { best = std::abs(pushRight); dx = pushRight; dy = 0.0; }
        if (std::abs(pushUp)    < best) { best = std::abs(pushUp);    dx = 0.0; dy = pushUp; }
        if (std::abs(pushDown)  < best) { best = std::abs(pushDown);  dx = 0.0; dy = pushDown; }

        comp->moveBy(dx, dy);
    }
}

// ---------------------------------------------------------------------------
// Undo / redo
// ---------------------------------------------------------------------------

void DiagramCanvas::scheduleHistoryCommit() {
    m_historyCommitTimer->start();
}

void DiagramCanvas::commitUndoState() {
    if (m_restoringHistory) {
        return;
    }

    const QString snapshot = DiagramSerializer::serialize(this);

    // Nothing actually changed since the current snapshot: ignore.
    if (m_historyIndex >= 0 && m_historyIndex < m_history.size()
        && snapshot == m_history[m_historyIndex]) {
        return;
    }

    // A new edit invalidates any redo entries beyond the current state.
    while (m_history.size() > m_historyIndex + 1) {
        m_history.removeLast();
    }
    // If the on-disk snapshot was among the discarded redo entries, the file no
    // longer matches any reachable state.
    if (m_savedHistoryIndex > m_historyIndex) {
        m_savedHistoryIndex = -1;
    }

    m_history.append(snapshot);
    m_historyIndex = m_history.size() - 1;

    emit historyChanged();
}

bool DiagramCanvas::undo() {
    if (!canUndo()) {
        return false;
    }
    m_historyCommitTimer->stop();
    --m_historyIndex;
    restoreSnapshot(m_history[m_historyIndex]);
    setModified(m_historyIndex != m_savedHistoryIndex);
    emit historyChanged();
    return true;
}

bool DiagramCanvas::redo() {
    if (!canRedo()) {
        return false;
    }
    m_historyCommitTimer->stop();
    ++m_historyIndex;
    restoreSnapshot(m_history[m_historyIndex]);
    setModified(m_historyIndex != m_savedHistoryIndex);
    emit historyChanged();
    return true;
}

void DiagramCanvas::resetHistory() {
    m_historyCommitTimer->stop();
    m_history.clear();
    m_history.append(DiagramSerializer::serialize(this));
    m_historyIndex = 0;
    m_savedHistoryIndex = 0;
    emit historyChanged();
}

void DiagramCanvas::markHistorySaved() {
    // Fold any pending (not-yet-coalesced) edit into a snapshot first so the
    // recorded saved state matches what was actually written to disk.
    m_historyCommitTimer->stop();
    commitUndoState();
    m_savedHistoryIndex = m_historyIndex;
}

void DiagramCanvas::clearDiagram() {
    // Connections reference their endpoint components, so remove them first.
    for (Connection* conn : m_connections) {
        m_scene->removeItem(conn);
        delete conn;
    }
    m_connections.clear();

    for (DiagramComponent* comp : m_components) {
        m_scene->removeItem(comp);
        delete comp;   // also disconnects its componentChanged signal
    }
    m_components.clear();
}

void DiagramCanvas::restoreSnapshot(const QString& snapshot) {
    m_restoringHistory = true;

    clearDiagram();
    DiagramSerializer::deserialize(this, snapshot);

    m_restoringHistory = false;

    // The rebuilt items are unselected; tell the property editor so it does not
    // hold pointers to the now-deleted components.
    emit selectionChanged(DiagramComponentList());
}

void DiagramCanvas::restoreFromSnapshot(const QString& snapshot) {
    if (snapshot.isEmpty())
        return;

    // Rebuild the canvas from the snapshot (clears + deserializes, suppressing
    // history commits while it runs).
    restoreSnapshot(snapshot);

    // The revert changed the canvas relative to disk, and should itself be an
    // undoable step.
    setModified(true);
    commitUndoState();
}
