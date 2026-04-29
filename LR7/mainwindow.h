#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QListWidget>
#include <QTreeWidget>
#include <QSpinBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"
#include "task5.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_task1GenerateButton_clicked();
    void on_task1RemoveNegativeButton_clicked();
    void on_task1ClearButton_clicked();
    void on_task2InsertButton_clicked();
    void on_task2DeleteMaxLeftButton_clicked();
    void on_task2BalanceButton_clicked();
    void on_task2ClearButton_clicked();
    void on_task3InsertButton_clicked();
    void on_task3CountAboveAverageButton_clicked();
    void on_task3ClearButton_clicked();
    void on_task4InsertButton_clicked();
    void on_task4CompareHashButton_clicked();
    void on_task4ClearButton_clicked();
    void on_task5PushBackButton_clicked();
    void on_task5PushFrontButton_clicked();
    void on_task5PopBackButton_clicked();
    void on_task5PopFrontButton_clicked();
    void on_task5ClearButton_clicked();

private:
    void createTask1Tab();
    void createTask2Tab();
    void createTask3Tab();
    void createTask4Tab();
    void createTask5Tab();
    void createUI();

    void updateTask1Display();
    void updateTask2Display();
    void updateTask3Display();
    void updateTask4Display();
    void updateTask5Display();

    Task1<int>* m_task1Queue;
    Task2<int, QString>* m_task2Tree;
    Task3<int, int>* m_task3Hash;
    Task4<int, QString>* m_task4Hash;
    Task5<int>* m_task5Deque;

    QTabWidget* m_tabWidget;

    QListWidget* m_task1ListWidget;
    QLabel* m_task1SizeLabel;
    QSpinBox* m_task1CountSpinBox;
    QSpinBox* m_task1MinSpinBox;
    QSpinBox* m_task1MaxSpinBox;
    QPushButton* m_task1GenerateButton;
    QPushButton* m_task1RemoveNegativeButton;
    QPushButton* m_task1ClearButton;

    QTreeWidget* m_task2TreeWidget;
    QLabel* m_task2SizeLabel;
    QSpinBox* m_task2KeySpinBox;
    QLineEdit* m_task2ValueEdit;
    QPushButton* m_task2InsertButton;
    QPushButton* m_task2DeleteMaxLeftButton;
    QPushButton* m_task2BalanceButton;
    QPushButton* m_task2ClearButton;

    QListWidget* m_task3Memo;
    QLabel* m_task3SizeLabel;
    QSpinBox* m_task3KeySpinBox;
    QSpinBox* m_task3ValueSpinBox;
    QPushButton* m_task3InsertButton;
    QPushButton* m_task3CountAboveAverageButton;
    QPushButton* m_task3ClearButton;

    QLabel* m_task4InfoLabel;
    QSpinBox* m_task4KeySpinBox;
    QLineEdit* m_task4ValueEdit;
    QSpinBox* m_task4SearchKeySpinBox;
    QPushButton* m_task4InsertButton;
    QPushButton* m_task4CompareHashButton;
    QPushButton* m_task4ClearButton;

    QListWidget* m_task5ListWidget;
    QLabel* m_task5SizeLabel;
    QSpinBox* m_task5ValueSpinBox;
    QPushButton* m_task5PushBackButton;
    QPushButton* m_task5PushFrontButton;
    QPushButton* m_task5PopBackButton;
    QPushButton* m_task5PopFrontButton;
    QPushButton* m_task5ClearButton;
};

#endif // MAINWINDOW_H
