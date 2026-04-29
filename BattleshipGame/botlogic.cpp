#include "botlogic.h"
#include <QRandomGenerator>

BotLogic::BotLogic(Difficulty difficulty)
    : m_difficulty(difficulty)
    , m_huntingMode(false)
{
}

void BotLogic::setDifficulty(Difficulty difficulty)
{
    m_difficulty = difficulty;
}

void BotLogic::reset()
{
    m_lastHit = QPoint(-1, -1);
    m_huntingMode = false;
    m_targetQueue.clear();
}

QPoint BotLogic::makeShot(const Field &playerField)
{
    switch (m_difficulty) {
    case Difficulty::Easy:
        return randomShot(playerField);
    case Difficulty::Medium:
        return smartShot(playerField);
    case Difficulty::Hard:
        return smartShot(playerField);
    default:
        return randomShot(playerField);
    }
}

QPoint BotLogic::randomShot(const Field &field)
{
    QRandomGenerator *rng = QRandomGenerator::global();
    int x, y;

    do {
        x = rng->bounded(Field::Size);
        y = rng->bounded(Field::Size);
    } while (field.cellState(x, y) != CellState::Empty &&
             field.cellState(x, y) != CellState::Ship);

    return QPoint(x, y);
}

QPoint BotLogic::smartShot(const Field &field)
{
    if (m_huntingMode && !m_targetQueue.isEmpty()) {
        QPoint target = m_targetQueue.takeFirst();

        if (target.x() >= 0 && target.x() < Field::Size &&
            target.y() >= 0 && target.y() < Field::Size &&
            (field.cellState(target) == CellState::Empty ||
             field.cellState(target) == CellState::Ship)) {
            return target;
        }
    }

    QPoint shot = randomShot(field);

    if (field.cellState(shot) == CellState::Ship) {
        m_huntingMode = true;
        m_lastHit = shot;

        QVector<QPoint> neighbors = {
            QPoint(shot.x(), shot.y() - 1),
            QPoint(shot.x(), shot.y() + 1),
            QPoint(shot.x() - 1, shot.y()),
            QPoint(shot.x() + 1, shot.y())
        };

        for (const QPoint &p : neighbors) {
            if (isValidTarget(field, p.x(), p.y())) {
                m_targetQueue.append(p);
            }
        }
    }

    return shot;
}

bool BotLogic::isValidTarget(const Field &field, int x, int y)
{
    if (x < 0 || x >= Field::Size || y < 0 || y >= Field::Size) {
        return false;
    }

    CellState state = field.cellState(x, y);
    return state == CellState::Empty || state == CellState::Ship;
}

QPoint BotLogic::huntShot(const Field &field)
{
    Q_UNUSED(field)
    return QPoint(-1, -1);
}
