#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "figure.h"

class Rectangle : public Figure {
public:
    Rectangle(double width, double height, const QPointF& center, QObject* parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    double area() const override;
    double perimeter() const override;
    QPointF centroid() const override;

    void move(const QPointF& delta) override;
    void rotate(double angle, const QPointF& center) override;
    void scale(double factor, const QPointF& center) override;

private:
    double m_width, m_height;
    QPointF m_center;

    void updateVertices();
};

#endif // RECTANGLE_H
