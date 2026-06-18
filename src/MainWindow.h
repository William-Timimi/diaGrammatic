#pragma once

/**
 * MainWindow
 * ----------
 * Top-level application window for the UML Prompt Generator. Owns and wires
 * together the entire UI.
 *
 * Startup / designs folder:
 *  - On launch MainWindow looks for a "designs" subfolder of the current working
 *    directory (designsDirectory()). If it exists, the app opens straight into
 *    editor mode and loads every *.uml file in it (loadDesignsFolder()). If it
 *    does NOT exist, the app shows a landing page (m_landingPage) with two
 *    buttons: "Start a design by prompting a model" (LEFT, disabled for now) and
 *    "Create a new design diagram" (RIGHT). Clicking the right button creates the
 *    designs folder and enters editor mode with a fresh diagram. All saved
 *    diagrams default to the designs folder.
 *
 * Layout / role in the app:
 *  - The central widget is a QStackedWidget (m_centralStack) with two pages:
 *    the landing page (m_landingPage) and the editor page (m_editorPage).
 *  - The editor page is a vertical layout containing the QTabWidget on top, the
 *    custom ToolBar (tool selection) below it, and the ChatPanel (AI chat)
 *    pinned to the very BOTTOM of the workspace. The QTabWidget holds one
 *    DiagramCanvas per open diagram, plus a single permanent rightmost "Prompt
 *    Generator" tab that hosts the PromptWindow (its close button is removed).
 *    Zoom controls (- / % label / + / Reset) live in the tab widget's TOP-RIGHT
 *    corner widget (set in setupEditorPage).
 *  - Left dock: ComponentPalette (drag/click source for new components).
 *  - Right dock (m_rightDock): a single dock whose widget is swapped depending
 *    on the active tab - shows PropertyEditor on diagram tabs, and OptionsPanel
 *    on the Prompt Generator tab.
 *  - Menus: File / Edit / View / Diagram, created in createMenus().
 *  - Each diagram tab shows a status glyph as its close button: a circle (●)
 *    when the canvas has unsaved changes, otherwise a cross (✕). Clicking it
 *    closes that tab (updateTabIndicator()).
 *
 * Key collaborators:
 *  - DiagramCanvas: the per-diagram editing surface; MainWindow creates these
 *    and relays their signals (selection/zoom/drop) to the docks and toolbar.
 *  - ComponentPalette -> component/connection requests.
 *  - ToolBar -> tool-mode and zoom requests.
 *  - PropertyEditor -> edits selected components.
 *  - OptionsPanel / PromptWindow -> prompt-generation preset/context/copy.
 *  - DiagramSerializer (in .cpp) -> file load/save of .uml diagrams.
 *
 * Ownership / lifetime:
 *  - All child widgets are constructed with `this` (or added to docks parented
 *    to this), so Qt parent ownership deletes them with the window. Canvases
 *    placed in the tab widget are owned by it; closing a tab via removeTab does
 *    NOT delete the canvas (Qt keeps it parented to MainWindow), except in
 *    openDiagram() where a failed load is explicitly deleted.
 *
 * Non-obvious behavior (verified in .cpp):
 *  - m_promptTabIndex tracks the Prompt Generator tab's index; it is recomputed
 *    via indexOf(m_promptWindow) whenever diagram tabs are added/removed.
 *  - New diagram tabs are inserted just left of the Prompt Generator tab through
 *    addDiagramTab(), which also installs the modified-indicator close button.
 *  - There is no unsaved-changes confirmation on close (modified state is
 *    tracked by the canvas but not gated here).
 */

#include <QMainWindow>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QTabWidget>
#include <QList>
#include <QString>
#include "DiagramType.h"
#include "TechManifest.h"
#include "WorkspaceSnapshot.h"
#include "widgets/ActionLogMessage.h"

class DiagramCanvas;
class DiagramComponent;
typedef QList<DiagramComponent*> DiagramComponentList;
class ComponentPalette;
class PropertyEditor;
class OptionsPanel;
class ToolBar;
class ChatPanel;
class PromptWindow;
class QDockWidget;
class QStackedWidget;
class QPushButton;
class QLabel;
class QAction;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    // Builds the full UI: the central stacked widget (landing + editor pages),
    // left/right docks, menus, and signal wiring. Then, depending on whether a
    // "designs" folder exists in the current directory, either enters editor mode
    // and loads all designs, or shows the landing page. See the class comment.
    explicit MainWindow(QWidget* parent = nullptr);

    // Absolute path of the "designs" folder this app reads/writes (a "designs"
    // subfolder of the current working directory). Static so it can be unit
    // tested without constructing the window.
    static QString designsDirectory();

    // Build a WorkspaceSnapshot from an explicit list of document canvases (in
    // tab order) and the index of the active one (PRD Section 8). Each
    // DocumentSnapshot records the canvas's file path, diagram type, modified
    // flag, and its DiagramSerializer::serialize() content. `activeIndex` is
    // stored as-is when in [0, documents.size()), otherwise clamped to -1.
    // Static and free of any MainWindow state so the capture logic can be
    // unit-tested by passing constructed canvases directly; the instance
    // overload (captureWorkspaceState()) walks the live tabs and delegates here.
    // Null entries in `documents` are skipped.
    static WorkspaceSnapshot captureWorkspaceState(const QList<DiagramCanvas*>& documents,
                                                   int activeIndex);

private slots:
    // --- File menu ---
    // Prompts (QInputDialog) for a diagram type, then creates a new empty
    // DiagramCanvas tab inserted just before the Prompt Generator tab.
    void newDiagram();
    // Shows an open-file dialog (*.uml diagrams and *.umlstyle style guides).
    // Creates a canvas, loads it via
    // DiagramSerializer::load; on success adds a tab named after the file, on
    // failure shows a warning and deletes the canvas.
    void openDiagram();
    // Saves the current canvas directly to its existing filePath via
    // DiagramSerializer, without opening a dialog. Delegates to saveAsDiagram()
    // (which does show a dialog) when no path is set yet, or when the existing
    // path's folder no longer exists / is inaccessible. Shows an info or warning
    // message box with the result. No-op if no diagram tab is active.
    void saveDiagram();
    // Always shows a save-file dialog, even when the document already has
    // a path. The file filter is type-aware: Style Guide documents use the
    // *.umlstyle filter, all other diagrams use *.uml.
    // Pre-fills the dialog with the canvas's existing filePath when set,
    // otherwise with a de-duplicated type-based default in the designs folder.
    // Sets the canvas filePath, saves, and on success renames the tab to the file
    // name. Shows result message box.
    void saveAsDiagram();
    // Closes the current diagram tab (removeTab). Never closes the Prompt
    // Generator tab; adjusts m_promptTabIndex if a lower tab was removed.
    void closeDiagram();

    // --- Edit menu ---
    // Deletes the current canvas's selected items. Selected connections are
    // removed first, then components (removing a component also removes its
    // attached connections). Commits one undo step covering the whole deletion.
    // No-op if no diagram tab is active.
    void deleteSelected();
    // Undo/redo the last change on the active canvas (no-op if none / nothing to
    // do). Delegate to DiagramCanvas::undo()/redo().
    void undo();
    void redo();
    // Refresh the enabled state of the Undo/Redo actions from the active canvas's
    // canUndo()/canRedo(). Called on tab change and on each canvas historyChanged.
    void updateHistoryActions();

    // --- View menu ---
    // Switches the active tab to the permanent Prompt Generator tab.
    void showPromptWindow();

    // --- Settings menu ---
    // Opens the modal SettingsDialog for editing AI provider configuration.
    // Loads the current settings from the OS-specific settings file (creating a
    // defaults file if none exists), shows the dialog, and on OK the dialog
    // persists the edits back to that file. No-op effect on cancel. After the
    // dialog closes it re-applies the persisted prompt-generation mode to the
    // Prompt Generator tab so a natural_language/raw_uml change takes effect
    // immediately.
    void showSettingsDialog();

    // --- Chat (AI) ---
    // Receiver for the ChatPanel's messageSubmitted signal. Appends the user's
    // message to the chat timeline, builds the AiClient for the provider
    // configured in settings (via AiClientFactory, reading the OS-specific
    // settings file), and sends a single-turn request. On a provider failure (or
    // when no provider is enabled / configured) a "System" entry explains the
    // problem; error text is the client's UI-safe, token-free message — this slot
    // never displays a token. On a successful reply the raw text is parsed and
    // validated as the structured JSON the system prompt requests
    // (StructuredAiResponseParser): an invalid/malformed response is surfaced as a
    // "System" entry ("AI returned an invalid response: <reason>") rather than
    // crashing or echoing raw JSON. For a valid reply, ONLY the structured
    // `message` field is appended as an "AI" entry (never the raw JSON or operation
    // content); if `message` is empty it falls back to `summary`, then to a neutral
    // placeholder so the user always sees a reply. Any `operations` in the reply
    // are applied to the designs-folder workspace (AiOperationApplier, which
    // enforces per-operation path safety) BEFORE the AI message is snapshotted, so
    // the workspace snapshot stored with the AI reply — and with every operation
    // entry below it — reflects the post-apply state (PRD Section 8: "A snapshot is
    // created after each AI response is applied"). Each applied operation is then
    // logged as an "Applied AI diff" action entry (capturing its own post-apply
    // snapshot via logAction), and each failed operation is surfaced as a "System"
    // entry describing the failure.
    void onChatMessageSubmitted(const QString& text);

    // Receiver for the ChatPanel's revertRequested signal. Reverts the workspace
    // to the snapshot captured immediately after the selected timeline entry: it
    // reads ChatPanel::snapshotAt(index) (a WorkspaceSnapshot JSON string), parses
    // it, and rebuilds the ENTIRE workspace from it via restoreWorkspaceState
    // (every document tab, not just the active one), then logs a "Reverted
    // workspace" action to the chat. Because reverting replaces the workspace
    // contents, it first asks the user to confirm via a Yes/No message box
    // (defaulting to No) and is a no-op if they decline. The confirmation also
    // WARNS that the revert restores the open diagrams only: on-disk files that
    // AI operations created, replaced, or deleted are left unchanged and are not
    // rolled back (PRD Section 8 file-backed-change handling), so the revert
    // cannot corrupt saved files. Also a no-op when the entry has no snapshot or
    // the parsed snapshot is empty.
    void onChatRevertRequested(int index);

    // --- Diagram management (signal handlers) ---
    // Reacts to the active tab changing. Swaps the right dock widget
    // (OptionsPanel on the prompt tab, PropertyEditor on diagram tabs) and, for
    // a diagram tab, syncs the palette diagram-type/tool, the toolbar zoom, and
    // points the PromptWindow at the new canvas. Clears the property editor
    // when leaving all diagram tabs.
    void onTabChanged(int index);
    // Forwards the canvas's current selection to the PropertyEditor so it shows
    // the selected components' properties.
    void onCanvasSelectionChanged(const DiagramComponentList& selected);
    // Handles a palette click (not drag). Ensures a diagram tab is active
    // (switching to the last one or showing an info box if none), constructs a
    // new component of the given type with a default name and fresh UUID,
    // positions it at the view center, adds it to the canvas, and selects it.
    void onComponentRequested(ComponentType type);
    // Handles a palette drag-drop onto a canvas. The sending canvas is obtained
    // via sender(); creates the typed component with default name/UUID, places
    // it at the drop scenePos, adds it, and selects it.
    void onComponentDropped(ComponentType type, const QPointF& scenePos);
    // Receiver for the palette's technologyToggled signal (tech stack diagrams).
    // On select, adds a TechLogoComponent for the technology (display name + SVG
    // resolved from the shipped manifest) to the current TechStackCanvas, laid
    // out in a simple grid; on deselect, removes the logo whose techId() matches.
    // No-op unless the current canvas is a TechStackDiagram. Commits an undo
    // state for each add/remove.
    void onTechnologyToggled(const QString& id, bool selected);
    // Receiver for the palette's connectionRequested signal. Sets the active
    // canvas's connection type so the Link tool creates that kind of connection.
    void onConnectionRequested(ConnectionType type);
    // Applies a new tool mode (Selection/Navigation/Link) to the current canvas
    // and syncs the palette's tool-mode display. No-op if no diagram tab.
    void onToolChanged(ToolMode mode);
    // Reflects a canvas zoom change in the toolbar's zoom indicator.
    void onZoomChanged(qreal level);

    // --- Zoom (View menu / toolbar) ---
    // Multiplies the current canvas zoom by 1.2 (in), divides by 1.2 (out), or
    // resets to 1.0. All no-op if no diagram tab is active.
    void zoomIn();
    void zoomOut();
    void zoomReset();

private:
    // Builds the File/Edit/View/Diagram menus and their actions/shortcuts and
    // connects them to the slots above. The Diagram menu's per-type entries use
    // inline lambdas that create and insert a canvas tab directly.
    void createMenus();
    // Creates the left "Components" dock (ComponentPalette) and the right
    // "Properties" dock (m_rightDock, initially PropertyEditor). Both docks are
    // fixed (NoDockWidgetFeatures - not floatable/closable/movable).
    void createDockWidgets();
    // Wires tab-widget signals (currentChanged, tabCloseRequested) and the
    // ComponentPalette/ToolBar signals to the corresponding slots.
    void setupConnections();

    // Appends a logged user action to the chat timeline (PRD Section 6, "Logged
    // Actions"), so important workspace events — creating/saving documents,
    // adding elements, selecting/deselecting technologies — appear alongside chat
    // messages in chronological order. Side effect: also captures a workspace
    // snapshot (captureWorkspaceSnapshot()) and stores it on the new timeline
    // entry, so the action can be reverted to from the chat (PRD Section 8,
    // "A snapshot is created after logged user actions"). A no-op (safe) when the
    // chat panel does not exist yet. Pass the action via the ActionLogMessage
    // factories, e.g. logAction(ActionLogMessage::savedDocument(name)).
    void logAction(const ActionLogMessage& action);

    // Capture the current workspace state as an opaque snapshot string, so the
    // chat timeline can store it alongside each message/action for
    // revert-to-message (PRD Section 6/8). The string is the JSON form of a full
    // WorkspaceSnapshot (every open diagram tab plus the active index — see
    // captureWorkspaceState()), so a stored entry captures the whole workspace,
    // not just the active document. Returns an empty string when there are no
    // open diagram tabs. Has no side effects on the canvas (no modified-flag
    // change, no I/O).
    QString captureWorkspaceSnapshot();

    // Capture the full multi-document workspace as a serializable
    // WorkspaceSnapshot (PRD Section 8): one DocumentSnapshot per open diagram
    // tab, in tab order, plus the index of the active document (or -1 when a
    // non-diagram tab — e.g. the Prompt Generator — is active). Pure read of the
    // live UI: no modified-flag change and no I/O. The string-based
    // captureWorkspaceSnapshot() wraps this and serializes it to JSON.
    WorkspaceSnapshot captureWorkspaceState();

    // Rebuild the entire workspace from `snapshot` (PRD Section 8 revert/restore):
    // removes every existing document tab (the permanent Prompt Generator tab is
    // kept), then recreates one diagram tab per snapshot document in order —
    // constructing the right canvas subclass for each DiagramType, deserializing
    // its captured content, restoring its file path and unsaved-changes flag, and
    // baselining its undo history at the restored content. Finally selects the
    // snapshot's active document. Reuses createDiagramCanvas/addDiagramTab so
    // restored documents behave exactly like opened ones. An empty snapshot
    // leaves only the Prompt Generator tab. When the restored active document is a
    // tech stack diagram, the technology toolbar's checkboxes are re-synced to the
    // logos present on the restored canvas (PRD Section 8 "Restore tech stack
    // diagram selections from a snapshot").
    void restoreWorkspaceState(const WorkspaceSnapshot& snapshot);

    // Constructs a DiagramComponent of the given ComponentType with a sensible
    // default name and a fresh UUID id. Returns nullptr for an unknown type.
    // Shared by the palette click (onComponentRequested) and drag-drop
    // (onComponentDropped) paths so the type->subclass mapping lives in one place.
    DiagramComponent* createComponentForType(ComponentType type);

    // Constructs a canvas of the given type parented to this window and connects
    // its selectionChanged/zoomChanged/componentDropped signals. For
    // DiagramType::StyleGuide this is a StyleGuideCanvas (column board); for
    // DiagramType::TechStackDiagram this is a TechStackCanvas (free-form,
    // connection-less logo board); for every UML type it is a plain
    // DiagramCanvas. Returns the canvas as a DiagramCanvas* (caller adds it to
    // the tab widget). Does not add a tab.
    DiagramCanvas* createDiagramCanvas(DiagramType type);
    // Returns the DiagramCanvas of the active tab, or nullptr if the active tab
    // is the Prompt Generator tab or no tab is selected.
    DiagramCanvas* currentCanvas();

    // Builds the landing page (two buttons) shown when no designs folder exists.
    void setupLandingPage();
    // Builds the editor page (tabs + bottom toolbar), adds the permanent Prompt
    // Generator tab, and installs the zoom controls (- / % / + / Reset) as the
    // tab widget's top-right corner widget. Idempotent: only initializes once.
    void setupEditorPage();
    // Updates the corner zoom-percentage label, e.g. level=1.0 shows "100%".
    // Display only; does not change any canvas zoom.
    void setZoomDisplay(qreal level);
    // Switches the central stack to the editor page and reveals the docks.
    void enterEditorMode();
    // Inserts a diagram tab just left of the prompt tab, installs its modified
    // indicator close button, connects modifiedChanged, and selects it. Returns
    // the new tab's index.
    int addDiagramTab(DiagramCanvas* canvas, const QString& title);
    // Sets/refreshes a diagram tab's close button glyph: circle (●) when the
    // canvas has unsaved changes, cross (✕) otherwise. Creates the button on
    // first call. Clicking it closes that tab.
    void updateTabIndicator(DiagramCanvas* canvas);
    // Loads every *.uml file in the designs folder into its own tab. Returns the
    // number of diagrams loaded.
    int loadDesignsFolder();
    // Right landing button handler: creates the designs folder, enters editor
    // mode, and opens a fresh Class Diagram.
    void createNewDesign();

    // --- UI Components (all Qt-parented to this window) ---
    QStackedWidget* m_centralStack;     // Central widget: switches landing <-> editor
    QWidget* m_landingPage;             // Welcome page shown when no designs folder exists
    QWidget* m_editorPage;              // Editor page (tabs + bottom toolbar)
    QPushButton* m_promptDesignButton;  // Landing LEFT button ("prompt a model"); disabled
    QTabWidget* m_tabWidget;            // Central tab host: diagram canvases + prompt tab
    ComponentPalette* m_componentPalette; // Left dock content
    PropertyEditor* m_propertyEditor;   // Right dock content while a diagram tab is active
    OptionsPanel* m_optionsPanel;       // Right dock content while the prompt tab is active
    ToolBar* m_toolBar;                 // Custom toolbar at BOTTOM of the editor page
    ChatPanel* m_chatPanel;             // AI chat panel at the very bottom of the editor page
    QLabel* m_zoomLabel;                // Zoom % label in the tab widget's top-right corner
    PromptWindow* m_promptWindow;       // Widget hosted by the permanent prompt tab
    QDockWidget* m_leftDock;            // Left "Components" dock
    QDockWidget* m_rightDock;           // Single right dock whose widget is swapped per tab

    // Absolute path to the designs folder (cached from designsDirectory()).
    QString m_designsDir;
    // True once setupEditorPage() has run (prompt tab added, etc.).
    bool m_editorInitialized;

    // --- Menus ---
    QMenu* m_fileMenu;
    QMenu* m_editMenu;
    QMenu* m_viewMenu;
    QMenu* m_diagramMenu;

    // Edit-menu undo/redo actions, kept so their enabled state can track the
    // active canvas's history availability.
    QAction* m_undoAction;
    QAction* m_redoAction;

    // Index of the permanent Prompt Generator tab in m_tabWidget. Used to skip
    // it in close logic and currentCanvas(); manually kept in sync when lower
    // tabs are removed. -1 until the prompt tab is added in the constructor.
    int m_promptTabIndex;

    // Shipped technology manifest, lazily loaded the first time a technology is
    // selected on a tech stack board (onTechnologyToggled). Maps a technology id
    // to its display name and local logo asset path.
    TechManifest m_techManifest;
    bool m_techManifestLoaded = false;
};
