#pragma once

#include "DiagramComponent.h"

class QSvgRenderer;

/**
 * TechLogoComponent
 * -----------------
 * A single technology logo placed on a Tech Stack board (DiagramType::
 * TechStackDiagram, see TechStackCanvas). It is NOT a UML shape: it just renders
 * a technology's LOCAL logo (an SVG from assets/tech_logos/, referenced by the
 * tech manifest) with the technology's display name as a label beneath it.
 *
 * Each logo on the board corresponds to a ticked technology checkbox in the
 * grouped tech-stack palette (ComponentPalette::updateTechStack). The component
 * stores the technology's stable manifest id (techId()) so the canvas can find
 * and remove the matching logo when its checkbox is unticked.
 *
 * Data model:
 *   - techId()   the manifest `id` (e.g. "react", "aws_lambda"); the stable key
 *                used to match a logo to its checkbox. Persisted via toText().
 *   - logoPath() the repo-relative logo asset path from the manifest (e.g.
 *                "assets/tech_logos/react.svg"). Resolved for rendering against
 *                TechManifest::shippedAssetPrefix() when the bare path does not
 *                exist relative to the current working directory.
 *   - name()     the technology display name (base-class field), drawn as a
 *                label beneath the logo. Persisted via toText().
 *   - label()    an OPTIONAL, user-supplied single-line text label associated
 *                with this technology (e.g. "primary DB", "v18"). Empty by
 *                default; when set it is drawn in a smaller grey font beneath the
 *                name. Edited through the generic property editor (which shows
 *                toText()/fromText()). Persisted via toText().
 *
 * Defaults (constructor): name "Technology", size 120x120, no logo (renders a
 * placeholder rounded square + name until setLogoPath() is given a valid SVG),
 * empty label.
 *
 * Serialization (relies on DiagramComponent::toYAML(), which base64-encodes
 * toText()):
 *   - toText():   "tech_id: <id>\nlogo: <repo-relative path>\nlabel: <label>\n
 *                 name: <display>" (name LAST; the parser tolerates extra lines
 *                 after it; label may be empty).
 *   - fromText(): parses the "tech_id:"/"logo:"/"label:"/"name:" lines and
 *                 applies them (rebuilding the SVG renderer), then repaints and
 *                 emits componentChanged().
 *   - toPlantUML(): a one-line readable comment, "' tech <name> (<id>)\n"
 *                 (export only; ignored on load).
 */
class TechLogoComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a default tech logo (name "Technology", size 120x120, no logo).
    explicit TechLogoComponent(QGraphicsItem* parent = nullptr);
    ~TechLogoComponent() override;

    // Returns ComponentType::TechLogo.
    ComponentType componentType() const override { return ComponentType::TechLogo; }

    // The manifest id of the technology this logo represents (stable key).
    QString techId() const { return m_techId; }
    // Sets the manifest id. Emits componentChanged() if changed.
    void setTechId(const QString& id);

    // The repo-relative logo asset path (as stored in the manifest), or empty.
    QString logoPath() const { return m_logoPath; }
    // Sets the logo asset path and (re)builds the SVG renderer used to draw it.
    // An empty/invalid path leaves the component drawing its name-only
    // placeholder. Repaints and emits componentChanged().
    void setLogoPath(const QString& path);

    // The optional user-supplied text label for this technology, or empty.
    QString label() const { return m_label; }
    // Sets the optional text label (drawn beneath the name when non-empty).
    // Repaints and emits componentChanged() if changed.
    void setLabel(const QString& label);

    // Draws the SVG logo centred in the upper square area (or a placeholder
    // rounded square if no valid SVG), the name label beneath, and the standard
    // selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns the one-line readable comment (see class comment). Export only.
    QString toPlantUML() const override;

    // Returns "tech_id: <id>\nlogo: <path>\nname: <name>" (name last).
    QString toText() const override;

    // Parses the "tech_id:"/"logo:"/"name:" lines and applies them (rebuilding
    // the renderer for the logo path). Repaints + emits componentChanged().
    void fromText(const QString& text) override;

private:
    // (Re)creates m_renderer from m_logoPath, resolving the path against the
    // shipped asset prefix when the bare path is not found. Sets m_renderer to
    // nullptr when no valid SVG can be loaded.
    void rebuildRenderer();

    QString m_techId;          // Manifest id (stable key).
    QString m_logoPath;        // Repo-relative logo asset path, or empty.
    QString m_label;           // Optional user-supplied text label, or empty.
    QSvgRenderer* m_renderer;  // Cached SVG renderer for m_logoPath (may be null).
};
