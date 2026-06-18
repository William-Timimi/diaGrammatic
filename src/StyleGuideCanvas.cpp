#include "StyleGuideCanvas.h"
#include "components/DiagramComponent.h"
#include <QPainter>
#include <QApplication>
#include <QShowEvent>
#include <QMouseEvent>
#include <algorithm>

namespace {
// Board geometry (scene coordinates).
constexpr qreal kColumnSpacing = 340.0;   // distance between column centres
constexpr qreal kHeaderY       = -120.0;   // top of the header pills
constexpr qreal kHeaderHeight  = 44.0;
constexpr qreal kContentTopY   = -40.0;    // y of the first item in every column
constexpr qreal kItemGap       = 26.0;     // vertical gap between stacked items
}

StyleGuideCanvas::StyleGuideCanvas(QWidget* parent)
    : DiagramCanvas(DiagramType::StyleGuide, parent)
    , m_inRelayout(false)
{
    setBackgroundBrush(QColor("#FAFAFA"));
}

QString StyleGuideCanvas::columnTitle(int col) {
    switch (col) {
        case 0: return "Typography";
        case 1: return "Colours";
        case 2: return "Assets";
        default: return QString();
    }
}

int StyleGuideCanvas::columnForType(ComponentType type) {
    switch (type) {
        case ComponentType::TextStyle:   return 0;
        case ComponentType::ColorSwatch: return 1;
        default:                         return -1;
    }
}

qreal StyleGuideCanvas::columnCenterX(int col) {
    // Centre the run of columns around x == 0.
    const qreal first = -((columnCount() - 1) * kColumnSpacing) / 2.0;
    return first + col * kColumnSpacing;
}

void StyleGuideCanvas::addComponent(DiagramComponent* component) {
    DiagramCanvas::addComponent(component);
    if (component) {
        // Park it far below so the stable-sort in relayout() appends it to the
        // bottom of its column (rather than inserting at a default y of 0).
        component->setPos(component->x(), 1.0e6);
        // Re-stack whenever this element changes size (e.g. font/content edits),
        // except mid-drag (deferred to mouseReleaseEvent).
        connect(component, &DiagramComponent::componentChanged,
                this, &StyleGuideCanvas::scheduleRelayout);
    }
    relayout();
}

void StyleGuideCanvas::removeComponent(DiagramComponent* component) {
    DiagramCanvas::removeComponent(component);
    relayout();
}

void StyleGuideCanvas::relayout() {
    if (m_inRelayout) {
        return;
    }
    m_inRelayout = true;

    const int cols = columnCount();
    for (int col = 0; col < cols; ++col) {
        // Gather this column's components.
        QList<DiagramComponent*> items;
        for (DiagramComponent* c : components()) {
            if (columnForType(c->componentType()) == col) {
                items.append(c);
            }
        }
        // Stable-sort by current y so dragging an item up/down reorders it while
        // equal-y items (e.g. during load) keep their existing order.
        std::stable_sort(items.begin(), items.end(),
                         [](DiagramComponent* a, DiagramComponent* b) {
                             return a->y() < b->y();
                         });
        // Re-stack at the column centre.
        qreal y = kContentTopY;
        const qreal cx = columnCenterX(col);
        for (DiagramComponent* c : items) {
            c->setPos(cx - c->width() / 2.0, y);
            y += c->height() + kItemGap;
        }
    }

    m_inRelayout = false;
}

void StyleGuideCanvas::scheduleRelayout() {
    // While the left button is held the user is dragging to reorder; let the item
    // follow the cursor and snap it on release (mouseReleaseEvent).
    if (QApplication::mouseButtons() & Qt::LeftButton) {
        return;
    }
    relayout();
}

void StyleGuideCanvas::mouseReleaseEvent(QMouseEvent* event) {
    DiagramCanvas::mouseReleaseEvent(event);
    relayout();
}

void StyleGuideCanvas::showEvent(QShowEvent* event) {
    DiagramCanvas::showEvent(event);
    relayout();
}

void StyleGuideCanvas::drawBackground(QPainter* painter, const QRectF& rect) {
    QGraphicsView::drawBackground(painter, rect);

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);

    QFont headerFont = painter->font();
    headerFont.setBold(true);
    headerFont.setPointSize(12);
    painter->setFont(headerFont);

    const int cols = columnCount();
    for (int col = 0; col < cols; ++col) {
        const qreal cx = columnCenterX(col);
        const QRectF pill(cx - kColumnSpacing / 2.0 + 20.0, kHeaderY,
                          kColumnSpacing - 40.0, kHeaderHeight);
        // The reserved Assets column is drawn muted.
        const bool active = (col <= 1);
        painter->setPen(Qt::NoPen);
        painter->setBrush(active ? QColor("#E3EAF2") : QColor("#EEEEEE"));
        painter->drawRoundedRect(pill, 10, 10);

        QString title = columnTitle(col);
        if (!active) {
            title += "  (soon)";
        }
        painter->setPen(active ? QColor("#2C3E50") : QColor("#9E9E9E"));
        painter->drawText(pill, Qt::AlignCenter, title);
    }

    painter->restore();
}
