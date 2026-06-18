#include "StructuredAiResponseParser.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>

namespace {

// Strips a single surrounding Markdown code fence (```json … ``` or ``` … ```)
// if the trimmed text is wrapped in one; otherwise returns the trimmed text
// unchanged. Models occasionally fence their JSON despite being told not to.
QString stripCodeFence(const QString& raw) {
    QString s = raw.trimmed();
    if (!s.startsWith(QStringLiteral("```"))) {
        return s;
    }
    // Drop the opening fence line (``` optionally followed by a language tag).
    const int firstNewline = s.indexOf(QLatin1Char('\n'));
    if (firstNewline < 0) {
        return s;  // Just a fence with no body; let the parser report the error.
    }
    s = s.mid(firstNewline + 1);
    // Drop a trailing closing fence if present.
    const int lastFence = s.lastIndexOf(QStringLiteral("```"));
    if (lastFence >= 0) {
        s = s.left(lastFence);
    }
    return s.trimmed();
}

}  // namespace

namespace StructuredAiResponseParser {

bool parse(const QString& raw, StructuredAiResponse* out, QString* error) {
    if (error) error->clear();
    StructuredAiResponse result;
    if (out) *out = result;

    const QString cleaned = stripCodeFence(raw);
    if (cleaned.isEmpty()) {
        if (error) *error = QStringLiteral("AI response was empty");
        return false;
    }

    QJsonParseError parseError{};
    const QJsonDocument doc = QJsonDocument::fromJson(cleaned.toUtf8(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (error) *error = QStringLiteral("Invalid AI JSON: %1").arg(parseError.errorString());
        return false;
    }
    if (!doc.isObject()) {
        if (error) *error = QStringLiteral("AI response root is not a JSON object");
        return false;
    }

    const QJsonObject root = doc.object();

    // message: optional string (an answer with no message is unusual but valid).
    result.message = root.value(QStringLiteral("message")).toString();

    // summary: optional string.
    result.summary = root.value(QStringLiteral("summary")).toString();

    // warnings: optional array of strings; non-string entries are skipped.
    const QJsonValue warningsVal = root.value(QStringLiteral("warnings"));
    if (warningsVal.isArray()) {
        const QJsonArray warnings = warningsVal.toArray();
        for (const QJsonValue& w : warnings) {
            if (w.isString()) {
                result.warnings.append(w.toString());
            }
        }
    } else if (!warningsVal.isUndefined() && !warningsVal.isNull()) {
        if (error) *error = QStringLiteral("\"warnings\" must be an array");
        return false;
    }

    // operations: optional array of objects; each is validated.
    const QJsonValue opsVal = root.value(QStringLiteral("operations"));
    if (!opsVal.isUndefined() && !opsVal.isNull()) {
        if (!opsVal.isArray()) {
            if (error) *error = QStringLiteral("\"operations\" must be an array");
            return false;
        }
        const QJsonArray ops = opsVal.toArray();
        for (int i = 0; i < ops.size(); ++i) {
            const QJsonValue opVal = ops.at(i);
            if (!opVal.isObject()) {
                if (error) *error = QStringLiteral("Operation %1 is not an object").arg(i);
                return false;
            }
            const QJsonObject opObj = opVal.toObject();
            const QString type = opObj.value(QStringLiteral("type")).toString();
            const QString path = opObj.value(QStringLiteral("path")).toString();
            const QString content = opObj.value(QStringLiteral("content")).toString();

            if (type.isEmpty()) {
                if (error) *error = QStringLiteral("Operation %1 is missing a \"type\"").arg(i);
                return false;
            }
            if (!AiOperationKind::isSupported(type)) {
                if (error) *error = QStringLiteral("Operation %1 has unsupported type \"%2\"").arg(i).arg(type);
                return false;
            }
            if (path.isEmpty()) {
                if (error) *error = QStringLiteral("Operation %1 (%2) is missing a \"path\"").arg(i).arg(type);
                return false;
            }
            // Every kind except delete_file needs content.
            if (type != QString::fromLatin1(AiOperationKind::DeleteFile) && content.isEmpty()) {
                if (error) *error = QStringLiteral("Operation %1 (%2) is missing \"content\"").arg(i).arg(type);
                return false;
            }

            result.operations.append(AiOperation(type, path, content));
        }
    }

    if (out) *out = result;
    return true;
}

}  // namespace StructuredAiResponseParser
