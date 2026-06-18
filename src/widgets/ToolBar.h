#pragma once

#include <QWidget>
#include <QToolButton>
#include "../DiagramType.h"

/**
 * ToolBar
 *
 * Horizontal strip of controls hosted by MainWindow at the BOTTOM of the editor
 * page (below the diagram tabs). Provides tool selection only:
 *   - Mutually exclusive checkable buttons (Select / Pan / Link / Group) backed
 *     by a QButtonGroup, so exactly one tool is active at a time. "Select" starts
 *     checked by default. Each button shows a bundled SVG icon (:/icons/*.svg
 *     via SvgIconLoader, tinted with the button-text colour) beside its label.
 *     The Group button activates ToolMode::Group, where dragging a rectangle on
 *     the canvas wraps the enclosed components in a new Group.
 *
 * Zoom controls are NOT part of this toolbar; MainWindow hosts them in the
 * top-right corner of the tab widget instead.
 *
 * Role in architecture: emits toolChanged() that MainWindow wires to the active
 * DiagramCanvas. The ToolBar itself holds no diagram state; it is a pure input
 * surface.
 *
 * Ownership/lifetime: all child buttons are parented to this widget and
 * destroyed with it. Created and owned by MainWindow.
 */
class ToolBar : public QWidget {
    Q_OBJECT

public:
    explicit ToolBar(QWidget* parent = nullptr);

    // Checks the button matching `mode` (without emitting toolChanged), so the
    // toolbar stays in sync when the active tool is changed programmatically
    // (e.g. the canvas switching back to Selection after the Group tool runs).
    void setActiveTool(ToolMode mode);

    // Apply the Ctrl-hold "temporary tool swap" highlight: `greenTool`'s button is
    // tinted GREEN (the tool now temporarily active) and `greyBlueTool`'s button is
    // tinted GREY-BLUE (the original tool that will be restored on Ctrl release).
    // Purely visual — does not change the checked button or emit toolChanged.
    // Cleared with clearCtrlSwapHint().
    void setCtrlSwapHint(ToolMode greenTool, ToolMode greyBlueTool);
    // Remove the Ctrl-swap tint from every button, restoring the normal checked
    // appearance (the button checked via setActiveTool stays highlighted).
    void clearCtrlSwapHint();

signals:
    // Emitted when the user clicks a tool button; mode is the chosen tool
    // (Selection / Navigation / Link). Buttons are exclusive so the previously
    // active tool is unchecked automatically.
    void toolChanged(ToolMode mode);

private:
    // Returns the button that activates `mode` (nullptr for an unknown mode).
    QToolButton* buttonFor(ToolMode mode) const;

    QToolButton* m_selectionButton;   // "Select": activates ToolMode::Selection (checked by default)
    QToolButton* m_navigationButton;  // "Pan": activates ToolMode::Navigation
    QToolButton* m_linkButton;        // "Link": activates ToolMode::Link
    QToolButton* m_groupButton;       // "Group": activates ToolMode::Group (drag a rectangle to group)
};
