#pragma once

#include <QIcon>
#include <QColor>
#include <QString>

/**
 * SvgIconLoader
 *
 * Small stateless helper that turns a bundled SVG resource into a crisp,
 * palette-coloured QIcon for use on toolbar buttons / actions.
 *
 * Why this exists: the bundled icons (Lucide + the custom link glyph) are
 * stroke icons authored with stroke="currentColor". Neither QIcon's built-in
 * SVG loader nor QSvgRenderer resolves the CSS "currentColor" keyword, so a
 * naive load renders them black regardless of theme. This helper substitutes
 * "currentColor" with a concrete colour before rasterising, so icons match the
 * surrounding widget palette (and stay visible on dark themes).
 *
 * Rendering: the SVG is rasterised with QSvgRenderer (module Qt6::Svg) at the
 * caller's logical size multiplied by the given device-pixel ratio, then tagged
 * with that ratio, so the result is sharp on HiDPI displays.
 */
namespace SvgIconLoader {

/**
 * Load an SVG resource and return it as a QIcon coloured with `color`.
 *
 * @param resourcePath  Qt resource path of the SVG, e.g. ":/icons/select.svg".
 *                      Must reference an SVG whose paint uses "currentColor"
 *                      (literal occurrences of the string are replaced).
 * @param color         Colour applied wherever the SVG uses "currentColor"
 *                      (both stroke and fill). Typically a palette role such as
 *                      QPalette::ButtonText.
 * @param size          Logical (device-independent) edge length in pixels of the
 *                      square icon, e.g. 20. Defaults to 20.
 * @param devicePixelRatio  HiDPI scale factor to rasterise at (e.g. 2.0 on a
 *                      Retina/200% display). The returned pixmap carries this
 *                      ratio so Qt draws it at `size` logical px. Defaults to 1.0.
 * @return A QIcon containing the rendered pixmap. If the resource is missing or
 *         not valid SVG, returns a null (empty) QIcon — callers may fall back to
 *         a text label.
 *
 * Side effects: none (pure; reads the embedded resource only).
 */
QIcon load(const QString& resourcePath,
           const QColor& color,
           int size = 20,
           qreal devicePixelRatio = 1.0);

} // namespace SvgIconLoader
