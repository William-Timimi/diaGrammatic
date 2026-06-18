#pragma once

#include <QString>
#include <QDateTime>
#include <utility>

/**
 * ActionLogMessage
 * ----------------
 * The model for a single LOGGED USER ACTION shown in the ChatPanel timeline (PRD
 * Section 6, "Logged Actions"). It is a pure data struct with no UI knowledge:
 * the panel renders it alongside ChatMessage entries in one chronological list.
 *
 * Where ChatMessage models a conversational text entry (user/AI/system text),
 * this type models an APP EVENT worth surfacing to the user — e.g. "created
 * document", "added UML element", "selected technology". Keeping the two models
 * separate lets the panel style action entries differently (an activity line
 * rather than a chat bubble) while still ordering them by timestamp.
 *
 * An action entry carries:
 *   - type       which action occurred (one of ActionLogType);
 *   - detail     optional context for the action — the element name, document
 *                title, technology id, etc. Empty when the action needs no
 *                context (e.g. "Created document" with no name yet). When
 *                present it is appended to the human-readable description.
 *   - timestamp  when the action occurred (PRD: "Each chat message/action has a
 *                timestamp"). Defaults to the current local time for the
 *                factories; pass an explicit value for deterministic tests or
 *                when restoring a saved transcript.
 *
 * Construct entries with the per-action factories (createdDocument(),
 * addedElement(), …) rather than setting the type by hand, so call sites read
 * clearly. typeLabel() gives a short fixed label for the action kind and
 * description() builds the full display string (label plus any detail);
 * formattedTime() provides the same 24-hour "HH:mm" string as ChatMessage.
 */

// The kinds of user action the chat timeline logs (PRD Section 6).
enum class ActionLogType {
    CreatedDocument,         // a new document/diagram was created
    SavedDocument,           // a document was saved to disk
    AddedElement,            // a UML element was added to the canvas
    EditedElement,           // a UML element's properties were edited
    DeletedElement,          // a UML element was removed from the canvas
    MovedElement,            // a UML element was moved on the canvas
    CreatedTechStackDiagram, // a tech stack diagram was created
    SelectedTechnology,      // a technology was ticked on a tech stack board
    DeselectedTechnology,    // a technology was unticked on a tech stack board
    AppliedAiDiff,           // an AI-produced diff/operation was applied
    RevertedWorkspace        // the workspace was reverted to a previous message state
};

struct ActionLogMessage {
    ActionLogType type = ActionLogType::CreatedDocument;
    QString detail;          // optional context (element/document/technology name)
    QDateTime timestamp;     // when the action occurred

    ActionLogMessage() = default;
    ActionLogMessage(ActionLogType type_, QString detail_, QDateTime timestamp_)
        : type(type_), detail(std::move(detail_)), timestamp(std::move(timestamp_)) {}

    // Factory helpers. Each takes an optional `detail` (the element/document/
    // technology name) and an optional timestamp that defaults to the current
    // local time; pass an explicit QDateTime to override it.
    static ActionLogMessage createdDocument(const QString& detail = QString(),
                                            const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::CreatedDocument, detail, timestamp);
    }
    static ActionLogMessage savedDocument(const QString& detail = QString(),
                                          const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::SavedDocument, detail, timestamp);
    }
    static ActionLogMessage addedElement(const QString& detail = QString(),
                                         const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::AddedElement, detail, timestamp);
    }
    static ActionLogMessage editedElement(const QString& detail = QString(),
                                          const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::EditedElement, detail, timestamp);
    }
    static ActionLogMessage deletedElement(const QString& detail = QString(),
                                           const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::DeletedElement, detail, timestamp);
    }
    static ActionLogMessage movedElement(const QString& detail = QString(),
                                         const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::MovedElement, detail, timestamp);
    }
    static ActionLogMessage createdTechStackDiagram(const QString& detail = QString(),
                                                    const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::CreatedTechStackDiagram, detail, timestamp);
    }
    static ActionLogMessage selectedTechnology(const QString& detail = QString(),
                                               const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::SelectedTechnology, detail, timestamp);
    }
    static ActionLogMessage deselectedTechnology(const QString& detail = QString(),
                                                 const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::DeselectedTechnology, detail, timestamp);
    }
    static ActionLogMessage appliedAiDiff(const QString& detail = QString(),
                                          const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::AppliedAiDiff, detail, timestamp);
    }
    static ActionLogMessage revertedWorkspace(const QString& detail = QString(),
                                              const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ActionLogMessage(ActionLogType::RevertedWorkspace, detail, timestamp);
    }

    // A short, fixed, human-readable label for the action kind, e.g.
    // "Created document", "Added element", "Selected technology".
    QString typeLabel() const {
        switch (type) {
            case ActionLogType::CreatedDocument:         return QStringLiteral("Created document");
            case ActionLogType::SavedDocument:           return QStringLiteral("Saved document");
            case ActionLogType::AddedElement:            return QStringLiteral("Added element");
            case ActionLogType::EditedElement:           return QStringLiteral("Edited element");
            case ActionLogType::DeletedElement:          return QStringLiteral("Deleted element");
            case ActionLogType::MovedElement:            return QStringLiteral("Moved element");
            case ActionLogType::CreatedTechStackDiagram: return QStringLiteral("Created tech stack diagram");
            case ActionLogType::SelectedTechnology:      return QStringLiteral("Selected technology");
            case ActionLogType::DeselectedTechnology:    return QStringLiteral("Deselected technology");
            case ActionLogType::AppliedAiDiff:           return QStringLiteral("Applied AI diff");
            case ActionLogType::RevertedWorkspace:       return QStringLiteral("Reverted workspace");
        }
        return QString();
    }

    // The full display string for the action: the type label, plus the detail in
    // quotes when present (e.g. `Added element "Dog"`). Falls back to just the
    // label when there is no detail.
    QString description() const {
        const QString label = typeLabel();
        return detail.isEmpty() ? label
                                : label + QStringLiteral(" \"") + detail + QStringLiteral("\"");
    }

    // The timestamp formatted as a 24-hour "HH:mm" wall-clock string for display
    // (empty if the timestamp is invalid). Matches ChatMessage::formattedTime().
    QString formattedTime() const {
        return timestamp.isValid() ? timestamp.toString(QStringLiteral("HH:mm")) : QString();
    }
};
