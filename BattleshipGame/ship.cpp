#include "ship.h"

Ship::Ship(int size, const QPoint &startPos, bool horizontal)
    : m_size(size)
    , m_hits(0)
    , m_horizontal(horizontal)
{
    for (int i = 0; i < size; ++i) {
        if (horizontal) {
            m_coordinates.append(QPoint(startPos.x() + i, startPos.y()));
        } else {
            m_coordinates.append(QPoint(startPos.x(), startPos.y() + i));
        }
    }
}

void Ship::hit()
{
    if (m_hits < m_size) {
        ++m_hits;
    }
}

bool Ship::contains(const QPoint &pos) const
{
    return m_coordinates.contains(pos);
}
