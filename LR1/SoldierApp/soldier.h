#ifndef SOLDIER_H
#define SOLDIER_H

#include "movingrectangle.h"
#include <QString>

class Soldier : public MovableRectangle
{
    Q_OBJECT

private:
    bool m_isSaluting;
    QString m_name;

public:
    explicit Soldier(int x = 0, int y = 0,
                     int width = 50, int height = 120,
                     QObject *parent = nullptr);

    void salute();
    bool isSaluting() const { return m_isSaluting; }
    void setName(const QString &name) { m_name = name; }
    QString getName() const { return m_name; }
    bool move(int dx, int dy) override;
    void setPosition(int x, int y);

signals:
    void saluteStarted();
    void saluteEnded();
};

#endif // SOLDIER_H
