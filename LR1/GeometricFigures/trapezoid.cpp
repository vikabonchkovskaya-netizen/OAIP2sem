#include "trapezoid.h"
#include <qmath.h>
#include <stdexcept>

Trapezoid::Trapezoid(double base1, double base2, double height, const QPointF& center, QObject* parent)
    : Figure(parent), m_base1(base1), m_base2(base2), m_height(height), m_center(center) {
    if (base1 <= 0 || base2 <= 0 || height <= 0) {
        throw std::invalid_argument("Основания и высота должны быть положительными");
    }
    setColor(QColor(255, 165, 0)); // Оранжевый
    calculateVertices();
}

QRectF Trapezoid::boundingRect() const {
    double minX = m_vertices[0].x(), maxX = minX;
    double minY = m_vertices[0].y(), maxY = minY;
    for (int i = 1; i < 4; i++) {
        minX = qMin(minX, m_vertices[i].x());
        maxX = qMax(maxX, m_vertices[i].x());
        minY = qMin(minY, m_vertices[i].y());
        maxY = qMax(maxY, m_vertices[i].y());
    }
    return QRectF(minX, minY, maxX - minX, maxY - minY);
}

void Trapezoid::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawPolygon(QPolygonF(m_vertices));
}

double Trapezoid::area() const {
    return (m_base1 + m_base2) * m_height / 2;
}

double Trapezoid::perimeter() const {
    double leg = sqrt(pow((m_base1 - m_base2) / 2, 2) + m_height * m_height);
    return m_base1 + m_base2 + 2 * leg;
}

QPointF Trapezoid::centroid() const {
    // Центр масс трапеции: на линии симметрии
    double y = m_center.y() - m_height * (m_base1 + 2 * m_base2) / (3 * (m_base1 + m_base2));
    return QPointF(m_center.x(), y);
}

void Trapezoid::move(const QPointF& delta) {
    for (auto& v : m_vertices) v += delta;
    m_center += delta;
    prepareGeometryChange();
}

void Trapezoid::rotate(double angle, const QPointF& center) {
    double cosA = qCos(qDegreesToRadians(angle));
    double sinA = qSin(qDegreesToRadians(angle));
    for (auto& v : m_vertices) {
        double dx = v.x() - center.x();
        double dy = v.y() - center.y();
        v = QPointF(center.x() + dx * cosA - dy * sinA,
                    center.y() + dx * sinA + dy * cosA);
    }
    double dx = m_center.x() - center.x();
    double dy = m_center.y() - center.y();
    m_center = QPointF(center.x() + dx * cosA - dy * sinA,
                       center.y() + dx * sinA + dy * cosA);
    prepareGeometryChange();
}

void Trapezoid::scale(double factor, const QPointF& center) {
    for (auto& v : m_vertices) {
        double dx = v.x() - center.x();
        double dy = v.y() - center.y();
        v = QPointF(center.x() + dx * factor,
                    center.y() + dy * factor);
    }
    double dx = m_center.x() - center.x();
    double dy = m_center.y() - center.y();
    m_center = QPointF(center.x() + dx * factor,
                       center.y() + dy * factor);
    m_base1 *= factor;
    m_base2 *= factor;
    m_height *= factor;
    prepareGeometryChange();
}

void Trapezoid::calculateVertices() {
    double halfDiff = (m_base1 - m_base2) / 2;
    m_vertices = {
        QPointF(m_center.x() - m_base1/2, m_center.y() - m_height/2),
        QPointF(m_center.x() + m_base1/2, m_center.y() - m_height/2),
        QPointF(m_center.x() + m_base2/2, m_center.y() + m_height/2),
        QPointF(m_center.x() - m_base2/2, m_center.y() + m_height/2)
    };
}
