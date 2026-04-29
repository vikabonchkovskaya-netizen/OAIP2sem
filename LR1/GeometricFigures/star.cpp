#include "star.h"
#include <qmath.h>
#include <stdexcept>

Star::Star(double side, const QPointF& center, Type type, QObject* parent)
    : Figure(parent), m_side(side), m_center(center), m_type(type) {
    if (side <= 0) {
        throw std::invalid_argument("Длина стороны должна быть положительной");
    }
    setColor(QColor(255, 255, 0)); // Жёлтый
    calculateVertices();
}

QRectF Star::boundingRect() const {
    double minX = m_vertices[0].x(), maxX = minX;
    double minY = m_vertices[0].y(), maxY = minY;
    for (int i = 1; i < m_vertices.size(); i++) {
        minX = qMin(minX, m_vertices[i].x());
        maxX = qMax(maxX, m_vertices[i].x());
        minY = qMin(minY, m_vertices[i].y());
        maxY = qMax(maxY, m_vertices[i].y());
    }
    return QRectF(minX, minY, maxX - minX, maxY - minY);
}

void Star::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(getColor()));
    painter->drawPolygon(QPolygonF(m_vertices));
}

double Star::area() const {
    return m_side * m_side * 0.5;
}

double Star::perimeter() const {
    return m_side * 10;
}

QPointF Star::centroid() const {
    QPointF sum(0, 0);
    for (const auto& v : m_vertices) {
        sum += v;
    }
    return sum / m_vertices.size();
}

void Star::move(const QPointF& delta) {
    for (auto& v : m_vertices) v += delta;
    m_center += delta;
    prepareGeometryChange();
}

void Star::rotate(double angle, const QPointF& center) {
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

void Star::scale(double factor, const QPointF& center) {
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

void Star::calculateVertices() {
    if (m_type == PENTAGRAM) {
        double outer = m_side;
        double inner = outer / 2.5;
        for (int i = 0; i < 5; i++) {
            double angle = 2 * M_PI * i / 5;
            double x = m_center.x() + outer * cos(angle);
            double y = m_center.y() + outer * sin(angle);
            m_vertices.append(QPointF(x, y));

            angle += M_PI / 5;
            x = m_center.x() + inner * cos(angle);
            y = m_center.y() + inner * sin(angle);
            m_vertices.append(QPointF(x, y));
        }
    }
}
