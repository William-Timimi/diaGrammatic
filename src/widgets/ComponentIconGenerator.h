#pragma once

#include <QPixmap>
#include "../DiagramType.h"

/**
 * ComponentIconGenerator
 *
 * Stateless utility (all static methods, never instantiated) that produces icons
 * for palette buttons. ComponentPalette calls the two public factories to obtain
 * pixmaps for ComponentButton tiles.
 *
 * Component icons come from bundled SVG glyphs (the Lucide set under
 * :/icons/components/*.svg, see resources.qrc), each rendered via SvgIconLoader
 * and tinted with that component's signature colour. If the SVG resource is
 * unavailable, generation falls back to the legacy procedurally-drawn QPainter
 * symbols (the private draw* helpers). Connection icons are still drawn entirely
 * with QPainter (standard UML line notation).
 *
 * Each generator returns a transparent-background QPixmap of the requested
 * square size (default 48). Unknown component types yield a blank pixmap, while
 * unknown connection types fall back to the association icon.
 */
class ComponentIconGenerator {
public:
    // Returns a size x size icon for the given component type. Prefers a colour-
    // tinted SVG glyph (:/icons/components/<type>.svg); falls back to the legacy
    // hand-drawn symbol if the resource is missing. Unknown types -> blank pixmap.
    static QPixmap generateComponentIcon(ComponentType type, int size = 48);
    // Returns a size x size icon for the given connection type. Unknown types
    // fall back to the association icon (a solid line with a filled arrowhead).
    static QPixmap generateConnectionIcon(ConnectionType type, int size = 48);

private:
    // --- Component symbols ---
    static void drawClassIcon(QPainter& painter, int size);           // Blue document/box with three text lines
    static void drawInterfaceIcon(QPainter& painter, int size);       // Orange circle with two plug-like prongs
    static void drawActorIcon(QPainter& painter, int size);           // Purple stick figure
    static void drawUseCaseIcon(QPainter& painter, int size);         // Green ellipse (oval)
    static void drawStateIcon(QPainter& painter, int size);           // Red rounded rectangle with a center dot
    static void drawActivityIcon(QPainter& painter, int size);        // Green diamond
    static void drawSequenceObjectIcon(QPainter& painter, int size);  // Blue box with a dashed vertical lifeline
    static void drawComponentIcon(QPainter& painter, int size);       // Gold puzzle-piece shape with a notch
    static void drawGroupIcon(QPainter& painter, int size);           // Gray folder shape
    static void drawNoteIcon(QPainter& painter, int size);            // Yellow note with a folded corner
    static void drawInitialNodeIcon(QPainter& painter, int size);     // Solid black filled circle
    static void drawFinalNodeIcon(QPainter& painter, int size);       // Bullseye (ring + inner disc)
    static void drawDecisionNodeIcon(QPainter& painter, int size);    // Yellow diamond outline
    static void drawForkJoinIcon(QPainter& painter, int size);        // Thick black horizontal bar
    static void drawPackageIcon(QPainter& painter, int size);         // Tabbed package box
    static void drawEnumIcon(QPainter& painter, int size);            // Violet box with literal lines
    static void drawTextStyleIcon(QPainter& painter, int size);       // Bold "Aa" glyph (style-guide typography)
    static void drawColorSwatchIcon(QPainter& painter, int size);     // Rounded colour square (style-guide swatch)

    // --- Connection symbols (drawn left-to-right; arrow/decoration at one end) ---
    static void drawAssociationIcon(QPainter& painter, int size);     // Solid line, filled arrowhead
    static void drawAggregationIcon(QPainter& painter, int size);     // Solid line, hollow (white) diamond
    static void drawCompositionIcon(QPainter& painter, int size);     // Solid line, filled diamond
    static void drawGeneralizationIcon(QPainter& painter, int size);  // Solid line, hollow triangle
    static void drawRealizationIcon(QPainter& painter, int size);     // Dashed line, hollow triangle
    static void drawDependencyIcon(QPainter& painter, int size);      // Dashed line, filled arrowhead
    static void drawIncludeIcon(QPainter& painter, int size);         // Dashed line, arrow, "inc" label
    static void drawExtendIcon(QPainter& painter, int size);          // Dashed line, arrow, "ext" label
    static void drawMessageIcon(QPainter& painter, int size);         // Same as association icon
    static void drawTransitionIcon(QPainter& painter, int size);      // Same as association icon
    static void drawAsyncMessageIcon(QPainter& painter, int size);    // Solid line, open (unfilled) arrowhead
};
