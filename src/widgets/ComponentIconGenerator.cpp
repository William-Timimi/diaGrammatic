#include "ComponentIconGenerator.h"
#include "SvgIconLoader.h"
#include <QPainter>
#include <QPainterPath>
#include <QIcon>
#include <QGuiApplication>

namespace {
// Maps a component type to its bundled Lucide glyph (:/icons/components/*.svg)
// and the signature colour the glyph is tinted with. Returns false for unknown
// types (caller then has nothing to draw).
bool componentGlyph(ComponentType type, QString& resource, QColor& color) {
    switch (type) {
        case ComponentType::Class:          resource = ":/icons/components/class.svg";     color = QColor(70, 130, 180);  return true;
        case ComponentType::Interface:      resource = ":/icons/components/interface.svg"; color = QColor(255, 140, 0);   return true;
        case ComponentType::Actor:          resource = ":/icons/components/actor.svg";     color = QColor(153, 102, 204); return true;
        case ComponentType::UseCase:        resource = ":/icons/components/usecase.svg";   color = QColor(46, 139, 87);   return true;
        case ComponentType::State:          resource = ":/icons/components/state.svg";     color = QColor(220, 20, 60);   return true;
        case ComponentType::Activity:       resource = ":/icons/components/activity.svg";  color = QColor(34, 139, 34);   return true;
        case ComponentType::SequenceObject: resource = ":/icons/components/sequence.svg";  color = QColor(30, 144, 255);  return true;
        case ComponentType::Component:      resource = ":/icons/components/component.svg"; color = QColor(184, 134, 11);  return true;
        case ComponentType::Group:          resource = ":/icons/components/group.svg";     color = QColor(128, 128, 128); return true;
        default: return false;
    }
}
} // namespace

QPixmap ComponentIconGenerator::generateComponentIcon(ComponentType type, int size) {
    // Preferred path: a colour-tinted SVG glyph from the bundled Lucide set.
    QString resource;
    QColor color;
    if (componentGlyph(type, resource, color)) {
        const qreal dpr = qGuiApp ? qGuiApp->devicePixelRatio() : 1.0;
        QIcon icon = SvgIconLoader::load(resource, color, size, dpr);
        if (!icon.isNull()) {
            return icon.pixmap(QSize(size, size));
        }
    }

    // Fallback: legacy procedurally-drawn icon (e.g. if the SVG resource is
    // unavailable). Keeps the palette populated under any circumstance.
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    switch (type) {
        case ComponentType::Class:
            drawClassIcon(painter, size);
            break;
        case ComponentType::Interface:
            drawInterfaceIcon(painter, size);
            break;
        case ComponentType::Actor:
            drawActorIcon(painter, size);
            break;
        case ComponentType::UseCase:
            drawUseCaseIcon(painter, size);
            break;
        case ComponentType::State:
            drawStateIcon(painter, size);
            break;
        case ComponentType::Activity:
            drawActivityIcon(painter, size);
            break;
        case ComponentType::SequenceObject:
            drawSequenceObjectIcon(painter, size);
            break;
        case ComponentType::Component:
            drawComponentIcon(painter, size);
            break;
        case ComponentType::Group:
            drawGroupIcon(painter, size);
            break;
        case ComponentType::Note:
            drawNoteIcon(painter, size);
            break;
        case ComponentType::InitialNode:
            drawInitialNodeIcon(painter, size);
            break;
        case ComponentType::FinalNode:
            drawFinalNodeIcon(painter, size);
            break;
        case ComponentType::DecisionNode:
            drawDecisionNodeIcon(painter, size);
            break;
        case ComponentType::ForkJoinNode:
            drawForkJoinIcon(painter, size);
            break;
        case ComponentType::Package:
            drawPackageIcon(painter, size);
            break;
        case ComponentType::Enumeration:
            drawEnumIcon(painter, size);
            break;
        case ComponentType::TextStyle:
            drawTextStyleIcon(painter, size);
            break;
        case ComponentType::ColorSwatch:
            drawColorSwatchIcon(painter, size);
            break;
        default:
            break;
    }

    return pixmap;
}

QPixmap ComponentIconGenerator::generateConnectionIcon(ConnectionType type, int size) {
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    switch (type) {
        case ConnectionType::Association:
            drawAssociationIcon(painter, size);
            break;
        case ConnectionType::Aggregation:
            drawAggregationIcon(painter, size);
            break;
        case ConnectionType::Composition:
            drawCompositionIcon(painter, size);
            break;
        case ConnectionType::Generalization:
            drawGeneralizationIcon(painter, size);
            break;
        case ConnectionType::Realization:
            drawRealizationIcon(painter, size);
            break;
        case ConnectionType::Dependency:
            drawDependencyIcon(painter, size);
            break;
        case ConnectionType::Include:
            drawIncludeIcon(painter, size);
            break;
        case ConnectionType::Extend:
            drawExtendIcon(painter, size);
            break;
        case ConnectionType::Message:
            drawMessageIcon(painter, size);
            break;
        case ConnectionType::Transition:
            drawTransitionIcon(painter, size);
            break;
        case ConnectionType::AsyncMessage:
            drawAsyncMessageIcon(painter, size);
            break;
        default:
            drawAssociationIcon(painter, size);
            break;
    }

    return pixmap;
}

// Component Icons - Simplified symbolic representations
void ComponentIconGenerator::drawClassIcon(QPainter& painter, int size) {
    int margin = size / 5;
    int boxSize = size - 2 * margin;

    painter.setPen(QPen(QColor(70, 130, 180), 3));
    painter.setBrush(QColor(135, 206, 250, 180));

    // Draw a document/page shape
    QRect rect(margin, margin, boxSize, boxSize * 0.85);
    painter.drawRect(rect);

    // Draw lines representing text/content
    painter.setPen(QPen(QColor(70, 130, 180), 2));
    int lineY1 = rect.top() + rect.height() * 0.3;
    int lineY2 = rect.top() + rect.height() * 0.5;
    int lineY3 = rect.top() + rect.height() * 0.7;
    painter.drawLine(rect.left() + 8, lineY1, rect.right() - 8, lineY1);
    painter.drawLine(rect.left() + 8, lineY2, rect.right() - 8, lineY2);
    painter.drawLine(rect.left() + 8, lineY3, rect.right() - 8, lineY3);
}

void ComponentIconGenerator::drawInterfaceIcon(QPainter& painter, int size) {
    int centerX = size / 2;
    int centerY = size / 2;
    int radius = size / 3;

    // Draw a circle with connection points (plug icon)
    painter.setPen(QPen(QColor(255, 140, 0), 3));
    painter.setBrush(QColor(255, 200, 100, 180));
    painter.drawEllipse(QPoint(centerX, centerY), radius, radius);

    // Draw connection lines (like a plug)
    painter.setPen(QPen(QColor(255, 140, 0), 3));
    painter.drawLine(centerX - radius/2, centerY - radius/2, centerX - radius/2, centerY + radius/2);
    painter.drawLine(centerX + radius/2, centerY - radius/2, centerX + radius/2, centerY + radius/2);
}

void ComponentIconGenerator::drawActorIcon(QPainter& painter, int size) {
    int centerX = size / 2;
    int margin = size / 6;
    int headRadius = size / 7;
    int headY = margin + headRadius + 2;

    painter.setPen(QPen(QColor(153, 102, 204), 3));
    painter.setBrush(QColor(200, 160, 255, 180));

    // Head
    painter.drawEllipse(QPoint(centerX, headY), headRadius, headRadius);

    // Body
    painter.setBrush(Qt::NoBrush);
    int bodyTop = headY + headRadius + 2;
    int bodyBottom = size - margin - size / 6;
    painter.drawLine(centerX, bodyTop, centerX, bodyBottom);

    // Arms
    int armY = bodyTop + (bodyBottom - bodyTop) / 3;
    painter.drawLine(centerX - size / 4, armY, centerX + size / 4, armY);

    // Legs
    painter.drawLine(centerX, bodyBottom, centerX - size / 6, size - margin);
    painter.drawLine(centerX, bodyBottom, centerX + size / 6, size - margin);
}

void ComponentIconGenerator::drawUseCaseIcon(QPainter& painter, int size) {
    int margin = size / 5;
    QRect rect(margin, margin + size / 10, size - 2 * margin, size - 2 * margin - size / 10);

    painter.setPen(QPen(QColor(46, 139, 87), 3));
    painter.setBrush(QColor(144, 238, 144, 180));
    painter.drawEllipse(rect);
}

void ComponentIconGenerator::drawStateIcon(QPainter& painter, int size) {
    int margin = size / 5;
    QRect rect(margin, margin, size - 2 * margin, size - 2 * margin);

    painter.setPen(QPen(QColor(220, 20, 60), 3));
    painter.setBrush(QColor(255, 160, 160, 180));
    painter.drawRoundedRect(rect, size / 5, size / 5);

    // Draw a small dot in the center
    painter.setBrush(QColor(220, 20, 60));
    painter.drawEllipse(QPoint(size / 2, size / 2), size / 12, size / 12);
}

void ComponentIconGenerator::drawActivityIcon(QPainter& painter, int size) {
    int centerX = size / 2;
    int centerY = size / 2;
    int diamondSize = size / 2.5;

    painter.setPen(QPen(QColor(34, 139, 34), 3));
    painter.setBrush(QColor(144, 238, 144, 180));

    // Draw diamond
    QPolygon diamond;
    diamond << QPoint(centerX, centerY - diamondSize)
            << QPoint(centerX + diamondSize, centerY)
            << QPoint(centerX, centerY + diamondSize)
            << QPoint(centerX - diamondSize, centerY);
    painter.drawPolygon(diamond);
}

void ComponentIconGenerator::drawSequenceObjectIcon(QPainter& painter, int size) {
    int margin = size / 5;
    int rectHeight = size / 2.5;
    int rectWidth = size - 2 * margin;
    QRect rect(margin, margin, rectWidth, rectHeight);

    painter.setPen(QPen(QColor(30, 144, 255), 3));
    painter.setBrush(QColor(135, 206, 250, 180));
    painter.drawRect(rect);

    // Lifeline (dashed vertical line)
    painter.setPen(QPen(QColor(30, 144, 255), 2, Qt::DashLine));
    painter.drawLine(size / 2, margin + rectHeight, size / 2, size - margin);
}

void ComponentIconGenerator::drawComponentIcon(QPainter& painter, int size) {
    int margin = size / 6;

    // Draw puzzle piece shape
    painter.setPen(QPen(QColor(184, 134, 11), 3));
    painter.setBrush(QColor(255, 215, 0, 180));

    QPainterPath path;
    int boxSize = size - 2 * margin;

    // Create a simplified puzzle piece
    path.moveTo(margin, margin + boxSize / 3);
    path.lineTo(margin, margin);
    path.lineTo(margin + boxSize, margin);
    path.lineTo(margin + boxSize, margin + boxSize);
    path.lineTo(margin, margin + boxSize);
    path.lineTo(margin, margin + 2 * boxSize / 3);

    // Add notch
    path.arcTo(margin - boxSize / 8, margin + boxSize / 3, boxSize / 4, boxSize / 3, 270, 180);

    painter.drawPath(path);
}

void ComponentIconGenerator::drawGroupIcon(QPainter& painter, int size) {
    int margin = size / 6;

    painter.setPen(QPen(QColor(128, 128, 128), 3));
    painter.setBrush(QColor(192, 192, 192, 120));

    // Draw folder icon
    int folderWidth = size - 2 * margin;
    int folderHeight = size * 0.6;
    int tabWidth = folderWidth / 3;
    int tabHeight = size / 8;

    QPainterPath path;
    // Tab
    path.moveTo(margin, margin + tabHeight);
    path.lineTo(margin, margin);
    path.lineTo(margin + tabWidth, margin);
    path.lineTo(margin + tabWidth + tabHeight, margin + tabHeight);
    // Main folder
    path.lineTo(margin + folderWidth, margin + tabHeight);
    path.lineTo(margin + folderWidth, margin + tabHeight + folderHeight);
    path.lineTo(margin, margin + tabHeight + folderHeight);
    path.lineTo(margin, margin + tabHeight);

    painter.drawPath(path);
}

// Connection Icons - Simplified and colorful
void ComponentIconGenerator::drawAssociationIcon(QPainter& painter, int size) {
    int margin = size / 4;
    painter.setPen(QPen(QColor(70, 130, 180), 3));
    painter.drawLine(margin, size / 2, size - margin - 10, size / 2);

    // Arrow
    painter.setBrush(QColor(70, 130, 180));
    QPolygon arrow;
    arrow << QPoint(size - margin, size / 2)
          << QPoint(size - margin - 10, size / 2 - 6)
          << QPoint(size - margin - 10, size / 2 + 6);
    painter.drawPolygon(arrow);
}

void ComponentIconGenerator::drawAggregationIcon(QPainter& painter, int size) {
    int margin = size / 4;
    int diamondSize = 12;

    painter.setPen(QPen(QColor(255, 140, 0), 3));
    painter.drawLine(margin + diamondSize, size / 2, size - margin, size / 2);

    // Hollow diamond
    QPolygon diamond;
    diamond << QPoint(margin, size / 2)
            << QPoint(margin + diamondSize/2, size / 2 - diamondSize/2)
            << QPoint(margin + diamondSize, size / 2)
            << QPoint(margin + diamondSize/2, size / 2 + diamondSize/2);
    painter.setBrush(Qt::white);
    painter.drawPolygon(diamond);
}

void ComponentIconGenerator::drawCompositionIcon(QPainter& painter, int size) {
    int margin = size / 4;
    int diamondSize = 12;

    painter.setPen(QPen(QColor(220, 20, 60), 3));
    painter.drawLine(margin + diamondSize, size / 2, size - margin, size / 2);

    // Filled diamond
    QPolygon diamond;
    diamond << QPoint(margin, size / 2)
            << QPoint(margin + diamondSize/2, size / 2 - diamondSize/2)
            << QPoint(margin + diamondSize, size / 2)
            << QPoint(margin + diamondSize/2, size / 2 + diamondSize/2);
    painter.setBrush(QColor(220, 20, 60));
    painter.drawPolygon(diamond);
}

void ComponentIconGenerator::drawGeneralizationIcon(QPainter& painter, int size) {
    int margin = size / 4;
    painter.setPen(QPen(QColor(34, 139, 34), 3));
    painter.drawLine(margin, size / 2, size - margin - 12, size / 2);

    // Hollow triangle
    QPolygon triangle;
    triangle << QPoint(size - margin, size / 2)
             << QPoint(size - margin - 12, size / 2 - 8)
             << QPoint(size - margin - 12, size / 2 + 8);
    painter.setBrush(Qt::white);
    painter.drawPolygon(triangle);
}

void ComponentIconGenerator::drawRealizationIcon(QPainter& painter, int size) {
    int margin = size / 4;
    painter.setPen(QPen(QColor(153, 102, 204), 3, Qt::DashLine));
    painter.drawLine(margin, size / 2, size - margin - 12, size / 2);

    // Hollow triangle
    painter.setPen(QPen(QColor(153, 102, 204), 3));
    QPolygon triangle;
    triangle << QPoint(size - margin, size / 2)
             << QPoint(size - margin - 12, size / 2 - 8)
             << QPoint(size - margin - 12, size / 2 + 8);
    painter.setBrush(Qt::white);
    painter.drawPolygon(triangle);
}

void ComponentIconGenerator::drawDependencyIcon(QPainter& painter, int size) {
    int margin = size / 4;
    painter.setPen(QPen(QColor(184, 134, 11), 3, Qt::DashLine));
    painter.drawLine(margin, size / 2, size - margin - 10, size / 2);

    // Arrow
    painter.setPen(QPen(QColor(184, 134, 11), 3));
    painter.setBrush(QColor(184, 134, 11));
    QPolygon arrow;
    arrow << QPoint(size - margin, size / 2)
          << QPoint(size - margin - 10, size / 2 - 6)
          << QPoint(size - margin - 10, size / 2 + 6);
    painter.drawPolygon(arrow);
}

void ComponentIconGenerator::drawIncludeIcon(QPainter& painter, int size) {
    int margin = size / 4;
    painter.setPen(QPen(QColor(46, 139, 87), 3, Qt::DashLine));
    painter.drawLine(margin, size / 2, size - margin - 10, size / 2);

    // Arrow with "inc" label
    painter.setPen(QPen(QColor(46, 139, 87), 3));
    painter.setBrush(QColor(46, 139, 87));
    QPolygon arrow;
    arrow << QPoint(size - margin, size / 2)
          << QPoint(size - margin - 10, size / 2 - 6)
          << QPoint(size - margin - 10, size / 2 + 6);
    painter.drawPolygon(arrow);

    QFont font = painter.font();
    font.setPointSize(7);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRect(0, size / 2 - 16, size, 12), Qt::AlignCenter, "inc");
}

void ComponentIconGenerator::drawExtendIcon(QPainter& painter, int size) {
    int margin = size / 4;
    painter.setPen(QPen(QColor(30, 144, 255), 3, Qt::DashLine));
    painter.drawLine(margin, size / 2, size - margin - 10, size / 2);

    // Arrow with "ext" label
    painter.setPen(QPen(QColor(30, 144, 255), 3));
    painter.setBrush(QColor(30, 144, 255));
    QPolygon arrow;
    arrow << QPoint(size - margin, size / 2)
          << QPoint(size - margin - 10, size / 2 - 6)
          << QPoint(size - margin - 10, size / 2 + 6);
    painter.drawPolygon(arrow);

    QFont font = painter.font();
    font.setPointSize(7);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRect(0, size / 2 - 16, size, 12), Qt::AlignCenter, "ext");
}

void ComponentIconGenerator::drawMessageIcon(QPainter& painter, int size) {
    drawAssociationIcon(painter, size);
}

void ComponentIconGenerator::drawTransitionIcon(QPainter& painter, int size) {
    drawAssociationIcon(painter, size);
}

void ComponentIconGenerator::drawAsyncMessageIcon(QPainter& painter, int size) {
    int margin = size / 4;
    painter.setPen(QPen(QColor(70, 130, 180), 3));
    painter.drawLine(margin, size / 2, size - margin, size / 2);

    // Open (unfilled) V-shaped arrowhead for an asynchronous signal.
    painter.drawLine(size - margin, size / 2, size - margin - 10, size / 2 - 6);
    painter.drawLine(size - margin, size / 2, size - margin - 10, size / 2 + 6);
}

void ComponentIconGenerator::drawNoteIcon(QPainter& painter, int size) {
    int margin = size / 5;
    int fold = size / 6;
    QRect r(margin, margin, size - 2 * margin, size - 2 * margin);

    painter.setPen(QPen(QColor(180, 160, 40), 3));
    painter.setBrush(QColor(255, 249, 196));

    QPolygon note;
    note << QPoint(r.left(), r.top())
         << QPoint(r.right() - fold, r.top())
         << QPoint(r.right(), r.top() + fold)
         << QPoint(r.right(), r.bottom())
         << QPoint(r.left(), r.bottom());
    painter.drawPolygon(note);

    // A couple of text lines.
    painter.setPen(QPen(QColor(180, 160, 40), 2));
    painter.drawLine(r.left() + 6, r.center().y(), r.right() - 8, r.center().y());
    painter.drawLine(r.left() + 6, r.center().y() + 8, r.right() - 14, r.center().y() + 8);
}

void ComponentIconGenerator::drawInitialNodeIcon(QPainter& painter, int size) {
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);
    painter.drawEllipse(QPoint(size / 2, size / 2), size / 4, size / 4);
}

void ComponentIconGenerator::drawFinalNodeIcon(QPainter& painter, int size) {
    QPoint c(size / 2, size / 2);
    painter.setPen(QPen(Qt::black, 3));
    painter.setBrush(Qt::white);
    painter.drawEllipse(c, size / 4, size / 4);
    painter.setBrush(Qt::black);
    painter.drawEllipse(c, size / 4 - 6, size / 4 - 6);
}

void ComponentIconGenerator::drawDecisionNodeIcon(QPainter& painter, int size) {
    int cx = size / 2;
    int cy = size / 2;
    int d = size / 3;

    painter.setPen(QPen(QColor(180, 160, 40), 3));
    painter.setBrush(QColor(251, 246, 213));

    QPolygon diamond;
    diamond << QPoint(cx, cy - d) << QPoint(cx + d, cy)
            << QPoint(cx, cy + d) << QPoint(cx - d, cy);
    painter.drawPolygon(diamond);
}

void ComponentIconGenerator::drawForkJoinIcon(QPainter& painter, int size) {
    int margin = size / 5;
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);
    painter.drawRect(margin, size / 2 - size / 12, size - 2 * margin, size / 6);
}

void ComponentIconGenerator::drawPackageIcon(QPainter& painter, int size) {
    int margin = size / 6;
    int tabHeight = size / 6;
    int tabWidth = (size - 2 * margin) / 2;

    painter.setPen(QPen(QColor(90, 110, 140), 3));
    painter.setBrush(QColor(238, 242, 248));

    // Tab.
    painter.drawRect(margin, margin, tabWidth, tabHeight);
    // Body.
    painter.drawRect(margin, margin + tabHeight, size - 2 * margin, size - 2 * margin - tabHeight);
}

void ComponentIconGenerator::drawEnumIcon(QPainter& painter, int size) {
    int margin = size / 5;
    QRect r(margin, margin, size - 2 * margin, size - 2 * margin);

    painter.setPen(QPen(QColor(120, 90, 170), 3));
    painter.setBrush(QColor(240, 234, 248));
    painter.drawRect(r);

    painter.setPen(QPen(QColor(120, 90, 170), 2));
    int top = r.top() + r.height() / 3;
    painter.drawLine(r.left(), top, r.right(), top);
    painter.drawLine(r.left() + 6, top + 10, r.right() - 8, top + 10);
    painter.drawLine(r.left() + 6, top + 20, r.right() - 12, top + 20);
}

void ComponentIconGenerator::drawTextStyleIcon(QPainter& painter, int size) {
    // A bold "Aa" glyph evoking a typography sample.
    QFont font = painter.font();
    font.setBold(true);
    font.setPointSizeF(size * 0.42);
    painter.setFont(font);
    painter.setPen(QColor(44, 62, 80));
    painter.drawText(QRect(0, 0, size, size), Qt::AlignCenter, "Aa");
}

void ComponentIconGenerator::drawColorSwatchIcon(QPainter& painter, int size) {
    // A rounded colour square (the swatch shape) over a small accent stripe.
    int margin = size / 5;
    QRect r(margin, margin, size - 2 * margin, size - 2 * margin);
    painter.setPen(QPen(QColor(0, 0, 0, 50), 1));
    painter.setBrush(QColor(74, 144, 217));
    painter.drawRoundedRect(r, size / 8.0, size / 8.0);
}
