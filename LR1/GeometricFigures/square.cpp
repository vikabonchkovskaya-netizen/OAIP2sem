#include "square.h"
#include <qmath.h>
#include <stdexcept>

Square::Square(double side, const QPointF& center, QObject* parent)
    : Figure(parent), m_side(side), m_center(center) {
    if (side <= 0) {
        throw std::invalid_argument("Длина стороны должна быть положительной");
    }
    setColor(QColor(144, 238, 144)); // Зеленый
    updateVertices();
}

QRectF Square::boundingRect() const {
    return QRectF(m_center.x() - m_side/2, m_center.y() - m_side/2,
                  m_side, m_side);
}

void Square::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawRect(boundingRect());
}

double Square::area() const {
    return m_side * m_side;
}

double Square::perimeter() const {
    return 4 * m_side;
}

QPointF Square::centroid() const {
    return m_center;
}

void Square::move(const QPointF& delta) {
    m_center += delta;
    updateVertices();
}

void Square::rotate(double angle, const QPointF& center) {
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

void Square::scale(double factor, const QPointF& center) {
    m_side *= factor;
    double dx = m_center.x() - center.x();
    double dy = m_center.y() - center.y();
    m_center = QPointF(
        center.x() + dx * factor,
        center.y() + dy * factor
        );
    updateVertices();
}

void Square::updateVertices() {
    prepareGeometryChange();
}
