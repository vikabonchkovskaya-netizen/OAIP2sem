#ifndef POLYGON_H
#define POLYGON_H

#include "figure.h"
#include <QVector>

// Базовый класс для всех многоугольников
class Polygon : public Figure {
    Q_OBJECT
public:
    Polygon(const QVector<QPointF>& vertices, QObject* parent = nullptr);
    Polygon(QObject* parent = nullptr) : Figure(parent) {}

    double area() const override;
    double perimeter() const override;
    QPointF centroid() const override;
    void move(const QPointF& delta) override;
    void rotate(double angle, const QPointF& center) override;
    void scale(double factor, const QPointF& center) override;

    // Реализация методов QGraphicsItem
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    QVector<QPointF> vertices;
    void updateBoundingBox();

private:
    QRectF boundingBox;
};

#endif // POLYGON_H
