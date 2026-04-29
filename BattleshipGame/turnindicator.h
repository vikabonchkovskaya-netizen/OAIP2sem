#ifndef TURNINDICATOR_H
#define TURNINDICATOR_H

#include <QWidget>
#include <QLabel>

class TurnIndicator : public QWidget
{
    Q_OBJECT

public:
    explicit TurnIndicator(QWidget *parent = nullptr);
    void setPlayerTurn(bool isPlayerTurn);

private:
    QLabel *m_label;
};

#endif // TURNINDICATOR_H
