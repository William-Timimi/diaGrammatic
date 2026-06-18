#include "SvgIconLoader.h"

#include <QFile>
#include <QByteArray>
#include <QPainter>
#include <QPixmap>
#include <QSvgRenderer>

namespace SvgIconLoader {

QIcon load(const QString& resourcePath,
           const QColor& color,
           int size,
           qreal devicePixelRatio) {
    QFile file(resourcePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return QIcon();
    }
    QByteArray svg = file.readAll();
    file.close();

    // Resolve the CSS "currentColor" keyword (unsupported by QSvgRenderer) to a
    // concrete colour so the icon matches the widget palette.
    svg.replace("currentColor", color.name(QColor::HexRgb).toUtf8());

    QSvgRenderer renderer(svg);
    if (!renderer.isValid()) {
        return QIcon();
    }

    const qreal dpr = devicePixelRatio > 0.0 ? devicePixelRatio : 1.0;
    QPixmap pixmap(qRound(size * dpr), qRound(size * dpr));
    pixmap.setDevicePixelRatio(dpr);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    // Render into a logical-size rect; QPainter accounts for the pixmap's DPR.
    renderer.render(&painter, QRectF(0, 0, size, size));
    painter.end();

    return QIcon(pixmap);
}

} // namespace SvgIconLoader
