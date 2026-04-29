#ifndef FIELD_H
#define FIELD_H

#include "ship.h"
#include <QVector>
#include <QPoint>

enum class CellState {
    Empty,
    Ship,
    Hit,
    Miss,
    Sunk
};

class Field
{
public:
    static const int Size = 10;

    Field();

    CellState cellState(int x, int y) const;
    CellState cellState(const QPoint &pos) const { return cellState(pos.x(), pos.y()); }

    bool placeShip(const Ship &ship);
    bool canPlaceShip(int x, int y, int size, bool horizontal) const;

    bool receiveShot(int x, int y);
    bool receiveShot(const QPoint &pos) { return receiveShot(pos.x(), pos.y()); }

    bool allShipsSunk() const;
    QVector<Ship> ships() const { return m_ships; }
    void clear();

private:
    QVector<QVector<CellState>> m_grid;
    QVector<Ship> m_ships;

    void markShipAsSunk(const Ship &ship);
};

#endif // FIELD_H
