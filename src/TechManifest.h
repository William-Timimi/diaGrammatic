#pragma once

#include <QString>
#include <QStringList>
#include <QList>

/**
 * TechManifest
 * ------------
 * Data-driven catalogue of the technologies that can be placed on a Tech Stack
 * diagram (DiagramType::TechStackDiagram). It is the single source of truth that
 * maps a technology to its display name, its category (the grouping shown in the
 * left toolbar), and the LOCAL logo asset used to render it. Nothing else in the
 * app should hardcode the technology list; it all flows from a parsed manifest.
 *
 * The manifest is loaded from a JSON document (file or in-memory bytes). The
 * canonical instance ships in the repository as `assets/tech_manifest.json`.
 *
 * ----------------------------------------------------------------------------
 * MANIFEST JSON FORMAT (UTF-8)
 * ----------------------------------------------------------------------------
 *   {
 *     "technologies": [
 *       {
 *         "id":       "react",                       // unique, lowercase snake_case
 *         "name":     "React",                       // human display name
 *         "category": "Frontend libraries/frameworks", // grouping label
 *         "logo":     "assets/tech_logos/react.svg"  // repo-relative logo path
 *       },
 *       ...
 *     ]
 *   }
 *
 * Field rules:
 *   - "id"       REQUIRED, must be non-empty and unique within the manifest.
 *                Used as a stable key (e.g. by future save/load and toolbar code).
 *   - "name"     REQUIRED, non-empty. Shown to the user.
 *   - "category" REQUIRED, non-empty. Entries are grouped under this label; the
 *                first time a category is seen fixes its order in categories().
 *   - "logo"     OPTIONAL. A repo-relative path (lowercase snake_case filename,
 *                preferably SVG). The manifest does NOT require the file to exist
 *                on disk — wiring the logo assets is a separate task. Missing or
 *                empty "logo" yields an empty TechEntry::logo.
 *
 * Parsing is lenient about extra/unknown fields (ignored) but strict about the
 * required ones: an entry missing a required field, or with a duplicate id, is
 * skipped and recorded in the error string (the rest of the manifest still
 * loads). A document that is not an object, or whose "technologies" is not an
 * array, produces an empty manifest and a non-empty error.
 */

// One technology entry from the manifest.
struct TechEntry {
    QString id;        // unique, lowercase snake_case key (e.g. "aws_lambda")
    QString name;      // display name (e.g. "AWS Lambda")
    QString category;  // grouping label (e.g. "AWS")
    QString logo;      // repo-relative logo path, or empty if none provided
};

class TechManifest {
public:
    // Parse a manifest from raw JSON bytes (see the format above). On a parse
    // error or malformed top-level shape, returns an empty manifest. If `error`
    // is non-null it is set to a human-readable message (empty on full success;
    // also populated with per-entry warnings when some entries were skipped).
    static TechManifest fromJson(const QByteArray& json, QString* error = nullptr);

    // Load and parse the manifest at `path`. If the file cannot be opened,
    // returns an empty manifest and (if `error` is non-null) an explanatory
    // message. Otherwise behaves exactly like fromJson() on the file contents.
    static TechManifest fromFile(const QString& path, QString* error = nullptr);

    // Resolve the location of the canonical, shipped manifest
    // (`assets/tech_manifest.json`) relative to the process working directory.
    // The app may run from the repo root or from `build_app/`, so this probes a
    // few likely relative locations and returns the first that exists, or an
    // empty string if none is found.
    static QString shippedManifestPath();

    // Convenience: locate (via shippedManifestPath()) and parse the canonical
    // manifest. If it cannot be located, returns an empty manifest and (if
    // `error` is non-null) an explanatory message; otherwise behaves like
    // fromFile() on the located path. Logo paths in the result remain
    // repo-relative, resolved against the same directory the manifest was found
    // in (see shippedAssetPrefix()).
    static TechManifest loadShipped(QString* error = nullptr);

    // The directory prefix that should be prepended to a manifest's repo-relative
    // `logo` paths so they resolve from the current working directory. Empty when
    // the manifest sits directly under the working dir, "../" when it is one
    // level up, etc. Returns an empty string if the manifest cannot be located.
    static QString shippedAssetPrefix();

    // All entries, in the order they appear in the manifest.
    const QList<TechEntry>& entries() const { return m_entries; }

    // Distinct category labels in first-seen order (the order they should appear
    // as sections in the left toolbar).
    QStringList categories() const;

    // All entries whose category equals `category`, in manifest order.
    QList<TechEntry> entriesInCategory(const QString& category) const;

    // The entry with the given id, or nullptr if none. The pointer is valid for
    // the lifetime of this manifest (points into entries()).
    const TechEntry* entryById(const QString& id) const;

    // Number of entries / whether the manifest has none.
    int count() const { return m_entries.size(); }
    bool isEmpty() const { return m_entries.isEmpty(); }

private:
    QList<TechEntry> m_entries;
};
