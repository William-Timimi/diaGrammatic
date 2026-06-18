#include "PromptGenerator.h"
#include "../DiagramCanvas.h"
#include "../components/DiagramComponent.h"
#include "../components/ClassComponent.h"
#include "../connections/Connection.h"

QString PromptGenerator::generate(DiagramCanvas* canvas, PromptPreset preset) {
    switch (preset) {
        case PromptPreset::OverviewFirst:
            return generateOverviewFirst(canvas);
        case PromptPreset::NamesFirst:
            return generateNamesFirst(canvas);
        case PromptPreset::Grouped:
            return generateGrouped(canvas);
        default:
            return generateOverviewFirst(canvas);
    }
}

QString PromptGenerator::rawUml(DiagramCanvas* canvas, PromptPreset preset) {
    // The raw UML mode is the app's original structured prompt output, preserved
    // verbatim. Delegating keeps a single source of truth for that behavior.
    return generate(canvas, preset);
}

QString PromptGenerator::generateOverviewFirst(DiagramCanvas* canvas) {
    QString prompt;
    prompt += "# " + getDiagramTypeName(canvas->diagramType()) + "\n\n";

    // Overview section
    prompt += "## Overview\n\n";
    prompt += "This diagram contains the following components:\n\n";

    for (DiagramComponent* comp : canvas->components()) {
        prompt += QString("- **%1**").arg(comp->name());
        if (!comp->comment().isEmpty()) {
            prompt += QString(": %1").arg(comp->comment());
        }
        prompt += "\n";
    }

    prompt += "\n## Relationships\n\n";
    for (Connection* conn : canvas->connections()) {
        prompt += QString("- %1 -> %2").arg(conn->from()->name(), conn->to()->name());
        if (!conn->label().isEmpty()) {
            prompt += QString(" (%1)").arg(conn->label());
        }
        prompt += "\n";
    }

    // Detailed section
    prompt += "\n## Detailed Specifications\n\n";

    for (DiagramComponent* comp : canvas->components()) {
        prompt += QString("### %1\n\n").arg(comp->name());

        if (!comp->comment().isEmpty()) {
            prompt += QString("**Description**: %1\n\n").arg(comp->comment());
        }

        // If it's a class, add field and method details
        ClassComponent* classComp = dynamic_cast<ClassComponent*>(comp);
        if (classComp) {
            if (!classComp->fields().isEmpty()) {
                prompt += "**Fields**:\n";
                for (const ClassField& field : classComp->fields()) {
                    prompt += QString("- %1\n").arg(field.toString());
                }
                prompt += "\n";
            }

            if (!classComp->methods().isEmpty()) {
                prompt += "**Methods**:\n";
                for (const ClassMethod& method : classComp->methods()) {
                    prompt += QString("- %1\n").arg(method.toString());
                }
                prompt += "\n";
            }
        } else {
            // Generic component text
            prompt += "```\n" + comp->toText() + "\n```\n\n";
        }
    }

    return prompt;
}

QString PromptGenerator::generateNamesFirst(DiagramCanvas* canvas) {
    QString prompt;
    prompt += "# " + getDiagramTypeName(canvas->diagramType()) + "\n\n";

    // List all component names
    prompt += "## Components\n\n";
    for (DiagramComponent* comp : canvas->components()) {
        prompt += QString("- %1\n").arg(comp->name());
    }

    prompt += "\n## Full Details\n\n";

    for (Connection* conn : canvas->connections()) {
        prompt += QString("- %1 -> %2\n").arg(conn->from()->name(), conn->to()->name());
    }

    prompt += "\n";

    for (DiagramComponent* comp : canvas->components()) {
        prompt += QString("### %1\n\n").arg(comp->name());
        prompt += "```\n" + comp->toText() + "\n```\n\n";
    }

    return prompt;
}

QString PromptGenerator::generateGrouped(DiagramCanvas* canvas) {
    QString prompt;
    prompt += "# " + getDiagramTypeName(canvas->diagramType()) + "\n\n";

    for (DiagramComponent* comp : canvas->components()) {
        prompt += QString("## %1\n\n").arg(comp->name());

        if (!comp->comment().isEmpty()) {
            prompt += QString("**Description**: %1\n\n").arg(comp->comment());
        }

        ClassComponent* classComp = dynamic_cast<ClassComponent*>(comp);
        if (classComp) {
            if (!classComp->fields().isEmpty()) {
                prompt += "**Fields**:\n";
                for (const ClassField& field : classComp->fields()) {
                    prompt += QString("- %1\n").arg(field.toString());
                }
                prompt += "\n";
            }

            if (!classComp->methods().isEmpty()) {
                prompt += "**Methods**:\n";
                for (const ClassMethod& method : classComp->methods()) {
                    prompt += QString("- %1\n").arg(method.toString());
                }
                prompt += "\n";
            }
        } else {
            prompt += "```\n" + comp->toText() + "\n```\n\n";
        }

        // Related connections
        QStringList outgoing, incoming;
        for (Connection* conn : canvas->connections()) {
            if (conn->from() == comp) {
                outgoing.append(QString("%1 -> %2").arg(comp->name(), conn->to()->name()));
            }
            if (conn->to() == comp) {
                incoming.append(QString("%1 -> %2").arg(conn->from()->name(), comp->name()));
            }
        }

        if (!outgoing.isEmpty()) {
            prompt += "**Outgoing relationships**:\n";
            for (const QString& rel : outgoing) {
                prompt += QString("- %1\n").arg(rel);
            }
            prompt += "\n";
        }

        if (!incoming.isEmpty()) {
            prompt += "**Incoming relationships**:\n";
            for (const QString& rel : incoming) {
                prompt += QString("- %1\n").arg(rel);
            }
            prompt += "\n";
        }
    }

    return prompt;
}

QString PromptGenerator::classToNaturalLanguage(ClassComponent* cls) {
    if (!cls) {
        return QString();
    }

    const QString name = cls->name().trimmed();
    QString sentence;
    if (name.isEmpty()) {
        sentence = cls->isAbstract()
            ? QStringLiteral("There is an unnamed abstract class.")
            : QStringLiteral("There is an unnamed class.");
    } else {
        sentence = cls->isAbstract()
            ? QString("There is an abstract class named %1.").arg(name)
            : QString("There is a class named %1.").arg(name);
    }

    const QString comment = cls->comment().trimmed();
    if (!comment.isEmpty()) {
        sentence += QString(" It is described as: %1.").arg(comment);
    }

    return sentence;
}

QString PromptGenerator::fieldToNaturalLanguage(const QString& className, const ClassField& field) {
    const QString name = field.name.trimmed();
    if (name.isEmpty()) {
        return QString();
    }

    const QString classLabel = className.trimmed().isEmpty()
        ? QStringLiteral("unnamed class")
        : QString("%1 class").arg(className.trimmed());

    // Spell out the UML visibility marker, if any.
    QString visibilityWord;
    const QString vis = field.visibility.trimmed();
    if (vis == "+") {
        visibilityWord = QStringLiteral("public ");
    } else if (vis == "-") {
        visibilityWord = QStringLiteral("private ");
    } else if (vis == "#") {
        visibilityWord = QStringLiteral("protected ");
    } else if (vis == "~") {
        visibilityWord = QStringLiteral("package ");
    }

    QString sentence = QString("The %1 has a %2field named %3")
        .arg(classLabel, visibilityWord, name);

    const QString type = field.type.trimmed();
    if (!type.isEmpty()) {
        sentence += QString(" with type %1").arg(type);
    }
    sentence += ".";

    const QString comment = field.comment.trimmed();
    if (!comment.isEmpty()) {
        sentence += QString(" It is described as: %1.").arg(comment);
    }

    return sentence;
}

QString PromptGenerator::methodToNaturalLanguage(const QString& className, const ClassMethod& method) {
    const QString name = method.name.trimmed();
    if (name.isEmpty()) {
        return QString();
    }

    const QString classLabel = className.trimmed().isEmpty()
        ? QStringLiteral("unnamed class")
        : QString("%1 class").arg(className.trimmed());

    // Spell out the UML visibility marker, if any.
    QString visibilityWord;
    const QString vis = method.visibility.trimmed();
    if (vis == "+") {
        visibilityWord = QStringLiteral("public ");
    } else if (vis == "-") {
        visibilityWord = QStringLiteral("private ");
    } else if (vis == "#") {
        visibilityWord = QStringLiteral("protected ");
    } else if (vis == "~") {
        visibilityWord = QStringLiteral("package ");
    }

    // Describe the method itself; parameters and return type are handled by
    // separate generators (later Section 9 tasks).
    QString sentence = QString("The %1 has a %2method named %3.")
        .arg(classLabel, visibilityWord, name);

    const QString comment = method.comment.trimmed();
    if (!comment.isEmpty()) {
        sentence += QString(" It is described as: %1.").arg(comment);
    }

    return sentence;
}

QString PromptGenerator::parametersToNaturalLanguage(const ClassMethod& method) {
    const QString name = method.name.trimmed();
    if (name.isEmpty()) {
        return QString();
    }

    const QString subject = QString("The %1 method").arg(name);

    // Choose "a" or "an" based on the first letter of the following word.
    auto article = [](const QString& nextWord) -> QString {
        if (nextWord.isEmpty()) {
            return QStringLiteral("a");
        }
        const QChar first = nextWord.at(0).toLower();
        const bool vowel = (first == 'a' || first == 'e' || first == 'i' ||
                            first == 'o' || first == 'u');
        return vowel ? QStringLiteral("an") : QStringLiteral("a");
    };

    // Parse the raw "name: type, name: type" parameter text into phrases.
    QStringList phrases;
    const QStringList rawParams = method.parameters.split(',');
    for (const QString& raw : rawParams) {
        const QString item = raw.trimmed();
        if (item.isEmpty()) {
            continue;
        }
        QString paramName = item;
        QString paramType;
        const int colon = item.indexOf(':');
        if (colon >= 0) {
            paramName = item.left(colon).trimmed();
            paramType = item.mid(colon + 1).trimmed();
        }
        if (paramName.isEmpty()) {
            continue;
        }
        if (paramType.isEmpty()) {
            phrases += QString("%1 argument named %2")
                           .arg(article(QStringLiteral("argument")), paramName);
        } else {
            phrases += QString("%1 %2 argument named %3")
                           .arg(article(paramType), paramType, paramName);
        }
    }

    if (phrases.isEmpty()) {
        return QString("%1 takes no arguments.").arg(subject);
    }

    QString list;
    if (phrases.size() == 1) {
        list = phrases.first();
    } else if (phrases.size() == 2) {
        list = phrases.at(0) + " and " + phrases.at(1);
    } else {
        const QString last = phrases.takeLast();
        list = phrases.join(", ") + ", and " + last;
    }

    return QString("%1 takes %2.").arg(subject, list);
}

QString PromptGenerator::returnTypeToNaturalLanguage(const ClassMethod& method) {
    const QString name = method.name.trimmed();
    if (name.isEmpty()) {
        return QString();
    }

    const QString subject = QString("The %1 method").arg(name);

    const QString returnType = method.returnType.trimmed();
    if (returnType.isEmpty()) {
        return QString("%1 has no declared return type.").arg(subject);
    }

    return QString("%1 returns %2.").arg(subject, returnType);
}

QString PromptGenerator::inheritanceToNaturalLanguage(const QString& subclassName,
                                                      const QString& superclassName,
                                                      ConnectionType type) {
    // Only generalization and realization express an inheritance relationship;
    // other connection kinds are described by separate generators.
    if (type != ConnectionType::Generalization &&
        type != ConnectionType::Realization) {
        return QString();
    }

    const QString subTrimmed = subclassName.trimmed();
    const QString subLabel = subTrimmed.isEmpty()
        ? QStringLiteral("unnamed class")
        : QString("%1 class").arg(subTrimmed);

    const QString superTrimmed = superclassName.trimmed();

    if (type == ConnectionType::Realization) {
        const QString superLabel = superTrimmed.isEmpty()
            ? QStringLiteral("an unnamed interface")
            : QString("the %1 interface").arg(superTrimmed);
        return QString("The %1 implements %2.").arg(subLabel, superLabel);
    }

    // Generalization (inheritance).
    const QString superLabel = superTrimmed.isEmpty()
        ? QStringLiteral("an unnamed class")
        : QString("the %1 class").arg(superTrimmed);
    return QString("The %1 inherits from %2.").arg(subLabel, superLabel);
}

QString PromptGenerator::associationToNaturalLanguage(const QString& fromName,
                                                      const QString& toName,
                                                      const QString& label,
                                                      ConnectionType type) {
    // Only the association-style relationships are described here; inheritance
    // (Generalization/Realization) and the other connection kinds are handled by
    // separate generators.
    if (type != ConnectionType::Association &&
        type != ConnectionType::Aggregation &&
        type != ConnectionType::Composition &&
        type != ConnectionType::Dependency) {
        return QString();
    }

    const QString fromTrimmed = fromName.trimmed();
    const QString fromLabel = fromTrimmed.isEmpty()
        ? QStringLiteral("The unnamed class")
        : QString("The %1 class").arg(fromTrimmed);

    const QString toTrimmed = toName.trimmed();
    const QString toLabel = toTrimmed.isEmpty()
        ? QStringLiteral("an unnamed class")
        : QString("the %1 class").arg(toTrimmed);

    QString sentence;
    switch (type) {
        case ConnectionType::Aggregation:
            sentence = QString("%1 aggregates %2.").arg(fromLabel, toLabel);
            break;
        case ConnectionType::Composition:
            sentence = QString("%1 is composed of %2.").arg(fromLabel, toLabel);
            break;
        case ConnectionType::Dependency:
            sentence = QString("%1 depends on %2.").arg(fromLabel, toLabel);
            break;
        case ConnectionType::Association:
        default:
            sentence = QString("%1 is associated with %2.").arg(fromLabel, toLabel);
            break;
    }

    const QString labelTrimmed = label.trimmed();
    if (!labelTrimmed.isEmpty()) {
        sentence += QString(" The relationship is labeled \"%1\".").arg(labelTrimmed);
    }

    return sentence;
}

QString PromptGenerator::techStackToNaturalLanguage(
    const QList<QPair<QString, QString>>& technologies) {
    // Build one rendered phrase per technology, skipping nameless entries.
    QStringList phrases;
    for (const QPair<QString, QString>& tech : technologies) {
        const QString name = tech.first.trimmed();
        if (name.isEmpty()) {
            continue;
        }
        const QString label = tech.second.trimmed();
        if (label.isEmpty()) {
            phrases += name;
        } else {
            phrases += QString("%1 (labeled \"%2\")").arg(name, label);
        }
    }

    if (phrases.isEmpty()) {
        return QStringLiteral("The tech stack diagram has no technologies selected.");
    }

    QString list;
    if (phrases.size() == 1) {
        list = phrases.first();
    } else if (phrases.size() == 2) {
        list = phrases.at(0) + " and " + phrases.at(1);
    } else {
        const QString last = phrases.takeLast();
        list = phrases.join(", ") + ", and " + last;
    }

    return QString("The tech stack diagram includes %1.").arg(list);
}

QString PromptGenerator::getDiagramTypeName(DiagramType type) {
    switch (type) {
        case DiagramType::ClassDiagram:
            return "Class Diagram";
        case DiagramType::UseCaseDiagram:
            return "Use Case Diagram";
        case DiagramType::SequenceDiagram:
            return "Sequence Diagram";
        case DiagramType::ActivityDiagram:
            return "Activity Diagram";
        case DiagramType::StateDiagram:
            return "State Diagram";
        case DiagramType::ComponentDiagram:
            return "Component Diagram";
        case DiagramType::StyleGuide:
            return "Style Guide";
        case DiagramType::TechStackDiagram:
            return "Tech Stack Diagram";
        default:
            return "UML Diagram";
    }
}
