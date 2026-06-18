#pragma once

#include "DiagramComponent.h"

/**
 * InterfaceComponent - a UML interface box for Class Diagrams.
 *
 * Represents a UML interface as a rectangle with two compartments: a header
 * containing the "<<interface>>" stereotype label above the interface name,
 * and a methods compartment listing the operation signatures.
 *
 * Unlike ClassComponent, methods here are stored as plain free-text strings
 * (whole signatures), not structured field/method objects.
 *
 * Rendering (paint): filled rectangle using backgroundColor (default #F8E8F4,
 * light pink/magenta) with black border (2px selected, else 1px). The italic
 * "<<interface>>" label is centered at top, the bold name centered below it,
 * then a separator line, then each method string left-aligned.
 *
 * Auto-sizes (updateSize): width = max(150, longest of name/method text + 20px);
 * height = 60px header (stereotype + name + separator) + 18px per method + 10px.
 */
class InterfaceComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs an empty interface. Sets backgroundColor to #F8E8F4 and sizes
    // the box to fit the (empty) name via updateSize().
    explicit InterfaceComponent(QGraphicsItem* parent = nullptr);

    // Identifies this component as a UML Interface for the editor/factory.
    ComponentType componentType() const override { return ComponentType::Interface; }

    // Draws the "<<interface>>" stereotype, name, and method list (see class comment).
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Operation signatures, each stored verbatim as a single string.
    QStringList methods() const { return m_methods; }
    // Replaces all methods, recomputes box size, repaints, and emits componentChanged().
    void setMethods(const QStringList& methods);

    // Serializes to PlantUML, e.g.:
    //   interface Foo {
    //     +doThing(): void
    //   }
    // (comment() is NOT emitted in PlantUML output.)
    QString toPlantUML() const override;

    // Serializes to the property-editor text format (round-trips with fromText):
    //   interface <Name>
    //   // <comment>        (only if comment non-empty)
    //   <method>            (one verbatim line per method)
    QString toText() const override;

    // Parses the toText() format, then resizes/repaints and emits componentChanged().
    // Clears methods and comment first. Line-based on trimmed, non-empty lines:
    //   - line starting "interface " -> name (text after "interface ").
    //   - line starting "//" -> comment (text after "//").
    //   - any other line -> appended verbatim (trimmed) as a method signature.
    void fromText(const QString& text) override;

private:
    // Recomputes width/height to fit current name and methods (see class comment).
    void updateSize();
    QStringList m_methods;  // operation signatures shown in the methods compartment
};
