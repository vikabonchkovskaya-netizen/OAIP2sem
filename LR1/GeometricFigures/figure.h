#ifndef FIGURE_H
#define FIGURE_H

#include <QGraphicsItem>
#include <QObject>
#include <QPointF>
#include <QTimer>
#include <QPainter>
#include <QPen>
#include <QBrush>

class Figure : public QObject, public QGraphicsItem {
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)
public:
    explicit Figure(QObject *parent = nullptr);
    virtual ~Figure() {}

    virtual QRectF boundingRect() const override = 0;
    virtual void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override = 0;

    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual QPointF centroid() const = 0;

    virtual void move(const QPointF& delta) = 0;
    virtual void rotate(double angle, const QPointF& center) = 0;
    virtual void scale(double factor, const QPointF& center) = 0;

    void startRotation(double targetAngle, const QPointF& center, int duration);
    void startMoving(const QPointF& target, int duration);
    void startScaling(double targetFactor, const QPointF& center, int duration);

    void setColor(const QColor& color) { m_color = color; }
    QColor getColor() const { return m_color; }

signals:
    void updated();

protected slots:
    void animate();

protected:
    QTimer m_timer;
    int m_currentStep = 0;
    int m_totalSteps = 30;
    double m_targetAngle = 0.0;
    QPointF m_targetPoint;
    double m_targetFactor = 1.0;
    QPointF m_rotationCenter; // Фиксированная точка поворота
    QPointF m_center;
    double m_lastAngle = 0.0;
    QPointF m_lastPoint;
    double m_lastFactor = 1.0;
    QColor m_color = Qt::lightGray;

    friend class MainWindow;
};

#endif // FIGURE_H
