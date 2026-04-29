#ifndef SHIP_H
#define SHIP_H

#include <QPoint>
#include <QVector>

class Ship
{
public:
    Ship(int size, const QPoint &startPos, bool horizontal);

    int size() const { return m_size; }
    int hits() const { return m_hits; }
    bool isSunk() const { return m_hits >= m_size; }
    QVector<QPoint> coordinates() const { return m_coordinates; }
    bool isHorizontal() const { return m_horizontal; }

    void hit();
    bool contains(const QPoint &pos) const;

private:
    int m_size;
    int m_hits;
    bool m_horizontal;
    QVector<QPoint> m_coordinates;
};

#endif // SHIP_H
