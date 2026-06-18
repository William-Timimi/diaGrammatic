#pragma once

/**
 * SettingsDialog
 * --------------
 * Modal dialog that exposes the application's persistent Settings for editing,
 * starting with the AI provider configuration section (Section 4 of the PRD).
 *
 * What it shows / edits:
 *  AI section (backed by the AiSettings model):
 *  - Enabled provider: a drop-down with the four valid providers
 *    (None / Claude / OpenAI / Ollama). "None" disables AI.
 *  - Claude API token.
 *  - OpenAI / ChatGPT API token.
 *  - Ollama base URL and model name.
 *  Prompt section (backed by the PromptSettings model, Section 9):
 *  - Prompt generation mode: a drop-down with the two valid modes
 *    (Natural language / Raw UML). Controls how UML diagrams are turned into
 *    LLM prompts; "natural language" is the default.
 *
 * Lifecycle / persistence:
 *  - Construct with the current Settings (pass the model loaded at startup). The
 *    fields are populated from it via setSettings().
 *  - On OK (accept) the dialog writes the field values back into a Settings model
 *    (collected by currentSettings()) and persists it via Settings::save() to the
 *    OS-specific settings file. If saving fails it shows a warning and keeps the
 *    dialog open so the user does not silently lose their edits.
 *  - On Cancel nothing is written.
 *  - After a successful save, the updated model is available via result().
 *
 * Testability: setSettings()/currentSettings() are the pure mapping between the
 * model and the widgets and can be exercised without driving the dialog buttons.
 *
 * Security: the Claude and OpenAI token fields are masked (Password echo mode)
 * by default, so a saved token is not shown in plain text when the dialog is
 * reopened. A "Show tokens" checkbox toggles both token fields between masked
 * and visible. Tokens hold plaintext only in memory and are never written to
 * any log by this dialog.
 */

#include <QDialog>
#include "Settings.h"

class QCheckBox;
class QComboBox;
class QLineEdit;

class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    // Builds the AI-configuration form and populates it from `initial`.
    explicit SettingsDialog(const Settings& initial, QWidget* parent = nullptr);

    // Populate the form widgets from a Settings model (provider drop-down,
    // token fields, Ollama URL/model, prompt-mode drop-down).
    void setSettings(const Settings& settings);

    // Build a Settings model from the current field values. The enabled provider
    // and prompt mode come from their drop-downs' selected strings; the token /
    // URL / model fields are copied verbatim (trimmed of surrounding whitespace).
    Settings currentSettings() const;

    // The settings model as last saved by a successful OK. Before the dialog is
    // accepted this equals the model passed to the constructor.
    Settings result() const { return m_result; }

private slots:
    // OK handler: collects currentSettings(), attempts Settings::save(), and on
    // success stores it in m_result and accepts the dialog. On failure shows a
    // warning and leaves the dialog open.
    void onAccept();

    // Toggle the Claude/OpenAI token fields between masked (Password echo, the
    // default) and visible (Normal echo). Wired to the "Show tokens" checkbox.
    void setTokensVisible(bool visible);

private:
    QComboBox* m_providerCombo;
    QLineEdit* m_claudeTokenEdit;
    QLineEdit* m_openAiTokenEdit;
    QLineEdit* m_ollamaUrlEdit;
    QLineEdit* m_ollamaModelEdit;
    QCheckBox* m_showTokensCheck;
    QComboBox* m_promptModeCombo;

    Settings m_result;
};
