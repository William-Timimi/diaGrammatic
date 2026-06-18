#include "AiOperationApplier.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>

namespace AiOperationApplier {

int ApplyReport::appliedCount() const {
    int n = 0;
    for (const OperationOutcome& o : outcomes) {
        if (o.applied) ++n;
    }
    return n;
}

int ApplyReport::failedCount() const {
    return static_cast<int>(outcomes.size()) - appliedCount();
}

bool ApplyReport::allApplied() const {
    for (const OperationOutcome& o : outcomes) {
        if (!o.applied) return false;
    }
    return true;
}

QString resolveSafePath(const QString& workspaceRoot, const QString& relativePath,
                        QString* error) {
    auto fail = [&](const QString& reason) -> QString {
        if (error) *error = reason;
        return QString();
    };

    if (relativePath.isEmpty()) {
        return fail(QStringLiteral("operation has no path"));
    }

    // Reject absolute and drive-rooted paths outright — the prompt requires
    // relative paths, and an absolute path could target anywhere on disk.
    const QString normalized = QDir::fromNativeSeparators(relativePath);
    if (QDir::isAbsolutePath(normalized) || normalized.startsWith(QLatin1Char('/'))) {
        return fail(QStringLiteral("path must be relative, not absolute: %1").arg(relativePath));
    }

    const QDir root(workspaceRoot);
    const QString rootClean = QDir::cleanPath(root.absolutePath());

    // Resolve the relative path against the root and clean out any `.`/`..`.
    const QString candidate = QDir::cleanPath(root.absoluteFilePath(normalized));

    // The resolved path must stay inside the workspace root. Compare on a path
    // boundary so a sibling like "<root>-evil" cannot masquerade as inside.
    if (candidate != rootClean
        && !candidate.startsWith(rootClean + QLatin1Char('/'))) {
        return fail(QStringLiteral("path escapes the workspace: %1").arg(relativePath));
    }

    if (error) error->clear();
    return candidate;
}

OperationOutcome applyOne(const AiOperation& op, const QString& workspaceRoot) {
    OperationOutcome outcome;
    outcome.type = op.type;
    outcome.path = op.path;

    if (!op.isSupported()) {
        outcome.applied = false;
        outcome.message = QStringLiteral("unsupported operation type: '%1'").arg(op.type);
        return outcome;
    }

    // delete_file is the only kind that targets a path without needing content;
    // every other kind requires a path. Path safety is enforced for all kinds.
    QString pathError;
    const QString resolved = resolveSafePath(workspaceRoot, op.path, &pathError);
    if (resolved.isEmpty()) {
        outcome.applied = false;
        outcome.message = pathError;
        return outcome;
    }

    // replace_file: overwrite the full contents of an EXISTING file with
    // op.content. The file must already exist (creating a new file is the
    // separate create_file operation) and must not be a directory.
    if (op.type == QString::fromLatin1(AiOperationKind::ReplaceFile)) {
        const QFileInfo info(resolved);
        if (!info.exists()) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("replace_file target does not exist: %1").arg(op.path);
            return outcome;
        }
        if (info.isDir()) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("replace_file target is a directory: %1").arg(op.path);
            return outcome;
        }

        QFile file(resolved);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            outcome.applied = false;
            outcome.message = QStringLiteral("could not open file for writing: %1 (%2)")
                                  .arg(op.path, file.errorString());
            return outcome;
        }
        const QByteArray bytes = op.content.toUtf8();
        const qint64 written = file.write(bytes);
        file.close();
        if (written != bytes.size()) {
            outcome.applied = false;
            outcome.message = QStringLiteral("failed to write file: %1").arg(op.path);
            return outcome;
        }

        outcome.applied = true;
        outcome.message = QStringLiteral("replaced file: %1").arg(op.path);
        return outcome;
    }

    // create_file: write op.content to a NEW file at the target path. The file
    // must NOT already exist (overwriting an existing file is replace_file's job)
    // and the target must not be an existing directory. Any missing parent
    // directories inside the workspace are created first.
    if (op.type == QString::fromLatin1(AiOperationKind::CreateFile)) {
        const QFileInfo info(resolved);
        if (info.exists()) {
            outcome.applied = false;
            outcome.message = info.isDir()
                ? QStringLiteral("create_file target is a directory: %1").arg(op.path)
                : QStringLiteral("create_file target already exists: %1").arg(op.path);
            return outcome;
        }

        // Ensure the parent directory exists (still inside the workspace, since
        // resolveSafePath already confirmed the resolved path stays in root).
        const QDir parent = info.dir();
        if (!parent.exists() && !parent.mkpath(QStringLiteral("."))) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("could not create parent directory for: %1").arg(op.path);
            return outcome;
        }

        QFile file(resolved);
        if (!file.open(QIODevice::WriteOnly | QIODevice::NewOnly)) {
            outcome.applied = false;
            outcome.message = QStringLiteral("could not create file: %1 (%2)")
                                  .arg(op.path, file.errorString());
            return outcome;
        }
        const QByteArray bytes = op.content.toUtf8();
        const qint64 written = file.write(bytes);
        file.close();
        if (written != bytes.size()) {
            outcome.applied = false;
            outcome.message = QStringLiteral("failed to write file: %1").arg(op.path);
            return outcome;
        }

        outcome.applied = true;
        outcome.message = QStringLiteral("created file: %1").arg(op.path);
        return outcome;
    }

    // delete_file: remove an EXISTING file at the target path. The file must
    // already exist (deleting something absent is a clear failure, not a silent
    // no-op) and must not be a directory (this operation deletes files, never
    // whole folders). op.content is ignored.
    if (op.type == QString::fromLatin1(AiOperationKind::DeleteFile)) {
        const QFileInfo info(resolved);
        if (!info.exists()) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("delete_file target does not exist: %1").arg(op.path);
            return outcome;
        }
        if (info.isDir()) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("delete_file target is a directory: %1").arg(op.path);
            return outcome;
        }

        QFile file(resolved);
        if (!file.remove()) {
            outcome.applied = false;
            outcome.message = QStringLiteral("could not delete file: %1 (%2)")
                                  .arg(op.path, file.errorString());
            return outcome;
        }

        outcome.applied = true;
        outcome.message = QStringLiteral("deleted file: %1").arg(op.path);
        return outcome;
    }

    // The remaining per-type handlers (patch_file / update_workspace_document)
    // are implemented by their own later Section 7 tasks. Until then, record a
    // clear failure rather than silently doing nothing or touching the disk.
    outcome.applied = false;
    outcome.message = QStringLiteral("operation '%1' is not yet implemented").arg(op.type);
    return outcome;
}

ApplyReport apply(const StructuredAiResponse& response, const QString& workspaceRoot) {
    ApplyReport report;
    report.outcomes.reserve(response.operations.size());
    for (const AiOperation& op : response.operations) {
        report.outcomes.append(applyOne(op, workspaceRoot));
    }
    return report;
}

}  // namespace AiOperationApplier
