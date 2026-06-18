#include "ComponentPalette.h"
#include "ComponentButton.h"
#include "ComponentIconGenerator.h"
#include <QVBoxLayout>
#include <QSizePolicy>
#include <QLabel>
#include <QCheckBox>
#include <QIcon>
#include <QPixmap>
#include <QPainter>
#include <QFileInfo>
#include <QSvgRenderer>

ComponentPalette::ComponentPalette(QWidget* parent)
    : QWidget(parent)
    , m_scrollArea(new QScrollArea(this))
    , m_contentWidget(new QWidget())
    , m_gridLayout(new QGridLayout(m_contentWidget))
    , m_diagramType(DiagramType::ClassDiagram)
    , m_toolMode(ToolMode::Selection)
    , m_activeConnectionType(ConnectionType::Association)
    , m_hasActiveConnection(false)
    , m_techManifestLoaded(false)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // No in-panel title label: the owning dock shows the heading (see
    // titleChanged), which keeps "Components"/"Links" from appearing twice.
    m_scrollArea->setWidget(m_contentWidget);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    mainLayout->addWidget(m_scrollArea);

    m_contentWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);

    m_gridLayout->setContentsMargins(8, 8, 8, 8);
    m_gridLayout->setSpacing(8);
    m_gridLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

    setMinimumWidth(150);
    setMaximumWidth(250);

    updateComponents();
}

void ComponentPalette::setDiagramType(DiagramType type) {
    m_diagramType = type;
    if (m_toolMode == ToolMode::Selection || m_toolMode == ToolMode::Navigation) {
        updateComponents();
    }
}

void ComponentPalette::setToolMode(ToolMode mode) {
    m_toolMode = mode;

    if (mode == ToolMode::Link) {
        emit titleChanged("Links");
        updateConnections();
    } else {
        emit titleChanged("Components");
        updateComponents();
    }
}

void ComponentPalette::onComponentButtonClicked() {
    ComponentButton* button = qobject_cast<ComponentButton*>(sender());
    if (!button) {
        return;
    }

    if (button->isConnectionButton()) {
        // Move the persistent blue selection border to the clicked tile and
        // remember it as the active link type.
        m_activeConnectionType = button->connectionType();
        m_hasActiveConnection = true;
        for (ComponentButton* b : m_connectionButtons) {
            b->setSelected(b == button);
        }
        emit connectionRequested(button->connectionType());
    } else {
        emit componentRequested(button->componentType());
    }
}

void ComponentPalette::clearButtons() {
    m_connectionButtons.clear();
    while (QLayoutItem* item = m_gridLayout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }
}

void ComponentPalette::updateComponents() {
    clearButtons();

    auto addButton = [this](const QString& name, ComponentType type, int row) {
        QPixmap icon = ComponentIconGenerator::generateComponentIcon(type, 64);
        ComponentButton* button = new ComponentButton(name, type, icon, m_contentWidget);
        connect(button, &ComponentButton::clicked, this, &ComponentPalette::onComponentButtonClicked);
        m_gridLayout->addWidget(button, row, 0, Qt::AlignCenter);
    };

    int row = 0;

    switch (m_diagramType) {
        case DiagramType::ClassDiagram:
            addButton("Class", ComponentType::Class, row++);
            addButton("Interface", ComponentType::Interface, row++);
            addButton("Enumeration", ComponentType::Enumeration, row++);
            addButton("Package", ComponentType::Package, row++);
            break;

        case DiagramType::UseCaseDiagram:
            addButton("Actor", ComponentType::Actor, row++);
            addButton("Use Case", ComponentType::UseCase, row++);
            break;

        case DiagramType::SequenceDiagram:
            addButton("Object", ComponentType::SequenceObject, row++);
            addButton("Actor", ComponentType::Actor, row++);
            break;

        case DiagramType::ActivityDiagram:
            addButton("Activity", ComponentType::Activity, row++);
            addButton("Initial Node", ComponentType::InitialNode, row++);
            addButton("Final Node", ComponentType::FinalNode, row++);
            addButton("Decision", ComponentType::DecisionNode, row++);
            addButton("Fork/Join", ComponentType::ForkJoinNode, row++);
            break;

        case DiagramType::StateDiagram:
            addButton("State", ComponentType::State, row++);
            addButton("Initial Node", ComponentType::InitialNode, row++);
            addButton("Final Node", ComponentType::FinalNode, row++);
            addButton("Choice", ComponentType::DecisionNode, row++);
            break;

        case DiagramType::ComponentDiagram:
            addButton("Component", ComponentType::Component, row++);
            addButton("Interface", ComponentType::Interface, row++);
            addButton("Package", ComponentType::Package, row++);
            break;

        case DiagramType::StyleGuide:
            // Style guide board elements (added into their fixed columns).
            addButton("Text Style", ComponentType::TextStyle, row++);
            addButton("Colour Swatch", ComponentType::ColorSwatch, row++);
            // The Style Guide is not a UML diagram, so it offers no free-text Note.
            return;

        case DiagramType::TechStackDiagram:
            // The tech stack board has no generic UML components or free-text
            // note; its palette is the grouped technology catalogue.
            updateTechStack();
            return;
    }

    // A free-text note is valid in every UML diagram type.
    addButton("Note", ComponentType::Note, row++);
}

QIcon ComponentPalette::techLogoIcon(const QString& logoPath) {
    if (logoPath.isEmpty()) {
        return QIcon();
    }

    // Manifest logo paths are repo-relative. Try the bare path first (works from
    // the repo root); otherwise prepend the shipped asset prefix so it resolves
    // from a build subdirectory too (same logic as TechLogoComponent).
    QString resolved = logoPath;
    if (!QFileInfo::exists(resolved)) {
        const QString prefixed = TechManifest::shippedAssetPrefix() + logoPath;
        if (QFileInfo::exists(prefixed)) {
            resolved = prefixed;
        }
    }
    if (!QFileInfo::exists(resolved)) {
        return QIcon();
    }

    QSvgRenderer renderer(resolved);
    if (!renderer.isValid()) {
        return QIcon();
    }

    QPixmap pixmap(20, 20);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    renderer.render(&painter, QRectF(0, 0, 20, 20));
    painter.end();
    return QIcon(pixmap);
}

void ComponentPalette::updateTechStack() {
    clearButtons();

    // Load the shipped technology manifest once; reuse it across rebuilds.
    if (!m_techManifestLoaded) {
        m_techManifest = TechManifest::loadShipped();
        m_techManifestLoaded = true;
    }

    int row = 0;

    if (m_techManifest.isEmpty()) {
        QLabel* empty = new QLabel(
            QStringLiteral("No technologies available.\n(could not load tech manifest)"),
            m_contentWidget);
        empty->setWordWrap(true);
        empty->setAlignment(Qt::AlignCenter);
        empty->setStyleSheet(QStringLiteral("color: #888; padding: 8px;"));
        m_gridLayout->addWidget(empty, row++, 0);
        return;
    }

    // One bold section header per category, then a row per technology in it.
    for (const QString& category : m_techManifest.categories()) {
        QLabel* header = new QLabel(category, m_contentWidget);
        header->setWordWrap(true);
        header->setStyleSheet(QStringLiteral(
            "font-weight: bold; color: #334; margin-top: 6px; "
            "border-bottom: 1px solid #ccd; padding: 2px 0;"));
        m_gridLayout->addWidget(header, row++, 0);

        for (const TechEntry& entry : m_techManifest.entriesInCategory(category)) {
            QCheckBox* item = new QCheckBox(entry.name, m_contentWidget);
            item->setStyleSheet(QStringLiteral("padding: 1px 0 1px 8px;"));
            // Show the technology's local logo next to its name so the toolbar
            // mirrors what appears on the canvas.
            const QIcon icon = techLogoIcon(entry.logo);
            if (!icon.isNull()) {
                item->setIcon(icon);
                item->setIconSize(QSize(20, 20));
            }
            item->setChecked(m_selectedTechIds.contains(entry.id));
            const QString id = entry.id;
            connect(item, &QCheckBox::toggled, this, [this, id](bool checked) {
                if (checked) {
                    m_selectedTechIds.insert(id);
                } else {
                    m_selectedTechIds.remove(id);
                }
                emit technologyToggled(id, checked);
            });
            m_gridLayout->addWidget(item, row++, 0);
        }
    }
}

void ComponentPalette::setSelectedTechnologies(const QSet<QString>& ids) {
    m_selectedTechIds = ids;
    // If the tech stack catalogue is currently visible, rebuild so the checkboxes
    // reflect the new selection. updateTechStack() applies setChecked BEFORE wiring
    // each checkbox's toggled handler, so this rebuild emits no technologyToggled.
    if (m_diagramType == DiagramType::TechStackDiagram && m_toolMode != ToolMode::Link) {
        updateTechStack();
    }
}

void ComponentPalette::updateConnections() {
    clearButtons();

    auto addButton = [this](const QString& name, ConnectionType type, int row) {
        QPixmap icon = ComponentIconGenerator::generateConnectionIcon(type, 64);
        ComponentButton* button = new ComponentButton(name, type, icon, m_contentWidget);
        connect(button, &ComponentButton::clicked, this, &ComponentPalette::onComponentButtonClicked);
        m_gridLayout->addWidget(button, row, 0, Qt::AlignCenter);
        m_connectionButtons.append(button);
    };

    int row = 0;

    switch (m_diagramType) {
        case DiagramType::ClassDiagram:
            addButton("Association", ConnectionType::Association, row++);
            addButton("Aggregation", ConnectionType::Aggregation, row++);
            addButton("Composition", ConnectionType::Composition, row++);
            addButton("Generalization", ConnectionType::Generalization, row++);
            addButton("Realization", ConnectionType::Realization, row++);
            addButton("Dependency", ConnectionType::Dependency, row++);
            break;

        case DiagramType::UseCaseDiagram:
            addButton("Association", ConnectionType::Association, row++);
            addButton("Include", ConnectionType::Include, row++);
            addButton("Extend", ConnectionType::Extend, row++);
            addButton("Generalization", ConnectionType::Generalization, row++);
            break;

        case DiagramType::SequenceDiagram:
            addButton("Message", ConnectionType::Message, row++);
            addButton("Async Message", ConnectionType::AsyncMessage, row++);
            addButton("Return", ConnectionType::Return, row++);
            break;

        case DiagramType::ActivityDiagram:
        case DiagramType::StateDiagram:
            addButton("Transition", ConnectionType::Transition, row++);
            break;

        case DiagramType::ComponentDiagram:
            addButton("Association", ConnectionType::Association, row++);
            addButton("Dependency", ConnectionType::Dependency, row++);
            addButton("Realization", ConnectionType::Realization, row++);
            addButton("Simple Line", ConnectionType::SimpleLine, row++);
            break;

        case DiagramType::StyleGuide:
            // The Style Guide board has no connections between elements.
            break;

        case DiagramType::TechStackDiagram:
            // The tech stack board has no connections/edges between technologies.
            break;
    }

    // Keep exactly one link type active (blue border). Reuse the last-clicked
    // type if it is still available; otherwise fall back to the first tile so
    // the user can always see which link type is active.
    if (!m_connectionButtons.isEmpty()) {
        bool stillAvailable = false;
        if (m_hasActiveConnection) {
            for (ComponentButton* b : m_connectionButtons) {
                if (b->connectionType() == m_activeConnectionType) {
                    stillAvailable = true;
                    break;
                }
            }
        }
        if (!stillAvailable) {
            m_activeConnectionType = m_connectionButtons.first()->connectionType();
            m_hasActiveConnection = true;
        }
        for (ComponentButton* b : m_connectionButtons) {
            b->setSelected(b->connectionType() == m_activeConnectionType);
        }
        emit connectionRequested(m_activeConnectionType);
    }
}
