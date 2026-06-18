#include "ClassComponent.h"
#include <QPainter>
#include <QFontMetrics>

ClassComponent::ClassComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
    , m_isAbstract(false)
{
    m_backgroundColor = QColor("#E8F4F8");
    updateSize();
}

void ClassComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    // Draw background
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(m_backgroundColor);
    painter->drawRect(boundingRect());

    QFont font = painter->font();
    QFontMetrics fm(font);
    qreal y = 10;

    // Draw class name
    QFont nameFont = font;
    if (m_isAbstract) {
        nameFont.setItalic(true);
    }
    nameFont.setBold(true);
    painter->setFont(nameFont);
    painter->drawText(QRectF(5, y, m_width - 10, 20), Qt::AlignCenter, m_name);
    y += 25;

    // Separator
    painter->drawLine(0, y, m_width, y);
    y += 5;

    // Draw fields
    painter->setFont(font);
    for (const auto& field : m_fields) {
        painter->drawText(QRectF(5, y, m_width - 10, 20), Qt::AlignLeft, field.toString());
        y += 18;
    }

    if (!m_fields.isEmpty()) {
        y += 5;
    }

    // Separator
    painter->drawLine(0, y, m_width, y);
    y += 5;

    // Draw methods
    for (const auto& method : m_methods) {
        painter->drawText(QRectF(5, y, m_width - 10, 20), Qt::AlignLeft, method.toString());
        y += 18;
    }

    paintSelectionHighlight(painter);
}

void ClassComponent::setFields(const QList<ClassField>& fields) {
    m_fields = fields;
    updateSize();
    update();
    emit componentChanged();
}

void ClassComponent::setMethods(const QList<ClassMethod>& methods) {
    m_methods = methods;
    updateSize();
    update();
    emit componentChanged();
}

void ClassComponent::setAbstract(bool abstract) {
    m_isAbstract = abstract;
    update();
    emit componentChanged();
}

QString ClassComponent::toPlantUML() const {
    QString result;

    if (m_isAbstract) {
        result += QString("abstract class %1").arg(m_name);
    } else {
        result += QString("class %1").arg(m_name);
    }

    if (!m_comment.isEmpty()) {
        result += QString(" << %1 >>").arg(m_comment);
    }

    result += " {\n";

    // Fields
    for (const auto& field : m_fields) {
        result += QString("  %1\n").arg(field.toString());
    }

    // Methods
    for (const auto& method : m_methods) {
        result += QString("  %1\n").arg(method.toString());
    }

    result += "}\n";
    return result;
}

QString ClassComponent::toText() const {
    QString text;

    if (m_isAbstract) {
        text += "abstract ";
    }
    text += QString("class %1\n").arg(m_name);

    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }

    // Fields
    for (const auto& field : m_fields) {
        text += field.toString() + "\n";
    }

    // Methods
    for (const auto& method : m_methods) {
        text += method.toString() + "\n";
    }

    return text;
}

void ClassComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    m_fields.clear();
    m_methods.clear();
    m_comment.clear();
    m_isAbstract = false;

    for (const QString& line : lines) {
        QString trimmed = line.trimmed();

        // Parse class declaration
        if (trimmed.startsWith("abstract class ") || trimmed.startsWith("class ")) {
            m_isAbstract = trimmed.startsWith("abstract");
            QString nameStr = trimmed;
            nameStr.remove("abstract ");
            nameStr.remove("class ");
            m_name = nameStr.trimmed();
        }
        // Parse comment
        else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
        // Parse field or method
        else if (trimmed.startsWith("+") || trimmed.startsWith("-") ||
                 trimmed.startsWith("#") || trimmed.startsWith("~")) {

            QString vis = trimmed.left(1);
            QString rest = trimmed.mid(1);

            // Split off an optional trailing "// comment" so it isn't mistaken
            // for part of the type/return type (matches the form toString() emits).
            QString memberComment;
            int commentPos = rest.indexOf("//");
            if (commentPos != -1) {
                memberComment = rest.mid(commentPos + 2).trimmed();
                rest = rest.left(commentPos).trimmed();
            }

            // Method has parentheses
            if (rest.contains('(')) {
                ClassMethod method;
                method.visibility = vis;
                method.comment = memberComment;

                int parenStart = rest.indexOf('(');
                method.name = rest.left(parenStart).trimmed();

                int parenEnd = rest.indexOf(')');
                method.parameters = rest.mid(parenStart + 1, parenEnd - parenStart - 1).trimmed();

                int colonPos = rest.indexOf(':', parenEnd);
                if (colonPos != -1) {
                    method.returnType = rest.mid(colonPos + 1).trimmed();
                }

                m_methods.append(method);
            }
            // Field
            else {
                ClassField field;
                field.visibility = vis;
                field.comment = memberComment;

                int colonPos = rest.indexOf(':');
                if (colonPos != -1) {
                    field.name = rest.left(colonPos).trimmed();
                    field.type = rest.mid(colonPos + 1).trimmed();
                } else {
                    field.name = rest.trimmed();
                    field.type = "unknown";
                }

                m_fields.append(field);
            }
        }
    }

    updateSize();
    update();
    emit componentChanged();
}

void ClassComponent::updateSize() {
    QFont font;
    QFontMetrics fm(font);

    qreal minWidth = 150.0;
    qreal width = fm.horizontalAdvance(m_name) + 20.0;
    width = qMax(width, minWidth);

    for (const auto& field : m_fields) {
        width = qMax(width, static_cast<qreal>(fm.horizontalAdvance(field.toString()) + 20));
    }

    for (const auto& method : m_methods) {
        width = qMax(width, static_cast<qreal>(fm.horizontalAdvance(method.toString()) + 20));
    }

    qreal height = 35;  // Header
    height += m_fields.size() * 18 + (m_fields.isEmpty() ? 0 : 10);
    height += m_methods.size() * 18 + (m_methods.isEmpty() ? 0 : 10);
    height += 10;  // Footer padding

    setSize(width, height);
}
