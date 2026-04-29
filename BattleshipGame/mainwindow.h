#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include "gamefield.h"
#include "field.h"
#include "shipmanager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void startPlacementPhase();
    void randomizePlayerShips();
    void onPlacementComplete();
    void makePlayerShot(int x, int y);
    void computerTurn();
    void showMainMenu();

private:
    void setupMenuScreen();
    void setupPlacementScreen();
    void setupGameScreen();
    void updatePlacementInfo();

    QStackedWidget *stackedWidget;

    // Экраны
    QWidget *menuScreen;
    QWidget *placementScreen;
    QWidget *gameScreen;

    // Виджеты
    GameField *playerFieldWidget;
    GameField *computerFieldWidget;
    QLabel *placementInfoLabel;
    QLabel *statusLabel;
    QPushButton *completePlacementButton;

    // Логика
    Field playerField;
    Field computerField;
    bool playerTurn;
    bool gameActive;
    int shipsToPlace;
};

#endif // MAINWINDOW_H
