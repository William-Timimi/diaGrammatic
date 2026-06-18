#include "PackageComponent.h"
#include <QPainter>
#include <QFontMetrics>

PackageComponent::PackageComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_name = "Package";
    m_backgroundColor = QColor("#EEF2F8");
    setSize(220, 150);
}

void PackageComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);

    const QRectF r = boundingRect();
    const qreal tabHeight = 22.0;
    QFontMetrics fm(painter->font());
    qreal tabWidth = qMin(r.width() - 4.0,
                          static_cast<qreal>(fm.horizontalAdvance(m_name)) + 24.0);
    tabWidth = qMax(tabWidth, 50.0);

    // Tab in the top-left.
    QRectF tab(r.left(), r.top(), tabWidth, tabHeight);
    painter->drawRect(tab);

    // Main body below the tab.
    QRectF body(r.left(), r.top() + tabHeight, r.width(), r.height() - tabHeight);
    painter->drawRect(body);

    // Package name in the tab.
    painter->drawText(tab.adjusted(6, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, m_name);

    paintSelectionHighlight(painter);
}

QString PackageComponent::toPlantUML() const {
    return QString("package %1 {\n}\n").arg(m_name);
}

QString PackageComponent::toText() const {
    QString text = QString("package %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    return text;
}

void PackageComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("package ")) {
            m_name = trimmed.mid(8).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
