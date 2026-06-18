#include "DiagramComponent.h"
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QCursor>

// Implement QDebug operator to resolve ambiguity
QDebug operator<<(QDebug debug, const DiagramComponent* component) {
    QDebugStateSaver saver(debug);
    debug.nospace() << "DiagramComponent(" << (component ? component->name() : QString("null")) << ")";
    return debug;
}

DiagramComponent::DiagramComponent(QGraphicsItem* parent)
    : QGraphicsItem(parent)
    , m_backgroundColor(Qt::white)
    , m_width(150)
    , m_height(100)
    , m_isMoving(false)
{
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setCursor(Qt::ArrowCursor);
}

QRectF DiagramComponent::boundingRect() const {
    return QRectF(0, 0, m_width, m_height);
}

void DiagramComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);
    painter->drawRect(boundingRect());

    paintSelectionHighlight(painter);
}

void DiagramComponent::paintSelectionHighlight(QPainter* painter) const {
    if (!isSelected()) {
        return;
    }
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(selectionColor(), 2));
    // Inset by 1px so the 2px stroke stays fully inside boundingRect() and the
    // scene never has to repaint outside the item's reported bounds.
    painter->drawRect(boundingRect().adjusted(1, 1, -1, -1));
    painter->restore();
}

void DiagramComponent::setName(const QString& name) {
    if (m_name != name) {
        m_name = name;
        update();
        emit componentChanged();
    }
}

void DiagramComponent::setComment(const QString& comment) {
    if (m_comment != comment) {
        m_comment = comment;
        emit componentChanged();
    }
}

void DiagramComponent::setBackgroundColor(const QColor& color) {
    if (m_backgroundColor != color) {
        m_backgroundColor = color;
        update();
        emit componentChanged();
    }
}

void DiagramComponent::setSize(qreal width, qreal height) {
    prepareGeometryChange();
    m_width = qMax(50.0, width);
    m_height = qMax(30.0, height);
    update();
    emit componentChanged();
}

QString DiagramComponent::toYAML() const {
    // `type` + `text` make this block self-describing so the loader can fully
    // reconstruct the component (DiagramSerializer creates the right subclass
    // from `type` and replays `text` through fromText()). `text` is base64 so a
    // multi-line toText() stays on a single, parser-safe line. `text` is written
    // before the geometry keys because fromText() recomputes size; geometry is
    // applied afterwards so the saved size/color win.
    QString yaml;
    yaml += QString("  %1:\n").arg(m_id);
    yaml += QString("    type: %1\n").arg(static_cast<int>(componentType()));
    yaml += QString("    text: %1\n").arg(QString::fromLatin1(toText().toUtf8().toBase64()));
    yaml += QString("    x: %1\n").arg(pos().x());
    yaml += QString("    y: %1\n").arg(pos().y());
    yaml += QString("    width: %1\n").arg(m_width);
    yaml += QString("    height: %1\n").arg(m_height);
    yaml += QString("    color: \"%1\"\n").arg(m_backgroundColor.name());
    return yaml;
}

void DiagramComponent::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    m_isMoving = true;
    m_lastPos = event->scenePos();
    QGraphicsItem::mousePressEvent(event);
}

void DiagramComponent::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (m_isMoving) {
        QPointF delta = event->scenePos() - m_lastPos;
        moveBy(delta.x(), delta.y());
        m_lastPos = event->scenePos();
        emit componentChanged();
    }
    QGraphicsItem::mouseMoveEvent(event);
}

void DiagramComponent::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    m_isMoving = false;
    QGraphicsItem::mouseReleaseEvent(event);
}
