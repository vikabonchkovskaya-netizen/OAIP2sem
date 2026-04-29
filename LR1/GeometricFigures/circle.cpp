#include "circle.h"
#include <qmath.h>
#include <stdexcept>

Circle::Circle(double radius, const QPointF& center, QObject* parent)
    : Figure(parent), m_radius(radius), m_center(center) {
    if (radius <= 0) {
        throw std::invalid_argument("Радиус должен быть положительным");
    }
    setColor(QColor(255, 182, 193)); // Розовый
}

QRectF Circle::boundingRect() const {
    return QRectF(m_center.x() - m_radius, m_center.y() - m_radius,
                  2 * m_radius, 2 * m_radius);
}

void Circle::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawEllipse(m_center, m_radius, m_radius);
}

double Circle::area() const {
    return M_PI * m_radius * m_radius;
}

double Circle::perimeter() const {
    return 2 * M_PI * m_radius;
}

QPointF Circle::centroid() const {
    return m_center;
}

void Circle::move(const QPointF& delta) {
    m_center += delta;
    prepareGeometryChange();
}

void Circle::rotate(double angle, const QPointF& center) {
    double dx = m_center.x() - center.x();
    double dy = m_center.y() - center.y();
    double cosA = qCos(qDegreesToRadians(angle));
    double sinA = qSin(qDegreesToRadians(angle));
    m_center = QPointF(
        center.x() + dx * cosA - dy * sinA,
        center.y() + dx * sinA + dy * cosA
        );
    prepareGeometryChange();
}

void Circle::scale(double factor, const QPointF& center) {
    m_radius *= factor;
    double dx = m_center.x() - center.x();
    double dy = m_center.y() - center.y();
    m_center = QPointF(
        center.x() + dx * factor,
        center.y() + dy * factor
        );
    prepareGeometryChange();
}
