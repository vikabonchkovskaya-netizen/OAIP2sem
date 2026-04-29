#include "soldierwindow.h"

SoldierWindow::SoldierWindow(QWidget *parent)
    : QWidget(parent)
{
    m_startX = 350;
    m_startY = 390;

    m_soldier = new Soldier(m_startX, m_startY, 50, 120, this);

    m_btnLeft = new QPushButton("← Влево", this);
    m_btnRight = new QPushButton("Вправо →", this);
    m_btnSalute = new QPushButton("Отдать честь", this);
    m_btnReset = new QPushButton("Сброс", this);

    m_btnLeft->setGeometry(50, 20, 130, 40);
    m_btnRight->setGeometry(200, 20, 130, 40);
    m_btnSalute->setGeometry(350, 20, 150, 40);
    m_btnReset->setGeometry(520, 20, 120, 40);

    m_btnLeft->setStyleSheet("QPushButton { background-color: #2196F3; color: white; font-weight: bold; font-size: 12px; border-radius: 5px; } QPushButton:hover { background-color: #0b7dda; }");
    m_btnRight->setStyleSheet("QPushButton { background-color: #2196F3; color: white; font-weight: bold; font-size: 12px; border-radius: 5px; } QPushButton:hover { background-color: #0b7dda; }");
    m_btnSalute->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; font-size: 12px; border-radius: 5px; } QPushButton:hover { background-color: #45a049; }");
    m_btnReset->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-weight: bold; font-size: 12px; border-radius: 5px; } QPushButton:hover { background-color: #da190b; }");

    connect(m_btnLeft, &QPushButton::clicked, this, &SoldierWindow::moveLeft);
    connect(m_btnRight, &QPushButton::clicked, this, &SoldierWindow::moveRight);
    connect(m_btnSalute, &QPushButton::clicked, this, &SoldierWindow::toggleSalute);
    connect(m_btnReset, &QPushButton::clicked, this, &SoldierWindow::resetPosition);

    setWindowTitle("Солдатик - Лабораторная №1");
    setMinimumSize(900, 650);
    resize(900, 650);
}

SoldierWindow::~SoldierWindow()
{
    delete m_soldier;
}

void SoldierWindow::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);

    m_startX = width()/2 - 25;
    m_startY = height() - 180;

    m_soldier->setPosition(m_startX, m_startY);
    m_soldier->setBoundary(width(), height());

    update();
}

void SoldierWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    m_soldier->setBoundary(width(), height());
}

void SoldierWindow::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(0, 0, width(), height() - 80, QColor(135, 206, 235));

    painter.setBrush(QColor(34, 139, 34));
    painter.setPen(Qt::NoPen);
    painter.drawRect(0, height() - 80, width(), 80);

    painter.setBrush(QColor(0, 100, 0));
    painter.drawRect(0, height() - 80, width(), 15);

    drawSoldier(painter);

    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 11, QFont::Bold));
    QRect rect = m_soldier->getRect();
    painter.drawText(10, height() - 15,
                     QString("X: %1  Y: %2  |  %3")
                         .arg(rect.x())
                         .arg(rect.y())
                         .arg(m_soldier->isSaluting() ? "🫡 ОТДАЕТ ЧЕСТЬ" : "Стоит"));
}

void SoldierWindow::drawSoldier(QPainter &painter)
{
    QRect rect = m_soldier->getRect();
    int x = rect.x();
    int y = rect.y();
    int w = rect.width();
    int h = rect.height();

    bool isSaluting = m_soldier->isSaluting();

    // ФУРАЖКА
    painter.setBrush(QColor(30, 80, 30));
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(x - 5, y, w + 10, 15);
    painter.setBrush(QColor(20, 60, 20));
    painter.drawEllipse(x + w/2 - 10, y + 11, 20, 6);
    painter.setBrush(Qt::red);
    painter.drawEllipse(x + w/2 - 4, y + 3, 8, 8);

    // ГОЛОВА
    painter.setBrush(QColor(255, 220, 180));
    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(x, y + 15, w, 35);

    // Глаза
    painter.setBrush(Qt::black);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(x + 12, y + 28, 5, 5);
    painter.drawEllipse(x + w - 17, y + 28, 5, 5);

    // Рот
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(x + 15, y + 40, x + w - 15, y + 40);

    // ТЕЛО
    painter.setBrush(QColor(60, 100, 60));
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(x, y + 50, w, 45);

    // Пуговицы
    painter.setBrush(Qt::yellow);
    painter.drawEllipse(x + w/2 - 4, y + 58, 8, 8);
    painter.drawEllipse(x + w/2 - 4, y + 72, 8, 8);
    painter.drawEllipse(x + w/2 - 4, y + 86, 8, 8);

    // Ремень
    painter.setBrush(QColor(101, 67, 33));
    painter.drawRect(x - 3, y + 88, w + 6, 9);

    // НОГИ
    painter.setBrush(QColor(40, 80, 40));
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(x + 10, y + 97, 14, 30);
    painter.drawRect(x + w - 24, y + 97, 14, 30);

    // Ботинки
    painter.setBrush(Qt::black);
    painter.drawRect(x + 7, y + 125, 20, 8);
    painter.drawRect(x + w - 27, y + 125, 20, 8);

    // РУКИ
    int shoulderY = y + 54;

    if (isSaluting) {
        // Правая рука поднята
        painter.setPen(QPen(Qt::black, 3));
        painter.setBrush(Qt::NoBrush);
        painter.drawLine(x + w - 2, shoulderY, x + w + 4, shoulderY + 10);
        painter.drawLine(x + w + 4, shoulderY + 10, x + w + 2, shoulderY - 8);

        painter.setBrush(QColor(255, 220, 180));
        painter.setPen(QPen(Qt::black, 2));
        painter.drawEllipse(x + w - 10, y + 10, 14, 12);

        painter.setPen(QPen(Qt::black, 1));
        painter.drawLine(x + w - 8, y + 12, x + w - 3, y + 20);
        painter.drawLine(x + w - 5, y + 11, x + w, y + 19);

        // Левая рука опущена
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(Qt::black, 3));
        painter.drawLine(x + 2, shoulderY, x - 6, shoulderY + 32);

        painter.setBrush(QColor(255, 220, 180));
        painter.setPen(QPen(Qt::black, 2));
        painter.drawEllipse(x - 13, shoulderY + 28, 12, 12);

    } else {
        // Обе руки опущены
        painter.setPen(QPen(Qt::black, 3));
        painter.setBrush(Qt::NoBrush);
        painter.drawLine(x + w - 2, shoulderY, x + w + 6, shoulderY + 30);

        painter.setBrush(QColor(255, 220, 180));
        painter.setPen(QPen(Qt::black, 2));
        painter.drawEllipse(x + w + 1, shoulderY + 26, 12, 12);

        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(Qt::black, 3));
        painter.drawLine(x + 2, shoulderY, x - 6, shoulderY + 30);

        painter.setBrush(QColor(255, 220, 180));
        painter.setPen(QPen(Qt::black, 2));
        painter.drawEllipse(x - 13, shoulderY + 26, 12, 12);
    }
}

void SoldierWindow::moveLeft()
{
    int step = 25;
    bool success = m_soldier->move(-step, 0);

    if (!success) {
        QMessageBox::information(this, "Граница", "Достигнута левая граница!");
    }
    update();
}

void SoldierWindow::moveRight()
{
    int step = 25;
    bool success = m_soldier->move(step, 0);

    if (!success) {
        QMessageBox::information(this, "Граница", "Достигнута правая граница!");
    }
    update();
}

void SoldierWindow::toggleSalute()
{
    m_soldier->salute();
    update();

    if (m_soldier->isSaluting()) {
        m_btnSalute->setText("Опустить руку");
        m_btnSalute->setStyleSheet("QPushButton { background-color: #ff9800; color: white; font-weight: bold; font-size: 12px; border-radius: 5px; } QPushButton:hover { background-color: #e68900; }");
    } else {
        m_btnSalute->setText("Отдать честь");
        m_btnSalute->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; font-size: 12px; border-radius: 5px; } QPushButton:hover { background-color: #45a049; }");
    }
}

void SoldierWindow::resetPosition()
{
    m_soldier->setPosition(m_startX, m_startY);

    if (m_soldier->isSaluting()) {
        m_soldier->salute();
    }

    m_btnSalute->setText("Отдать честь");
    m_btnSalute->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; font-size: 12px; border-radius: 5px; } QPushButton:hover { background-color: #45a049; }");

    update();
    QMessageBox::information(this, "Сброс",
                             QString("Солдат возвращен на позицию!\nX: %1, Y: %2").arg(m_startX).arg(m_startY));
}
