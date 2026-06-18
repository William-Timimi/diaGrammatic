#pragma once

#include <QGraphicsItem>
#include <QObject>
#include <QString>
#include <QRectF>
#include <QColor>
#include <QDebug>
#include "../DiagramType.h"

class QPainter;
class DiagramComponent;

// Shared accent colour used to mark the current selection across every
// component and connection (a material-design blue). Selected items draw their
// outline / a surrounding frame in this colour so the selection is obvious.
inline QColor selectionColor() { return QColor(33, 150, 243); }

// Forward declare QDebug operator to resolve ambiguity
QDebug operator<<(QDebug debug, const DiagramComponent* component);

/**
 * DiagramComponent
 *
 * Abstract base class for every drawable "shape" (node) on the diagram canvas:
 * classes, interfaces, actors, use cases, states, activities, notes, etc.
 * Concrete subclasses live under src/components/ and must implement the pure
 * virtuals below (componentType, toPlantUML, toText, fromText).
 *
 * Inheritance: derives from BOTH QObject (for signals/slots -- it emits
 * componentChanged()) and QGraphicsItem (so it can live in a QGraphicsScene).
 * Q_INTERFACES(QGraphicsItem) makes qgraphicsitem_cast work. The standalone
 * QDebug operator<< above exists only to disambiguate streaming a pointer to
 * this multiply-inherited type.
 *
 * Role / collaborators:
 *   - Added to a QGraphicsScene by the canvas/editor; Connection objects
 *     reference pairs of these as their endpoints (Connection::from()/to()).
 *   - AutoRouter reads sceneBoundingRect() of these to route connections and
 *     to treat other components as obstacles.
 *   - The property editor calls toText()/fromText() to display/parse the
 *     component, and toPlantUML()/toYAML() are used for export/serialization.
 *
 * Ownership & lifetime:
 *   - As a QGraphicsItem, once added to a scene the SCENE owns it and deletes
 *     it (or its QGraphicsItem parent does, if given one). It is NOT parented
 *     as a QObject (no QObject parent is set), so do not rely on QObject parent
 *     deletion. Destructor is defaulted.
 *
 * Default geometry / flags (set in the constructor):
 *   - Local bounding rect origin is (0,0); size defaults to 150 x 100.
 *   - Default background color is white.
 *   - Flags enabled: ItemIsMovable, ItemIsSelectable, ItemSendsGeometryChanges.
 *   - Cursor is Qt::ArrowCursor.
 *
 * Coordinate system: boundingRect() is in ITEM-LOCAL coords (0,0,w,h); the
 * item's scene position is tracked separately via QGraphicsItem::pos(), which
 * toYAML() persists as x/y.
 */
class DiagramComponent : public QObject, public QGraphicsItem {
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)

public:
    // parent: optional QGraphicsItem parent (NOT a QObject parent). Initializes
    // white background, 150x100 size, movable/selectable flags and arrow cursor.
    explicit DiagramComponent(QGraphicsItem* parent = nullptr);
    virtual ~DiagramComponent() = default;

    // QGraphicsItem interface
    // Item-local bounding rectangle: QRectF(0, 0, width, height).
    QRectF boundingRect() const override;
    // Base implementation draws a plain rectangle filled with backgroundColor,
    // a black border, then the selection frame (see paintSelectionHighlight).
    // Subclasses typically override to draw their specific shape and text, and
    // should call paintSelectionHighlight(painter) at the end of their paint().
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Draws the standard selection indicator -- a 2px solid selectionColor()
    // rectangle just inside boundingRect() -- when (and only when) the item is
    // selected. No-op otherwise. Every concrete component calls this at the end
    // of its paint() so the blue selection frame is consistent shape-to-shape
    // and stays within boundingRect() (so it never leaves repaint artifacts).
    // Saves/restores the painter state. Does not fill.
    void paintSelectionHighlight(QPainter* painter) const;

    // Component properties
    // Returns the concrete kind of this component. Pure virtual.
    virtual ComponentType componentType() const = 0;
    // Stable identifier used as the key in YAML serialization. No side effects.
    QString id() const { return m_id; }
    void setId(const QString& id) { m_id = id; }

    QString name() const { return m_name; }
    // Sets display name. If changed: calls update() (repaint) and emits
    // componentChanged(). No-op if value is unchanged.
    void setName(const QString& name);

    QString comment() const { return m_comment; }
    // Sets the comment/annotation text. If changed: emits componentChanged().
    // Does NOT trigger a repaint (no update() call). No-op if unchanged.
    void setComment(const QString& comment);

    QColor backgroundColor() const { return m_backgroundColor; }
    // Sets fill color. If changed: calls update() and emits componentChanged().
    // No-op if unchanged.
    void setBackgroundColor(const QColor& color);

    // Size management
    qreal width() const { return m_width; }
    qreal height() const { return m_height; }
    // Sets size, clamped to a minimum of 50 (width) x 30 (height). Always calls
    // prepareGeometryChange() (so the scene re-indexes), update(), and emits
    // componentChanged() -- even if the clamped size is unchanged.
    void setSize(qreal width, qreal height);

    // Serialization
    // PlantUML fragment for this component. Pure virtual (subclass-specific).
    virtual QString toPlantUML() const = 0;
    // Base YAML: emits an "<id>:" mapping with `type` (ComponentType as int),
    // `text` (base64-encoded toText(), so multi-line text stays on one line),
    // then x, y (from pos()), width, height and color (hex name). This block is
    // self-describing: DiagramSerializer reconstructs the component entirely from
    // it (create-by-type, then fromText(text), then apply geometry/color).
    // Subclasses normally rely on this base implementation.
    virtual QString toYAML() const;

    // Text representation for property editor
    // Human-editable textual form shown in the property editor. Pure virtual.
    virtual QString toText() const = 0;
    // Parses text produced/edited in the property editor back into this
    // component's fields. Pure virtual.
    virtual void fromText(const QString& text) = 0;

signals:
    // Emitted whenever any visible/persisted property changes: name, comment,
    // background color, size, or while the user drags the item (mouseMove).
    // Listeners use it to mark the document dirty, re-route connections, etc.
    void componentChanged();

protected:
    // Drag handling: press records the starting scene position and arms moving.
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    // While armed, translates the item by the scene-position delta and emits
    // componentChanged() on every move (so connections can re-route live).
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    // Disarms moving. Does not emit componentChanged() itself.
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

    QString m_id;               // Serialization key / stable identifier.
    QString m_name;             // Display name.
    QString m_comment;          // Free-text annotation (not painted by base).
    QColor m_backgroundColor;   // Fill color (default white).
    qreal m_width;              // Item-local width (min 50 via setSize).
    qreal m_height;             // Item-local height (min 30 via setSize).

    bool m_isMoving;            // True between mousePress and mouseRelease (drag in progress).
    QPointF m_lastPos;          // Last observed scene position during a drag, for delta calc.
};
