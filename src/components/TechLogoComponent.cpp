#include "TechLogoComponent.h"
#include "../TechManifest.h"
#include <QPainter>
#include <QSvgRenderer>
#include <QFileInfo>

TechLogoComponent::TechLogoComponent(QGraphicsItem* parent)
    : DiagramComponent(parent)
    , m_renderer(nullptr)
{
    m_name = "Technology";
    setSize(120, 120);
}

TechLogoComponent::~TechLogoComponent() {
    delete m_renderer;
}

void TechLogoComponent::setTechId(const QString& id) {
    if (m_techId == id) {
        return;
    }
    m_techId = id;
    emit componentChanged();
}

void TechLogoComponent::setLogoPath(const QString& path) {
    m_logoPath = path;
    rebuildRenderer();
    update();
    emit componentChanged();
}

void TechLogoComponent::setLabel(const QString& label) {
    if (m_label == label) {
        return;
    }
    m_label = label;
    update();
    emit componentChanged();
}

void TechLogoComponent::rebuildRenderer() {
    delete m_renderer;
    m_renderer = nullptr;

    if (m_logoPath.isEmpty()) {
        return;
    }

    // The manifest stores logo paths repo-relative. Try the bare path first
    // (works when running from the repo root); otherwise prepend the shipped
    // asset prefix so it resolves from a build subdirectory too.
    QString resolved = m_logoPath;
    if (!QFileInfo::exists(resolved)) {
        const QString prefixed = TechManifest::shippedAssetPrefix() + m_logoPath;
        if (QFileInfo::exists(prefixed)) {
            resolved = prefixed;
        }
    }

    if (!QFileInfo::exists(resolved)) {
        return;
    }

    QSvgRenderer* renderer = new QSvgRenderer(resolved);
    if (renderer->isValid()) {
        m_renderer = renderer;
    } else {
        delete renderer;
    }
}

void TechLogoComponent::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    const QRectF r = boundingRect();
    const qreal nameH = 24.0;
    // Extra room reserved beneath the name for the optional user label.
    const qreal extraH = m_label.isEmpty() ? 0.0 : 18.0;
    // Largest centred square that fits above the name (and optional label).
    const qreal side = qMax<qreal>(10.0, qMin(r.width(), r.height() - nameH - extraH));
    const QRectF square((r.width() - side) / 2.0, 0.0, side, side);

    if (m_renderer) {
        m_renderer->render(painter, square);
    } else {
        // Placeholder: a soft rounded square so the technology is still visible
        // when its SVG is missing/invalid.
        painter->setPen(QPen(QColor(0, 0, 0, 40), 1));
        painter->setBrush(QColor("#E8EEF3"));
        painter->drawRoundedRect(square, 12, 12);
    }

    // Name label below the logo.
    QFont nameFont = painter->font();
    nameFont.setPointSize(10);
    painter->setFont(nameFont);
    painter->setPen(Qt::black);
    painter->drawText(QRectF(0, square.bottom() + 2, r.width(), nameH - 2),
                      Qt::AlignHCenter | Qt::AlignTop, m_name);

    // Optional user-supplied label, in a smaller grey font beneath the name.
    if (!m_label.isEmpty()) {
        QFont labelFont = painter->font();
        labelFont.setPointSize(8);
        painter->setFont(labelFont);
        painter->setPen(QColor("#555555"));
        painter->drawText(QRectF(0, square.bottom() + nameH, r.width(), extraH),
                          Qt::AlignHCenter | Qt::AlignTop, m_label);
    }

    paintSelectionHighlight(painter);
}

QString TechLogoComponent::toPlantUML() const {
    return QString("' tech %1 (%2)\n").arg(m_name, m_techId);
}

QString TechLogoComponent::toText() const {
    // Name is emitted LAST so the parser can tolerate trailing lines.
    return QString("tech_id: %1\nlogo: %2\nlabel: %3\nname: %4")
        .arg(m_techId, m_logoPath, m_label, m_name);
}

void TechLogoComponent::fromText(const QString& text) {
    const QStringList lines = text.split('\n');
    for (const QString& line : lines) {
        const QString trimmed = line.trimmed();
        if (trimmed.startsWith("tech_id:")) {
            m_techId = trimmed.mid(QStringLiteral("tech_id:").length()).trimmed();
        } else if (trimmed.startsWith("logo:")) {
            m_logoPath = trimmed.mid(QStringLiteral("logo:").length()).trimmed();
        } else if (trimmed.startsWith("label:")) {
            m_label = trimmed.mid(QStringLiteral("label:").length()).trimmed();
        } else if (trimmed.startsWith("name:")) {
            m_name = trimmed.mid(QStringLiteral("name:").length()).trimmed();
        }
    }
    rebuildRenderer();
    update();
    emit componentChanged();
}
