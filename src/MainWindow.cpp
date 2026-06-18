#include "MainWindow.h"
#include "DiagramCanvas.h"
#include "StyleGuideCanvas.h"
#include "TechStackCanvas.h"
#include "MiniMap.h"
#include "widgets/ComponentPalette.h"
#include "widgets/PropertyEditor.h"
#include "widgets/OptionsPanel.h"
#include "widgets/SettingsDialog.h"
#include "Settings.h"
#include "widgets/ToolBar.h"
#include "widgets/ChatPanel.h"
#include "ai/AiClientFactory.h"
#include "ai/AiClient.h"
#include "ai/AiTypes.h"
#include "ai/StructuredAiResponseParser.h"
#include "ai/StructuredAiResponse.h"
#include "ai/StructuredAiPrompt.h"
#include "ai/AiOperationApplier.h"
#include "prompt/PromptWindow.h"
#include "serialization/DiagramSerializer.h"
#include "WorkspaceSnapshot.h"
#include "components/DiagramComponent.h"
#include "components/ClassComponent.h"
#include "components/InterfaceComponent.h"
#include "components/ActorComponent.h"
#include "components/UseCaseComponent.h"
#include "components/StateComponent.h"
#include "components/ActivityComponent.h"
#include "components/SequenceObjectComponent.h"
#include "components/ComponentComponent.h"
#include "components/GroupComponent.h"
#include "components/NoteComponent.h"
#include "components/ControlNodeComponent.h"
#include "components/PackageComponent.h"
#include "components/EnumerationComponent.h"
#include "components/TextStyleComponent.h"
#include "components/ColorSwatchComponent.h"
#include "components/TechLogoComponent.h"
#include "connections/Connection.h"
#include "TechManifest.h"

#include <QMenuBar>
#include <QAction>
#include <QDockWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QUuid>
#include <QClipboard>
#include <QApplication>
#include <QStackedWidget>
#include <QPushButton>
#include <QToolButton>
#include <QLabel>
#include <QDir>
#include <QFileInfo>

namespace {
// Human-readable tab title for a diagram type, used when a restored document has
// no saved file path to derive a title from. Mirrors the type names used by the
// New Diagram picker.
QString diagramTypeTitle(DiagramType type) {
    switch (type) {
        case DiagramType::ClassDiagram:     return "Class Diagram";
        case DiagramType::UseCaseDiagram:   return "Use Case Diagram";
        case DiagramType::SequenceDiagram:  return "Sequence Diagram";
        case DiagramType::ActivityDiagram:  return "Activity Diagram";
        case DiagramType::StateDiagram:     return "State Diagram";
        case DiagramType::ComponentDiagram: return "Component Diagram";
        case DiagramType::StyleGuide:       return "Style Guide";
        case DiagramType::TechStackDiagram: return "Tech Stack Diagram";
        case DiagramType::DeploymentDiagram: return "Deployment Diagram";
        default:                            return "Diagram";
    }
}
}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_centralStack(new QStackedWidget(this))
    , m_landingPage(nullptr)
    , m_editorPage(nullptr)
    , m_promptDesignButton(nullptr)
    , m_tabWidget(new QTabWidget(this))
    , m_componentPalette(new ComponentPalette(this))
    , m_propertyEditor(new PropertyEditor(this))
    , m_optionsPanel(new OptionsPanel(this))
    , m_toolBar(new ToolBar(this))
    , m_chatPanel(nullptr)
    , m_zoomLabel(nullptr)
    , m_promptWindow(new PromptWindow(this))
    , m_leftDock(nullptr)
    , m_rightDock(nullptr)
    , m_designsDir(designsDirectory())
    , m_editorInitialized(false)
    , m_undoAction(nullptr)
    , m_redoAction(nullptr)
    , m_promptTabIndex(-1)
{
    setWindowTitle("UML Prompt Generator");
    resize(1400, 900);

    setCentralWidget(m_centralStack);

    setupLandingPage();
    setupEditorPage();

    createMenus();
    createDockWidgets();
    setupConnections();

    // Connect OptionsPanel signals to PromptWindow
    connect(m_optionsPanel, &OptionsPanel::presetChanged, m_promptWindow, [this](int preset) {
        m_promptWindow->setPreset(static_cast<PromptPreset>(preset));
    });
    connect(m_optionsPanel, &OptionsPanel::contextChanged, m_promptWindow, &PromptWindow::setContext);
    connect(m_optionsPanel, &OptionsPanel::copyRequested, [this]() {
        QClipboard* clipboard = QApplication::clipboard();
        clipboard->setText(m_promptWindow->promptText());
    });

    // Apply the persisted prompt-generation mode (Section 9) so the Prompt
    // Generator tab honors the natural_language / raw_uml setting from startup.
    m_promptWindow->setPromptMode(Settings::loadOrCreateDefaults().prompt.mode);

    // Startup: if a "designs" folder exists, open editor mode and load it;
    // otherwise show the landing page.
    if (QDir(m_designsDir).exists()) {
        enterEditorMode();
        int loaded = loadDesignsFolder();
        if (loaded == 0) {
            // Empty designs folder: give the user a canvas to start from.
            addDiagramTab(createDiagramCanvas(DiagramType::ClassDiagram), "Class Diagram");
        }
    } else {
        m_centralStack->setCurrentWidget(m_landingPage);
        // Docks are only meaningful in editor mode.
        m_leftDock->hide();
        m_rightDock->hide();
    }
}

QString MainWindow::designsDirectory() {
    return QDir(QDir::currentPath()).filePath("designs");
}

void MainWindow::setupLandingPage() {
    m_landingPage = new QWidget(m_centralStack);
    QHBoxLayout* layout = new QHBoxLayout(m_landingPage);
    layout->setContentsMargins(80, 80, 80, 80);
    layout->setSpacing(40);

    // LEFT: start a design by prompting a model (disabled for now).
    m_promptDesignButton = new QPushButton("Start a design by\nprompting a model", m_landingPage);
    m_promptDesignButton->setMinimumSize(240, 160);
    m_promptDesignButton->setEnabled(false);
    m_promptDesignButton->setToolTip("Coming soon");

    // RIGHT: create a new design diagram.
    QPushButton* newDesignButton = new QPushButton("Create a new\ndesign diagram", m_landingPage);
    newDesignButton->setMinimumSize(240, 160);
    connect(newDesignButton, &QPushButton::clicked, this, &MainWindow::createNewDesign);

    layout->addStretch();
    layout->addWidget(m_promptDesignButton);
    layout->addWidget(newDesignButton);
    layout->addStretch();

    m_centralStack->addWidget(m_landingPage);
}

void MainWindow::setupEditorPage() {
    if (m_editorInitialized) {
        return;
    }

    m_editorPage = new QWidget(m_centralStack);
    QVBoxLayout* layout = new QVBoxLayout(m_editorPage);
    layout->setContentsMargins(0, 0, 0, 0);
    // Tabs on top, tool selection below them, and the AI chat panel pinned to
    // the very BOTTOM of the workspace.
    m_chatPanel = new ChatPanel(m_editorPage);
    layout->addWidget(m_tabWidget);
    layout->addWidget(m_toolBar);
    layout->addWidget(m_chatPanel);
    m_centralStack->addWidget(m_editorPage);

    m_tabWidget->setTabsClosable(true);

    // Zoom controls live in the tab widget's top-right corner.
    QWidget* zoomBar = new QWidget(m_tabWidget);
    QHBoxLayout* zoomLayout = new QHBoxLayout(zoomBar);
    zoomLayout->setContentsMargins(4, 2, 6, 2);
    zoomLayout->setSpacing(2);

    QToolButton* zoomOutButton = new QToolButton(zoomBar);
    zoomOutButton->setText("-");
    zoomOutButton->setToolTip("Zoom Out (Ctrl+-)");

    m_zoomLabel = new QLabel("100%", zoomBar);
    m_zoomLabel->setAlignment(Qt::AlignCenter);
    m_zoomLabel->setMinimumWidth(44);

    QToolButton* zoomInButton = new QToolButton(zoomBar);
    zoomInButton->setText("+");
    zoomInButton->setToolTip("Zoom In (Ctrl++)");

    QToolButton* zoomResetButton = new QToolButton(zoomBar);
    zoomResetButton->setText("Reset");
    zoomResetButton->setToolTip("Reset Zoom (Ctrl+0)");

    zoomLayout->addWidget(zoomOutButton);
    zoomLayout->addWidget(m_zoomLabel);
    zoomLayout->addWidget(zoomInButton);
    zoomLayout->addWidget(zoomResetButton);

    connect(zoomInButton, &QToolButton::clicked, this, &MainWindow::zoomIn);
    connect(zoomOutButton, &QToolButton::clicked, this, &MainWindow::zoomOut);
    connect(zoomResetButton, &QToolButton::clicked, this, &MainWindow::zoomReset);

    m_tabWidget->setCornerWidget(zoomBar, Qt::TopRightCorner);

    // Add prompt window as permanent rightmost tab (cannot be closed).
    m_promptTabIndex = m_tabWidget->addTab(m_promptWindow, "Prompt Generator");
    m_tabWidget->tabBar()->setTabButton(m_promptTabIndex, QTabBar::RightSide, nullptr);

    m_editorInitialized = true;
}

void MainWindow::setZoomDisplay(qreal level) {
    if (m_zoomLabel) {
        m_zoomLabel->setText(QString("%1%").arg(qRound(level * 100)));
    }
}

void MainWindow::enterEditorMode() {
    m_centralStack->setCurrentWidget(m_editorPage);
    if (m_leftDock) m_leftDock->show();
    if (m_rightDock) m_rightDock->show();
}

void MainWindow::createMenus() {
    // File menu
    m_fileMenu = menuBar()->addMenu("&File");

    QAction* newAction = m_fileMenu->addAction("&New Diagram...");
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::newDiagram);

    QAction* openAction = m_fileMenu->addAction("&Open...");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openDiagram);

    QAction* saveAction = m_fileMenu->addAction("&Save");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveDiagram);

    QAction* saveAsAction = m_fileMenu->addAction("Save &As...");
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveAsDiagram);

    m_fileMenu->addSeparator();

    QAction* closeAction = m_fileMenu->addAction("&Close Diagram");
    closeAction->setShortcut(QKeySequence::Close);
    connect(closeAction, &QAction::triggered, this, &MainWindow::closeDiagram);

    m_fileMenu->addSeparator();

    QAction* exitAction = m_fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);

    // Edit menu
    m_editMenu = menuBar()->addMenu("&Edit");

    m_undoAction = m_editMenu->addAction("&Undo");
    m_undoAction->setShortcut(QKeySequence::Undo);          // Ctrl+Z
    m_undoAction->setEnabled(false);
    connect(m_undoAction, &QAction::triggered, this, &MainWindow::undo);

    m_redoAction = m_editMenu->addAction("&Redo");
    // Ctrl+Y plus Ctrl+Shift+Z so both common conventions work.
    m_redoAction->setShortcuts({QKeySequence::Redo, QKeySequence("Ctrl+Shift+Z")});
    m_redoAction->setEnabled(false);
    connect(m_redoAction, &QAction::triggered, this, &MainWindow::redo);

    m_editMenu->addSeparator();

    QAction* deleteAction = m_editMenu->addAction("&Delete");
    deleteAction->setShortcut(QKeySequence::Delete);
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deleteSelected);

    // View menu
    m_viewMenu = menuBar()->addMenu("&View");

    QAction* zoomInAction = m_viewMenu->addAction("Zoom &In");
    zoomInAction->setShortcut(QKeySequence::ZoomIn);
    connect(zoomInAction, &QAction::triggered, this, &MainWindow::zoomIn);

    QAction* zoomOutAction = m_viewMenu->addAction("Zoom &Out");
    zoomOutAction->setShortcut(QKeySequence::ZoomOut);
    connect(zoomOutAction, &QAction::triggered, this, &MainWindow::zoomOut);

    QAction* zoomResetAction = m_viewMenu->addAction("&Reset Zoom");
    zoomResetAction->setShortcut(QKeySequence("Ctrl+0"));
    connect(zoomResetAction, &QAction::triggered, this, &MainWindow::zoomReset);

    m_viewMenu->addSeparator();

    QAction* promptAction = m_viewMenu->addAction("Show &Prompt Generator");
    connect(promptAction, &QAction::triggered, this, &MainWindow::showPromptWindow);

    m_viewMenu->addSeparator();

    QAction* settingsAction = m_viewMenu->addAction("&Settings...");
    settingsAction->setShortcut(QKeySequence::Preferences);
    connect(settingsAction, &QAction::triggered, this, &MainWindow::showSettingsDialog);

    // Diagram menu
    m_diagramMenu = menuBar()->addMenu("&Diagram");
    m_diagramMenu->addAction("New Class Diagram", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::ClassDiagram), "Class Diagram");
    });
    m_diagramMenu->addAction("New Use Case Diagram", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::UseCaseDiagram), "Use Case Diagram");
    });
    m_diagramMenu->addAction("New Sequence Diagram", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::SequenceDiagram), "Sequence Diagram");
    });
    m_diagramMenu->addAction("New Activity Diagram", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::ActivityDiagram), "Activity Diagram");
    });
    m_diagramMenu->addAction("New State Diagram", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::StateDiagram), "State Diagram");
    });
    m_diagramMenu->addAction("New Component Diagram", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::ComponentDiagram), "Component Diagram");
    });
    m_diagramMenu->addSeparator();
    m_diagramMenu->addAction("New Style Guide", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::StyleGuide), "Style Guide");
    });
    m_diagramMenu->addAction("New Tech Stack Diagram", [this]() {
        enterEditorMode();
        addDiagramTab(createDiagramCanvas(DiagramType::TechStackDiagram), "Tech Stack Diagram");
    });
}

void MainWindow::createDockWidgets() {
    // Left dock for component palette
    m_leftDock = new QDockWidget("Components", this);
    m_leftDock->setWidget(m_componentPalette);
    m_leftDock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    addDockWidget(Qt::LeftDockWidgetArea, m_leftDock);

    // Right dock - will switch between property editor and options panel
    m_rightDock = new QDockWidget("Properties", this);
    m_rightDock->setWidget(m_propertyEditor);
    m_rightDock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    addDockWidget(Qt::RightDockWidgetArea, m_rightDock);
}

void MainWindow::setupConnections() {
    connect(m_tabWidget, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);
    connect(m_tabWidget, &QTabWidget::tabCloseRequested, this, [this](int index) {
        if (index != m_tabWidget->indexOf(m_promptWindow)) {
            QWidget* w = m_tabWidget->widget(index);
            m_tabWidget->removeTab(index);
            m_promptTabIndex = m_tabWidget->indexOf(m_promptWindow);
            if (w) {
                w->deleteLater();
            }
        }
    });

    connect(m_componentPalette, &ComponentPalette::componentRequested, this, &MainWindow::onComponentRequested);
    connect(m_componentPalette, &ComponentPalette::connectionRequested, this, &MainWindow::onConnectionRequested);
    connect(m_componentPalette, &ComponentPalette::technologyToggled, this, &MainWindow::onTechnologyToggled);
    connect(m_componentPalette, &ComponentPalette::titleChanged, this, [this](const QString& title) {
        if (m_leftDock) {
            m_leftDock->setWindowTitle(title);
        }
    });

    connect(m_toolBar, &ToolBar::toolChanged, this, &MainWindow::onToolChanged);

    if (m_chatPanel) {
        connect(m_chatPanel, &ChatPanel::messageSubmitted, this, &MainWindow::onChatMessageSubmitted);
        connect(m_chatPanel, &ChatPanel::revertRequested, this, &MainWindow::onChatRevertRequested);
    }
}

DiagramComponent* MainWindow::createComponentForType(ComponentType type) {
    DiagramComponent* comp = nullptr;

    switch (type) {
        case ComponentType::Class:
            comp = new ClassComponent();
            comp->setName("NewClass");
            break;
        case ComponentType::Interface:
            comp = new InterfaceComponent();
            comp->setName("INewInterface");
            break;
        case ComponentType::Actor:
            comp = new ActorComponent();
            comp->setName("Actor");
            break;
        case ComponentType::UseCase:
            comp = new UseCaseComponent();
            comp->setName("Use Case");
            break;
        case ComponentType::State:
            comp = new StateComponent();
            comp->setName("State");
            break;
        case ComponentType::Activity:
            comp = new ActivityComponent();
            comp->setName("Activity");
            break;
        case ComponentType::SequenceObject:
            comp = new SequenceObjectComponent();
            comp->setName("Object");
            break;
        case ComponentType::Component:
            comp = new ComponentComponent();
            comp->setName("Component");
            break;
        case ComponentType::Group:
            comp = new GroupComponent();
            comp->setName("Group");
            break;
        case ComponentType::Note:
            comp = new NoteComponent();
            break;
        case ComponentType::Package:
            comp = new PackageComponent();
            break;
        case ComponentType::Enumeration:
            comp = new EnumerationComponent();
            break;
        case ComponentType::TextStyle:
            comp = new TextStyleComponent();
            break;
        case ComponentType::ColorSwatch:
            comp = new ColorSwatchComponent();
            break;
        case ComponentType::TechLogo:
            // Tech-stack logos are created from the technology manifest via
            // onTechnologyToggled(), not from a palette component button.
            comp = new TechLogoComponent();
            break;
        case ComponentType::InitialNode:
        case ComponentType::FinalNode:
        case ComponentType::DecisionNode:
        case ComponentType::ForkJoinNode:
            comp = new ControlNodeComponent(type);
            if (type == ComponentType::DecisionNode) {
                comp->setName("");
            }
            break;
    }

    if (comp) {
        comp->setId(QUuid::createUuid().toString());
    }
    return comp;
}

DiagramCanvas* MainWindow::createDiagramCanvas(DiagramType type) {
    // The Style Guide board uses a specialized column-layout canvas; the Tech
    // Stack board uses its own free-form (connection-less) canvas; all UML
    // diagram types use the plain free-form canvas.
    DiagramCanvas* canvas = nullptr;
    if (type == DiagramType::StyleGuide) {
        canvas = new StyleGuideCanvas(this);
    } else if (type == DiagramType::TechStackDiagram) {
        canvas = new TechStackCanvas(this);
    } else {
        canvas = new DiagramCanvas(type, this);
    }

    connect(canvas, &DiagramCanvas::selectionChanged, this, &MainWindow::onCanvasSelectionChanged);
    connect(canvas, &DiagramCanvas::zoomChanged, this, &MainWindow::onZoomChanged);
    connect(canvas, &DiagramCanvas::componentDropped, this, &MainWindow::onComponentDropped);
    // The canvas switches itself back to Selection after the Group tool finishes;
    // mirror that in the toolbar and palette (it does NOT re-set the canvas tool).
    connect(canvas, &DiagramCanvas::toolModeChanged, this, [this](ToolMode mode) {
        m_toolBar->setActiveTool(mode);
        m_componentPalette->setToolMode(mode);
    });
    // Keep the Undo/Redo actions in sync with this canvas's history (only acts
    // when it is the active tab; updateHistoryActions() reads currentCanvas()).
    connect(canvas, &DiagramCanvas::historyChanged, this, &MainWindow::updateHistoryActions);
    // Ctrl-hold temporarily swaps Select<->Pan: tint the toolbar (green = now
    // active, grey-blue = original) for the duration of the hold.
    connect(canvas, &DiagramCanvas::temporaryToolActivated, this,
            [this](ToolMode temporaryTool, ToolMode baseTool) {
        m_toolBar->setCtrlSwapHint(temporaryTool, baseTool);
    });
    connect(canvas, &DiagramCanvas::temporaryToolDeactivated, this,
            [this](ToolMode) {
        m_toolBar->clearCtrlSwapHint();
    });

    return canvas;
}

DiagramCanvas* MainWindow::currentCanvas() {
    int index = m_tabWidget->currentIndex();
    if (index >= 0 && index != m_promptTabIndex) {
        return qobject_cast<DiagramCanvas*>(m_tabWidget->widget(index));
    }
    return nullptr;
}

int MainWindow::addDiagramTab(DiagramCanvas* canvas, const QString& title) {
    // Insert just left of the permanent prompt tab.
    int promptIndex = m_tabWidget->indexOf(m_promptWindow);
    int insertAt = (promptIndex >= 0) ? promptIndex : m_tabWidget->count();
    int index = m_tabWidget->insertTab(insertAt, canvas, title);

    // Keep the cached prompt-tab index in sync.
    m_promptTabIndex = m_tabWidget->indexOf(m_promptWindow);

    // Repaint the tab's close glyph whenever the canvas dirties/cleans.
    connect(canvas, &DiagramCanvas::modifiedChanged, this, [this, canvas](bool) {
        updateTabIndicator(canvas);
    });
    updateTabIndicator(canvas);   // creates the indicator button

    m_tabWidget->setCurrentIndex(index);
    return index;
}

void MainWindow::updateTabIndicator(DiagramCanvas* canvas) {
    int index = m_tabWidget->indexOf(canvas);
    if (index < 0) {
        return;
    }

    QTabBar* bar = m_tabWidget->tabBar();
    QToolButton* btn = qobject_cast<QToolButton*>(bar->tabButton(index, QTabBar::RightSide));
    if (!btn) {
        // Create the per-tab close/indicator button once.
        btn = new QToolButton();
        btn->setAutoRaise(true);
        btn->setFocusPolicy(Qt::NoFocus);
        btn->setFixedSize(16, 16);
        connect(btn, &QToolButton::clicked, this, [this, canvas]() {
            int idx = m_tabWidget->indexOf(canvas);
            if (idx < 0) {
                return;
            }
            m_tabWidget->removeTab(idx);
            m_promptTabIndex = m_tabWidget->indexOf(m_promptWindow);
            canvas->deleteLater();
        });
        bar->setTabButton(index, QTabBar::RightSide, btn);
    }

    // Circle = unsaved changes, cross = saved/clean.
    if (canvas->isModified()) {
        btn->setText("●");          // ● filled circle
        btn->setToolTip("Unsaved changes - click to close");
    } else {
        btn->setText("✕");          // ✕ cross
        btn->setToolTip("Close");
    }
}

int MainWindow::loadDesignsFolder() {
    QDir dir(m_designsDir);
    if (!dir.exists()) {
        return 0;
    }

    int loaded = 0;
    const QStringList files = dir.entryList(QStringList() << "*.uml", QDir::Files, QDir::Name);
    for (const QString& fileName : files) {
        const QString filePath = dir.filePath(fileName);
        DiagramCanvas* canvas = createDiagramCanvas(DiagramSerializer::diagramTypeOf(filePath));
        if (DiagramSerializer::load(canvas, filePath)) {
            canvas->setFilePath(filePath);
            canvas->resetHistory();   // baseline = loaded diagram, not empty
            addDiagramTab(canvas, QFileInfo(filePath).fileName());
            ++loaded;
        } else {
            delete canvas;
        }
    }
    return loaded;
}

void MainWindow::createNewDesign() {
    // Ensure the designs folder exists (created within the current directory).
    QDir().mkpath(m_designsDir);

    enterEditorMode();
    addDiagramTab(createDiagramCanvas(DiagramType::ClassDiagram), "Class Diagram");
}

void MainWindow::newDiagram() {
    QStringList types;
    types << "Class Diagram" << "Use Case Diagram" << "Sequence Diagram"
          << "Activity Diagram" << "State Diagram" << "Component Diagram"
          << "Style Guide" << "Tech Stack Diagram";

    bool ok;
    QString type = QInputDialog::getItem(this, "New Diagram", "Select diagram type:",
                                          types, 0, false, &ok);
    if (!ok) {
        return;
    }

    DiagramType diagramType = DiagramType::ClassDiagram;
    if (type == "Use Case Diagram") diagramType = DiagramType::UseCaseDiagram;
    else if (type == "Sequence Diagram") diagramType = DiagramType::SequenceDiagram;
    else if (type == "Activity Diagram") diagramType = DiagramType::ActivityDiagram;
    else if (type == "State Diagram") diagramType = DiagramType::StateDiagram;
    else if (type == "Component Diagram") diagramType = DiagramType::ComponentDiagram;
    else if (type == "Style Guide") diagramType = DiagramType::StyleGuide;
    else if (type == "Tech Stack Diagram") diagramType = DiagramType::TechStackDiagram;

    enterEditorMode();
    addDiagramTab(createDiagramCanvas(diagramType), type);

    // Surface the creation in the chat timeline. A tech stack board gets its own
    // action kind; every other diagram type logs as a generic created document.
    if (diagramType == DiagramType::TechStackDiagram) {
        logAction(ActionLogMessage::createdTechStackDiagram(type));
    } else {
        logAction(ActionLogMessage::createdDocument(type));
    }
}

void MainWindow::openDiagram() {
    QString filePath = QFileDialog::getOpenFileName(this, "Open Diagram", m_designsDir,
                                                     "UML & Style Guide (*.uml *.umlstyle);;"
                                                     "UML Diagram (*.uml);;"
                                                     "Style Guide (*.umlstyle);;All Files (*)");
    if (filePath.isEmpty()) {
        return;
    }

    // Determine the diagram type from the file so the canvas is built correctly.
    DiagramCanvas* canvas = createDiagramCanvas(DiagramSerializer::diagramTypeOf(filePath));

    if (DiagramSerializer::load(canvas, filePath)) {
        canvas->setFilePath(filePath);
        canvas->resetHistory();   // baseline = loaded diagram, not empty
        enterEditorMode();
        addDiagramTab(canvas, QFileInfo(filePath).fileName());
    } else {
        QMessageBox::warning(this, "Error", "Failed to load diagram from file.");
        delete canvas;
    }
}

void MainWindow::saveDiagram() {
    DiagramCanvas* canvas = currentCanvas();
    if (!canvas) {
        return;
    }

    QString filePath = canvas->filePath();
    if (filePath.isEmpty()) {
        saveAsDiagram();
        return;
    }

    // If the existing path is no longer usable (its folder was deleted or is
    // inaccessible), don't dead-end on an error: fall back to Save As so the
    // user can pick a new location.
    if (!QFileInfo(filePath).absoluteDir().exists()) {
        saveAsDiagram();
        return;
    }

    if (DiagramSerializer::save(canvas, filePath)) {
        canvas->markHistorySaved();
        logAction(ActionLogMessage::savedDocument(QFileInfo(filePath).fileName()));
        QMessageBox::information(this, "Success", "Diagram saved successfully.");
    } else {
        QMessageBox::warning(this, "Error", "Failed to save diagram.");
    }
}

void MainWindow::saveAsDiagram() {
    DiagramCanvas* canvas = currentCanvas();
    if (!canvas) {
        return;
    }

    // Save As always opens the dialog (even for already-saved documents). If the
    // canvas already has a path, pre-fill the dialog with it so the user keeps
    // their current location/name by default. Otherwise default to the designs
    // folder (created if needed) with a meaningful, de-duplicated filename based
    // on the document's diagram type so the default never overwrites a file.
    QString suggested;
    if (!canvas->filePath().isEmpty()) {
        suggested = canvas->filePath();
    } else {
        QDir().mkpath(m_designsDir);
        QString defaultName = DiagramSerializer::nextAvailableFileName(
            m_designsDir, DiagramSerializer::defaultFileName(canvas->diagramType()));
        suggested = QDir(m_designsDir).filePath(defaultName);
    }
    // Style guide documents are not UML documents, so they save with the
    // distinct .umlstyle extension/filter; everything else uses .uml.
    const QString saveFilter = (canvas->diagramType() == DiagramType::StyleGuide)
        ? "Style Guide (*.umlstyle);;All Files (*)"
        : "UML Diagram (*.uml);;All Files (*)";
    QString filePath = QFileDialog::getSaveFileName(this, "Save Diagram", suggested,
                                                     saveFilter);
    if (filePath.isEmpty()) {
        return;
    }

    canvas->setFilePath(filePath);

    if (DiagramSerializer::save(canvas, filePath)) {
        canvas->markHistorySaved();
        QFileInfo fileInfo(filePath);
        m_tabWidget->setTabText(m_tabWidget->currentIndex(), fileInfo.fileName());
        logAction(ActionLogMessage::savedDocument(fileInfo.fileName()));
        QMessageBox::information(this, "Success", "Diagram saved successfully.");
    } else {
        QMessageBox::warning(this, "Error", "Failed to save diagram.");
    }
}

void MainWindow::closeDiagram() {
    int index = m_tabWidget->currentIndex();
    if (index >= 0 && index != m_tabWidget->indexOf(m_promptWindow)) {
        QWidget* w = m_tabWidget->widget(index);
        m_tabWidget->removeTab(index);
        m_promptTabIndex = m_tabWidget->indexOf(m_promptWindow);
        if (w) {
            w->deleteLater();
        }
    }
}

void MainWindow::deleteSelected() {
    DiagramCanvas* canvas = currentCanvas();
    if (!canvas) {
        return;
    }

    // Get selected items
    QList<QGraphicsItem*> selected = canvas->diagramScene()->selectedItems();

    // Separate components and connections
    QList<DiagramComponent*> componentsToDelete;
    QList<Connection*> connectionsToDelete;

    for (QGraphicsItem* item : selected) {
        DiagramComponent* comp = dynamic_cast<DiagramComponent*>(item);
        if (comp) {
            componentsToDelete.append(comp);
        } else {
            Connection* conn = dynamic_cast<Connection*>(item);
            if (conn) {
                connectionsToDelete.append(conn);
            }
        }
    }

    // Delete connections first
    for (Connection* conn : connectionsToDelete) {
        canvas->removeConnection(conn);
    }

    // Delete components (this will also delete their connections)
    for (DiagramComponent* comp : componentsToDelete) {
        canvas->removeComponent(comp);
    }

    // One undo step covering the whole deletion (no-op if nothing was selected).
    if (!componentsToDelete.isEmpty() || !connectionsToDelete.isEmpty()) {
        canvas->commitUndoState();
    }
}

void MainWindow::undo() {
    if (DiagramCanvas* canvas = currentCanvas()) {
        canvas->undo();
    }
}

void MainWindow::redo() {
    if (DiagramCanvas* canvas = currentCanvas()) {
        canvas->redo();
    }
}

void MainWindow::updateHistoryActions() {
    DiagramCanvas* canvas = currentCanvas();
    m_undoAction->setEnabled(canvas && canvas->canUndo());
    m_redoAction->setEnabled(canvas && canvas->canRedo());
}

void MainWindow::showPromptWindow() {
    enterEditorMode();
    m_tabWidget->setCurrentWidget(m_promptWindow);
}

void MainWindow::showSettingsDialog() {
    // Load (creating a defaults file if none exists) so the dialog always opens
    // on a concrete, persisted model. A corrupt file self-heals to defaults.
    Settings current = Settings::loadOrCreateDefaults();
    SettingsDialog dialog(current, this);
    dialog.exec();  // the dialog persists on OK; nothing to do here on cancel

    // Re-apply the (possibly changed) prompt-generation mode so the Prompt
    // Generator tab reflects a natural_language / raw_uml change without a restart.
    m_promptWindow->setPromptMode(Settings::loadOrCreateDefaults().prompt.mode);
}

QString MainWindow::captureWorkspaceSnapshot() {
    WorkspaceSnapshot snapshot = captureWorkspaceState();
    if (snapshot.isEmpty())
        return QString();
    return QString::fromUtf8(snapshot.toJson());
}

WorkspaceSnapshot MainWindow::captureWorkspaceState() {
    // Walk every tab in order; the qobject_cast filters out the permanent
    // Prompt Generator tab (a PromptWindow, not a DiagramCanvas) so only real
    // documents are captured. The active document index is the position of the
    // currently-selected canvas within that filtered list, or -1 when a
    // non-diagram tab is active.
    QList<DiagramCanvas*> documents;
    DiagramCanvas* active = currentCanvas();
    int activeIndex = -1;
    for (int i = 0; i < m_tabWidget->count(); ++i) {
        DiagramCanvas* canvas = qobject_cast<DiagramCanvas*>(m_tabWidget->widget(i));
        if (!canvas)
            continue;
        if (canvas == active)
            activeIndex = documents.size();
        documents.append(canvas);
    }
    return captureWorkspaceState(documents, activeIndex);
}

WorkspaceSnapshot MainWindow::captureWorkspaceState(const QList<DiagramCanvas*>& documents,
                                                    int activeIndex) {
    WorkspaceSnapshot snapshot;
    for (DiagramCanvas* canvas : documents) {
        if (!canvas)
            continue;
        DocumentSnapshot doc;
        doc.filePath = canvas->filePath();
        doc.diagramType = static_cast<int>(canvas->diagramType());
        doc.modified = canvas->isModified();
        doc.content = DiagramSerializer::serialize(canvas);
        snapshot.documents.append(doc);
    }
    snapshot.activeDocumentIndex =
        (activeIndex >= 0 && activeIndex < snapshot.documents.size()) ? activeIndex : -1;
    return snapshot;
}

void MainWindow::restoreWorkspaceState(const WorkspaceSnapshot& snapshot) {
    // Rebuild the whole multi-document workspace from `snapshot` (PRD Section 8
    // "Restore canvas/document state from a snapshot"). Remove every existing
    // document tab (the permanent Prompt Generator tab is left untouched — it is
    // not a DiagramCanvas), then recreate one tab per snapshot document, in order,
    // reusing the same canvas construction + deserialization as open/new so a
    // restored document behaves exactly like a freshly opened one.
    QList<DiagramCanvas*> stale;
    for (int i = 0; i < m_tabWidget->count(); ++i) {
        if (DiagramCanvas* canvas = qobject_cast<DiagramCanvas*>(m_tabWidget->widget(i)))
            stale.append(canvas);
    }
    for (DiagramCanvas* canvas : stale) {
        int idx = m_tabWidget->indexOf(canvas);
        if (idx >= 0)
            m_tabWidget->removeTab(idx);
        canvas->deleteLater();
    }
    m_promptTabIndex = m_tabWidget->indexOf(m_promptWindow);

    // Recreate each document tab. addDiagramTab selects each tab as it is added,
    // so the active document is selected explicitly afterwards.
    int activeTabIndex = -1;
    for (int i = 0; i < snapshot.documents.size(); ++i) {
        const DocumentSnapshot& doc = snapshot.documents[i];
        DiagramType type = static_cast<DiagramType>(doc.diagramType);
        DiagramCanvas* canvas = createDiagramCanvas(type);
        if (!doc.content.isEmpty())
            DiagramSerializer::deserialize(canvas, doc.content);
        canvas->setFilePath(doc.filePath);
        // Baseline the undo history at the restored content, then re-apply the
        // captured unsaved-changes flag (resetHistory clears it).
        canvas->resetHistory();
        canvas->setModified(doc.modified);
        const QString title = doc.filePath.isEmpty()
            ? diagramTypeTitle(type)
            : QFileInfo(doc.filePath).fileName();
        int idx = addDiagramTab(canvas, title);
        if (i == snapshot.activeDocumentIndex)
            activeTabIndex = idx;
    }
    if (activeTabIndex >= 0)
        m_tabWidget->setCurrentIndex(activeTabIndex);

    // Re-sync the technology toolbar with the restored board. Rebuilding the tabs
    // fires onTabChanged (which rebuilds the palette using the PREVIOUS checkbox
    // state), so the ticks could be stale after a revert. If the now-active
    // document is a tech stack diagram, derive the selected set from the technology
    // logos actually present on the restored canvas and push it to the palette
    // (PRD Section 8 "Restore tech stack diagram selections from a snapshot").
    if (DiagramCanvas* active = currentCanvas()) {
        if (active->diagramType() == DiagramType::TechStackDiagram) {
            QSet<QString> techIds;
            for (DiagramComponent* comp : active->components()) {
                if (comp->componentType() == ComponentType::TechLogo) {
                    const QString id = static_cast<TechLogoComponent*>(comp)->techId();
                    if (!id.isEmpty())
                        techIds.insert(id);
                }
            }
            m_componentPalette->setSelectedTechnologies(techIds);
        }
    }
}

void MainWindow::logAction(const ActionLogMessage& action) {
    if (!m_chatPanel)
        return;
    // Store a snapshot of the workspace state after this action so it can be
    // reverted to from the chat timeline (PRD Section 6/8).
    m_chatPanel->addActionLog(action, captureWorkspaceSnapshot());
}

void MainWindow::onChatMessageSubmitted(const QString& text) {
    if (!m_chatPanel)
        return;

    // Echo the user's message into the timeline immediately, snapshotting the
    // workspace state after the message so it can be reverted to later.
    m_chatPanel->addChatMessage(ChatMessage::user(text), captureWorkspaceSnapshot());

    // Build the client for whatever provider is enabled in settings. The factory
    // always returns a non-null client; a disabled ("none") or misconfigured
    // provider yields one whose isEnabled() is false.
    Settings settings = Settings::loadOrCreateDefaults();
    AiClientPtr client = AiClientFactory::create(settings);

    if (!client || !client->isEnabled()) {
        m_chatPanel->addChatMessage(ChatMessage::system(
            "AI is not configured. Choose a provider and add its API token or "
            "base URL in Settings."), captureWorkspaceSnapshot());
        return;
    }

    // Single-turn request for now: the running conversation and workspace context
    // are added by later tasks. The structured-response system prompt (PRD
    // Section 7) is attached here so the provider is instructed to reply with the
    // {message, operations, warnings, summary} JSON the parser/applier below
    // expect. sendMessage() blocks on a local event loop but never throws.
    AiRequest request;
    request.systemPrompt = StructuredAiPrompt::systemPrompt();
    request.messages.append(AiRequest::userMessage(text));

    AiResponse response = client->sendMessage(request);
    if (response.hasError()) {
        // error.message is already UI-safe and token-free (see AiClient contract).
        m_chatPanel->addChatMessage(ChatMessage::system(
            QStringLiteral("AI error: ") + response.error.message),
            captureWorkspaceSnapshot());
        return;
    }

    // The provider replied successfully; the reply is expected to be the
    // STRUCTURED JSON the system prompt asks for (PRD Section 7). Parse and
    // validate it before doing anything with it. If the model returned malformed
    // or unsupported data, surface the parser's reason as a system message rather
    // than crashing or dumping raw JSON into the chat as if it were a reply.
    // (Applying operations is a separate, later Section 7 task.)
    StructuredAiResponse structured;
    QString parseError;
    if (!StructuredAiResponseParser::parse(response.rawText, &structured, &parseError)) {
        m_chatPanel->addChatMessage(ChatMessage::system(
            QStringLiteral("AI returned an invalid response: ") + parseError),
            captureWorkspaceSnapshot());
        return;
    }

    // Compute the user-facing text to display in chat (PRD Section 7) — never the
    // raw JSON or operation/patch content. Fall back to the `summary` (and then a
    // neutral placeholder) if the model produced no `message` text so the user
    // always sees a reply rather than a blank entry.
    QString display = structured.message.trimmed();
    if (display.isEmpty())
        display = structured.summary.trimmed();
    if (display.isEmpty())
        display = QStringLiteral("(The AI returned no message.)");

    // Apply any file/workspace operations the model proposed BEFORE snapshotting
    // the AI reply (PRD Section 8: "A snapshot is created after each AI response is
    // applied"). Applying first means the snapshot stored with the AI message — and
    // with every operation entry logged below it — reflects the workspace state
    // AFTER the response was applied, so reverting to any of those entries returns
    // to the post-apply state rather than the pre-apply one. The operations are
    // rooted at the designs folder (the app's workspace root) and path-safety is
    // enforced per-operation by AiOperationApplier.
    AiOperationApplier::ApplyReport report;
    if (structured.hasOperations())
        report = AiOperationApplier::apply(structured, designsDirectory());

    // Display ONLY the user-facing `message` field, carrying the post-apply
    // workspace snapshot.
    m_chatPanel->addChatMessage(ChatMessage::ai(display),
        captureWorkspaceSnapshot());

    // LOG each operation in the chat timeline below the AI message (PRD Section 7:
    // "Log applied operations in chat"). Each successfully-applied operation becomes
    // an "Applied AI diff" action entry (which captures its own post-apply snapshot
    // via logAction); each failure is surfaced as a system message so failures are
    // reported clearly rather than silently dropped.
    for (const AiOperationApplier::OperationOutcome& outcome : report.outcomes) {
        const QString target = outcome.path.isEmpty()
            ? outcome.type
            : outcome.type + QStringLiteral(" ") + outcome.path;
        if (outcome.applied) {
            logAction(ActionLogMessage::appliedAiDiff(target));
        } else {
            m_chatPanel->addChatMessage(ChatMessage::system(
                QStringLiteral("Operation failed (") + target +
                QStringLiteral("): ") + outcome.message),
                captureWorkspaceSnapshot());
        }
    }
}

void MainWindow::onChatRevertRequested(int index) {
    if (!m_chatPanel)
        return;

    // Restore the workspace snapshot captured immediately after the selected
    // timeline entry (empty when that entry had no snapshot). The stored string
    // is a full WorkspaceSnapshot JSON; restoreWorkspaceState rebuilds every
    // document tab from it, not just the active one.
    const QString snapshotJson = m_chatPanel->snapshotAt(index);
    if (snapshotJson.isEmpty())
        return;

    WorkspaceSnapshot snapshot = WorkspaceSnapshot::fromJson(snapshotJson.toUtf8());
    if (snapshot.isEmpty())
        return;

    // Reverting replaces the workspace contents, so make it a deliberate,
    // user-confirmed action rather than something an accidental double-click can
    // trigger silently (PRD Section 8 revert-from-selected-message UI).
    //
    // Warn about file-backed changes (PRD Section 8: "If file contents would be
    // changed by revert, the user is warned or the behavior is clearly
    // documented"). The snapshot only captures the in-memory diagram documents,
    // so reverting rebuilds those tabs but does NOT undo any on-disk file changes
    // that AI operations may have written (replace_file/create_file/delete_file/
    // patch_file). Those files are left exactly as they are on disk, so the revert
    // cannot corrupt or roll back files behind the user's back.
    const QMessageBox::StandardButton choice = QMessageBox::question(
        this, tr("Revert workspace"),
        tr("Revert the workspace to the state immediately after this chat entry?\n\n"
           "Every open diagram will be replaced with the snapshot's documents.\n\n"
           "Note: this restores the open diagrams only. Any files that AI "
           "operations created, replaced, or deleted on disk are left unchanged "
           "and are not rolled back."),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (choice != QMessageBox::Yes)
        return;

    restoreWorkspaceState(snapshot);

    // Reverting logs a new action in the chat (PRD Section 6/8). logAction()
    // captures a fresh snapshot of the now-restored workspace for this entry.
    logAction(ActionLogMessage::revertedWorkspace());
}

void MainWindow::onTabChanged(int index) {
    QWidget* current = (index >= 0) ? m_tabWidget->widget(index) : nullptr;
    bool onPromptTab = (current == m_promptWindow);

    DiagramCanvas* canvas = onPromptTab ? nullptr
                                        : qobject_cast<DiagramCanvas*>(current);

    // Switch right dock widget based on active tab
    if (onPromptTab) {
        // On prompt generator tab - show options panel
        m_rightDock->setWidget(m_optionsPanel);
        m_rightDock->setWindowTitle("Options");
    } else {
        // On diagram tab - show property editor
        m_rightDock->setWidget(m_propertyEditor);
        m_rightDock->setWindowTitle("Properties");
    }

    if (canvas) {
        m_componentPalette->setDiagramType(canvas->diagramType());
        m_componentPalette->setToolMode(canvas->currentTool());
        setZoomDisplay(canvas->zoomLevel());
        m_promptWindow->setCanvas(canvas);
    } else {
        m_propertyEditor->setSelectedComponents({});
    }

    updateHistoryActions();
}

void MainWindow::onCanvasSelectionChanged(const DiagramComponentList& selected) {
    m_propertyEditor->setSelectedComponents(selected);
}

void MainWindow::onComponentRequested(ComponentType type) {
    DiagramCanvas* canvas = currentCanvas();
    if (!canvas) {
        // If on prompt tab, switch to the last diagram tab
        if (m_tabWidget->count() > 1) {
            int lastDiagramTab = m_tabWidget->count() - 2; // -1 for prompt tab, -1 for 0-based index
            if (lastDiagramTab >= 0) {
                m_tabWidget->setCurrentIndex(lastDiagramTab);
                canvas = currentCanvas();
            }
        }

        if (!canvas) {
            QMessageBox::information(this, "No Diagram",
                "Please create or select a diagram first.\nFile → New Diagram");
            return;
        }
    }

    DiagramComponent* comp = createComponentForType(type);
    if (comp) {
        // Position in center of current view
        QPointF centerPoint = canvas->mapToScene(canvas->viewport()->rect().center());
        comp->setPos(centerPoint);

        canvas->addComponent(comp);

        // Select the newly created component
        canvas->diagramScene()->clearSelection();
        comp->setSelected(true);

        canvas->commitUndoState();
        logAction(ActionLogMessage::addedElement(comp->name()));
    }
}

void MainWindow::onTechnologyToggled(const QString& id, bool selected) {
    DiagramCanvas* canvas = currentCanvas();
    if (!canvas || canvas->diagramType() != DiagramType::TechStackDiagram) {
        return;
    }

    // Locate any logo already on the board for this technology.
    TechLogoComponent* existing = nullptr;
    for (DiagramComponent* comp : canvas->components()) {
        if (comp->componentType() == ComponentType::TechLogo) {
            auto* logo = static_cast<TechLogoComponent*>(comp);
            if (logo->techId() == id) {
                existing = logo;
                break;
            }
        }
    }

    if (!selected) {
        // Deselecting removes the technology's logo from the canvas.
        if (existing) {
            const QString name = existing->name();
            canvas->removeComponent(existing);
            canvas->commitUndoState();
            logAction(ActionLogMessage::deselectedTechnology(name.isEmpty() ? id : name));
        }
        return;
    }

    // Selecting adds the logo (no-op if it is somehow already present).
    if (existing) {
        return;
    }

    // Resolve the technology's display name + logo path from the shipped
    // manifest (loaded once and cached).
    if (!m_techManifestLoaded) {
        m_techManifest = TechManifest::loadShipped();
        m_techManifestLoaded = true;
    }
    const TechEntry* entry = m_techManifest.entryById(id);

    auto* logo = new TechLogoComponent();
    logo->setId(QUuid::createUuid().toString());
    logo->setTechId(id);
    if (entry) {
        logo->setName(entry->name);
        logo->setLogoPath(entry->logo);
    } else {
        logo->setName(id);
    }

    // Lay logos out in a simple left-to-right, top-to-bottom grid so newly
    // ticked technologies do not stack on top of each other.
    int placed = 0;
    for (DiagramComponent* comp : canvas->components()) {
        if (comp->componentType() == ComponentType::TechLogo) {
            ++placed;
        }
    }
    const int columns = 6;
    const qreal cellW = logo->width() + 20.0;
    const qreal cellH = logo->height() + 20.0;
    logo->setPos(20.0 + (placed % columns) * cellW,
                 20.0 + (placed / columns) * cellH);

    canvas->addComponent(logo);
    canvas->diagramScene()->clearSelection();
    logo->setSelected(true);
    canvas->commitUndoState();
    logAction(ActionLogMessage::selectedTechnology(logo->name()));
}

void MainWindow::onComponentDropped(ComponentType type, const QPointF& scenePos) {
    DiagramCanvas* canvas = qobject_cast<DiagramCanvas*>(sender());
    if (!canvas) {
        return;
    }

    DiagramComponent* comp = createComponentForType(type);
    if (comp) {
        // Position at drop location
        comp->setPos(scenePos);

        canvas->addComponent(comp);

        // Select the newly created component
        canvas->diagramScene()->clearSelection();
        comp->setSelected(true);

        canvas->commitUndoState();
        logAction(ActionLogMessage::addedElement(comp->name()));
    }
}

void MainWindow::onConnectionRequested(ConnectionType type) {
    // Pre-select the link type the Link tool will create when the user clicks
    // two components on the active canvas.
    DiagramCanvas* canvas = currentCanvas();
    if (canvas) {
        canvas->setActiveConnectionType(type);
    }
}

void MainWindow::onToolChanged(ToolMode mode) {
    DiagramCanvas* canvas = currentCanvas();
    if (canvas) {
        canvas->setCurrentTool(mode);
        m_componentPalette->setToolMode(mode);
    }
}

void MainWindow::onZoomChanged(qreal level) {
    setZoomDisplay(level);
}

void MainWindow::zoomIn() {
    DiagramCanvas* canvas = currentCanvas();
    if (canvas) {
        canvas->setZoomLevel(canvas->zoomLevel() * 1.2);
    }
}

void MainWindow::zoomOut() {
    DiagramCanvas* canvas = currentCanvas();
    if (canvas) {
        canvas->setZoomLevel(canvas->zoomLevel() / 1.2);
    }
}

void MainWindow::zoomReset() {
    DiagramCanvas* canvas = currentCanvas();
    if (canvas) {
        canvas->setZoomLevel(1.0);
    }
}
