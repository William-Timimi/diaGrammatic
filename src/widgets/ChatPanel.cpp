#include "ChatPanel.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QToolButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>
#include <QLineEdit>
#include <QPushButton>
#include <QEvent>

ChatPanel::ChatPanel(QWidget* parent)
    : QWidget(parent),
      m_titleLabel(nullptr),
      m_toggleButton(nullptr),
      m_contentArea(nullptr),
      m_contentLayout(nullptr),
      m_messageScroll(nullptr),
      m_messageContainer(nullptr),
      m_messageLayout(nullptr),
      m_inputEdit(nullptr),
      m_sendButton(nullptr),
      m_selectedIndex(-1),
      m_minimised(false) {

    QVBoxLayout* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    // Header bar: a thin strip with the panel title and the minimise/expand
    // toggle button at the right edge.
    QWidget* header = new QWidget(this);
    header->setObjectName("chatPanelHeader");
    header->setStyleSheet("#chatPanelHeader { background: #E8EDF2; "
                          "border-top: 1px solid #C5CDD6; }");
    QHBoxLayout* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(8, 4, 8, 4);

    m_titleLabel = new QLabel("AI Chat", header);
    QFont titleFont = m_titleLabel->font();
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    headerLayout->addWidget(m_titleLabel);
    headerLayout->addStretch();

    m_toggleButton = new QToolButton(header);
    m_toggleButton->setAutoRaise(true);
    // Expanded by default: arrow points down ("click to minimise").
    m_toggleButton->setArrowType(Qt::DownArrow);
    m_toggleButton->setToolTip(tr("Minimise chat"));
    headerLayout->addWidget(m_toggleButton);
    connect(m_toggleButton, &QToolButton::clicked, this, &ChatPanel::toggleMinimised);

    outer->addWidget(header);

    // Content area: holds the scrollable message list (and, in a later task, the
    // input box appended below it via contentLayout()).
    m_contentArea = new QWidget(this);
    m_contentLayout = new QVBoxLayout(m_contentArea);
    m_contentLayout->setContentsMargins(8, 6, 8, 6);
    m_contentLayout->setSpacing(4);
    outer->addWidget(m_contentArea, 1);

    // Scrollable message list: a container widget laid out top-to-bottom, with a
    // trailing stretch so the first few messages sit at the top and new entries
    // grow downward.
    m_messageScroll = new QScrollArea(m_contentArea);
    m_messageScroll->setWidgetResizable(true);
    m_messageScroll->setFrameShape(QFrame::NoFrame);
    m_messageScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_messageContainer = new QWidget(m_messageScroll);
    m_messageLayout = new QVBoxLayout(m_messageContainer);
    m_messageLayout->setContentsMargins(0, 0, 0, 0);
    m_messageLayout->setSpacing(6);
    m_messageLayout->addStretch();  // keeps entries top-aligned

    m_messageScroll->setWidget(m_messageContainer);
    m_contentLayout->addWidget(m_messageScroll, 1);

    // Message input box: a single-line field plus a Send button, below the list.
    QHBoxLayout* inputLayout = new QHBoxLayout();
    inputLayout->setContentsMargins(0, 0, 0, 0);
    inputLayout->setSpacing(4);

    m_inputEdit = new QLineEdit(m_contentArea);
    m_inputEdit->setPlaceholderText(tr("Type a message…"));
    inputLayout->addWidget(m_inputEdit, 1);

    m_sendButton = new QPushButton(tr("Send"), m_contentArea);
    inputLayout->addWidget(m_sendButton);

    m_contentLayout->addLayout(inputLayout);

    connect(m_inputEdit, &QLineEdit::returnPressed, this, &ChatPanel::sendCurrentMessage);
    connect(m_sendButton, &QPushButton::clicked, this, &ChatPanel::sendCurrentMessage);

    // Keep the expanded panel to a modest height so it doesn't crowd the canvas.
    setMinimumHeight(100);
    setMaximumHeight(180);
}

QString ChatPanel::inputText() const {
    return m_inputEdit ? m_inputEdit->text() : QString();
}

void ChatPanel::setInputText(const QString& text) {
    if (m_inputEdit)
        m_inputEdit->setText(text);
}

void ChatPanel::sendCurrentMessage() {
    if (!m_inputEdit)
        return;
    const QString text = m_inputEdit->text().trimmed();
    if (text.isEmpty())
        return;
    m_inputEdit->clear();
    emit messageSubmitted(text);
}

void ChatPanel::addChatMessage(const ChatMessage& message, const QString& snapshot) {
    QLabel* entry = new QLabel(m_messageContainer);
    entry->setTextFormat(Qt::RichText);
    entry->setWordWrap(true);
    entry->setTextInteractionFlags(Qt::TextSelectableByMouse);

    const QString time = message.formattedTime();
    QString heading = message.senderLabel().toHtmlEscaped();
    if (!time.isEmpty())
        heading += QStringLiteral(" · ") + time.toHtmlEscaped();

    entry->setText(QStringLiteral("<b>%1</b><br>%2")
                       .arg(heading, message.text.toHtmlEscaped()));

    QString plain = message.senderLabel();
    if (!time.isEmpty())
        plain += QStringLiteral(" · ") + time;
    plain += QStringLiteral("\n") + message.text;
    appendEntry(entry, plain, snapshot);
}

void ChatPanel::addActionLog(const ActionLogMessage& action, const QString& snapshot) {
    QLabel* entry = new QLabel(m_messageContainer);
    entry->setTextFormat(Qt::RichText);
    entry->setWordWrap(true);

    const QString time = action.formattedTime();
    QString line = action.description();
    QString display = line.toHtmlEscaped();
    if (!time.isEmpty())
        display += QStringLiteral(" · ") + time.toHtmlEscaped();

    // Action entries read as a lighter, italic activity line.
    entry->setText(QStringLiteral("<i><span style='color:#5A6470'>%1</span></i>")
                       .arg(display));

    QString plain = line;
    if (!time.isEmpty())
        plain += QStringLiteral(" · ") + time;
    appendEntry(entry, plain, snapshot);
}

void ChatPanel::appendEntry(QLabel* entry, const QString& plainText, const QString& snapshot) {
    // Tag the entry with its index and let a double-click on it request a revert
    // of the workspace to the snapshot captured after this entry.
    const int index = m_messageTexts.size();
    entry->setProperty("chatEntryIndex", index);
    entry->installEventFilter(this);
    entry->setCursor(Qt::PointingHandCursor);
    entry->setToolTip(tr("Double-click to revert the workspace to this point"));

    // Insert before the trailing stretch (the last layout item).
    m_messageLayout->insertWidget(m_messageLayout->count() - 1, entry);
    m_messageTexts.append(plainText);
    m_snapshots.append(snapshot);
    m_entries.append(entry);

    // Scroll to the newest entry once the layout has updated.
    QTimer::singleShot(0, this, [this]() {
        if (m_messageScroll && m_messageScroll->verticalScrollBar())
            m_messageScroll->verticalScrollBar()->setValue(
                m_messageScroll->verticalScrollBar()->maximum());
    });
}

void ChatPanel::clearMessages() {
    // Remove every entry widget, leaving the trailing stretch in place.
    while (m_messageLayout->count() > 1) {
        QLayoutItem* item = m_messageLayout->takeAt(0);
        if (item->widget())
            item->widget()->deleteLater();
        delete item;
    }
    m_messageTexts.clear();
    m_snapshots.clear();
    m_entries.clear();
    m_selectedIndex = -1;
}

int ChatPanel::messageCount() const {
    return m_messageTexts.size();
}

QString ChatPanel::messageTextAt(int index) const {
    if (index < 0 || index >= m_messageTexts.size())
        return QString();
    return m_messageTexts.at(index);
}

QString ChatPanel::snapshotAt(int index) const {
    if (index < 0 || index >= m_snapshots.size())
        return QString();
    return m_snapshots.at(index);
}

void ChatPanel::setSelectedIndex(int index) {
    // -1 clears the selection; any other out-of-range value is ignored.
    if (index != -1 && (index < 0 || index >= m_messageTexts.size()))
        return;
    if (index == m_selectedIndex)
        return;

    applyEntryHighlight(m_selectedIndex, false);
    m_selectedIndex = index;
    applyEntryHighlight(m_selectedIndex, true);

    emit selectionChanged(m_selectedIndex);
}

void ChatPanel::applyEntryHighlight(int index, bool selected) {
    if (index < 0 || index >= m_entries.size())
        return;
    QLabel* entry = m_entries.at(index);
    if (!entry)
        return;
    // A subtle blue wash marks the selected entry; clear it otherwise.
    entry->setStyleSheet(selected
                             ? QStringLiteral("background:#D6E4F0; border-radius:3px;")
                             : QString());
}

void ChatPanel::requestRevert(int index) {
    if (index < 0 || index >= m_messageTexts.size())
        return;
    emit revertRequested(index);
}

void ChatPanel::revertSelected() {
    // No-op when nothing is selected; otherwise revert to the selected entry.
    requestRevert(m_selectedIndex);
}

bool ChatPanel::eventFilter(QObject* watched, QEvent* event) {
    const QEvent::Type type = event->type();
    if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick) {
        if (QWidget* w = qobject_cast<QWidget*>(watched)) {
            const QVariant idx = w->property("chatEntryIndex");
            if (idx.isValid()) {
                // Single click selects the entry; double-click also requests a
                // revert (the press that begins the double-click already selected
                // it). Don't consume the single press so text selection still works.
                setSelectedIndex(idx.toInt());
                if (type == QEvent::MouseButtonDblClick) {
                    requestRevert(idx.toInt());
                    return true;  // consume the double-click
                }
            }
        }
    }
    return QWidget::eventFilter(watched, event);
}

void ChatPanel::setMinimised(bool minimised) {
    if (minimised == m_minimised)
        return;
    m_minimised = minimised;

    // Hide/show the content area and clamp the panel height so the layout
    // actually collapses to the header strip (and expands back).
    m_contentArea->setVisible(!minimised);
    if (minimised) {
        // Collapse to just the header bar's natural height.
        const int headerHeight = sizeHint().height();
        setMinimumHeight(0);
        setMaximumHeight(headerHeight);
        m_toggleButton->setArrowType(Qt::UpArrow);
        m_toggleButton->setToolTip(tr("Expand chat"));
    } else {
        setMinimumHeight(100);
        setMaximumHeight(180);
        m_toggleButton->setArrowType(Qt::DownArrow);
        m_toggleButton->setToolTip(tr("Minimise chat"));
    }

    emit minimisedChanged(minimised);
}
