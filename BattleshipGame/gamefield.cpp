#include "gamefield.h"
#include <QPainter>
#include <QMouseEvent>
#include <QPen>

GameField::GameField(bool isPlayer, QWidget *parent)
    : QWidget(parent), m_field(nullptr), m_isPlayer(isPlayer),
    m_placementMode(false), m_cellSize(38), m_offset(35),
    m_shipsPlaced(0), m_horizontal(true)
{
    // Уменьшили клетку до 38, чтобы поле 100% влезало в интерфейс
    int totalSize = m_offset + (10 * m_cellSize) + 5;
    setFixedSize(totalSize, totalSize);
    setMouseTracking(true);
    m_shipSizes = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
}

void GameField::setField(Field *field) { m_field = field; update(); }
void GameField::setPlacementMode(bool placement) { m_placementMode = placement; update(); }
void GameField::resetShipsToPlace() { m_shipsPlaced = 0; }

QPoint GameField::getCellFromPos(const QPoint &pos) const {
    int x = (pos.x() - m_offset) / m_cellSize;
    int y = (pos.y() - m_offset) / m_cellSize;
    return QPoint(x, y);
}

void GameField::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(20, 30, 50));

    if (m_field) {
        drawGrid(painter);
        drawShips(painter);
        if (m_placementMode && m_isPlayer) {
            drawPlacementPreview(painter);
        }
    }
}

void GameField::drawGrid(QPainter &painter) {
    painter.setPen(QPen(QColor(100, 150, 255, 100), 1));
    for (int i = 0; i <= 10; ++i) {
        int pos = m_offset + i * m_cellSize;
        painter.drawLine(m_offset, pos, m_offset + 10 * m_cellSize, pos);
        painter.drawLine(pos, m_offset, pos, m_offset + 10 * m_cellSize);
    }
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    for (int i = 0; i < 10; ++i) {
        // Буквы
        painter.drawText(m_offset + i * m_cellSize, 0, m_cellSize, m_offset, Qt::AlignCenter, QString(QChar('A' + i)));
        // Цифры (теперь 10-ка точно видна)
        painter.drawText(0, m_offset + i * m_cellSize, m_offset - 5, m_cellSize, Qt::AlignCenter, QString::number(i + 1));
    }
}

void GameField::drawShips(QPainter &painter) {
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            CellState state = m_field->cellState(x, y);
            QRect cellRect(m_offset + x * m_cellSize + 2, m_offset + y * m_cellSize + 2, m_cellSize - 4, m_cellSize - 4);

            if (state == CellState::Ship && m_isPlayer) {
                painter.setBrush(QColor(120, 120, 130));
                painter.setPen(QPen(Qt::white, 1));
                painter.drawRoundedRect(cellRect, 3, 3);
            }
            else if (state == CellState::Hit || state == CellState::Sunk) {
                // Красный крест вместо заливки
                painter.setPen(QPen(Qt::red, 3));
                painter.drawLine(cellRect.topLeft(), cellRect.bottomRight());
                painter.drawLine(cellRect.topRight(), cellRect.bottomLeft());
            }
            else if (state == CellState::Miss) {
                painter.setBrush(QColor(80, 120, 200));
                painter.setPen(Qt::NoPen);
                painter.drawEllipse(cellRect.center(), 4, 4);
            }
        }
    }
}

void GameField::drawPlacementPreview(QPainter &painter) {
    QPoint cell = getCellFromPos(m_lastMousePos);
    if (cell.x() < 0 || cell.x() >= 10 || cell.y() < 0 || cell.y() >= 10) return;
    if (m_shipsPlaced >= m_shipSizes.size()) return;

    int size = m_shipSizes[m_shipsPlaced];
    bool canPlace = m_field->canPlaceShip(cell.x(), cell.y(), size, m_horizontal);

    painter.setBrush(canPlace ? QColor(0, 255, 0, 100) : QColor(255, 0, 0, 100));
    painter.setPen(Qt::NoPen);

    for (int i = 0; i < size; ++i) {
        int nx = m_horizontal ? cell.x() + i : cell.x();
        int ny = m_horizontal ? cell.y() : cell.y() + i;
        if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
            painter.drawRect(m_offset + nx * m_cellSize + 2, m_offset + ny * m_cellSize + 2, m_cellSize - 4, m_cellSize - 4);
        }
    }
}

void GameField::mousePressEvent(QMouseEvent *event) {
    if (!m_field) return;
    if (event->button() == Qt::RightButton) {
        m_horizontal = !m_horizontal; // Поворот
        update();
        return;
    }

    QPoint cell = getCellFromPos(event->pos());
    if (cell.x() < 0 || cell.x() >= 10 || cell.y() < 0 || cell.y() >= 10) return;

    if (m_placementMode && m_isPlayer && m_shipsPlaced < m_shipSizes.size()) {
        int size = m_shipSizes[m_shipsPlaced];
        if (m_field->canPlaceShip(cell.x(), cell.y(), size, m_horizontal)) {
            Ship ship(size, cell, m_horizontal);
            if (m_field->placeShip(ship)) {
                m_shipsPlaced++;
                emit shipPlaced();
                update();
            }
        }
    } else if (!m_placementMode && !m_isPlayer) {
        emit cellClicked(cell.x(), cell.y());
    }
}

void GameField::mouseMoveEvent(QMouseEvent *event) {
    m_lastMousePos = event->pos();
    update(); // Перерисовка для предпросмотра корабля
}

void GameField::mouseReleaseEvent(QMouseEvent *event) { Q_UNUSED(event) }
