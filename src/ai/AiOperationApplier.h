#pragma once

#include "StructuredAiResponse.h"

#include <QList>
#include <QString>

/**
 * AiOperationApplier
 * ------------------
 * Applies the validated `operations` of a StructuredAiResponse (PRD Section 7)
 * to the workspace on disk. This is the step that runs AFTER
 * StructuredAiResponseParser has produced a StructuredAiResponse and the chat UI
 * has decided to apply the model's proposed changes.
 *
 * This module owns the *application framework*: it iterates the operations in
 * order, enforces path safety, dispatches each operation to its per-type
 * handler, and collects a per-operation OperationOutcome so the caller can show
 * which changes applied and report failures clearly (PRD: "Failed operations are
 * reported clearly"). It never crashes on a bad operation — a failure is recorded
 * as an outcome and the remaining operations still run.
 *
 * Path safety (enforced for every operation before any I/O):
 *   - the operation `path` must be non-empty and RELATIVE (absolute paths and
 *     drive-rooted paths are rejected);
 *   - the resolved path must stay inside `workspaceRoot` — any path that escapes
 *     the root (e.g. via `..`) is rejected.
 * Use resolveSafePath() to perform this check; it returns the cleaned absolute
 * path on success or an empty string + reason on failure.
 *
 * Per-type handlers:
 *   - replace_file: IMPLEMENTED — overwrites the full contents of an EXISTING,
 *     non-directory file with the operation's content (UTF-8). Fails clearly if
 *     the target does not exist (use create_file for new files) or is a
 *     directory.
 *   - create_file: IMPLEMENTED — writes the operation's content (UTF-8) to a NEW
 *     file at the target path, creating any missing parent directories inside the
 *     workspace first. Fails clearly if the target already exists (use
 *     replace_file to overwrite) or is a directory.
 *   - delete_file: IMPLEMENTED — removes an EXISTING, non-directory file at the
 *     target path (op.content is ignored). Fails clearly if the target does not
 *     exist or is a directory (it never deletes whole folders).
 *   - patch_file: IMPLEMENTED — applies op.content (a unified diff) to an
 *     EXISTING, non-directory file. Each hunk's context (` `) and removed (`-`)
 *     lines must match the current file exactly; added (`+`) lines are inserted.
 *     If any hunk fails to match (or the diff is malformed) the file is left
 *     untouched and a clear failure is recorded. Fails clearly if the target does
 *     not exist (use create_file for new files) or is a directory.
 *   - update_workspace_document: IMPLEMENTED — writes op.content (UTF-8) as the
 *     full new contents of the workspace document at the target path. This is an
 *     UPSERT: it updates an existing document or creates it if missing (creating
 *     any missing parent directories inside the workspace first), unlike
 *     replace_file (requires the file to exist) and create_file (requires it to be
 *     absent). Fails clearly if the target is an existing directory.
 */
namespace AiOperationApplier {

// The result of attempting a single AiOperation.
struct OperationOutcome {
    // True only if the operation was carried out successfully.
    bool applied = false;

    // Echo of the operation that was attempted (for display/logging).
    QString type;
    QString path;

    // Human-readable detail: a success note when `applied`, otherwise the reason
    // the operation could not be applied. Never empty after an attempt.
    QString message;
};

// The aggregate result of applying every operation in a response, in order.
struct ApplyReport {
    QList<OperationOutcome> outcomes;

    // Number of operations that applied successfully / failed.
    int appliedCount() const;
    int failedCount() const;

    // True when every attempted operation applied (vacuously true when there
    // were no operations).
    bool allApplied() const;
};

// Validates `relativePath` against `workspaceRoot` and returns the cleaned,
// absolute on-disk path the operation should target.
//
// Returns an empty string and sets `*error` (when non-null) to a human-readable
// reason when the path is empty, absolute/drive-rooted, or escapes
// `workspaceRoot` (e.g. via `..`). On success `*error` is cleared. Performs no
// file I/O — it only resolves and range-checks the path.
QString resolveSafePath(const QString& workspaceRoot, const QString& relativePath,
                        QString* error = nullptr);

// Applies a single operation rooted at `workspaceRoot` and returns its outcome.
// Enforces path safety first, then dispatches on `op.type`. An unsupported or
// not-yet-implemented type yields a failed outcome (never throws, never exits).
OperationOutcome applyOne(const AiOperation& op, const QString& workspaceRoot);

// Applies every operation in `response.operations`, in order, rooted at
// `workspaceRoot`, and returns one OperationOutcome per operation. A failed
// operation does not stop the rest.
ApplyReport apply(const StructuredAiResponse& response, const QString& workspaceRoot);

}  // namespace AiOperationApplier
