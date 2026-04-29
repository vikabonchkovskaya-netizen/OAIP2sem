#ifndef SHIPMANAGER_H
#define SHIPMANAGER_H

#include "field.h"
#include "ship.h"
#include <QVector>
#include <QPoint>

class ShipManager
{
public:
    static void placeShipsRandomly(Field &field);
    static bool placeAllShips(Field &field);
    static QVector<int> getShipSizes();

private:
    static bool tryPlaceShip(Field &field, int size);
};

#endif // SHIPMANAGER_H
