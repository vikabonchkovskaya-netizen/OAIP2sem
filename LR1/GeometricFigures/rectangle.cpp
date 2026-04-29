#include "rectangle.h"
#include <qmath.h>
#include <stdexcept>

Rectangle::Rectangle(double width, double height, const QPointF& center, QObject* parent)
    : Figure(parent), m_width(width), m_height(height), m_center(center) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Ширина и высота должны быть положительными");
    }
    setColor(QColor(173, 216, 230)); // Голубой
    updateVertices();
}

QRectF Rectangle::boundingRect() const {
    return QRectF(m_center.x() - m_width/2, m_center.y() - m_height/2,
                  m_width, m_height);
}

void Rectangle::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawRect(boundingRect());
}

double Rectangle::area() const {
    return m_width * m_height;
}

double Rectangle::perimeter() const {
    return 2 * (m_width + m_height);
}

QPointF Rectangle::centroid() const {
    return m_center;
}

void Rectangle::move(const QPointF& delta) {
    m_center += delta;
    updateVertices();
}

void Rectangle::rotate(double angle, const QPointF& center) {
    double dx = m_center.x() - center.x();
    double dy = m_center.y() - center.y();
    double cosA = qCos(qDegreesToRadians(angle));
    double sinA = qSin(qDegreesToRadians(angle));
    m_center = QPointF(
        center.x() + dx * cosA - dy * sinA,
        center.y() + dx * sinA + dy * cosA
        );
    updateVertices();
}

void Rectangle::scale(double factor, const QPointF& center) {
    m_width *= factor;
    m_height *= factor;
    double dx = m_center.x() - center.x();
    double dy = m_center.y() - center.y();
    m_center = QPointF(
        center.x() + dx * factor,
        center.y() + dy * factor
        );
    updateVertices();
}

void Rectangle::updateVertices() {
    prepareGeometryChange();
}
