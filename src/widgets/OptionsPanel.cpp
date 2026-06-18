#include "OptionsPanel.h"
#include "../prompt/PromptGenerator.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QGroupBox>

OptionsPanel::OptionsPanel(QWidget* parent)
    : QWidget(parent)
    , m_presetComboBox(new QComboBox(this))
    , m_contextEdit(new QTextEdit(this))
    , m_copyButton(new QPushButton("Copy to Clipboard", this))
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    mainLayout->setSpacing(12);

    // Title
    QLabel* titleLabel = new QLabel("Options", this);
    QFont titleFont = titleLabel->font();
    titleFont.setBold(true);
    titleFont.setPointSize(titleFont.pointSize() + 1);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);

    // Preset section
    QGroupBox* presetGroup = new QGroupBox("Preset", this);
    QVBoxLayout* presetLayout = new QVBoxLayout(presetGroup);

    m_presetComboBox->addItem("Overview First", static_cast<int>(PromptPreset::OverviewFirst));
    m_presetComboBox->addItem("Names First", static_cast<int>(PromptPreset::NamesFirst));
    m_presetComboBox->addItem("Grouped by Component", static_cast<int>(PromptPreset::Grouped));

    presetLayout->addWidget(m_presetComboBox);
    mainLayout->addWidget(presetGroup);

    // Context section
    QGroupBox* contextGroup = new QGroupBox("Add Context (optional)", this);
    QVBoxLayout* contextLayout = new QVBoxLayout(contextGroup);

    m_contextEdit->setPlaceholderText("Enter additional context to include at the top of the prompt...");
    m_contextEdit->setMaximumHeight(120);

    contextLayout->addWidget(m_contextEdit);
    mainLayout->addWidget(contextGroup);

    // Copy button
    mainLayout->addWidget(m_copyButton);

    mainLayout->addStretch();

    // Connect signals
    connect(m_presetComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this]() {
        emit presetChanged(m_presetComboBox->currentData().toInt());
    });

    connect(m_contextEdit, &QTextEdit::textChanged,
            this, [this]() {
        emit contextChanged(m_contextEdit->toPlainText());
    });

    connect(m_copyButton, &QPushButton::clicked,
            this, &OptionsPanel::copyRequested);
}

int OptionsPanel::currentPreset() const {
    return m_presetComboBox->currentData().toInt();
}

QString OptionsPanel::context() const {
    return m_contextEdit->toPlainText();
}
