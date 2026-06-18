#pragma once

#include "DiagramComponent.h"
#include <QList>
#include <QStringList>

/**
 * GroupComponent
 *
 * A grouping frame that spatially groups other components. Unlike a plain box it
 * remembers a set of MEMBER components and moves them as a unit when the frame
 * is dragged. Groups are created by the Group tool (see DiagramCanvas group
 * mode), which drags out a rectangle, sizes the frame to enclose the highlighted
 * components with a margin, and pushes non-members out of the way. A group can
 * optionally be flagged as a SYSTEM BOUNDARY, in which case it carries an extra
 * free-text description of that boundary and is drawn with a solid accent border.
 *
 * Members are NOT Qt child items (setParentItem is intentionally not used) so
 * that every component keeps its own SCENE position -- this keeps serialization
 * simple (each component stores its absolute x/y) and avoids parent/child
 * coordinate surprises. Movement is propagated manually: dragging the group
 * translates every member by the same delta (see mouseMoveEvent). Membership is
 * persisted as a list of member ids and rewired after load via resolveMembers().
 *
 * The base-class name is the group's title; the base-class comment is the
 * group's free-text description (shown/edited in the property panel).
 *
 * Defaults (constructor): background rgba(33,150,243,28) (faint translucent
 *   blue), size 220x160, not a system boundary. Z-value -2 so the frame draws
 *   behind components and connections.
 *
 * Serialization formats:
 *   - toPlantUML(): "package <title> {\n" + each member's toPlantUML() indented
 *     two spaces + "}\n" (title defaults to "Group").
 *   - toText() (round-trippable):
 *       group <title>
 *       // <description>             (only if a description/comment is set)
 *       system-boundary: true|false
 *       boundary: <text>             (only if set)
 *       member: <id>                 (one line per current member)
 *   - fromText(): parses the above; member ids are stored pending until
 *     resolveMembers() wires them to live components after a full load.
 */
class GroupComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs an empty group frame (faint blue, 220x160, not a system
    // boundary, z-value -2).
    explicit GroupComponent(QGraphicsItem* parent = nullptr);

    // Returns ComponentType::Group.
    ComponentType componentType() const override { return ComponentType::Group; }

    // Draws the group frame and title. A normal group uses a dashed gray border;
    // a system boundary uses a solid accent border and a "«system»" tag. Selected
    // groups also get the standard blue selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Replaces the member set (non-owning pointers). Does not reposition/resize
    // the group or the members; the caller (the Group tool) handles geometry.
    void setMembers(const QList<DiagramComponent*>& members);
    // Current member components.
    QList<DiagramComponent*> members() const { return m_members; }
    // Adds a member if not already present (no geometry change).
    void addMember(DiagramComponent* component);
    // Removes a member if present (no geometry change). Safe if not a member.
    void removeMember(DiagramComponent* component);

    // Whether this group represents a system boundary (drawn with a solid accent
    // border). Setter repaints and emits componentChanged().
    bool isSystemBoundary() const { return m_isSystemBoundary; }
    void setSystemBoundary(bool boundary);

    // Free-text describing the system boundary (only meaningful when
    // isSystemBoundary() is true). Setter emits componentChanged().
    QString systemBoundaryDescription() const { return m_systemBoundaryDescription; }
    void setSystemBoundaryDescription(const QString& description);

    // After a full load, wire pending member ids (parsed by fromText) to the
    // actual components in `allComponents` by matching id(). Clears the pending
    // list. No-op if there are no pending ids.
    void resolveMembers(const QList<DiagramComponent*>& allComponents);

    // PlantUML "package" wrapping each member (see class comment).
    QString toPlantUML() const override;

    // Editor/text form (see class comment). Includes title, description,
    // system-boundary flag/description and one "member:" line per member.
    QString toText() const override;

    // Parses the toText() form (see class comment). Member ids are stored as
    // pending (resolve later via resolveMembers). Repaints; emits componentChanged().
    void fromText(const QString& text) override;

protected:
    // Moves every member by the same scene delta as the group, then defers to the
    // base drag handling (which moves the group itself).
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;

private:
    QList<DiagramComponent*> m_members;       // Member components (non-owning, not Qt children).
    bool m_isSystemBoundary;                  // True => drawn as a system boundary.
    QString m_systemBoundaryDescription;      // Free text about the boundary (when flagged).
    QStringList m_pendingMemberIds;           // Member ids parsed by fromText, awaiting resolveMembers().
};
