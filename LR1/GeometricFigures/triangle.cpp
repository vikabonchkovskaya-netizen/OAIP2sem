#include "triangle.h"
#include <qmath.h>
#include <stdexcept>

Triangle::Triangle(double side, const QPointF& center, QObject* parent)
    : Figure(parent), m_side(side), m_center(center) {
    if (side <= 0) {
        throw std::invalid_argument("Длина стороны должна быть положительной");
    }
    setColor(QColor(255, 215, 0)); // Золотой
    calculateVertices();
}

QRectF Triangle::boundingRect() const {
    double minX = m_vertices[0].x(), maxX = minX;
    double minY = m_vertices[0].y(), maxY = minY;
    for (int i = 1; i < 3; i++) {
        minX = qMin(minX, m_vertices[i].x());
        maxX = qMax(maxX, m_vertices[i].x());
        minY = qMin(minY, m_vertices[i].y());
        maxY = qMax(maxY, m_vertices[i].y());
    }
    return QRectF(minX, minY, maxX - minX, maxY - minY);
}

void Triangle::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawPolygon(QPolygonF(m_vertices));
}

double Triangle::area() const {
    return sqrt(3) * m_side * m_side / 4;
}

double Triangle::perimeter() const {
    return 3 * m_side;
}

QPointF Triangle::centroid() const {
    return (m_vertices[0] + m_vertices[1] + m_vertices[2]) / 3.0;
}

void Triangle::move(const QPointF& delta) {
    for (auto& v : m_vertices) v += delta;
    m_center += delta;
    prepareGeometryChange();
}

void Triangle::rotate(double angle, const QPointF& center) {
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

void Triangle::scale(double factor, const QPointF& center) {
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
    m_side *= factor;
    prepareGeometryChange();
}

void Triangle::calculateVertices() {
    double height = sqrt(3) * m_side / 2;
    m_vertices = {
        QPointF(m_center.x(), m_center.y() - height/2),
        QPointF(m_center.x() - m_side/2, m_center.y() + height/2),
        QPointF(m_center.x() + m_side/2, m_center.y() + height/2)
    };
}
