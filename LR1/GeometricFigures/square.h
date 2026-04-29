#ifndef SQUARE_H
#define SQUARE_H

#include "figure.h"

class Square : public Figure {
public:
    Square(double side, const QPointF& center, QObject* parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    double area() const override;
    double perimeter() const override;
    QPointF centroid() const override;

    void move(const QPointF& delta) override;
    void rotate(double angle, const QPointF& center) override;
    void scale(double factor, const QPointF& center) override;

private:
    double m_side;
    QPointF m_center;

    void updateVertices();
};

#endif // SQUARE_H
