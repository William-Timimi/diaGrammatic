#include "SettingsDialog.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QVBoxLayout>

SettingsDialog::SettingsDialog(const Settings& initial, QWidget* parent)
    : QDialog(parent), m_result(initial) {
    setWindowTitle("Settings");
    setModal(true);

    auto* layout = new QVBoxLayout(this);

    auto* heading = new QLabel("<b>AI Provider</b>", this);
    layout->addWidget(heading);

    auto* form = new QFormLayout();

    // Enabled-provider drop-down. The userData carries the on-disk provider
    // string so currentSettings() can read it back without parsing the label.
    m_providerCombo = new QComboBox(this);
    m_providerCombo->addItem("None (AI disabled)", QString(AiProvider::None));
    m_providerCombo->addItem("Claude", QString(AiProvider::Claude));
    m_providerCombo->addItem("OpenAI / ChatGPT", QString(AiProvider::OpenAi));
    m_providerCombo->addItem("Ollama (local)", QString(AiProvider::Ollama));
    form->addRow("Enabled provider:", m_providerCombo);

    // Token fields are masked (Password echo) by default so the secrets are not
    // shown on screen after they are saved/reloaded; the "Show tokens" toggle
    // below reveals them when the user needs to edit/verify them.
    m_claudeTokenEdit = new QLineEdit(this);
    m_claudeTokenEdit->setPlaceholderText("Claude API token");
    m_claudeTokenEdit->setEchoMode(QLineEdit::Password);
    form->addRow("Claude API token:", m_claudeTokenEdit);

    m_openAiTokenEdit = new QLineEdit(this);
    m_openAiTokenEdit->setPlaceholderText("OpenAI API token");
    m_openAiTokenEdit->setEchoMode(QLineEdit::Password);
    form->addRow("OpenAI API token:", m_openAiTokenEdit);

    m_showTokensCheck = new QCheckBox("Show tokens", this);
    m_showTokensCheck->setChecked(false);
    connect(m_showTokensCheck, &QCheckBox::toggled, this,
            &SettingsDialog::setTokensVisible);
    form->addRow(QString(), m_showTokensCheck);

    m_ollamaUrlEdit = new QLineEdit(this);
    m_ollamaUrlEdit->setPlaceholderText("http://localhost:11434");
    form->addRow("Ollama base URL:", m_ollamaUrlEdit);

    m_ollamaModelEdit = new QLineEdit(this);
    m_ollamaModelEdit->setPlaceholderText("e.g. llama3");
    form->addRow("Ollama model:", m_ollamaModelEdit);

    layout->addLayout(form);

    // Prompt-generation section (Section 9): choose natural language vs raw UML.
    auto* promptHeading = new QLabel("<b>Prompt Generation</b>", this);
    layout->addWidget(promptHeading);

    auto* promptForm = new QFormLayout();

    // Prompt-mode drop-down. The userData carries the on-disk mode string so
    // currentSettings() can read it back without parsing the label.
    m_promptModeCombo = new QComboBox(this);
    m_promptModeCombo->addItem("Natural language",
                               QString(PromptMode::NaturalLanguage));
    m_promptModeCombo->addItem("Raw UML", QString(PromptMode::RawUml));
    promptForm->addRow("Prompt mode:", m_promptModeCombo);

    layout->addLayout(promptForm);

    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &SettingsDialog::onAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);

    setSettings(initial);
}

void SettingsDialog::setSettings(const Settings& settings) {
    const QString provider = settings.ai.isValidProvider()
                                 ? settings.ai.enabledProvider
                                 : QString(AiProvider::None);
    int idx = m_providerCombo->findData(provider);
    m_providerCombo->setCurrentIndex(idx >= 0 ? idx : 0);

    m_claudeTokenEdit->setText(settings.ai.claudeApiToken);
    m_openAiTokenEdit->setText(settings.ai.openAiApiToken);
    m_ollamaUrlEdit->setText(settings.ai.ollamaBaseUrl);
    m_ollamaModelEdit->setText(settings.ai.ollamaModel);

    const QString mode = settings.prompt.isValidMode()
                             ? settings.prompt.mode
                             : QString(PromptMode::NaturalLanguage);
    int modeIdx = m_promptModeCombo->findData(mode);
    m_promptModeCombo->setCurrentIndex(modeIdx >= 0 ? modeIdx : 0);
}

Settings SettingsDialog::currentSettings() const {
    Settings settings;
    settings.ai.enabledProvider = m_providerCombo->currentData().toString();
    settings.ai.claudeApiToken = m_claudeTokenEdit->text().trimmed();
    settings.ai.openAiApiToken = m_openAiTokenEdit->text().trimmed();
    settings.ai.ollamaBaseUrl = m_ollamaUrlEdit->text().trimmed();
    settings.ai.ollamaModel = m_ollamaModelEdit->text().trimmed();
    settings.prompt.mode = m_promptModeCombo->currentData().toString();
    return settings;
}

void SettingsDialog::setTokensVisible(bool visible) {
    const QLineEdit::EchoMode mode =
        visible ? QLineEdit::Normal : QLineEdit::Password;
    m_claudeTokenEdit->setEchoMode(mode);
    m_openAiTokenEdit->setEchoMode(mode);
}

void SettingsDialog::onAccept() {
    Settings collected = currentSettings();
    QString error;
    if (!collected.save(QString(), &error)) {
        QMessageBox::warning(
            this, "Settings",
            "Could not save settings:\n" + error);
        return;  // keep the dialog open so edits are not lost
    }
    m_result = collected;
    accept();
}
