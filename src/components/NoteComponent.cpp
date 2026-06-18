#include "NoteComponent.h"
#include <QPainter>

NoteComponent::NoteComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_name = "Note";
    m_backgroundColor = QColor("#FFF9C4");
    setSize(170, 90);
}

void NoteComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);

    const QRectF r = boundingRect();
    const qreal fold = 14.0;

    // Note body with a folded (cut) top-right corner.
    QPolygonF body;
    body << r.topLeft()
         << QPointF(r.right() - fold, r.top())
         << QPointF(r.right(), r.top() + fold)
         << r.bottomRight()
         << r.bottomLeft();
    painter->drawPolygon(body);

    // The little folded triangle in the top-right corner.
    QPolygonF ear;
    ear << QPointF(r.right() - fold, r.top())
        << QPointF(r.right() - fold, r.top() + fold)
        << QPointF(r.right(), r.top() + fold);
    painter->drawPolygon(ear);

    // Body text.
    painter->drawText(r.adjusted(6, 6, -6, -6),
                      Qt::TextWordWrap | Qt::AlignLeft | Qt::AlignTop,
                      m_comment);

    paintSelectionHighlight(painter);
}

QString NoteComponent::toPlantUML() const {
    QString alias;
    for (const QChar& ch : m_id) {
        if (ch.isLetterOrNumber()) {
            alias.append(ch);
        }
    }
    if (alias.isEmpty()) {
        alias = "N";
    }
    return QString("note as %1\n%2\nend note\n").arg(alias, m_comment);
}

QString NoteComponent::toText() const {
    return m_comment;
}

void NoteComponent::fromText(const QString& text) {
    m_comment = text;
    update();
    emit componentChanged();
}
