#include "MiniMap.h"
#include "DiagramCanvas.h"
#include "components/DiagramComponent.h"
#include <QPainter>
#include <QMouseEvent>
#include <QGraphicsScene>

MiniMap::MiniMap(DiagramCanvas* canvas, QWidget* parent)
    : QWidget(parent)
    , m_canvas(canvas)
{
    setFixedSize(250, 200);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_NoSystemBackground);
}

void MiniMap::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw background with border
    painter.fillRect(rect(), QColor(250, 250, 250, 220));
    painter.setPen(QPen(QColor(100, 100, 100), 2));
    painter.drawRect(rect().adjusted(1, 1, -2, -2));

    QRectF viewportRect = getViewportRect();
    if (viewportRect.isEmpty()) {
        return;
    }

    // Show the whole diagram (all components, padded) plus the current viewport,
    // so the minimap is a true overview rather than a zoomed-in slice.
    QRectF sceneRect = getSceneRect().united(viewportRect);

    // Calculate scale factor
    qreal scaleX = (width() - 20) / sceneRect.width();
    qreal scaleY = (height() - 20) / sceneRect.height();
    qreal scale = qMin(scaleX, scaleY);

    painter.save();
    painter.translate(width() / 2, height() / 2);
    painter.scale(scale, scale);
    painter.translate(-sceneRect.center().x(), -sceneRect.center().y());

    // Draw simplified components
    painter.setPen(QPen(QColor(80, 80, 80), 1.5 / scale));
    for (DiagramComponent* comp : m_canvas->components()) {
        QRectF compRect = comp->sceneBoundingRect();
        // Only draw components that are in or near the visible area
        if (sceneRect.intersects(compRect.adjusted(-100, -100, 100, 100))) {
            painter.fillRect(compRect, QColor(180, 180, 180));
            painter.drawRect(compRect);
        }
    }

    painter.restore();

    // Draw viewport rectangle
    painter.save();
    painter.translate(width() / 2, height() / 2);
    painter.scale(scale, scale);
    painter.translate(-sceneRect.center().x(), -sceneRect.center().y());

    painter.setPen(QPen(QColor(50, 150, 50), 2.5 / scale));
    painter.setBrush(QColor(50, 200, 50, 40));
    painter.drawRect(viewportRect);

    painter.restore();
}

void MiniMap::mousePressEvent(QMouseEvent* event) {
    mouseMoveEvent(event);
}

void MiniMap::mouseMoveEvent(QMouseEvent* event) {
    QRectF viewportRect = getViewportRect();
    if (viewportRect.isEmpty()) {
        return;
    }

    // Must match the mapping used in paintEvent so clicks map to the right scene point.
    QRectF sceneRect = getSceneRect().united(viewportRect);

    qreal scaleX = (width() - 20) / sceneRect.width();
    qreal scaleY = (height() - 20) / sceneRect.height();
    qreal scale = qMin(scaleX, scaleY);

    // Convert click to scene coordinates
    QPointF localPos = event->pos() - QPointF(width() / 2, height() / 2);
    QPointF scenePos = localPos / scale + sceneRect.center();

    // Center view on clicked position
    m_canvas->centerOn(scenePos);
    update();
}

QRectF MiniMap::getSceneRect() const {
    QRectF bounds;
    for (DiagramComponent* comp : m_canvas->components()) {
        bounds = bounds.united(comp->sceneBoundingRect());
    }

    if (bounds.isEmpty()) {
        bounds = QRectF(-100, -100, 200, 200);
    } else {
        bounds.adjust(-50, -50, 50, 50);
    }

    return bounds;
}

QRectF MiniMap::getViewportRect() const {
    return m_canvas->mapToScene(m_canvas->viewport()->rect()).boundingRect();
}
