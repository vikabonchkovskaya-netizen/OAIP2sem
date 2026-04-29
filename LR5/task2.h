#ifndef TASK2_H
#define TASK2_H

#include <QWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QTabWidget>
#include <QScrollArea>
#include "task2_string.h"

class Task2 : public QWidget
{
    Q_OBJECT

public:
    explicit Task2(QWidget *parent = nullptr);
    ~Task2();

private slots:
    void onTestMemcpy();
    void onTestMemmove();
    void onTestStrcpy();
    void onTestStrncpy();
    void onTestStrcat();
    void onTestStrncat();
    void onTestMemcmp();
    void onTestStrcmp();
    void onTestStrncmp();
    void onTestStrcoll();
    void onTestStrxfrm();
    void onTestStrtok();
    void onTestMemset();
    void onTestStrerror();
    void onTestStrlen();
    void onTestMyString();

private:
    void setupUI();
    void appendResult(const QString &text);
    void clearResult();

    QTextEdit *resultText;
    QLineEdit *input1;
    QLineEdit *input2;
    MyString testString;
};

#endif // TASK2_H
