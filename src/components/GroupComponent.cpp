#include "GroupComponent.h"
#include <QPainter>
#include <QGraphicsSceneMouseEvent>

GroupComponent::GroupComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
    , m_isSystemBoundary(false)
{
    m_backgroundColor = QColor(33, 150, 243, 28);
    setZValue(-2);   // Behind components (0) and connections (-1).
    setSize(220, 160);
}

void GroupComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    const QString title = m_name.isEmpty() ? QStringLiteral("Group") : m_name;

    if (m_isSystemBoundary) {
        // System boundary: solid accent border + a "«system»" tag.
        painter->setPen(QPen(QColor(0, 121, 107), 2, Qt::SolidLine));
        painter->setBrush(m_backgroundColor);
        painter->drawRoundedRect(boundingRect(), 8, 8);

        painter->setPen(QColor(0, 121, 107));
        QFont tagFont = painter->font();
        tagFont.setItalic(true);
        painter->setFont(tagFont);
        painter->drawText(QRectF(8, 4, m_width - 16, 16), Qt::AlignLeft, "« system »");

        QFont nameFont = painter->font();
        nameFont.setItalic(false);
        nameFont.setBold(true);
        painter->setFont(nameFont);
        painter->drawText(QRectF(8, 20, m_width - 16, 18), Qt::AlignLeft, title);
    } else {
        // Plain group: dashed gray frame with a top-left title.
        painter->setPen(QPen(Qt::gray, 1, Qt::DashLine));
        painter->setBrush(m_backgroundColor);
        painter->drawRoundedRect(boundingRect(), 8, 8);

        painter->setPen(Qt::black);
        painter->drawText(QRectF(6, 5, m_width - 12, 18), Qt::AlignLeft, title);
    }

    paintSelectionHighlight(painter);
}

void GroupComponent::setMembers(const QList<DiagramComponent*>& members) {
    m_members = members;
    m_members.removeAll(static_cast<DiagramComponent*>(this));
}

void GroupComponent::addMember(DiagramComponent* component) {
    if (component && component != this && !m_members.contains(component)) {
        m_members.append(component);
    }
}

void GroupComponent::removeMember(DiagramComponent* component) {
    m_members.removeAll(component);
}

void GroupComponent::setSystemBoundary(bool boundary) {
    if (m_isSystemBoundary != boundary) {
        m_isSystemBoundary = boundary;
        update();
        emit componentChanged();
    }
}

void GroupComponent::setSystemBoundaryDescription(const QString& description) {
    if (m_systemBoundaryDescription != description) {
        m_systemBoundaryDescription = description;
        emit componentChanged();
    }
}

void GroupComponent::resolveMembers(const QList<DiagramComponent*>& allComponents) {
    if (m_pendingMemberIds.isEmpty()) {
        return;
    }
    m_members.clear();
    for (const QString& id : m_pendingMemberIds) {
        for (DiagramComponent* comp : allComponents) {
            if (comp != this && comp->id() == id) {
                m_members.append(comp);
                break;
            }
        }
    }
    m_pendingMemberIds.clear();
}

void GroupComponent::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (m_isMoving) {
        const QPointF delta = event->scenePos() - m_lastPos;
        for (DiagramComponent* member : m_members) {
            member->moveBy(delta.x(), delta.y());
        }
    }
    // Base moves the group itself (by the same delta) and updates m_lastPos.
    DiagramComponent::mouseMoveEvent(event);
}

QString GroupComponent::toPlantUML() const {
    QString result = QString("package %1 {\n").arg(m_name.isEmpty() ? "Group" : m_name);
    for (DiagramComponent* member : m_members) {
        result += "  " + member->toPlantUML();
    }
    result += "}\n";
    return result;
}

QString GroupComponent::toText() const {
    QString text = QString("group %1\n").arg(m_name.isEmpty() ? "Group" : m_name);
    if (!m_comment.isEmpty()) {
        text += QString("// %1\n").arg(m_comment);
    }
    text += QString("system-boundary: %1\n").arg(m_isSystemBoundary ? "true" : "false");
    if (!m_systemBoundaryDescription.isEmpty()) {
        text += QString("boundary: %1\n").arg(m_systemBoundaryDescription);
    }
    for (DiagramComponent* member : m_members) {
        text += QString("member: %1\n").arg(member->id());
    }
    return text;
}

void GroupComponent::fromText(const QString& text) {
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    m_pendingMemberIds.clear();
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("group ")) {
            m_name = trimmed.mid(6).trimmed();
        } else if (trimmed.startsWith("system-boundary:")) {
            m_isSystemBoundary = trimmed.mid(QStringLiteral("system-boundary:").length()).trimmed() == "true";
        } else if (trimmed.startsWith("boundary:")) {
            m_systemBoundaryDescription = trimmed.mid(QStringLiteral("boundary:").length()).trimmed();
        } else if (trimmed.startsWith("member:")) {
            m_pendingMemberIds.append(trimmed.mid(QStringLiteral("member:").length()).trimmed());
        } else if (trimmed.startsWith("//")) {
            m_comment = trimmed.mid(2).trimmed();
        }
    }
    update();
    emit componentChanged();
}
