#include "mainwindow.h"
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <cmath>

// Реализация HumanItem
HumanItem::HumanItem() {
    // Голова: серый круг
    head = new QGraphicsEllipseItem(-10, -10, 20, 20);
    head->setBrush(QColor(200, 220, 255)); // светло-голубой

    // Тело: тёмно-серый прямоугольник
    body = new QGraphicsRectItem(-5, 0, 10, 40);
    body->setBrush(QColor(100, 100, 100));

    // Руки: чёрные линии
    leftArm = new QGraphicsLineItem(-5, 5, -20, 25);
    rightArm = new QGraphicsLineItem(5, 5, 20, 25);
    leftArm->setPen(QPen(Qt::black, 2));
    rightArm->setPen(QPen(Qt::black, 2));

    // Ноги: коричневые линии
    leftLeg = new QGraphicsLineItem(-5, 40, -15, 70);
    rightLeg = new QGraphicsLineItem(5, 40, 15, 70);
    leftLeg->setPen(QPen(QColor(139, 69, 19), 2)); // brown
    rightLeg->setPen(QPen(QColor(139, 69, 19), 2));

    addToGroup(head);
    addToGroup(body);
    addToGroup(leftArm);
    addToGroup(rightArm);
    addToGroup(leftLeg);
    addToGroup(rightLeg);
}

// Реализация MainWindow
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    scene(new QGraphicsScene(this)),
    view(new QGraphicsView(scene)),
    human(new HumanItem()),
    timer(new QTimer(this))
{
    setWindowTitle("Движущийся человечек");
    resize(800, 600);

    scene->setSceneRect(0, 0, 800, 600);
    scene->setBackgroundBrush(Qt::white); // белый фон

    human->setPos(100, 200);
    scene->addItem(human);

    setCentralWidget(view);

    connect(timer, &QTimer::timeout, this, &MainWindow::moveHuman);
    timer->start(50); // 50 мс = 20 кадров/сек
}

MainWindow::~MainWindow() {}

void MainWindow::moveHuman() {
    static double step = 0;
    step += 0.1;

    // Двигаем по X
    qreal newX = human->pos().x() + 2;
    if (newX > 700) {
        newX = 100; // цикл
    }
    human->setX(newX);

    // Анимация ног: поворот через sin
    qreal angleLeft = qSin(step) * 20;
    qreal angleRight = -qSin(step) * 20;

    // Устанавливаем поворот для ног (если они существуют)
    if (human->childItems().size() >= 6) {
        auto* leftLeg = dynamic_cast<QGraphicsLineItem*>(human->childItems()[4]);
        auto* rightLeg = dynamic_cast<QGraphicsLineItem*>(human->childItems()[5]);
        if (leftLeg) leftLeg->setRotation(angleLeft);
        if (rightLeg) rightLeg->setRotation(angleRight);
    }
}
