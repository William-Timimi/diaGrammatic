#pragma once

#include <QString>
#include <QList>
#include <utility>

/**
 * StructuredAiResponse
 * --------------------
 * Pure value types for the STRUCTURED JSON reply an AI provider returns (PRD
 * Section 7). The structured-response system prompt (see StructuredAiPrompt)
 * instructs the model to emit exactly this shape:
 *
 *   {
 *     "message":    "A natural language response to show to the user.",
 *     "operations": [ { "type": ..., "path": ..., "content": ... }, ... ],
 *     "warnings":   [ "..." , ... ],
 *     "summary":    "A short summary of what you changed."
 *   }
 *
 * These structs are the in-memory form of that document. The app displays only
 * `message` in chat, applies `operations` to the workspace/files, surfaces
 * `warnings`, and may log `summary`.
 *
 * This file ONLY defines the types. It deliberately does NOT parse or validate
 * JSON, apply operations, or perform any I/O — JSON parsing/validation, invalid-
 * response handling, and operation application are separate, later Section 7
 * tasks that build on these types.
 */

// The operation `type` values supported in the first version (PRD Section 7).
// These are also the exact on-the-wire strings the model must use in the JSON
// `type` field, so callers can compare against them directly.
namespace AiOperationKind {
    inline constexpr const char* ReplaceFile             = "replace_file";
    inline constexpr const char* PatchFile               = "patch_file";
    inline constexpr const char* CreateFile              = "create_file";
    inline constexpr const char* DeleteFile              = "delete_file";
    inline constexpr const char* UpdateWorkspaceDocument = "update_workspace_document";

    // True when `kind` is one of the five supported operation strings above.
    inline bool isSupported(const QString& kind) {
        return kind == QString::fromLatin1(ReplaceFile)
            || kind == QString::fromLatin1(PatchFile)
            || kind == QString::fromLatin1(CreateFile)
            || kind == QString::fromLatin1(DeleteFile)
            || kind == QString::fromLatin1(UpdateWorkspaceDocument);
    }
}

// One file/workspace change requested by the model. Which fields are meaningful
// depends on `type`:
//   replace_file              -> path + content (full new file content)
//   create_file               -> path + content
//   delete_file               -> path (content ignored)
//   patch_file                -> path + content (content is a unified diff)
//   update_workspace_document -> path + content (the document's new contents)
struct AiOperation {
    // One of the AiOperationKind strings. May be any string the model returned;
    // use AiOperationKind::isSupported() to check it before applying.
    QString type;

    // Relative path to the target file/document. Always relative (the prompt
    // forbids absolute paths); empty when the model omitted it.
    QString path;

    // The payload: full file content for replace/create/update, or a unified
    // diff for patch_file. Empty for delete_file.
    QString content;

    AiOperation() = default;
    AiOperation(QString type_, QString path_, QString content_)
        : type(std::move(type_)), path(std::move(path_)), content(std::move(content_)) {}

    // True when `type` is one of the five supported operation kinds.
    bool isSupported() const { return AiOperationKind::isSupported(type); }
};

// The parsed structured reply. An empty `operations` list is valid and common
// (the model answered without proposing any change).
struct StructuredAiResponse {
    // User-facing text to display in chat. This is the ONLY field shown to the
    // user as the chat reply; never display operation content here.
    QString message;

    // Zero or more file/workspace changes to apply, in order.
    QList<AiOperation> operations;

    // Optional caveats to surface to the user. May be empty.
    QList<QString> warnings;

    // Optional short summary of what changed. May be empty.
    QString summary;

    bool hasOperations() const { return !operations.isEmpty(); }
    bool hasWarnings() const { return !warnings.isEmpty(); }
};
