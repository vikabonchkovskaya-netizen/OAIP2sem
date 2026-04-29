#ifndef MOVINGRECTANGLE_H
#define MOVINGRECTANGLE_H

#include <QObject>
#include <QRect>

class MovableRectangle : public QObject
{
    Q_OBJECT

protected:
    QRect m_rect;
    int m_boundaryWidth;
    int m_boundaryHeight;

public:
    explicit MovableRectangle(int x = 0, int y = 0,
                              int width = 50, int height = 100,
                              QObject *parent = nullptr);

    virtual bool move(int dx, int dy);
    QRect getRect() const;
    void setBoundary(int width, int height);
    int getX() const { return m_rect.x(); }
    int getY() const { return m_rect.y(); }
    int getWidth() const { return m_rect.width(); }
    int getHeight() const { return m_rect.height(); }

signals:
    void positionChanged(int x, int y);
    void boundaryError(const QString &message);
};

#endif // MOVINGRECTANGLE_H
