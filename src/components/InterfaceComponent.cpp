#include "InterfaceComponent.h"
#include <QPainter>
#include <QFontMetrics>

InterfaceComponent::InterfaceComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
{
    m_backgroundColor = QColor("#F8E8F4");
    updateSize();
}

void InterfaceComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);
    painter->drawRect(boundingRect());

    QFont font = painter->font();
    qreal y = 10;

    // Draw interface stereotype
    QFont italicFont = font;
    italicFont.setItalic(true);
    painter->setFont(italicFont);
    painter->drawText(QRectF(5, y, m_width - 10, 20), Qt::AlignCenter, "<<interface>>");
    y += 20;

    // Draw interface name
    QFont boldFont = font;
    boldFont.setBold(true);
    painter->setFont(boldFont);
    painter->drawText(QRectF(5, y, m_width - 10, 20), Qt::AlignCenter, m_name);
    y += 25;

    painter->drawLine(0, y, m_width, y);
    y += 5;

    // Draw methods
    painter->setFont(font);
    for (const auto& method : m_methods) {
        painter->drawText(QRectF(5, y, m_width - 10, 20), Qt::AlignLeft, method);
        y += 18;
    }

    paintSelectionHighlight(painter);
}

void InterfaceComponent::setMethods(const QStringList& methods) {
    m_methods = methods;
    updateSize();
    update();
    emit componentChanged();
}

QString InterfaceComponent::toPlantUML() const {
    QString result = QString("interface %1 {\n").arg(m_name);
    for (const auto& method : m_methods) {
        result += QString("  %1\n").arg(method);
    }
    result += "}\n";
    return result;
}

QString InterfaceComponent::toText() const {
    QString text = QString("interface %1\n").arg(m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    for (const auto& method : m_methods) {
        text += method + "\n";
    }
    return text;
}

void InterfaceComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    m_methods.clear();
    m_comment.clear();

    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("interface ")) {
            m_name = trimmed.mid(10).trimmed();
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        } else {
            m_methods.append(trimmed);
        }
    }

    updateSize();
    update();
    emit componentChanged();
}

void InterfaceComponent::updateSize() {
    QFont font;
    QFontMetrics fm(font);

    qreal width = qMax(150.0, fm.horizontalAdvance(m_name) + 20.0);
    for (const auto& method : m_methods) {
        width = qMax(width, fm.horizontalAdvance(method) + 20.0);
    }

    qreal height = 60 + m_methods.size() * 18 + 10;
    setSize(width, height);
}
