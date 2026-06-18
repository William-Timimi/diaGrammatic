#pragma once

#include <QWidget>
#include <QScrollArea>
#include <QGridLayout>
#include <QList>
#include <QSet>
#include <QString>
#include <QIcon>
#include "../DiagramType.h"
#include "../TechManifest.h"

class ComponentButton;

/**
 * ComponentPalette
 *
 * Scrollable side panel (hosted by MainWindow) listing the items the user can
 * add to the canvas for the current diagram. Its content is rebuilt on demand:
 * it shows component buttons (Group + the components valid for the active
 * DiagramType) in Selection/Navigation mode, and connection buttons (the
 * connection types valid for the active DiagramType) in Link mode.
 *
 * The panel has no built-in title label of its own; instead it emits
 * titleChanged() ("Components" in component modes, "Links" in Link mode) so the
 * owning dock can show a single, mode-appropriate title (avoiding a duplicate
 * heading inside the panel).
 *
 * Rebuild behavior:
 *   - clearButtons() removes and deleteLater()s all current buttons and forgets
 *     the tracked connection-button list.
 *   - updateComponents() repopulates with a one-column grid: always a "Group"
 *     button, then a per-DiagramType set (e.g. Class+Interface for a class
 *     diagram, Actor+UseCase for a use-case diagram).
 *   - updateTechStack() repopulates the grid for DiagramType::TechStackDiagram:
 *     instead of component buttons it shows the technology catalogue from the
 *     shipped manifest (TechManifest::loadShipped()) grouped into one bold
 *     section header per category, followed by a QCheckBox per technology in
 *     that category. Each checkbox shows the technology's local SVG logo (from
 *     its manifest `logo` path, rendered via techLogoIcon()) next to its name,
 *     mirroring what appears on the canvas. Ticking a checkbox marks the
 *     technology as selected and
 *     emits technologyToggled(id, true); unticking emits technologyToggled(id,
 *     false). Selection state is tracked in m_selectedTechIds and preserved
 *     across rebuilds (so switching diagram types and back keeps the ticks).
 *     Logo rendering on the canvas/toolbar is layered on in later tasks.
 *     If the manifest cannot be located/parsed, a single placeholder row
 *     explains that no technologies are available.
 *   - updateConnections() repopulates with the per-DiagramType connection set
 *     (e.g. Association/Aggregation/Composition/Generalization/Realization/
 *     Dependency for class diagrams). It also keeps exactly one connection tile
 *     marked selected (blue border) - the last-clicked link type, or the first
 *     available one if none has been chosen yet - and emits connectionRequested
 *     for that active type so the canvas always has a link type ready.
 *   Icons are produced by ComponentIconGenerator at 64px; each button's
 *   clicked() is connected to onComponentButtonClicked().
 *
 * Role in architecture: clicking a component button emits componentRequested;
 * clicking a connection button emits connectionRequested AND moves the blue
 * selection border to that tile. (Drag-and-drop creation is handled inside
 * ComponentButton via MIME data for components only; connection tiles are
 * click-only.)
 *
 * Ownership/lifetime: buttons are parented to m_contentWidget inside the scroll
 * area and are recreated on every rebuild. Created and owned by MainWindow.
 */
class ComponentPalette : public QWidget {
    Q_OBJECT

public:
    explicit ComponentPalette(QWidget* parent = nullptr);

    // Sets the active diagram type and, unless currently in Link mode, rebuilds
    // the component buttons. (In Link mode the type is stored but the connection
    // list is not refreshed until the mode changes.)
    void setDiagramType(DiagramType type);
    // Sets the active tool mode: Link mode rebuilds the connection buttons; any
    // other mode rebuilds the component buttons.
    void setToolMode(ToolMode mode);

    // The ids of technologies currently ticked in the tech stack palette (in no
    // particular order). Empty for non-tech-stack diagrams.
    QSet<QString> selectedTechnologies() const { return m_selectedTechIds; }

    // Replaces the set of ticked technologies with `ids`. Used when the workspace
    // is reverted/restored from a snapshot, to re-sync the toolbar checkboxes with
    // the technology logos actually present on the restored tech stack canvas. If
    // the tech stack catalogue is currently shown it is rebuilt so the checkboxes
    // reflect `ids`. Does NOT emit technologyToggled — the canvas is already in the
    // desired state, so this only updates the toolbar's checkbox display.
    void setSelectedTechnologies(const QSet<QString>& ids);

signals:
    // Emitted when a component button is clicked; type is the component to create.
    void componentRequested(ComponentType type);
    // Emitted when a connection button is clicked, and when Link mode is entered
    // (for the auto-selected active link type); type is the connection to create.
    void connectionRequested(ConnectionType type);
    // Emitted whenever the panel's heading should change: "Links" in Link mode,
    // "Components" otherwise. The owning dock wires this to its title.
    void titleChanged(const QString& title);
    // Emitted when a technology checkbox is ticked (selected == true) or
    // unticked (selected == false) in the tech stack palette. `id` is the
    // manifest id of the technology. Canvas/toolbar logo rendering listens to
    // this in later tasks.
    void technologyToggled(const QString& id, bool selected);

private slots:
    // Handles any button's clicked(): inspects the sending ComponentButton and
    // re-emits componentRequested or connectionRequested accordingly.
    void onComponentButtonClicked();

private:
    void updateComponents();   // Rebuild grid with component buttons for m_diagramType
    void updateConnections();  // Rebuild grid with connection buttons for m_diagramType
    void updateTechStack();    // Rebuild grid with grouped technology sections (TechStackDiagram)
    void clearButtons();       // Remove and schedule deletion of all current buttons

    // Render a technology's local SVG logo (manifest repo-relative `logoPath`,
    // resolved against the working dir or the shipped asset prefix) to a small
    // QIcon for display next to its toolbar checkbox. Returns a null QIcon when
    // the path is empty, unresolvable, or not a valid SVG.
    static QIcon techLogoIcon(const QString& logoPath);

    QScrollArea* m_scrollArea;    // Wraps the button grid for vertical scrolling
    QWidget* m_contentWidget;     // Parent of the buttons; holds the grid layout
    QGridLayout* m_gridLayout;    // Single-column layout the buttons are added to
    DiagramType m_diagramType;    // Active diagram type, selects which buttons appear
    ToolMode m_toolMode;          // Active tool mode; Link -> connections, else components

    QList<ComponentButton*> m_connectionButtons;  // Connection tiles in the current Link-mode grid
    ConnectionType m_activeConnectionType;        // The last-clicked / active link type
    bool m_hasActiveConnection;                   // Whether m_activeConnectionType has been set yet

    TechManifest m_techManifest;   // Lazily-loaded technology catalogue (tech stack toolbar)
    bool m_techManifestLoaded;     // Whether loadShipped() has been attempted yet
    QSet<QString> m_selectedTechIds;  // Manifest ids of ticked technologies (preserved across rebuilds)
};
