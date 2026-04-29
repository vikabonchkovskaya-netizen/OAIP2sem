#include "polygon.h"
#include <qmath.h>
#include <stdexcept>
#include <QPolygonF>

Polygon::Polygon(const QVector<QPointF>& vertices, QObject* parent)
    : Figure(parent), vertices(vertices)
{
    if (vertices.size() < 3) {
        throw std::invalid_argument("Многоугольник должен иметь не менее 3 вершин");
    }
    updateBoundingBox();
}

double Polygon::area() const {
    double area = 0.0;
    int n = vertices.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        area += vertices[i].x() * vertices[j].y() -
                vertices[j].x() * vertices[i].y();
    }
    return qAbs(area) / 2.0;
}

double Polygon::perimeter() const {
    double perimeter = 0.0;
    int n = vertices.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        perimeter += QLineF(vertices[i], vertices[j]).length();
    }
    return perimeter;
}

QPointF Polygon::centroid() const {
    double cx = 0.0, cy = 0.0;
    double signedArea = 0.0;
    int n = vertices.size();

    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        double x0 = vertices[i].x();
        double y0 = vertices[i].y();
        double x1 = vertices[j].x();
        double y1 = vertices[j].y();
        double a = x0 * y1 - x1 * y0;
        signedArea += a;
        cx += (x0 + x1) * a;
        cy += (y0 + y1) * a;
    }

    signedArea *= 0.5;
    cx /= (6.0 * signedArea);
    cy /= (6.0 * signedArea);

    return QPointF(cx, cy);
}

void Polygon::move(const QPointF& delta) {
    for (QPointF& v : vertices) {
        v += delta;
    }
    updateBoundingBox();
    prepareGeometryChange();
    emit updated();
}

void Polygon::rotate(double angle, const QPointF& center) {
    double cosA = qCos(qDegreesToRadians(angle));
    double sinA = qSin(qDegreesToRadians(angle));

    for (QPointF& v : vertices) {
        double dx = v.x() - center.x();
        double dy = v.y() - center.y();
        v.setX(center.x() + dx * cosA - dy * sinA);
        v.setY(center.y() + dx * sinA + dy * cosA);
    }
    updateBoundingBox();
    prepareGeometryChange();
    emit updated();
}

void Polygon::scale(double factor, const QPointF& center) {
    for (QPointF& v : vertices) {
        double dx = v.x() - center.x();
        double dy = v.y() - center.y();
        v.setX(center.x() + dx * factor);
        v.setY(center.y() + dy * factor);
    }
    updateBoundingBox();
    prepareGeometryChange();
    emit updated();
}

QRectF Polygon::boundingRect() const {
    return boundingBox;
}

void Polygon::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(Qt::lightGray));
    painter->drawPolygon(QPolygonF(vertices));
}

void Polygon::updateBoundingBox() {
    if (vertices.isEmpty()) {
        boundingBox = QRectF();
        return;
    }

    double minX = vertices[0].x();
    double maxX = minX;
    double minY = vertices[0].y();
    double maxY = minY;

    for (int i = 1; i < vertices.size(); ++i) {
        minX = qMin(minX, vertices[i].x());
        maxX = qMax(maxX, vertices[i].x());
        minY = qMin(minY, vertices[i].y());
        maxY = qMax(maxY, vertices[i].y());
    }

    boundingBox = QRectF(minX, minY, maxX - minX, maxY - minY);
}
