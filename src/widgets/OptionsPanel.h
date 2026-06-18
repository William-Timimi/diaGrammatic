#pragma once

#include <QWidget>
#include <QComboBox>
#include <QTextEdit>
#include <QPushButton>

/**
 * OptionsPanel
 *
 * Side panel (hosted by MainWindow) that configures how a textual prompt is
 * generated from the current diagram. Contains:
 *   - A preset combo box whose items map to PromptPreset values
 *     (OverviewFirst / NamesFirst / Grouped) stored as item data.
 *   - A multi-line context text area for free-form text the user wants
 *     prepended to the generated prompt.
 *   - A "Copy to Clipboard" button.
 *
 * Role in architecture: emits signals consumed by MainWindow, which drives the
 * PromptGenerator (see ../prompt/PromptGenerator.h) and clipboard copy. This
 * widget holds only UI state; it performs no prompt generation itself.
 *
 * Ownership/lifetime: child widgets are parented to this panel and destroyed
 * with it. Created and owned by MainWindow.
 */
class OptionsPanel : public QWidget {
    Q_OBJECT

public:
    explicit OptionsPanel(QWidget* parent = nullptr);

    // Returns the currently selected preset as an int (a PromptPreset value
    // stored in the combo box's item data).
    int currentPreset() const;
    // Returns the current free-form context text (may be empty).
    QString context() const;

signals:
    // Emitted whenever the preset selection changes; preset is the PromptPreset
    // value (as int) from the newly selected combo item.
    void presetChanged(int preset);
    // Emitted on every edit of the context text area; carries the full text.
    void contextChanged(const QString& context);
    // Emitted when the "Copy to Clipboard" button is clicked.
    void copyRequested();

private:
    QComboBox* m_presetComboBox;  // Items carry PromptPreset values as item data
    QTextEdit* m_contextEdit;     // Optional free-form context prepended to the prompt
    QPushButton* m_copyButton;    // Triggers copyRequested
};
