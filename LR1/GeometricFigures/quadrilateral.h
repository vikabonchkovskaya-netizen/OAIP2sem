#ifndef QUADRILATERAL_H
#define QUADRILATERAL_H

#include "polygon.h"

// Базовый класс для всех четырехугольников
class Quadrilateral : public Polygon {
    Q_OBJECT
public:
    Quadrilateral(const QVector<QPointF>& vertices, QObject* parent = nullptr);
};

#endif // QUADRILATERAL_H
