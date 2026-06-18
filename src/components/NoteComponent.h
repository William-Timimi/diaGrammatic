#pragma once

#include "DiagramComponent.h"

/**
 * NoteComponent
 *
 * A free-text annotation note, valid in any diagram type (the UML "note" /
 * comment box). It is drawn as a rectangle with a folded top-right corner
 * ("dog-ear") containing the note's text.
 *
 * The note's body text is stored in the base-class comment field (m_comment) so
 * that it flows into prompt generation as the note's description; the display
 * name is fixed to "Note". The property editor edits a note through the generic
 * text editor, which shows toText() (the raw body) and writes edits back via
 * fromText().
 *
 * Defaults (constructor): name "Note", size 170x90, background #FFF9C4 (pale
 * yellow sticky-note colour), empty body.
 *
 * Rendering: paint() draws the dog-eared rectangle filled with the background
 *   colour and the word-wrapped body text inset by 6px, then the standard blue
 *   selection frame.
 *
 * Serialization formats:
 *   - toPlantUML(): a floating note block:
 *       "note as <alias>\n<body>\nend note\n"
 *     where <alias> is the component id with non-alphanumeric characters removed
 *     (or "N" if that is empty). Readable export only.
 *   - toText():     the raw body text verbatim (may be empty or multi-line).
 *   - fromText():   stores the given text verbatim as the body. Repaints and
 *                   emits componentChanged().
 */
class NoteComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs an empty note. Sets name "Note", background #FFF9C4, size 170x90.
    explicit NoteComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::Note.
    ComponentType componentType() const override { return ComponentType::Note; }

    // Draws the dog-eared note box with its word-wrapped body, then the selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns the floating-note PlantUML block (see class comment).
    QString toPlantUML() const override;

    // Returns the note body text verbatim (the editable content).
    QString toText() const override;

    // Stores the given text verbatim as the note body, repaints, and emits
    // componentChanged().
    void fromText(const QString& text) override;
};
