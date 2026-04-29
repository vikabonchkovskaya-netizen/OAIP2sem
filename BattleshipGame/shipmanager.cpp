#include "shipmanager.h"
#include <QRandomGenerator>

QVector<int> ShipManager::getShipSizes()
{
    return {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
}

void ShipManager::placeShipsRandomly(Field &field)
{
    field.clear();
    placeAllShips(field);
}

bool ShipManager::placeAllShips(Field &field)
{
    QVector<int> sizes = getShipSizes();

    for (int size : sizes) {
        if (!tryPlaceShip(field, size)) {
            return false;
        }
    }
    return true;
}

bool ShipManager::tryPlaceShip(Field &field, int size)
{
    QRandomGenerator *rng = QRandomGenerator::global();
    int attempts = 0;
    const int maxAttempts = 100;

    while (attempts < maxAttempts) {
        int x = rng->bounded(Field::Size);
        int y = rng->bounded(Field::Size);
        bool horizontal = rng->bounded(2) == 0;

        if (field.canPlaceShip(x, y, size, horizontal)) {
            Ship ship(size, QPoint(x, y), horizontal);
            return field.placeShip(ship);
        }

        ++attempts;
    }

    return false;
}
