#include "TechStackCanvas.h"
#include <QColor>

TechStackCanvas::TechStackCanvas(QWidget* parent)
    : DiagramCanvas(DiagramType::TechStackDiagram, parent)
{
    // A lightly tinted background so the tech stack board reads as a distinct,
    // non-UML surface (cf. StyleGuideCanvas's own background).
    setBackgroundBrush(QColor("#F5F8FA"));
}
