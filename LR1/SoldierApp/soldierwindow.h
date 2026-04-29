#ifndef SOLDIERWINDOW_H
#define SOLDIERWINDOW_H

#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QPushButton>
#include <QMessageBox>
#include <QResizeEvent>
#include "soldier.h"

class SoldierWindow : public QWidget
{
    Q_OBJECT

public:
    SoldierWindow(QWidget *parent = nullptr);
    ~SoldierWindow();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;

private slots:
    void moveLeft();
    void moveRight();
    void toggleSalute();
    void resetPosition();

private:
    Soldier *m_soldier;
    QPushButton *m_btnLeft;
    QPushButton *m_btnRight;
    QPushButton *m_btnSalute;
    QPushButton *m_btnReset;

    int m_startX;
    int m_startY;

    void drawSoldier(QPainter &painter);
};

#endif // SOLDIERWINDOW_H
