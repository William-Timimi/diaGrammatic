#include "PromptWindow.h"
#include "../DiagramCanvas.h"
#include "../Settings.h"
#include <QVBoxLayout>
#include <QLabel>

PromptWindow::PromptWindow(QWidget* parent)
    : QWidget(parent)
    , m_canvas(nullptr)
    , m_promptText(new QTextEdit(this))
    , m_currentPreset(PromptPreset::OverviewFirst)
    , m_context("")
    , m_promptMode(PromptMode::NaturalLanguage)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // Prompt display
    m_promptText->setReadOnly(true);
    m_promptText->setPlaceholderText("Generated prompt will appear here...");
    QFont monoFont("Consolas");
    if (!monoFont.exactMatch()) {
        monoFont.setFamily("Courier New");
    }
    monoFont.setPointSize(10);
    m_promptText->setFont(monoFont);

    mainLayout->addWidget(m_promptText);
}

void PromptWindow::setCanvas(DiagramCanvas* canvas) {
    if (m_canvas) {
        disconnectCanvasSignals();
    }

    m_canvas = canvas;

    if (m_canvas) {
        connectCanvasSignals();
    }

    regeneratePrompt();
}

void PromptWindow::setPreset(PromptPreset preset) {
    m_currentPreset = preset;
    regeneratePrompt();
}

void PromptWindow::setContext(const QString& context) {
    m_context = context;
    regeneratePrompt();
}

void PromptWindow::setPromptMode(const QString& mode) {
    m_promptMode = mode;
    regeneratePrompt();
}

QString PromptWindow::promptText() const {
    return m_promptText->toPlainText();
}

void PromptWindow::regeneratePrompt() {
    if (!m_canvas) {
        m_promptText->setPlainText("No diagram selected.");
        return;
    }

    QString prompt = PromptGenerator::generateForMode(m_canvas, m_currentPreset, m_promptMode);

    // Add context if provided
    if (!m_context.trimmed().isEmpty()) {
        QString fullPrompt = m_context.trimmed();
        fullPrompt += "\n\nhere is more info\n\n";
        fullPrompt += prompt;
        m_promptText->setPlainText(fullPrompt);
    } else {
        m_promptText->setPlainText(prompt);
    }
}

void PromptWindow::connectCanvasSignals() {
    if (!m_canvas) {
        return;
    }

    connect(m_canvas, &DiagramCanvas::modifiedChanged, this, &PromptWindow::regeneratePrompt);
}

void PromptWindow::disconnectCanvasSignals() {
    if (!m_canvas) {
        return;
    }

    disconnect(m_canvas, &DiagramCanvas::modifiedChanged, this, &PromptWindow::regeneratePrompt);
}
