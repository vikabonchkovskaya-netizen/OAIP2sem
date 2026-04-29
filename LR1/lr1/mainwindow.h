#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>
#include <QGraphicsEllipseItem>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QColor>

class HumanItem : public QGraphicsItemGroup {
public:
    explicit HumanItem();

private:
    QGraphicsEllipseItem* head;
    QGraphicsRectItem* body;
    QGraphicsLineItem* leftArm;
    QGraphicsLineItem* rightArm;
    QGraphicsLineItem* leftLeg;
    QGraphicsLineItem* rightLeg;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void moveHuman();

private:
    QGraphicsScene* scene;
    QGraphicsView* view;
    HumanItem* human;
    QTimer* timer;
};

#endif // MAINWINDOW_H
