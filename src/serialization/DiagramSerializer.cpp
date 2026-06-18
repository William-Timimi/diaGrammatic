#include "DiagramSerializer.h"
#include "../DiagramCanvas.h"
#include "../components/DiagramComponent.h"
#include "../components/ClassComponent.h"
#include "../components/InterfaceComponent.h"
#include "../components/ActorComponent.h"
#include "../components/UseCaseComponent.h"
#include "../components/StateComponent.h"
#include "../components/ActivityComponent.h"
#include "../components/SequenceObjectComponent.h"
#include "../components/ComponentComponent.h"
#include "../components/GroupComponent.h"
#include "../components/NoteComponent.h"
#include "../components/ControlNodeComponent.h"
#include "../components/PackageComponent.h"
#include "../components/EnumerationComponent.h"
#include "../components/TextStyleComponent.h"
#include "../components/ColorSwatchComponent.h"
#include "../components/TechLogoComponent.h"
#include "../connections/Connection.h"
#include <QFile>
#include <QTextStream>
#include <QByteArray>
#include <QColor>
#include <QPointF>
#include <QDir>
#include <QFileInfo>

QString DiagramSerializer::serialize(DiagramCanvas* canvas) {
    QString out;
    // Readable PlantUML section (written, ignored on load).
    out += "@startuml\n";
    out += generatePlantUML(canvas);
    out += "@enduml\n";
    // Separator.
    out += "\n---STYLE---\n\n";
    // Authoritative YAML section.
    out += generateYAML(canvas);
    return out;
}

bool DiagramSerializer::deserialize(DiagramCanvas* canvas, const QString& content) {
    // Split into the readable PlantUML section and the authoritative YAML section.
    QStringList sections = content.split("---STYLE---");
    if (sections.size() != 2) {
        return false;
    }

    // The YAML section is self-describing and is the source of truth for
    // reconstruction; the PlantUML section is a human-readable export only.
    QString yamlSection = sections[1].trimmed();
    return parseYAML(canvas, yamlSection);
}

bool DiagramSerializer::save(DiagramCanvas* canvas, const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out << serialize(canvas);

    file.close();
    canvas->setModified(false);
    return true;
}

bool DiagramSerializer::load(DiagramCanvas* canvas, const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QString content = file.readAll();
    file.close();

    if (!deserialize(canvas, content)) {
        return false;
    }

    canvas->setModified(false);
    return true;
}

DiagramType DiagramSerializer::diagramTypeOf(const QString& filePath) {
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.startsWith("diagram_type:")) {
                bool ok = false;
                int value = line.mid(QStringLiteral("diagram_type:").length()).trimmed().toInt(&ok);
                if (ok) {
                    return static_cast<DiagramType>(value);
                }
                break;
            }
        }
    }
    return DiagramType::ClassDiagram;
}

QString DiagramSerializer::defaultFileName(DiagramType type) {
    switch (type) {
        case DiagramType::ClassDiagram:     return QStringLiteral("class_diagram.uml");
        case DiagramType::UseCaseDiagram:   return QStringLiteral("use_case_diagram.uml");
        case DiagramType::SequenceDiagram:  return QStringLiteral("sequence_diagram.uml");
        case DiagramType::ActivityDiagram:  return QStringLiteral("activity_diagram.uml");
        case DiagramType::StateDiagram:     return QStringLiteral("state_diagram.uml");
        case DiagramType::ComponentDiagram: return QStringLiteral("component_diagram.uml");
        case DiagramType::StyleGuide:       return QStringLiteral("style_guide.umlstyle");
        case DiagramType::TechStackDiagram: return QStringLiteral("tech_stack_diagram.uml");
        case DiagramType::DeploymentDiagram: return QStringLiteral("deployment_diagram.uml");
    }
    return QStringLiteral("diagram.uml");
}

QString DiagramSerializer::nextAvailableFileName(const QString& dirPath, const QString& desiredName) {
    QDir dir(dirPath);
    if (!dir.exists() || !dir.exists(desiredName)) {
        return desiredName;
    }

    // Split off the last extension so the number is inserted before it.
    QFileInfo info(desiredName);
    const QString base = info.completeBaseName();   // "class_diagram"
    const QString suffix = info.suffix();            // "uml" (no dot)
    const QString dot = suffix.isEmpty() ? QString() : QStringLiteral(".");

    for (int n = 1; ; ++n) {
        const QString candidate = base + QString::number(n) + dot + suffix;
        if (!dir.exists(candidate)) {
            return candidate;
        }
    }
}

QString DiagramSerializer::generatePlantUML(DiagramCanvas* canvas) {
    QString result;

    // Add components
    const QList<DiagramComponent*>& components = canvas->components();
    for (auto* comp : components) {
        result += comp->toPlantUML();
    }

    result += "\n";

    // Add connections
    const QList<Connection*>& connections = canvas->connections();
    for (auto* conn : connections) {
        result += conn->toPlantUML();
    }

    return result;
}

QString DiagramSerializer::generateYAML(DiagramCanvas* canvas) {
    QString result;

    // Diagram metadata
    result += "diagram_type: " + QString::number(static_cast<int>(canvas->diagramType())) + "\n";
    result += "zoom: " + QString::number(canvas->zoomLevel()) + "\n\n";

    // Components
    result += "components:\n";
    const QList<DiagramComponent*>& components2 = canvas->components();
    for (auto* comp : components2) {
        result += comp->toYAML();
    }

    result += "\n";

    // Connections
    result += "connections:\n";
    const QList<Connection*>& connections2 = canvas->connections();
    for (auto* conn : connections2) {
        result += conn->toYAML();
    }

    return result;
}

// Helper: find an already-loaded component by its id.
static DiagramComponent* findById(DiagramCanvas* canvas, const QString& id) {
    for (auto* c : canvas->components()) {
        if (c->id() == id) {
            return c;
        }
    }
    return nullptr;
}

bool DiagramSerializer::parseYAML(DiagramCanvas* canvas, const QString& yaml) {
    // Intentionally simple, indentation-light parser tailored to the exact shape
    // generateYAML()/DiagramComponent::toYAML()/Connection::toYAML() produce.
    QStringList lines = yaml.split('\n');
    QString currentSection;

    // State for the component currently being built.
    QString currentComponentId;
    DiagramComponent* currentComp = nullptr;

    // State for the connection currently being built (connections come after all
    // components, so the endpoint components already exist by then).
    QString connFromId, connToId, connLabel;
    int connType = 0;
    bool connAutoRouted = true;
    QList<QPointF> connPoints;
    bool inConnection = false;

    auto finalizeConnection = [&]() {
        if (!inConnection) {
            return;
        }
        DiagramComponent* from = findById(canvas, connFromId);
        DiagramComponent* to = findById(canvas, connToId);
        if (from && to) {
            Connection* conn = new Connection(from, to, static_cast<ConnectionType>(connType));
            conn->setLabel(connLabel);
            conn->setAutoRouted(connAutoRouted);
            if (!connAutoRouted && !connPoints.isEmpty()) {
                conn->setWaypoints(connPoints);
            }
            canvas->addConnection(conn);
        }
        // Reset for the next connection.
        inConnection = false;
        connFromId.clear();
        connToId.clear();
        connLabel.clear();
        connType = 0;
        connAutoRouted = true;
        connPoints.clear();
    };

    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.isEmpty()) {
            continue;
        }

        if (trimmed.startsWith("diagram_type:")) {
            // Handled by diagramTypeOf() before the canvas is created.
            continue;
        }
        if (trimmed.startsWith("zoom:")) {
            qreal zoom = trimmed.mid(QStringLiteral("zoom:").length()).trimmed().toDouble();
            if (zoom > 0.0) {
                canvas->setZoomLevel(zoom);
            }
            continue;
        }
        if (trimmed == "components:") {
            currentSection = "components";
            continue;
        }
        if (trimmed == "connections:") {
            finalizeConnection();   // (no-op here, but keeps state tidy)
            currentSection = "connections";
            continue;
        }

        if (currentSection == "components") {
            // A component block header is "<id>:" (no value after the colon).
            if (trimmed.endsWith(":")) {
                currentComponentId = trimmed.left(trimmed.length() - 1);
                currentComp = nullptr;
                continue;
            }
            if (trimmed.startsWith("type:")) {
                int typeInt = trimmed.mid(QStringLiteral("type:").length()).trimmed().toInt();
                currentComp = createComponent(static_cast<ComponentType>(typeInt));
                if (currentComp) {
                    currentComp->setId(currentComponentId);
                    canvas->addComponent(currentComp);
                }
            } else if (currentComp && trimmed.startsWith("text:")) {
                QString b64 = trimmed.mid(QStringLiteral("text:").length()).trimmed();
                QString text = QString::fromUtf8(QByteArray::fromBase64(b64.toLatin1()));
                currentComp->fromText(text);
            } else if (currentComp && trimmed.startsWith("x:")) {
                QPointF p = currentComp->pos();
                p.setX(trimmed.mid(2).trimmed().toDouble());
                currentComp->setPos(p);
            } else if (currentComp && trimmed.startsWith("y:")) {
                QPointF p = currentComp->pos();
                p.setY(trimmed.mid(2).trimmed().toDouble());
                currentComp->setPos(p);
            } else if (currentComp && trimmed.startsWith("width:")) {
                qreal w = trimmed.mid(QStringLiteral("width:").length()).trimmed().toDouble();
                currentComp->setSize(w, currentComp->height());
            } else if (currentComp && trimmed.startsWith("height:")) {
                qreal h = trimmed.mid(QStringLiteral("height:").length()).trimmed().toDouble();
                currentComp->setSize(currentComp->width(), h);
            } else if (currentComp && trimmed.startsWith("color:")) {
                QString colorStr = trimmed.mid(QStringLiteral("color:").length()).trimmed();
                colorStr.remove('"');
                QColor color(colorStr);
                if (color.isValid()) {
                    currentComp->setBackgroundColor(color);
                }
            }
        } else if (currentSection == "connections") {
            // Each connection starts with a "- from: <id>" list item.
            if (trimmed.startsWith("- from:")) {
                finalizeConnection();
                inConnection = true;
                connFromId = trimmed.mid(QStringLiteral("- from:").length()).trimmed();
            } else if (inConnection && trimmed.startsWith("to:")) {
                connToId = trimmed.mid(QStringLiteral("to:").length()).trimmed();
            } else if (inConnection && trimmed.startsWith("type:")) {
                connType = trimmed.mid(QStringLiteral("type:").length()).trimmed().toInt();
            } else if (inConnection && trimmed.startsWith("label:")) {
                QString label = trimmed.mid(QStringLiteral("label:").length()).trimmed();
                if (label.startsWith('"') && label.endsWith('"') && label.length() >= 2) {
                    label = label.mid(1, label.length() - 2);
                }
                connLabel = label;
            } else if (inConnection && trimmed.startsWith("auto_routed:")) {
                connAutoRouted = trimmed.mid(QStringLiteral("auto_routed:").length()).trimmed() == "true";
            } else if (inConnection && trimmed.startsWith("- [")) {
                // A waypoint: "- [x, y]"
                QString coords = trimmed.mid(trimmed.indexOf('[') + 1);
                coords = coords.left(coords.indexOf(']'));
                QStringList parts = coords.split(',');
                if (parts.size() == 2) {
                    connPoints.append(QPointF(parts[0].trimmed().toDouble(),
                                              parts[1].trimmed().toDouble()));
                }
            }
        }
    }

    finalizeConnection();   // flush the last connection

    // All components now exist: wire each group's pending member ids (parsed from
    // its "member:" lines) to the live components by id.
    const QList<DiagramComponent*> all = canvas->components();
    for (DiagramComponent* comp : all) {
        if (GroupComponent* group = dynamic_cast<GroupComponent*>(comp)) {
            group->resolveMembers(all);
        }
    }

    return true;
}

DiagramComponent* DiagramSerializer::createComponent(ComponentType type) {
    switch (type) {
        case ComponentType::Class:
            return new ClassComponent();
        case ComponentType::Interface:
            return new InterfaceComponent();
        case ComponentType::Actor:
            return new ActorComponent();
        case ComponentType::UseCase:
            return new UseCaseComponent();
        case ComponentType::State:
            return new StateComponent();
        case ComponentType::Activity:
            return new ActivityComponent();
        case ComponentType::SequenceObject:
            return new SequenceObjectComponent();
        case ComponentType::Component:
            return new ComponentComponent();
        case ComponentType::Group:
            return new GroupComponent();
        case ComponentType::Note:
            return new NoteComponent();
        case ComponentType::Package:
            return new PackageComponent();
        case ComponentType::Enumeration:
            return new EnumerationComponent();
        case ComponentType::TextStyle:
            return new TextStyleComponent();
        case ComponentType::ColorSwatch:
            return new ColorSwatchComponent();
        case ComponentType::TechLogo:
            return new TechLogoComponent();
        case ComponentType::InitialNode:
        case ComponentType::FinalNode:
        case ComponentType::DecisionNode:
        case ComponentType::ForkJoinNode:
            return new ControlNodeComponent(type);
        default:
            return nullptr;
    }
}
