#pragma once

#include <QString>
#include <QByteArray>
#include <QVector>

/**
 * WorkspaceSnapshot
 * -----------------
 * In-memory model + JSON schema for a point-in-time capture of the whole
 * multi-document workspace (PRD Section 8). This is ONLY the serializable data
 * model and its (de)serialization — capturing it from a live MainWindow,
 * snapshotting after chat messages/actions, and restoring/reverting are separate
 * tasks that build on this type.
 *
 * It generalizes the existing per-canvas snapshot (a single
 * DiagramSerializer::serialize() string used by undo/redo and the chat timeline)
 * to the FULL workspace: the set of open documents, which one is active, and each
 * document's file path / type / serialized content / unsaved-changes state. The
 * per-document `content` is exactly the two-section string produced by
 * DiagramSerializer::serialize() and consumed by DiagramSerializer::deserialize()
 * / DiagramCanvas::restoreFromSnapshot(), so restoring a workspace reuses the
 * already-tested canvas (de)serialization.
 *
 * ----------------------------------------------------------------------------
 * WORKSPACE SNAPSHOT JSON FORMAT (UTF-8)
 * ----------------------------------------------------------------------------
 *   {
 *     "activeDocumentIndex": 0,        // index into "documents"; -1 if none active
 *     "documents": [
 *       {
 *         "filePath": "",              // saved path; "" for a never-saved document
 *         "diagramType": 0,            // DiagramType enum value as integer
 *         "modified": true,            // had unsaved changes when captured
 *         "content": "@startuml ..."   // DiagramSerializer::serialize() of the canvas
 *       }
 *     ]
 *   }
 *
 * Field rules / parsing:
 *   - Parsing is LENIENT, mirroring Settings/TechManifest: missing fields fall
 *     back to their defaults, unknown fields are ignored, and a non-object
 *     document entry is skipped. An empty document `{}` parses to an empty
 *     workspace (no documents, activeDocumentIndex == -1).
 *   - "diagramType" is stored as a raw int (the DiagramType enum value), matching
 *     the on-disk file format; it is NOT range-checked here so future enum values
 *     round-trip.
 *   - "activeDocumentIndex" is clamped on parse to [-1, documents.size()-1]; an
 *     out-of-range or missing value becomes -1 (no active document) or, when at
 *     least one document is present and the stored index is otherwise valid, the
 *     stored value.
 *   - A document whose root is not a JSON object is treated as a parse failure:
 *     fromJson() returns an EMPTY snapshot and sets `error` (so callers can
 *     distinguish "corrupt" from "absent" and recover gracefully).
 */

// One open document within a workspace snapshot.
struct DocumentSnapshot {
    // The document's saved file path, or empty for a never-saved document.
    QString filePath;

    // The document's DiagramType, stored as the raw enum integer.
    int diagramType = 0;

    // Whether the document had unsaved changes when the snapshot was captured.
    bool modified = false;

    // The serialized canvas: the two-section string produced by
    // DiagramSerializer::serialize() (PlantUML + "---STYLE---" + authoritative
    // YAML). Restoring feeds this straight to deserialize()/restoreFromSnapshot().
    QString content;
};

class WorkspaceSnapshot {
public:
    // The open documents, in tab order.
    QVector<DocumentSnapshot> documents;

    // Index into `documents` of the active/selected document, or -1 when none is
    // active (e.g. an empty workspace, or a non-document tab is selected).
    int activeDocumentIndex = -1;

    // True when there are no documents in this snapshot.
    bool isEmpty() const { return documents.isEmpty(); }

    // Serialize to a pretty-printed JSON document matching the format above.
    QByteArray toJson() const;

    // Parse a workspace snapshot from raw JSON bytes (see the format above).
    // Lenient about missing/unknown fields (each falls back to its default) and
    // skips malformed document entries. On a hard parse error or a non-object
    // root, returns an EMPTY snapshot and, if `error` is non-null, sets it to a
    // human-readable message (empty on success).
    static WorkspaceSnapshot fromJson(const QByteArray& json, QString* error = nullptr);
};
