#include "WorkspaceSnapshot.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>

QByteArray WorkspaceSnapshot::toJson() const {
    QJsonArray docs;
    for (const DocumentSnapshot& d : documents) {
        QJsonObject obj;
        obj["filePath"] = d.filePath;
        obj["diagramType"] = d.diagramType;
        obj["modified"] = d.modified;
        obj["content"] = d.content;
        docs.append(obj);
    }

    QJsonObject root;
    root["activeDocumentIndex"] = activeDocumentIndex;
    root["documents"] = docs;

    return QJsonDocument(root).toJson(QJsonDocument::Indented);
}

WorkspaceSnapshot WorkspaceSnapshot::fromJson(const QByteArray& json, QString* error) {
    WorkspaceSnapshot snapshot;  // starts empty
    if (error) error->clear();

    QJsonParseError parseError{};
    const QJsonDocument doc = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (error) *error = QStringLiteral("Invalid workspace snapshot JSON: %1").arg(parseError.errorString());
        return snapshot;
    }
    if (!doc.isObject()) {
        if (error) *error = QStringLiteral("Workspace snapshot root is not a JSON object");
        return snapshot;
    }

    const QJsonObject root = doc.object();

    const QJsonArray docs = root.value("documents").toArray();
    for (const QJsonValue& v : docs) {
        if (!v.isObject())
            continue;  // skip malformed entries leniently
        const QJsonObject obj = v.toObject();
        DocumentSnapshot d;
        d.filePath = obj.value("filePath").toString();
        d.diagramType = obj.value("diagramType").toInt(0);
        d.modified = obj.value("modified").toBool(false);
        d.content = obj.value("content").toString();
        snapshot.documents.append(d);
    }

    // Clamp the active index to [-1, size-1]; anything out of range (or a
    // missing value) collapses to -1 (no active document).
    int active = root.value("activeDocumentIndex").toInt(-1);
    if (active < 0 || active >= snapshot.documents.size()) {
        active = -1;
    }
    snapshot.activeDocumentIndex = active;

    return snapshot;
}
