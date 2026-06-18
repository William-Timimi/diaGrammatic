#include "TechManifest.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>
#include <QFile>
#include <QSet>

TechManifest TechManifest::fromJson(const QByteArray& json, QString* error) {
    TechManifest manifest;
    QStringList problems;

    QJsonParseError parseError{};
    const QJsonDocument doc = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (error) *error = QStringLiteral("Invalid JSON: %1").arg(parseError.errorString());
        return manifest;
    }
    if (!doc.isObject()) {
        if (error) *error = QStringLiteral("Manifest root is not a JSON object.");
        return manifest;
    }

    const QJsonValue techs = doc.object().value(QStringLiteral("technologies"));
    if (!techs.isArray()) {
        if (error) *error = QStringLiteral("Manifest \"technologies\" is missing or not an array.");
        return manifest;
    }

    QSet<QString> seenIds;
    const QJsonArray arr = techs.toArray();
    for (int i = 0; i < arr.size(); ++i) {
        const QJsonValue v = arr.at(i);
        if (!v.isObject()) {
            problems << QStringLiteral("entry %1: not an object (skipped)").arg(i);
            continue;
        }
        const QJsonObject o = v.toObject();
        TechEntry e;
        e.id = o.value(QStringLiteral("id")).toString().trimmed();
        e.name = o.value(QStringLiteral("name")).toString().trimmed();
        e.category = o.value(QStringLiteral("category")).toString().trimmed();
        e.logo = o.value(QStringLiteral("logo")).toString().trimmed();

        if (e.id.isEmpty() || e.name.isEmpty() || e.category.isEmpty()) {
            problems << QStringLiteral("entry %1: missing required id/name/category (skipped)").arg(i);
            continue;
        }
        if (seenIds.contains(e.id)) {
            problems << QStringLiteral("entry %1: duplicate id \"%2\" (skipped)").arg(i).arg(e.id);
            continue;
        }
        seenIds.insert(e.id);
        manifest.m_entries.append(e);
    }

    if (error) *error = problems.join(QStringLiteral("; "));
    return manifest;
}

TechManifest TechManifest::fromFile(const QString& path, QString* error) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error) *error = QStringLiteral("Cannot open manifest file: %1").arg(path);
        return TechManifest();
    }
    const QByteArray data = file.readAll();
    file.close();
    return fromJson(data, error);
}

QString TechManifest::shippedAssetPrefix() {
    // The candidate manifest locations share the same "assets/tech_manifest.json"
    // suffix; the prefix is whatever precedes it (e.g. "", "../", "../../").
    static const QStringList candidates = {
        QStringLiteral("assets/tech_manifest.json"),
        QStringLiteral("../assets/tech_manifest.json"),
        QStringLiteral("../../assets/tech_manifest.json"),
    };
    const QString suffix = QStringLiteral("assets/tech_manifest.json");
    for (const QString& c : candidates) {
        if (QFile::exists(c)) {
            QString prefix = c;
            prefix.chop(suffix.size());
            return prefix;
        }
    }
    return QString();
}

QString TechManifest::shippedManifestPath() {
    static const QStringList candidates = {
        QStringLiteral("assets/tech_manifest.json"),
        QStringLiteral("../assets/tech_manifest.json"),
        QStringLiteral("../../assets/tech_manifest.json"),
    };
    for (const QString& c : candidates) {
        if (QFile::exists(c)) return c;
    }
    return QString();
}

TechManifest TechManifest::loadShipped(QString* error) {
    const QString path = shippedManifestPath();
    if (path.isEmpty()) {
        if (error) *error = QStringLiteral("Could not locate assets/tech_manifest.json.");
        return TechManifest();
    }
    return fromFile(path, error);
}

QStringList TechManifest::categories() const {
    QStringList ordered;
    QSet<QString> seen;
    for (const TechEntry& e : m_entries) {
        if (!seen.contains(e.category)) {
            seen.insert(e.category);
            ordered.append(e.category);
        }
    }
    return ordered;
}

QList<TechEntry> TechManifest::entriesInCategory(const QString& category) const {
    QList<TechEntry> result;
    for (const TechEntry& e : m_entries) {
        if (e.category == category) result.append(e);
    }
    return result;
}

const TechEntry* TechManifest::entryById(const QString& id) const {
    for (const TechEntry& e : m_entries) {
        if (e.id == id) return &e;
    }
    return nullptr;
}
