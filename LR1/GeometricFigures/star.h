#ifndef STAR_H
#define STAR_H

#include "figure.h"

class Star : public Figure {
public:
    enum Type { PENTAGRAM = 5, HEXAGRAM = 6, OCTAGRAM = 8 };

    Star(double side, const QPointF& center, Type type, QObject* parent = nullptr);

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
    Type m_type;
    QVector<QPointF> m_vertices;

    void calculateVertices();
};

#endif // STAR_H
