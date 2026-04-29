#ifndef GAMEFIELD_H
#define GAMEFIELD_H

#include <QWidget>
#include <QVector>
#include <QPoint>
#include "field.h"

class GameField : public QWidget
{
    Q_OBJECT
public:
    explicit GameField(bool isPlayer, QWidget *parent = nullptr);
    void setField(Field *field);
    void setPlacementMode(bool placement);
    void resetShipsToPlace();

signals:
    void cellClicked(int x, int y);
    void shipPlaced();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    Field *m_field;
    bool m_isPlayer;
    bool m_placementMode;
    int m_cellSize;
    int m_offset;

    int m_shipsPlaced;
    QVector<int> m_shipSizes;
    bool m_horizontal;
    QPoint m_lastMousePos;

    QPoint getCellFromPos(const QPoint &pos) const;
    void drawGrid(QPainter &painter);
    void drawShips(QPainter &painter);
    void drawPlacementPreview(QPainter &painter);
};

#endif // GAMEFIELD_H
