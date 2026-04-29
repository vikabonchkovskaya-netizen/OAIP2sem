#include "hexagon.h"
#include <qmath.h>
#include <stdexcept>

Hexagon::Hexagon(double side, const QPointF& center, QObject* parent)
    : Figure(parent), m_side(side), m_center(center) {
    if (side <= 0) {
        throw std::invalid_argument("Длина стороны должна быть положительной");
    }
    setColor(QColor(100, 149, 237)); // Королевский синий
    calculateVertices();
}

QRectF Hexagon::boundingRect() const {
    double minX = m_vertices[0].x(), maxX = minX;
    double minY = m_vertices[0].y(), maxY = minY;
    for (int i = 1; i < 6; i++) {
        minX = qMin(minX, m_vertices[i].x());
        maxX = qMax(maxX, m_vertices[i].x());
        minY = qMin(minY, m_vertices[i].y());
        maxY = qMax(maxY, m_vertices[i].y());
    }
    return QRectF(minX, minY, maxX - minX, maxY - minY);
}

void Hexagon::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawPolygon(QPolygonF(m_vertices));
}

double Hexagon::area() const {
    return (3 * sqrt(3) * m_side * m_side) / 2;
}

double Hexagon::perimeter() const {
    return 6 * m_side;
}

QPointF Hexagon::centroid() const {
    QPointF sum(0, 0);
    for (const auto& v : m_vertices) {
        sum += v;
    }
    return sum / m_vertices.size();
}

void Hexagon::move(const QPointF& delta) {
    for (auto& v : m_vertices) v += delta;
    m_center += delta;
    prepareGeometryChange();
}

void Hexagon::rotate(double angle, const QPointF& center) {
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

void Hexagon::scale(double factor, const QPointF& center) {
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

void Hexagon::calculateVertices() {
    for (int i = 0; i < 6; i++) {
        double angle = 2 * M_PI * i / 6;
        double x = m_center.x() + m_side * cos(angle);
        double y = m_center.y() + m_side * sin(angle);
        m_vertices.append(QPointF(x, y));
    }
}
