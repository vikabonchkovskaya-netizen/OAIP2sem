#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QSplitter>
#include <QScrollArea>
#include <QTabWidget>
#include "figure.h"
#include "circle.h"
#include "rectangle.h"
#include "square.h"
#include "triangle.h"
#include "rhombus.h"
#include "hexagon.h"
#include "star.h"
#include "trapezoid.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddFigure();
    void onRotate();
    void onScale();
    void onMove();
    void onUpdateScene();
    void onFigureSelected(int index);
    void onFigureUpdated();

private:
    void setupUI();
    void setupConnections();
    void clearInputFields();
    void updateInputFieldsForFigure(const QString& figureType);
    void updateFigureInfo();

    QGraphicsScene *scene;
    QList<Figure*> figures;
    Figure* currentFigure = nullptr;

    // UI Elements
    QComboBox *figureTypeComboBox;
    QDoubleSpinBox *radiusSpinBox;
    QDoubleSpinBox *widthSpinBox;
    QDoubleSpinBox *heightSpinBox;
    QDoubleSpinBox *sideSpinBox;
    QDoubleSpinBox *angleSpinBox;
    QDoubleSpinBox *scaleSpinBox;
    QDoubleSpinBox *moveXSpinBox;
    QDoubleSpinBox *moveYSpinBox;
    QPushButton *addButton;
    QPushButton *rotateButton;
    QPushButton *scaleButton;
    QPushButton *moveButton;
    QLabel *statusLabel;

    // Правая часть: информация и управление
    QWidget *rightPanel;
    QLabel *areaLabel;
    QLabel *perimeterLabel;
    QLabel *centroidLabel;

    // Панель управления (в правой части)
    QWidget *controlPanel;
    QGroupBox *creationGroup;
    QGroupBox *transformationGroup;
};

#endif // MAINWINDOW_H
