#include "AiOperationApplier.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QStringList>

namespace AiOperationApplier {
namespace {

// Applies `diff` (a unified diff) to `original` and writes the patched text to
// `*result`. Returns true on success; on failure returns false, sets `*error`
// to a human-readable reason, and leaves `*result` unspecified.
//
// Each hunk header `@@ -oldStart[,oldCount] +newStart[,newCount] @@` locates the
// hunk against the ORIGINAL file by `oldStart` (1-based). Within a hunk, ` `
// context and `-` removed lines must match the original exactly; `+` lines are
// inserted. Any mismatch (or a malformed/empty diff) is a clear failure so the
// caller can leave the file untouched. A `\ No newline at end of file` marker
// drops the trailing newline from the output.
bool applyUnifiedDiff(const QString& original, const QString& diff,
                      QString* result, QString* error) {
    auto fail = [&](const QString& reason) -> bool {
        if (error) *error = reason;
        return false;
    };

    // Split the original into text lines, remembering a trailing newline so we
    // can restore the exact terminator after patching.
    bool hadTrailingNewline = original.endsWith(QLatin1Char('\n'));
    QStringList src = original.split(QLatin1Char('\n'));
    if (hadTrailingNewline && !src.isEmpty())
        src.removeLast();  // drop the empty element produced by the final '\n'

    QStringList diffLines = diff.split(QLatin1Char('\n'));
    // Drop the empty trailing element produced by the diff's own final newline,
    // so it is not mistaken for an empty context line at end of patch.
    if (diff.endsWith(QLatin1Char('\n')) && !diffLines.isEmpty())
        diffLines.removeLast();

    static const QRegularExpression hunkRe(
        QStringLiteral("^@@ -([0-9]+)(?:,[0-9]+)? \\+([0-9]+)(?:,[0-9]+)? @@"));

    QStringList out;
    int srcIndex = 0;  // 0-based index into src
    int i = 0;
    bool sawHunk = false;

    while (i < diffLines.size()) {
        const QString& line = diffLines.at(i);
        const QRegularExpressionMatch m = hunkRe.match(line);
        if (!m.hasMatch()) {
            // Before the first hunk, ignore preamble (file headers, blank lines).
            // Once hunks have started, any non-hunk line outside a body is stray.
            if (!sawHunk) { ++i; continue; }
            if (line.isEmpty()) { ++i; continue; }
            return fail(QStringLiteral("unexpected line in patch: %1").arg(line));
        }
        sawHunk = true;
        const int oldStart = m.captured(1).toInt();
        const int hunkSrc = oldStart > 0 ? oldStart - 1 : 0;
        if (hunkSrc < srcIndex)
            return fail(QStringLiteral("patch hunks are out of order"));
        if (hunkSrc > src.size())
            return fail(QStringLiteral("patch hunk starts past end of file"));
        // Copy unchanged original lines preceding this hunk.
        while (srcIndex < hunkSrc) {
            out.append(src.at(srcIndex));
            ++srcIndex;
        }
        ++i;  // move past the hunk header

        // Process the hunk body until the next hunk header or end of diff.
        while (i < diffLines.size()) {
            const QString& body = diffLines.at(i);
            if (hunkRe.match(body).hasMatch()) break;
            if (body.isEmpty()) {
                // A bare empty line stands for an empty context line whose
                // leading space was stripped (some tools/JSON do this).
                if (srcIndex >= src.size() || !src.at(srcIndex).isEmpty())
                    return fail(QStringLiteral("patch context mismatch at line %1")
                                    .arg(srcIndex + 1));
                out.append(QString());
                ++srcIndex;
                ++i;
                continue;
            }
            const QChar tag = body.at(0);
            const QString text = body.mid(1);
            if (tag == QLatin1Char(' ')) {
                if (srcIndex >= src.size() || src.at(srcIndex) != text)
                    return fail(QStringLiteral("patch context mismatch at line %1")
                                    .arg(srcIndex + 1));
                out.append(text);
                ++srcIndex;
            } else if (tag == QLatin1Char('-')) {
                if (srcIndex >= src.size() || src.at(srcIndex) != text)
                    return fail(QStringLiteral("patch removal mismatch at line %1")
                                    .arg(srcIndex + 1));
                ++srcIndex;
            } else if (tag == QLatin1Char('+')) {
                out.append(text);
            } else if (tag == QLatin1Char('\\')) {
                // "\ No newline at end of file" — output ends without a newline.
                hadTrailingNewline = false;
            } else {
                return fail(QStringLiteral("unrecognised patch line: %1").arg(body));
            }
            ++i;
        }
    }

    if (!sawHunk)
        return fail(QStringLiteral("patch contains no hunks"));

    // Append any remaining unchanged original lines.
    while (srcIndex < src.size()) {
        out.append(src.at(srcIndex));
        ++srcIndex;
    }

    QString patched = out.join(QLatin1Char('\n'));
    if (hadTrailingNewline)
        patched.append(QLatin1Char('\n'));
    if (result) *result = patched;
    if (error) error->clear();
    return true;
}

}  // namespace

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

    // patch_file: apply op.content (a unified diff) to an EXISTING file. The
    // file must already exist (creating a new file is create_file's job) and
    // must not be a directory. If any hunk fails to match the current contents
    // the file is left untouched and a clear failure is recorded.
    if (op.type == QString::fromLatin1(AiOperationKind::PatchFile)) {
        const QFileInfo info(resolved);
        if (!info.exists()) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("patch_file target does not exist: %1").arg(op.path);
            return outcome;
        }
        if (info.isDir()) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("patch_file target is a directory: %1").arg(op.path);
            return outcome;
        }

        QFile in(resolved);
        if (!in.open(QIODevice::ReadOnly)) {
            outcome.applied = false;
            outcome.message = QStringLiteral("could not open file for reading: %1 (%2)")
                                  .arg(op.path, in.errorString());
            return outcome;
        }
        const QString original = QString::fromUtf8(in.readAll());
        in.close();

        QString patched;
        QString diffError;
        if (!applyUnifiedDiff(original, op.content, &patched, &diffError)) {
            outcome.applied = false;
            outcome.message =
                QStringLiteral("could not apply patch to %1: %2").arg(op.path, diffError);
            return outcome;
        }

        QFile out(resolved);
        if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            outcome.applied = false;
            outcome.message = QStringLiteral("could not open file for writing: %1 (%2)")
                                  .arg(op.path, out.errorString());
            return outcome;
        }
        const QByteArray bytes = patched.toUtf8();
        const qint64 written = out.write(bytes);
        out.close();
        if (written != bytes.size()) {
            outcome.applied = false;
            outcome.message = QStringLiteral("failed to write file: %1").arg(op.path);
            return outcome;
        }

        outcome.applied = true;
        outcome.message = QStringLiteral("patched file: %1").arg(op.path);
        return outcome;
    }

    // update_workspace_document: write op.content as the full new contents of the
    // workspace document at the target path. Unlike replace_file (which requires
    // the file to already exist) and create_file (which requires it to be absent),
    // this is an UPSERT: it updates an existing document or creates it if missing,
    // creating any missing parent directories inside the workspace first. The
    // target must not be an existing directory.
    if (op.type == QString::fromLatin1(AiOperationKind::UpdateWorkspaceDocument)) {
        const QFileInfo info(resolved);
        if (info.exists() && info.isDir()) {
            outcome.applied = false;
            outcome.message = QStringLiteral(
                "update_workspace_document target is a directory: %1").arg(op.path);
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

        const bool existed = info.exists();
        QFile file(resolved);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            outcome.applied = false;
            outcome.message = QStringLiteral("could not open document for writing: %1 (%2)")
                                  .arg(op.path, file.errorString());
            return outcome;
        }
        const QByteArray bytes = op.content.toUtf8();
        const qint64 written = file.write(bytes);
        file.close();
        if (written != bytes.size()) {
            outcome.applied = false;
            outcome.message = QStringLiteral("failed to write document: %1").arg(op.path);
            return outcome;
        }

        outcome.applied = true;
        outcome.message = existed
            ? QStringLiteral("updated workspace document: %1").arg(op.path)
            : QStringLiteral("created workspace document: %1").arg(op.path);
        return outcome;
    }

    // No per-type handler matched a supported kind — this should not happen since
    // isSupported() gated the switch above, but record a clear failure rather than
    // silently doing nothing.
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
