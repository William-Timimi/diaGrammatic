#include "ComponentButton.h"
#include <QVBoxLayout>
#include <QDrag>
#include <QMimeData>
#include <QPainter>
#include <QApplication>

ComponentButton::ComponentButton(const QString& name, ComponentType type, const QPixmap& icon, QWidget* parent)
    : QWidget(parent)
    , m_iconLabel(new QLabel(this))
    , m_textLabel(new QLabel(name, this))
    , m_componentType(type)
    , m_connectionType(ConnectionType::Association)
    , m_isConnectionButton(false)
    , m_isHovered(false)
    , m_isSelected(false)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);

    m_iconLabel->setPixmap(icon);
    m_iconLabel->setAlignment(Qt::AlignCenter);
    m_iconLabel->setFixedSize(64, 64);

    m_textLabel->setAlignment(Qt::AlignCenter);
    m_textLabel->setWordWrap(true);
    QFont font = m_textLabel->font();
    font.setPointSize(9);
    m_textLabel->setFont(font);

    // The icon label has a fixed 64px width inside a 120px-wide tile, so it must
    // be explicitly centered — otherwise the layout left-aligns it while the
    // full-width text label below still looks centered.
    layout->addWidget(m_iconLabel, 0, Qt::AlignHCenter);
    layout->addWidget(m_textLabel);

    setFixedSize(120, 110);
    setCursor(Qt::PointingHandCursor);
}

ComponentButton::ComponentButton(const QString& name, ConnectionType type, const QPixmap& icon, QWidget* parent)
    : QWidget(parent)
    , m_iconLabel(new QLabel(this))
    , m_textLabel(new QLabel(name, this))
    , m_componentType(ComponentType::Class)
    , m_connectionType(type)
    , m_isConnectionButton(true)
    , m_isHovered(false)
    , m_isSelected(false)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);

    m_iconLabel->setPixmap(icon);
    m_iconLabel->setAlignment(Qt::AlignCenter);
    m_iconLabel->setFixedSize(64, 64);

    m_textLabel->setAlignment(Qt::AlignCenter);
    m_textLabel->setWordWrap(true);
    QFont font = m_textLabel->font();
    font.setPointSize(9);
    m_textLabel->setFont(font);

    // The icon label has a fixed 64px width inside a 120px-wide tile, so it must
    // be explicitly centered — otherwise the layout left-aligns it while the
    // full-width text label below still looks centered.
    layout->addWidget(m_iconLabel, 0, Qt::AlignHCenter);
    layout->addWidget(m_textLabel);

    setFixedSize(120, 110);
    setCursor(Qt::PointingHandCursor);
}

void ComponentButton::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragStartPosition = event->pos();
    }
    QWidget::mousePressEvent(event);
}

void ComponentButton::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && rect().contains(event->pos())) {
        emit clicked();
    }
    QWidget::mouseReleaseEvent(event);
}

void ComponentButton::mouseMoveEvent(QMouseEvent* event) {
    // Connection (link-type) tiles are click-only: there is nowhere to drop a
    // link type, so never start a drag for them.
    if (m_isConnectionButton) {
        return;
    }

    if (!(event->buttons() & Qt::LeftButton)) {
        return;
    }

    if ((event->pos() - m_dragStartPosition).manhattanLength() < QApplication::startDragDistance()) {
        return;
    }

    // Start drag operation
    QDrag* drag = new QDrag(this);
    QMimeData* mimeData = new QMimeData();
    mimeData->setData("application/x-uml-component", QByteArray::number(static_cast<int>(m_componentType)));

    drag->setMimeData(mimeData);

    // Create drag pixmap (show the icon being dragged)
    QPixmap dragPixmap(64, 64);
    dragPixmap.fill(Qt::transparent);
    QPainter painter(&dragPixmap);
    painter.setOpacity(0.7);
    painter.drawPixmap(0, 0, m_iconLabel->pixmap(Qt::ReturnByValue));
    drag->setPixmap(dragPixmap);
    drag->setHotSpot(QPoint(32, 32));

    drag->exec(Qt::CopyAction);
}

void ComponentButton::enterEvent(QEnterEvent* event) {
    m_isHovered = true;
    update();
    QWidget::enterEvent(event);
}

void ComponentButton::leaveEvent(QEvent* event) {
    m_isHovered = false;
    update();
    QWidget::leaveEvent(event);
}

void ComponentButton::setSelected(bool selected) {
    if (m_isSelected != selected) {
        m_isSelected = selected;
        update();
    }
}

void ComponentButton::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);

    if (m_isSelected) {
        // Persistent blue border marking the active (last-clicked) tile.
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor(100, 150, 255), 2));
        painter.setBrush(QColor(100, 150, 255, 30));
        painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 6, 6);
    } else if (m_isHovered) {
        // White border while hovering an unselected tile.
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor(255, 255, 255), 2));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 6, 6);
    }
}
