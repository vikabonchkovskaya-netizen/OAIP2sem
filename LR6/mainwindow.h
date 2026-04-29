#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QInputDialog>
#include <fstream>
#include <string>
#include <cstring>

// Вариант 11: Структура Фирма
struct Firm {
    int id;                 // int
    double budget;          // double
    char rating;            // char
    bool isOpen;            // bool
    char name[50];          // статический строковый массив
    int codes[3];           // статический массив числового типа
};

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Задание 1
    void runTask1();

    // Задание 2 (Меню)
    void task2_WriteParagraph();
    void task2_ReadParagraph();
    void task2_WriteArray();
    void task2_ReadArray();
    void task2_WriteStructText();
    void task2_ReadStructText();
    void task2_WriteStructBin();
    void task2_ReadStructBin();
    void task2_WriteLine();
    void task2_ReadLines();
    void exitApp();

private:
    void log(const QString &text);
    QString getFileName(const QString &suffix);
    QTextEdit *logBox;
};
#endif // MAINWINDOW_H
