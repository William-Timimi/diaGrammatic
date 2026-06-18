#include "ToolBar.h"
#include "SvgIconLoader.h"
#include <QHBoxLayout>
#include <QButtonGroup>
#include <QLabel>
#include <QSize>

ToolBar::ToolBar(QWidget* parent)
    : QWidget(parent)
    , m_selectionButton(new QToolButton(this))
    , m_navigationButton(new QToolButton(this))
    , m_linkButton(new QToolButton(this))
    , m_groupButton(new QToolButton(this))
{
    QHBoxLayout* layout = new QHBoxLayout(this);

    // Tool-mode icons are bundled SVGs (see resources.qrc); colour them with the
    // button-text palette role and show icon + text beside each other.
    const QColor iconColor = palette().color(QPalette::ButtonText);
    const int iconPx = 18;
    const qreal dpr = devicePixelRatioF();
    const QIcon selectIcon = SvgIconLoader::load(":/icons/select.svg", iconColor, iconPx, dpr);
    const QIcon panIcon = SvgIconLoader::load(":/icons/pan.svg", iconColor, iconPx, dpr);
    const QIcon linkIcon = SvgIconLoader::load(":/icons/link.svg", iconColor, iconPx, dpr);
    const QIcon groupIcon = SvgIconLoader::load(":/icons/components/group.svg", iconColor, iconPx, dpr);

    // Tool buttons
    m_selectionButton->setText("Select");
    m_selectionButton->setIcon(selectIcon);
    m_selectionButton->setIconSize(QSize(iconPx, iconPx));
    m_selectionButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_selectionButton->setCheckable(true);
    m_selectionButton->setChecked(true);
    m_selectionButton->setToolTip("Selection/Edit Tool (S)");

    m_navigationButton->setText("Pan");
    m_navigationButton->setIcon(panIcon);
    m_navigationButton->setIconSize(QSize(iconPx, iconPx));
    m_navigationButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_navigationButton->setCheckable(true);
    m_navigationButton->setToolTip("Navigation Tool (N)");

    m_linkButton->setText("Link");
    m_linkButton->setIcon(linkIcon);
    m_linkButton->setIconSize(QSize(iconPx, iconPx));
    m_linkButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_linkButton->setCheckable(true);
    m_linkButton->setToolTip("Link Tool (L)");

    m_groupButton->setText("Group");
    m_groupButton->setIcon(groupIcon);
    m_groupButton->setIconSize(QSize(iconPx, iconPx));
    m_groupButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_groupButton->setCheckable(true);
    m_groupButton->setToolTip("Group Tool (G) - drag a rectangle around items to group them");

    QButtonGroup* toolGroup = new QButtonGroup(this);
    toolGroup->addButton(m_selectionButton);
    toolGroup->addButton(m_navigationButton);
    toolGroup->addButton(m_linkButton);
    toolGroup->addButton(m_groupButton);

    layout->addWidget(new QLabel("Tools:", this));
    layout->addWidget(m_selectionButton);
    layout->addWidget(m_navigationButton);
    layout->addWidget(m_linkButton);
    layout->addWidget(m_groupButton);
    layout->addStretch();

    // Connect signals
    connect(m_selectionButton, &QToolButton::clicked, this, [this]() {
        emit toolChanged(ToolMode::Selection);
    });
    connect(m_navigationButton, &QToolButton::clicked, this, [this]() {
        emit toolChanged(ToolMode::Navigation);
    });
    connect(m_linkButton, &QToolButton::clicked, this, [this]() {
        emit toolChanged(ToolMode::Link);
    });
    connect(m_groupButton, &QToolButton::clicked, this, [this]() {
        emit toolChanged(ToolMode::Group);
    });
}

void ToolBar::setActiveTool(ToolMode mode) {
    // Checking a button in an exclusive QButtonGroup does not emit clicked(), so
    // this does not re-fire toolChanged().
    switch (mode) {
        case ToolMode::Selection:  m_selectionButton->setChecked(true);  break;
        case ToolMode::Navigation: m_navigationButton->setChecked(true); break;
        case ToolMode::Link:       m_linkButton->setChecked(true);       break;
        case ToolMode::Group:      m_groupButton->setChecked(true);      break;
    }
}

QToolButton* ToolBar::buttonFor(ToolMode mode) const {
    switch (mode) {
        case ToolMode::Selection:  return m_selectionButton;
        case ToolMode::Navigation: return m_navigationButton;
        case ToolMode::Link:       return m_linkButton;
        case ToolMode::Group:      return m_groupButton;
    }
    return nullptr;
}

void ToolBar::setCtrlSwapHint(ToolMode greenTool, ToolMode greyBlueTool) {
    // Green = the tool now temporarily active while Ctrl is held; grey-blue = the
    // original tool that will be restored on release. Stylesheet backgrounds win
    // over the platform checked appearance for the duration of the hold.
    if (QToolButton* green = buttonFor(greenTool)) {
        green->setStyleSheet(
            "QToolButton { background-color: #4CAF50; color: white;"
            " border: 1px solid #2E7D32; border-radius: 3px; }");
    }
    if (QToolButton* greyBlue = buttonFor(greyBlueTool)) {
        greyBlue->setStyleSheet(
            "QToolButton { background-color: #607D8B; color: white;"
            " border: 1px solid #455A64; border-radius: 3px; }");
    }
}

void ToolBar::clearCtrlSwapHint() {
    m_selectionButton->setStyleSheet(QString());
    m_navigationButton->setStyleSheet(QString());
    m_linkButton->setStyleSheet(QString());
    m_groupButton->setStyleSheet(QString());
}
