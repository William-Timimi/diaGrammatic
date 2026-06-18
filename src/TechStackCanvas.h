#pragma once

/**
 * TechStackCanvas
 * ---------------
 * A specialized DiagramCanvas for the Tech Stack board (DiagramType::
 * TechStackDiagram). It is NOT a UML diagram: it is a free-form board on which
 * the user places technology LOGOS selected from grouped categories. There are
 * deliberately NO connections/edges between technologies (the connection palette
 * is empty for this diagram type, see ComponentPalette).
 *
 * For now this subclass exists mainly to give the tech stack page its own
 * identity and a home for the tech-stack-specific behavior added in later
 * Section 3 tasks (grouped technology toolbar with checkboxes, rendering selected
 * logos on the canvas, optional text labels). It currently differs from a plain
 * DiagramCanvas only in:
 *   - reporting diagramType() == DiagramType::TechStackDiagram (set at
 *     construction);
 *   - a distinct, lightly tinted background so the board reads as a non-UML
 *     surface.
 *
 * Everything else (selection, free placement, the property editor wiring, zoom,
 * save/load via DiagramSerializer, undo/redo) is inherited unchanged from
 * DiagramCanvas. Unlike StyleGuideCanvas, placement is free-form (no columns).
 */

#include "DiagramCanvas.h"

class TechStackCanvas : public DiagramCanvas {
    Q_OBJECT

public:
    // Builds a Tech Stack canvas (diagramType() == DiagramType::TechStackDiagram).
    explicit TechStackCanvas(QWidget* parent = nullptr);
};
