#pragma once

#include "DiagramComponent.h"

/**
 * ControlNodeComponent
 *
 * A single small class implementing the four anonymous "control" nodes shared by
 * Activity and State diagrams, selected by the ComponentType passed to the
 * constructor:
 *   - ComponentType::InitialNode  -- the start / initial pseudostate: a solid
 *                                    black filled circle.
 *   - ComponentType::FinalNode    -- the end / final state: a "bullseye" (an
 *                                    outline ring around a smaller filled disc).
 *   - ComponentType::DecisionNode -- a decision/merge (activity) or choice
 *                                    (state): a diamond. Unlike the others this
 *                                    one carries an optional name drawn centred
 *                                    in the diamond (e.g. a guard label).
 *   - ComponentType::ForkJoinNode -- a fork/join synchronization bar: a thick
 *                                    solid black horizontal bar filling the box.
 *
 * Using one class (instead of four near-identical subclasses) keeps the node
 * family in one place; componentType() returns the kind handed to the
 * constructor, which is also what DiagramSerializer::createComponent passes back
 * in when reloading.
 *
 * Defaults (constructor, per kind):
 *   - InitialNode / FinalNode : size 50x50, white background.
 *   - DecisionNode            : size 90x60, pale-yellow (#FBF6D5) background.
 *   - ForkJoinNode            : size 120x30, black background.
 *
 * Rendering: paint() draws the shape for m_kind centred in boundingRect(), then
 *   the standard blue selection frame (DiagramComponent::paintSelectionHighlight).
 *
 * Serialization formats (only DecisionNode has a meaningful name):
 *   - toPlantUML(): readable, NON-authoritative. "start\n" (initial),
 *     "stop\n" (final), "fork\n" (fork/join), and for a decision either
 *     "if (<name>) then\n" when named or "" when unnamed.
 *   - toText():     "<keyword> <name>\n" (keyword = initial|final|decision|fork;
 *                   name is normally empty except for a decision) plus
 *                   "// <comment>\n" when a comment is set.
 *   - fromText():   parses the toText() format; sets name (decision) / comment.
 *                   Never changes the node kind (that is fixed at construction).
 */
class ControlNodeComponent : public DiagramComponent {
    Q_OBJECT

public:
    // Constructs a control node of the given kind (InitialNode, FinalNode,
    // DecisionNode or ForkJoinNode). Sets the per-kind default size/background
    // (see class comment). Passing any other ComponentType still works but
    // renders as a plain box.
    explicit ControlNodeComponent(ComponentType kind, QGraphicsItem* parent = nullptr);

    // Returns the kind passed to the constructor.
    ComponentType componentType() const override { return m_kind; }

    // Draws the shape for this node's kind, then the selection frame.
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    // Readable PlantUML token for this node (see class comment). Non-authoritative.
    QString toPlantUML() const override;

    // Editor text form: "<keyword> <name>\n" (+ "// <comment>\n"). See class comment.
    QString toText() const override;

    // Parses the toText() form: a leading keyword line sets the name (text after
    // the keyword, meaningful for a decision); a "//" line sets the comment.
    // Repaints and emits componentChanged(). Does not change the node kind.
    void fromText(const QString& text) override;

    // Returns the keyword used in toText()/PlantUML for the given kind
    // ("initial"/"final"/"decision"/"fork"); "node" for anything else.
    static QString keywordFor(ComponentType kind);

private:
    ComponentType m_kind;   // Which control node this is (fixed at construction).
};
