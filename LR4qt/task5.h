#ifndef TASK5_H
#define TASK5_H

#include <QMainWindow>
#include "task4.h"

template <typename T1, typename T2>
class Pair {
public:
    T1 first;
    T2 second;

    Pair() : first(), second() {}
    Pair(const T1& a, const T2& b) : first(a), second(b) {}
};

QT_BEGIN_NAMESPACE
namespace Ui { class Task5; }
QT_END_NAMESPACE

class Task5 : public QMainWindow {
    Q_OBJECT

public:
    Task5(QWidget *parent = nullptr);
    ~Task5();

private slots:
    void on_btnPushBack_clicked();
    void on_btnPopBack_clicked();
    void on_btnInsert_clicked();
    void on_btnErase_clicked();
    void on_btnClear_clicked();
    void on_btnSwap_clicked();
    void on_btnResize_clicked();
    void on_btnAssign_clicked();
    void on_btnReserve_clicked();
    void on_btnRefresh_clicked();

private:
    Ui::Task5 *ui;
    void updateDisplay();
    void log(const QString& text);

    typedef Pair<int, double> InnerPair;
    typedef Pair< Vector<int>, Vector<InnerPair> > OuterPair;

    OuterPair* data;
};

#endif // TASK5_H
