#pragma once

#include "DiagramComponent.h"

/**
 * PackageComponent
 *
 * A UML package / namespace box (used mainly in class and component diagrams).
 * It is a labelled visual container drawn as a rectangle with a small "tab" in
 * the top-left corner holding the package name.
 *
 * NOTE: this is a passive visual node, NOT the interactive grouping frame. To
 * group items spatially (auto-size around a selection, move members together),
 * use the Group tool instead (see GroupComponent / DiagramCanvas group mode).
 *
 * Defaults (constructor): name "Package", size 220x150, background #EEF2F8
 *   (pale blue-grey).
 *
 * Rendering: paint() draws the name tab, the main body rectangle, and the name
 *   inside the tab, then the standard blue selection frame.
 *
 * Serialization formats:
 *   - toPlantUML(): "package <name> {\n}\n".
 *   - toText():     "package <name>\n" plus "// <comment>\n" if a comment is set.
 *   - fromText():   a "package " line sets the name; a "//" line sets the comment.
 */
class PackageComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a package box. Sets name "Package", background #EEF2F8, size 220x150.
    explicit PackageComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::Package.
    ComponentType componentType() const override { return ComponentType::Package; }

    // Draws the tabbed package box and its name, then the selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Returns "package <name> {\n}\n".
    QString toPlantUML() const override;

    // Returns "package <name>\n" (+ "// <comment>\n" when a comment is set).
    QString toText() const override;

    // Parses the toText() format: a "package " line sets the name (text after the
    // 8-char prefix); a "//" line sets the comment. Repaints and emits componentChanged().
    void fromText(const QString& text) override;
};
