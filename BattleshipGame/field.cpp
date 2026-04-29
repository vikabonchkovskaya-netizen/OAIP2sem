#include "field.h"

Field::Field()
{
    m_grid.resize(Size, QVector<CellState>(Size, CellState::Empty));
}

CellState Field::cellState(int x, int y) const
{
    if (x >= 0 && x < Size && y >= 0 && y < Size) {
        return m_grid[y][x];
    }
    return CellState::Empty;
}

bool Field::canPlaceShip(int x, int y, int size, bool horizontal) const
{
    if (horizontal) {
        if (x + size > Size) return false;
    } else {
        if (y + size > Size) return false;
    }

    int startX = qMax(0, x - 1);
    int endX = qMin(Size - 1, horizontal ? x + size : x + 1);
    int startY = qMax(0, y - 1);
    int endY = qMin(Size - 1, horizontal ? y + 1 : y + size);

    for (int i = startY; i <= endY; ++i) {
        for (int j = startX; j <= endX; ++j) {
            if (m_grid[i][j] == CellState::Ship) {
                return false;
            }
        }
    }

    return true;
}

bool Field::placeShip(const Ship &ship)
{
    if (ship.coordinates().isEmpty()) {
        return false;
    }

    QPoint start = ship.coordinates().first();
    bool horizontal = ship.isHorizontal();
    int size = ship.size();

    if (!canPlaceShip(start.x(), start.y(), size, horizontal)) {
        return false;
    }

    for (const QPoint &pos : ship.coordinates()) {
        m_grid[pos.y()][pos.x()] = CellState::Ship;
    }

    m_ships.append(ship);
    return true;
}

bool Field::receiveShot(int x, int y)
{
    if (x < 0 || x >= Size || y < 0 || y >= Size) {
        return false;
    }

    CellState &cell = m_grid[y][x];

    if (cell == CellState::Ship) {
        cell = CellState::Hit;

        for (Ship &ship : m_ships) {
            if (ship.contains(QPoint(x, y))) {
                ship.hit();
                if (ship.isSunk()) {
                    markShipAsSunk(ship);
                }
                break;
            }
        }

        return true;
    } else if (cell == CellState::Empty) {
        cell = CellState::Miss;
        return false;
    }

    return false;
}

void Field::markShipAsSunk(const Ship &ship)
{
    for (const QPoint &pos : ship.coordinates()) {
        m_grid[pos.y()][pos.x()] = CellState::Sunk;
    }
}

bool Field::allShipsSunk() const
{
    for (const Ship &ship : m_ships) {
        if (!ship.isSunk()) {
            return false;
        }
    }
    return true;
}

void Field::clear()
{
    m_grid.clear();
    m_ships.clear();
    m_grid.resize(Size, QVector<CellState>(Size, CellState::Empty));
}
