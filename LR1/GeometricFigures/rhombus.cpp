#include "rhombus.h"
#include <qmath.h>
#include <stdexcept>

Rhombus::Rhombus(double side, const QPointF& center, QObject* parent)
    : Figure(parent), m_side(side), m_center(center) {
    if (side <= 0) {
        throw std::invalid_argument("Длина стороны должна быть положительной");
    }
    setColor(QColor(255, 105, 180)); // Розово-красный
    calculateVertices();
}

QRectF Rhombus::boundingRect() const {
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

void Rhombus::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawPolygon(QPolygonF(m_vertices));
}

double Rhombus::area() const {
    return m_side * m_side * sin(M_PI/3);
}

double Rhombus::perimeter() const {
    return 4 * m_side;
}

QPointF Rhombus::centroid() const {
    return (m_vertices[0] + m_vertices[1] + m_vertices[2] + m_vertices[3]) / 4.0;
}

void Rhombus::move(const QPointF& delta) {
    for (auto& v : m_vertices) v += delta;
    m_center += delta;
    prepareGeometryChange();
}

void Rhombus::rotate(double angle, const QPointF& center) {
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

void Rhombus::scale(double factor, const QPointF& center) {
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

void Rhombus::calculateVertices() {
    double d = m_side * sqrt(2);
    m_vertices = {
        QPointF(m_center.x(), m_center.y() - d/2),
        QPointF(m_center.x() + d/2, m_center.y()),
        QPointF(m_center.x(), m_center.y() + d/2),
        QPointF(m_center.x() - d/2, m_center.y())
    };
}
