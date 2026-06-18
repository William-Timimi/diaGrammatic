#pragma once

#include <QWidget>
#include <QStringList>
#include <QList>

#include "ChatMessage.h"
#include "ActionLogMessage.h"

class QLabel;
class QVBoxLayout;
class QToolButton;
class QScrollArea;
class QLineEdit;
class QPushButton;
class QEvent;

/**
 * ChatPanel
 *
 * The AI chat panel hosted by MainWindow at the BOTTOM of the editor page,
 * below the diagram tabs and the tool selection ToolBar. It is the home for the
 * conversational UI described in PRD Section 6: user messages, AI messages, and
 * logged user actions, plus (in later tasks) a message input box, a
 * minimise/expand control, and revert-to-message behavior.
 *
 * This version provides the panel's structural shell, minimise/expand, and the
 * message list:
 *   - a header bar with a title label ("AI Chat") and a minimise/expand toggle
 *     button at its right edge; clicking the button (or calling
 *     setMinimised()/toggleMinimised()) collapses the panel to just the header
 *     bar and expands it back to the content view;
 *   - a scrollable message list inside the content area that renders chat
 *     entries (ChatMessage) and logged user actions (ActionLogMessage) in one
 *     chronological timeline, newest at the bottom; and
 *   - a message input box (a single-line text field plus a "Send" button) below
 *     the message list. Submitting the input (pressing Enter or clicking Send)
 *     emits messageSubmitted(text) with the trimmed text and clears the field;
 *     an empty/whitespace-only field is a no-op. Wiring this signal to the AI
 *     provider / appending the message to the timeline is a later Section 6 task.
 *     The content area (list + input) is hidden while minimised.
 *
 * Message rendering: addChatMessage()/addActionLog() append a row to the list.
 * A chat entry shows a bold sender label ("You"/"AI"/"System") with its time,
 * then the wrapped message text. An action entry shows a lighter, italic
 * activity line (its description plus time). The view auto-scrolls to the newest
 * entry. Text is rendered as plain text (HTML-escaped) so message content can
 * never inject markup. clearMessages() empties the list; messageCount() and
 * messageTextAt() expose the rendered list for tests.
 *
 * Selection: single-clicking an entry (or calling setSelectedIndex()) marks it as
 * the currently selected timeline entry, highlights it, and emits
 * selectionChanged(index). selectedIndex() returns the selected entry's 0-based
 * index, or -1 when nothing is selected. Selecting an entry is how the user picks
 * the message whose workspace state they may then revert to (PRD Section 6).
 *
 * Revert-to-message: each rendered entry stores an opaque workspace snapshot
 * (see snapshotAt()). Double-clicking an entry (or calling requestRevert()) emits
 * revertRequested(index); MainWindow restores that entry's snapshot into the
 * canvas. The panel itself only signals the request and stays state-agnostic.
 *
 * When expanded the panel keeps a modest height (a few message lines) so it does
 * not crowd the canvas; when minimised it shrinks to the header strip. The panel
 * itself stays AI-agnostic: it only emits messageSubmitted(text). MainWindow
 * connects that signal to the AI provider interface (see
 * MainWindow::onChatMessageSubmitted) and feeds replies back via
 * addChatMessage().
 *
 * Role in architecture: a pure UI container created and owned by MainWindow and
 * added to the editor page's vertical layout. It holds no diagram or AI state of
 * its own yet.
 *
 * Ownership/lifetime: all child widgets are parented to this widget and
 * destroyed with it; the panel itself is Qt-parented to the editor page.
 */
class ChatPanel : public QWidget {
    Q_OBJECT

public:
    explicit ChatPanel(QWidget* parent = nullptr);

    // The vertical layout of the content area (below the header bar, holding the
    // message list and the input box). Never null.
    QVBoxLayout* contentLayout() const { return m_contentLayout; }

    // The current text of the message input field (not trimmed).
    QString inputText() const;

    // Set the message input field's text (e.g. for tests or to restore a draft).
    void setInputText(const QString& text);

    // Whether the panel is currently collapsed to just its header bar.
    bool isMinimised() const { return m_minimised; }

    // The 0-based index of the currently selected timeline entry, or -1 if no
    // entry is selected (the default, and after clearMessages()).
    int selectedIndex() const { return m_selectedIndex; }

    // Append a chat entry (user/AI/system text) to the bottom of the message
    // list and scroll it into view. Renders a bold sender label + time heading
    // followed by the wrapped, HTML-escaped message text.
    // `snapshot` is an opaque workspace-state snapshot (the serialized canvas)
    // captured immediately after this message, stored alongside the entry and
    // retrievable via snapshotAt() so a later task can revert to it (PRD Section
    // 6/8). It is not displayed; pass an empty string when there is no snapshot.
    void addChatMessage(const ChatMessage& message, const QString& snapshot = QString());

    // Append a logged user action to the bottom of the message list and scroll
    // it into view. Renders a lighter italic activity line (the action's
    // description() plus its time). `snapshot` behaves as for addChatMessage().
    void addActionLog(const ActionLogMessage& action, const QString& snapshot = QString());

    // The opaque workspace snapshot stored with the entry at `index` (0-based, in
    // the order added), or an empty string if `index` is out of range or no
    // snapshot was captured for that entry. The string is the serialized canvas
    // state captured after the entry (DiagramSerializer::serialize form);
    // revert-to-message will deserialize it back into the canvas.
    QString snapshotAt(int index) const;

    // Remove every rendered entry from the message list (does not affect the
    // minimise/expand state).
    void clearMessages();

    // The number of entries currently rendered in the message list (chat
    // messages and action logs combined).
    int messageCount() const;

    // The plain display text of the rendered entry at `index` (0-based, in the
    // order added). Returns an empty string if `index` is out of range. Intended
    // for tests/inspection; the string includes the sender/action heading and
    // the body for a chat entry, or the action description for an action entry.
    QString messageTextAt(int index) const;

public slots:
    // Collapse the panel to just the header bar (minimised == true) or expand it
    // back to show the content area (minimised == false). Hides/shows the content
    // area, updates the toggle button's arrow/tooltip, and shrinks/restores the
    // panel's height. A no-op (no signal) if already in the requested state.
    // Emits minimisedChanged(minimised) when the state actually changes.
    void setMinimised(bool minimised);

    // Flip between minimised and expanded. Convenience wrapper over setMinimised.
    void toggleMinimised() { setMinimised(!m_minimised); }

    // Submit the current input field: if it holds non-whitespace text, emits
    // messageSubmitted() with the trimmed text and clears the field; otherwise a
    // no-op. Invoked by Enter in the field and by the Send button.
    void sendCurrentMessage();

    // Select the timeline entry at `index` (0-based, in the order added), or pass
    // -1 to clear the selection. Validates the index (out-of-range values other
    // than -1 are ignored). Updates the visual highlight and emits
    // selectionChanged(index) when the selection actually changes; a no-op (no
    // signal) if `index` is already selected. Invoked by single-clicking an entry.
    void setSelectedIndex(int index);

    // Request a revert of the workspace to the state captured immediately after
    // the timeline entry at `index` (0-based, in the order added). Validates the
    // index and, if in range, emits revertRequested(index); out-of-range is a
    // no-op. Invoked by double-clicking an entry in the message list; MainWindow
    // connects revertRequested to the actual restore (see snapshotAt()).
    void requestRevert(int index);

    // Request a revert of the workspace to the state immediately after the
    // currently selected timeline entry (see selectedIndex()/setSelectedIndex()).
    // Convenience wrapper over requestRevert(selectedIndex()): a no-op when no
    // entry is selected (selectedIndex() == -1). This is how the user reverts to
    // a message they selected via single click (PRD Section 6), as opposed to the
    // double-click shortcut which selects and reverts in one gesture.
    void revertSelected();

signals:
    // Emitted whenever the minimised/expanded state changes (via the toggle
    // button or setMinimised()/toggleMinimised()).
    void minimisedChanged(bool minimised);

    // Emitted when the selected timeline entry changes (via a single click or
    // setSelectedIndex()). `index` is the newly selected 0-based entry index, or
    // -1 when the selection was cleared.
    void selectionChanged(int index);

    // Emitted when the user submits a non-empty message via the input box. The
    // text is trimmed of surrounding whitespace. A later Section 6 task connects
    // this to the AI provider and appends the message to the timeline.
    void messageSubmitted(const QString& text);

    // Emitted when the user asks to revert the workspace to a timeline entry
    // (by double-clicking it, or via requestRevert()). `index` is the 0-based
    // entry index; the caller restores the snapshot from snapshotAt(index).
    void revertRequested(int index);

protected:
    // Watches the rendered entry labels for mouse clicks: a single click selects
    // that entry (setSelectedIndex), and a double-click turns into a
    // requestRevert() for that entry's index (entries carry their index in the
    // "chatEntryIndex" dynamic property). Other events pass through.
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    // Append a configured label to the message list (before the trailing
    // stretch), record its plain text for messageTextAt() and its workspace
    // `snapshot` for snapshotAt(), and scroll to it.
    void appendEntry(QLabel* entry, const QString& plainText, const QString& snapshot);

    // Apply or clear the visual highlight on the entry at `index` (no-op if out of
    // range). Used by setSelectedIndex() to mark the selected entry.
    void applyEntryHighlight(int index, bool selected);

    QLabel* m_titleLabel;            // Header bar title ("AI Chat")
    QToolButton* m_toggleButton;     // Header minimise/expand control
    QWidget* m_contentArea;          // Container below the header for messages/input
    QVBoxLayout* m_contentLayout;    // Layout of m_contentArea (exposed for later tasks)
    QScrollArea* m_messageScroll;    // Scrollable viewport over the message list
    QWidget* m_messageContainer;     // Holds the message rows
    QVBoxLayout* m_messageLayout;    // Lays out the message rows (top-aligned)
    QLineEdit* m_inputEdit;          // Message input field (below the list)
    QPushButton* m_sendButton;       // Send button next to the input field
    QStringList m_messageTexts;      // Plain text of each rendered entry, in order
    QStringList m_snapshots;         // Workspace snapshot per entry (parallel to m_messageTexts)
    QList<QLabel*> m_entries;        // Rendered entry labels, in order (parallel to m_messageTexts)
    int m_selectedIndex;             // Currently selected entry index, or -1 for none
    bool m_minimised;                // True when collapsed to just the header bar
};
