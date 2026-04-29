#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>

class Task1;
class Task2;
class Task3;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QTabWidget *tabWidget;
    Task1 *task1;
    Task2 *task2;
    Task3 *task3;
};

#endif // MAINWINDOW_H
