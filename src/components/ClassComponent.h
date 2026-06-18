#pragma once

#include "DiagramComponent.h"
#include <QStringList>

/**
 * ClassComponent - a UML class box for Class Diagrams.
 *
 * Represents a UML class (or abstract class) as the classic three-compartment
 * rectangle: a header with the class name, a fields/attributes compartment, and
 * a methods/operations compartment, separated by horizontal lines.
 *
 * Rendering (paint): filled rectangle using backgroundColor (default #E8F4F8,
 * light blue) with a black border (2px when selected, else 1px). The name is
 * drawn bold and centered at the top; if isAbstract() it is also italicized.
 * Below the name a separator line is drawn, then each field left-aligned, then
 * another separator line, then each method left-aligned. Both separators are
 * always drawn even when a compartment is empty.
 *
 * The box auto-sizes (updateSize): width = max(150, longest of name/field/method
 * text + 20px); height = 35px header + 18px per field + 18px per method, plus
 * 10px padding per non-empty compartment and a 10px footer. Size recomputes on
 * every setFields/setMethods/fromText.
 */

// A single attribute row in the fields compartment.
struct ClassField {
    QString visibility;  // UML visibility marker: + public, - private, # protected, ~ package
    QString name;        // attribute name
    QString type;        // attribute type
    QString comment;     // optional free-form comment (round-tripped via the property editor)

    // Renders as "<visibility><name>: <type>", e.g. "+count: int".
    // A non-empty comment is appended as a trailing " // <comment>", which is the
    // exact form ClassComponent::fromText() parses back into the comment field.
    QString toString() const {
        QString s = QString("%1%2: %3").arg(visibility, name, type);
        if (!comment.isEmpty()) {
            s += QString(" // %1").arg(comment);
        }
        return s;
    }
};

// A single operation row in the methods compartment.
struct ClassMethod {
    QString visibility;  // UML visibility marker: + public, - private, # protected, ~ package
    QString name;        // operation name
    QString parameters;  // raw parameter list text (kept as-is between the parentheses)
    QString returnType;  // return type
    QString comment;     // optional free-form comment (round-tripped via the property editor)

    // Renders as "<visibility><name>(<parameters>): <returnType>",
    // e.g. "+area(w: int, h: int): int". A non-empty comment is appended as a
    // trailing " // <comment>" (parsed back by ClassComponent::fromText()).
    QString toString() const {
        QString s = QString("%1%2(%3): %4").arg(visibility, name, parameters, returnType);
        if (!comment.isEmpty()) {
            s += QString(" // %1").arg(comment);
        }
        return s;
    }
};

class ClassComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs an empty class. Sets backgroundColor to #E8F4F8, isAbstract=false,
    // and sizes the box to fit the (empty) name via updateSize().
    explicit ClassComponent(QGraphicsItem* parent = nullptr);

    // Identifies this component as a UML Class for the editor/factory.
    ComponentType componentType() const override { return ComponentType::Class; }

    // Draws the three-compartment class box (see class-level comment for layout).
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Attributes shown in the fields compartment.
    QList<ClassField> fields() const { return m_fields; }
    // Replaces all fields, recomputes box size, repaints, and emits componentChanged().
    void setFields(const QList<ClassField>& fields);

    // Operations shown in the methods compartment.
    QList<ClassMethod> methods() const { return m_methods; }
    // Replaces all methods, recomputes box size, repaints, and emits componentChanged().
    void setMethods(const QList<ClassMethod>& methods);

    // Whether the class is abstract (name rendered italic; emits "abstract class" in output).
    bool isAbstract() const { return m_isAbstract; }
    // Sets the abstract flag, repaints, and emits componentChanged(). Does NOT resize.
    void setAbstract(bool abstract);

    // Serializes to PlantUML, e.g.:
    //   class Foo << someComment >> {
    //     +x: int
    //     +bar(p): void
    //   }
    // Uses "abstract class" instead of "class" when isAbstract(). The "<< comment >>"
    // stereotype clause is appended only when comment() is non-empty.
    QString toPlantUML() const override;

    // Serializes to the property-editor text format (round-trips with fromText):
    //   [abstract ]class <Name>
    //   // <comment>            (only if comment non-empty)
    //   <field.toString()>      (one per field, e.g. +x: int)
    //   <method.toString()>     (one per method, e.g. +bar(p): void)
    QString toText() const override;

    // Parses the toText() format and rebuilds the class, then resizes/repaints
    // and emits componentChanged(). Clears fields, methods, comment, and isAbstract
    // first. Parsing is line-based on trimmed, non-empty lines:
    //   - line starting "abstract class " / "class " -> sets name (and isAbstract).
    //   - line starting "//" -> comment (text after "//").
    //   - line starting +/-/#/~ -> first char is visibility; an optional trailing
    //     "// <comment>" is split off into the row's comment first, then the
    //     remainder is parsed as:
    //       * method if it contains '(': name = text before '(', parameters = text
    //         between '(' and ')', returnType = text after the ':' following ')'.
    //       * field otherwise: name = text before ':', type = text after ':'
    //         (type defaults to "unknown" when no ':' present).
    void fromText(const QString& text) override;

private:
    // Recomputes width/height to fit current name/fields/methods (see class comment).
    void updateSize();

    QList<ClassField> m_fields;     // attribute rows (middle compartment)
    QList<ClassMethod> m_methods;   // operation rows (bottom compartment)
    bool m_isAbstract;              // abstract class flag (italic name; "abstract class" output)
};
