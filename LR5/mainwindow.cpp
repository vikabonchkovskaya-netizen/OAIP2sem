#include "mainwindow.h"
#include "task1.h"
#include "task2.h"
#include "task3.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Лабораторная работа №5");
    setMinimumSize(1200, 800);

    tabWidget = new QTabWidget(this);

    task1 = new Task1();
    tabWidget->addTab(task1, "Задание 1: Клавиатурный тренажёр");

    task2 = new Task2();
    tabWidget->addTab(task2, "Задание 2: Библиотека String");

    task3 = new Task3();
    tabWidget->addTab(task3, "Задание 3: BitSet");

    setCentralWidget(tabWidget);
}

MainWindow::~MainWindow()
{
}
