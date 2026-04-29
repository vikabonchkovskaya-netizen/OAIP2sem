#include "soldier.h"

Soldier::Soldier(int x, int y, int width, int height, QObject *parent)
    : MovableRectangle(x, y, width, height, parent)
{
    m_isSaluting = false;
    m_name = "Рядовой";
}

void Soldier::salute()
{
    m_isSaluting = !m_isSaluting;
    if (m_isSaluting)
        emit saluteStarted();
    else
        emit saluteEnded();
}

bool Soldier::move(int dx, int dy)
{
    if (m_isSaluting) {
        return false;
    }
    return MovableRectangle::move(dx, dy);
}

void Soldier::setPosition(int x, int y)
{
    m_rect.moveTo(x, y);
}
