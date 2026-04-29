#include "quadrilateral.h"

Quadrilateral::Quadrilateral(const QVector<QPointF>& vertices, QObject* parent)
    : Polygon(vertices, parent)
{
    if (vertices.size() != 4) {
        throw std::invalid_argument("Четырехугольник должен иметь ровно 4 вершины");
    }
}
