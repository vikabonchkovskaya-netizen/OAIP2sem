#ifndef BOTLOGIC_H
#define BOTLOGIC_H

#include "field.h"
#include "difficulty.h"
#include <QPoint>
#include <QVector>

class BotLogic
{
public:
    BotLogic(Difficulty difficulty = Difficulty::Medium);

    QPoint makeShot(const Field &playerField);
    void setDifficulty(Difficulty difficulty);
    void reset();

private:
    Difficulty m_difficulty;
    QPoint m_lastHit;
    bool m_huntingMode;
    QVector<QPoint> m_targetQueue;

    QPoint randomShot(const Field &field);
    QPoint huntShot(const Field &field);
    QPoint smartShot(const Field &field);
    bool isValidTarget(const Field &field, int x, int y);
};

#endif // BOTLOGIC_H
