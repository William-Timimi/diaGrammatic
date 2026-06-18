#pragma once

/**
 * DiagramCanvas
 * -------------
 * The editing surface for a single UML diagram. A QGraphicsView backed by an
 * owned QGraphicsScene that holds DiagramComponent items and Connection items.
 * MainWindow creates one DiagramCanvas per open diagram and places it in a tab.
 *
 * Responsibilities:
 *  - Hold the scene and the typed lists of components/connections.
 *  - Implement the three tool modes (see setCurrentTool / mousePressEvent):
 *      * Selection  - RubberBandDrag, normal item selection/move.
 *      * Navigation - hand-drag panning (manual pan via scrollbars).
 *      * Link       - click two components to create a Connection between them,
 *                     using the active connection type (setActiveConnectionType,
 *                     default Association).
 *  - Zoom via Ctrl+wheel or setZoomLevel (clamped 0.1x..5.0x).
 *  - Accept drag-drop of palette components ("application/x-uml-component"
 *    MIME), translating the drop point to scene coords and emitting
 *    componentDropped so MainWindow constructs the actual component.
 *  - Host an overlay MiniMap kept in the top-right corner.
 *  - Maintain a per-canvas undo/redo history of full-diagram snapshots (see the
 *    undo/redo section below: commitUndoState/undo/redo/resetHistory).
 *
 * Ownership / lifetime:
 *  - m_scene is parented to this view (deleted with it).
 *  - Components/connections added via addComponent/addConnection are owned by
 *    the scene; removeComponent/removeConnection remove them from the scene and
 *    delete them. removeComponent also deletes every Connection touching it.
 *  - m_miniMap is a child widget of this view (Qt-owned).
 *
 * Non-obvious behavior (verified in .cpp):
 *  - Fixed scene rect of (-2000,-2000,4000,4000).
 *  - Any add/remove and any component change sets the modified flag.
 *  - removeComponent emits an empty selectionChanged BEFORE deleting, so the
 *    PropertyEditor's instant-apply won't write to a freed component.
 *  - onComponentChanged re-routes all auto-routed connections via AutoRouter
 *    and repositions/repaints the minimap.
 */

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QList>
#include <QStringList>
#include <QPointF>
#include "DiagramType.h"

class DiagramComponent;
class GroupComponent;
class Connection;
class MiniMap;
class QGraphicsRectItem;
class QTimer;
class QKeyEvent;
class QFocusEvent;

typedef QList<DiagramComponent*> DiagramComponentList;
Q_DECLARE_METATYPE(DiagramComponentList)

class DiagramCanvas : public QGraphicsView {
    Q_OBJECT

public:
    // Creates the canvas for the given diagram type: builds the scene, sets
    // render hints, RubberBandDrag mode, drop acceptance, the fixed scene rect,
    // and the overlay MiniMap.
    explicit DiagramCanvas(DiagramType type, QWidget* parent = nullptr);

    // The diagram kind this canvas represents (fixed at construction).
    DiagramType diagramType() const { return m_diagramType; }

    // The underlying scene (owned by this view). Used by callers to query/clear
    // selection and add/remove items directly.
    QGraphicsScene* diagramScene() const { return m_scene; }

    // Adds a component to the scene and the tracked list, connects its
    // componentChanged signal, and marks the canvas modified. Virtual so
    // specialized canvases (e.g. StyleGuideCanvas) can re-layout afterwards.
    virtual void addComponent(DiagramComponent* component);
    // Removes a component: first emits an empty selectionChanged, removes and
    // deletes every Connection attached to it, removes it from the scene/list,
    // deletes it, and marks modified. Safe to call with nullptr. Virtual so
    // specialized canvases can re-layout afterwards.
    virtual void removeComponent(DiagramComponent* component);
    // Adds a connection to the scene and tracked list; if it is auto-routed,
    // computes waypoints via AutoRouter. Marks modified.
    void addConnection(Connection* connection);
    // Removes a connection from the scene/list, deletes it, marks modified.
    // Safe to call with nullptr.
    void removeConnection(Connection* connection);

    // Snapshots of the tracked items (copies of the internal lists).
    QList<DiagramComponent*> components() const { return m_components; }
    QList<Connection*> connections() const { return m_connections; }

    // Current interaction tool. setCurrentTool also updates the view drag mode
    // and cursor and resets any in-progress link (m_linkStart) or group rubber
    // band.
    ToolMode currentTool() const { return m_currentTool; }
    void setCurrentTool(ToolMode tool);

    // The connection type the Link tool creates when the user clicks two
    // components. Defaults to ConnectionType::Association; MainWindow updates it
    // from the ComponentPalette's active link type. setActiveConnectionType does
    // not affect connections already on the canvas, only the next one created.
    ConnectionType activeConnectionType() const { return m_activeConnectionType; }
    void setActiveConnectionType(ConnectionType type) { m_activeConnectionType = type; }

    // Zoom factor. setZoomLevel clamps to [0.1, 5.0], applies the incremental
    // scale to the view, emits zoomChanged, and repaints the minimap.
    qreal zoomLevel() const { return m_zoomLevel; }
    void setZoomLevel(qreal level);

    // Path this diagram was last loaded from / saved to (empty if never saved).
    // Used by MainWindow to decide Save vs Save As.
    QString filePath() const { return m_filePath; }
    void setFilePath(const QString& path) { m_filePath = path; }

    // Unsaved-changes flag. setModified emits modifiedChanged only on a real
    // transition.
    bool isModified() const { return m_isModified; }
    void setModified(bool modified);

    // The overlay minimap widget (owned as a child of this view).
    MiniMap* miniMap() const { return m_miniMap; }

    // --- Undo / redo (snapshot based) ---
    // The history is a stack of full-diagram snapshots (the exact string
    // DiagramSerializer::serialize() produces). One entry is the "current" state
    // (m_historyIndex); entries before it are undo targets, entries after it are
    // redo targets.
    //
    // commitUndoState(): capture the canvas's current state. If it differs from
    //   the current snapshot, any redo entries are discarded and the new state is
    //   pushed as the new current state. A no-op if nothing changed since the last
    //   commit, so it is safe to call generously at operation boundaries. Emits
    //   historyChanged(). Ignored while a snapshot is being restored.
    void commitUndoState();
    // undo()/redo(): restore the neighboring snapshot (rebuilding all components
    //   and connections), clear the selection, refresh the modified flag relative
    //   to the last-saved snapshot, and emit historyChanged(). Each returns true
    //   if it moved, false if there was nothing to undo/redo.
    bool undo();
    bool redo();
    // Whether an undo/redo step is currently available.
    bool canUndo() const { return m_historyIndex > 0; }
    bool canRedo() const { return m_historyIndex < m_history.size() - 1; }
    // Discard all history and capture the current canvas state as the sole
    // baseline (also marked as the saved state). Call after constructing/loading a
    // canvas so the first undo target is the loaded diagram, not an empty canvas.
    void resetHistory();
    // Mark the current state as the on-disk saved state (call after a successful
    // save). First flushes any pending edit into a snapshot via commitUndoState(),
    // then records the current index so that undo/redo back to it clears the
    // modified flag.
    void markHistorySaved();

    // Restore the canvas to a previously serialized snapshot (the string form
    // produced by DiagramSerializer::serialize(), e.g. one captured in the chat
    // timeline). Rebuilds all components/connections from `snapshot` exactly as
    // loading a file would, clears the selection, marks the canvas modified, and
    // records the restored state as a new undo step (so the revert can itself be
    // undone). A no-op when `snapshot` is empty. Used by revert-to-message (PRD
    // Section 6/8); distinct from undo()/redo(), which step through existing
    // history, this jumps the canvas to an external snapshot.
    void restoreFromSnapshot(const QString& snapshot);

signals:
    // Emitted when the zoom factor changes; level is the new clamped factor.
    void zoomChanged(qreal level);
    // Emitted when the scene selection changes (or is force-cleared during a
    // component removal). Carries the currently selected components.
    void selectionChanged(const DiagramComponentList& selected);
    // Emitted when the modified flag transitions; modified is the new value.
    void modifiedChanged(bool modified);
    // Emitted from dropEvent when a palette component is dropped; type is the
    // component kind and scenePos is the drop point in scene coordinates.
    // MainWindow constructs the actual component in response.
    void componentDropped(ComponentType type, const QPointF& scenePos);
    // Emitted when the canvas changes its own tool mode (currently only after the
    // Group tool finishes a group and switches back to Selection). MainWindow
    // uses it to keep the toolbar/palette UI in sync. NOT emitted from
    // setCurrentTool() calls made by MainWindow itself (avoids a feedback loop).
    void toolModeChanged(ToolMode mode);
    // Emitted whenever the undo/redo availability may have changed (after a
    // commit, undo, redo, or resetHistory). MainWindow uses it to enable/disable
    // the Undo/Redo menu actions for the active canvas.
    void historyChanged();
    // Emitted while the user holds Ctrl with the Select or Pan tool active: the
    // tool is temporarily swapped to the other of the two. `temporaryTool` is the
    // now-active tool (to be tinted green on the toolbar) and `baseTool` is the
    // original one held down (to be tinted grey-blue). MainWindow forwards these
    // to ToolBar::setCtrlSwapHint().
    void temporaryToolActivated(ToolMode temporaryTool, ToolMode baseTool);
    // Emitted when Ctrl is released (or focus is lost) and the temporary swap ends;
    // `baseTool` is the restored tool. MainWindow forwards this to
    // ToolBar::clearCtrlSwapHint().
    void temporaryToolDeactivated(ToolMode baseTool);

protected:
    // Ctrl+wheel zooms (1.1x up / 0.9x down) around the cursor; otherwise the
    // default scroll behavior runs. A Ctrl+wheel is also a shortcut combo, so it
    // cancels/suppresses any temporary Select<->Pan swap (see keyPressEvent).
    void wheelEvent(QWheelEvent* event) override;
    // Link tool: first click records the start component, second click creates a
    // Connection of the active connection type (activeConnectionType()) between
    // the two. EXCEPTION: on a TechStackDiagram the Link tool is inert (the tech
    // stack board has no connections/edges between technologies) — the click is
    // swallowed and no link is ever started or created. Navigation tool: begins
    // manual panning (records anchor, sets closed-hand cursor). Otherwise defers
    // to the base view (selection/move).
    void mousePressEvent(QMouseEvent* event) override;
    // While panning, scrolls the view by the mouse delta. Otherwise defers to
    // the base view and repaints the minimap.
    void mouseMoveEvent(QMouseEvent* event) override;
    // Ends panning (restores open-hand cursor); otherwise defers to base view.
    void mouseReleaseEvent(QMouseEvent* event) override;
    // Drag enter/move: accept only the "application/x-uml-component" MIME type,
    // otherwise ignore (no drop cursor).
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    // Decodes the component type from the MIME payload, maps the drop point to
    // scene coords, and emits componentDropped.
    void dropEvent(QDropEvent* event) override;
    // Keep the minimap pinned to the top-right corner on resize / first show.
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;
    // A bare Ctrl press (no auto-repeat) temporarily swaps Select<->Pan while held.
    // Pressing any OTHER key while Ctrl is down is treated as a shortcut combo
    // (e.g. Ctrl+Z): it cancels the swap and suppresses it until Ctrl is released,
    // so shortcuts don't leave the tool swapped. See activateCtrlToolSwap().
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    // Losing focus while Ctrl is held would otherwise strand the swap (no key
    // release arrives), so end it here too.
    void focusOutEvent(QFocusEvent* event) override;

private slots:
    // Scene selectionChanged handler: builds the list of selected
    // DiagramComponents and re-emits it via this canvas's selectionChanged.
    void onSceneSelectionChanged();
    // A component reported a change (moved/edited): marks modified, re-routes
    // all auto-routed connections, and refreshes the minimap.
    void onComponentChanged();

private:
    // Moves the minimap to the top-right corner (10px margin), raises and shows it.
    void repositionMiniMap();

    // --- Undo / redo helpers ---
    // Delete every component and connection from the scene and the tracked lists
    // (no per-item signal churn). Used before restoring a snapshot.
    void clearDiagram();
    // Replace the canvas contents with the diagram encoded in `snapshot` (clears
    // then deserializes). Sets m_restoringHistory for the duration so the change
    // does not feed back into the history, and clears the selection afterwards.
    void restoreSnapshot(const QString& snapshot);
    // (Re)start the coalescing timer so a burst of componentChanged signals (a
    // drag or a run of property edits) collapses into a single committed snapshot.
    void scheduleHistoryCommit();

    // --- Ctrl-hold temporary tool swap (Select <-> Pan) ---
    // Begin the swap: if the current tool is Selection or Navigation, remember it,
    // switch to the other, and emit temporaryToolActivated(). No-op if a swap is
    // already active, if it has been suppressed by a combo this Ctrl-hold, or if
    // the current tool is Link/Group.
    void activateCtrlToolSwap();
    // End the swap: restore the remembered tool and emit temporaryToolDeactivated().
    // No-op if no swap is active.
    void deactivateCtrlToolSwap();

    // --- Group tool helpers ---
    // During a Group-tool drag, returns the non-group components whose center
    // lies inside `sceneRect` (the candidate members of the group being drawn).
    QList<DiagramComponent*> componentsInside(const QRectF& sceneRect) const;
    // Finishes the Group gesture: builds a GroupComponent enclosing `members`
    // (their bounding union expanded by GROUP_MARGIN, or `drawnRect` if there are
    // no members), pushes every overlapping non-member outward so a margin gap
    // remains, adds and selects the group. Switches the tool back to Selection
    // (emitting toolModeChanged). No-op if `members` is empty and `drawnRect` is
    // too small to be a deliberate group.
    void finalizeGroup(const QRectF& drawnRect, const QList<DiagramComponent*>& members);
    // Pushes non-member components that intersect `group`'s rect (expanded by a
    // margin) outward along the shortest axis so they clear it with that margin.
    void pushOutNonMembers(GroupComponent* group, const QList<DiagramComponent*>& members);

    DiagramType m_diagramType;            // Diagram kind (fixed at construction)
    QGraphicsScene* m_scene;              // Owned scene holding all items
    QList<DiagramComponent*> m_components; // Tracked component items
    QList<Connection*> m_connections;      // Tracked connection items

    ToolMode m_currentTool;               // Active interaction mode
    ConnectionType m_activeConnectionType; // Connection type the Link tool creates
    qreal m_zoomLevel;                    // Current zoom factor (1.0 == 100%)

    bool m_isPanning;                     // True while Navigation-tool hand-pan is in progress
    QPoint m_lastPanPoint;                // Last mouse pos during a pan, for delta computation

    DiagramComponent* m_linkStart;        // First-clicked component while drawing a Link (null when none pending)

    // --- Group tool state ---
    bool m_isGrouping;                    // True while dragging out a group rectangle
    QPointF m_groupStartScene;            // Group-drag anchor in scene coords
    QGraphicsRectItem* m_groupRectItem;   // Live rubber-band rectangle shown while grouping (scene-owned)

    QString m_filePath;                   // Backing file path (empty == never saved)
    bool m_isModified;                    // Unsaved-changes flag

    MiniMap* m_miniMap;                   // Overlay minimap child widget

    // --- Undo / redo state ---
    QStringList m_history;                // Snapshot stack (serialized diagrams)
    int m_historyIndex;                   // Index of the current state in m_history
    int m_savedHistoryIndex;             // Index matching the on-disk file (-1 if none)
    bool m_restoringHistory;             // True while restoreSnapshot() runs (suppresses commits)
    QTimer* m_historyCommitTimer;        // Coalesces componentChanged bursts into one commit

    // --- Ctrl-hold temporary tool swap state ---
    bool m_ctrlSwapActive;               // True while Ctrl is held and a Select<->Pan swap is in effect
    ToolMode m_ctrlSwapBaseTool;         // Tool to restore when the swap ends
    bool m_ctrlSwapSuppressed;           // True once Ctrl is combined with another key/wheel
                                         // (a shortcut combo, not a bare hold); blocks
                                         // re-activation until Ctrl is released

    // Margin (scene px) left around members inside a new group, and the gap kept
    // between the group and any non-member pushed out of its way.
    static constexpr qreal GROUP_MARGIN = 20.0;
};
