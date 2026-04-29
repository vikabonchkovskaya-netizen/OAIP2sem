#include "movingrectangle.h"

MovableRectangle::MovableRectangle(int x, int y, int width, int height, QObject *parent)
    : QObject(parent)
{
    m_rect = QRect(x, y, width, height);
    m_boundaryWidth = 800;
    m_boundaryHeight = 600;
}

bool MovableRectangle::move(int dx, int dy)
{
    int newX = m_rect.x() + dx;
    int newY = m_rect.y() + dy;

    if (newX < 0) {
        emit boundaryError("Левая граница!");
        return false;
    }

    if (newX + m_rect.width() > m_boundaryWidth) {
        emit boundaryError("Правая граница!");
        return false;
    }

    if (newY < 0) {
        emit boundaryError("Верхняя граница!");
        return false;
    }

    if (newY + m_rect.height() > m_boundaryHeight) {
        emit boundaryError("Нижняя граница!");
        return false;
    }

    m_rect.moveTo(newX, newY);
    emit positionChanged(newX, newY);

    return true;
}

QRect MovableRectangle::getRect() const
{
    return m_rect;
}

void MovableRectangle::setBoundary(int width, int height)
{
    m_boundaryWidth = width;
    m_boundaryHeight = height;
}
