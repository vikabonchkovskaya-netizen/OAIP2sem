#include "mainwindow.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QTextEdit>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , playerTurn(true)
    , gameActive(false)
    , shipsToPlace(10)
{
    setWindowTitle("Морской Бой - Курсовая Работа");
    setMinimumSize(1300, 950);

    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    setupMenuScreen();
    setupPlacementScreen();
    setupGameScreen();

    stackedWidget->addWidget(menuScreen);
    stackedWidget->addWidget(placementScreen);
    stackedWidget->addWidget(gameScreen);

    showMainMenu();
}

MainWindow::~MainWindow() {}

void MainWindow::setupMenuScreen() {
    menuScreen = new QWidget();
    menuScreen->setStyleSheet("background-color: #1a1a2e;");
    QVBoxLayout *layout = new QVBoxLayout(menuScreen);

    QLabel *title = new QLabel("🚢 МОРСКОЙ БОЙ");
    title->setStyleSheet("color: #FFD700; font-size: 60px; font-weight: bold;");
    title->setAlignment(Qt::AlignCenter);

    QPushButton *startBtn = new QPushButton("ИГРАТЬ");
    startBtn->setFixedSize(300, 60);
    startBtn->setCursor(Qt::PointingHandCursor);
    startBtn->setStyleSheet("QPushButton { background-color: #0072ff; color: white; border-radius: 30px; font-size: 20px; font-weight: bold; } "
                            "QPushButton:hover { background-color: #00d9ff; }");

    connect(startBtn, &QPushButton::clicked, this, &MainWindow::startPlacementPhase);

    layout->addStretch();
    layout->addWidget(title);
    layout->addSpacing(50);
    layout->addWidget(startBtn, 0, Qt::AlignCenter);
    layout->addStretch();
}

void MainWindow::setupPlacementScreen() {
    placementScreen = new QWidget();
    placementScreen->setStyleSheet("background-color: #1a1a2e;");
    QVBoxLayout *mainLayout = new QVBoxLayout(placementScreen);

    QLabel *header = new QLabel("🚢 РАССТАВЬТЕ КОРАБЛИ");
    header->setStyleSheet("color: #FFD700; font-size: 36px; font-weight: bold;");
    header->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(header);

    placementInfoLabel = new QLabel("Осталось кораблей: 10");
    placementInfoLabel->setStyleSheet("color: #00d9ff; font-size: 22px; font-weight: bold;");
    placementInfoLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(placementInfoLabel);

    QHBoxLayout *contentLayout = new QHBoxLayout();

    playerFieldWidget = new GameField(true);
    playerFieldWidget->setField(&playerField);
    playerFieldWidget->setPlacementMode(true);
    contentLayout->addWidget(playerFieldWidget);

    QWidget *sidePanel = new QWidget();
    QVBoxLayout *sideLayout = new QVBoxLayout(sidePanel);

    // Твоя новая инструкция
    QLabel *helpTitle = new QLabel("ИНСТРУКЦИЯ:");
    helpTitle->setStyleSheet("color: #FFD700; font-size: 18px; font-weight: bold;");

    QTextEdit *helpBody = new QTextEdit();
    helpBody->setReadOnly(true);
    helpBody->setPlainText("1. ЛКМ - поставить\n"
                           "2. ПКМ - повернуть\n"
                           "3. Корабли не должны касаться.");
    helpBody->setStyleSheet("background: #16213e; color: #ffffff; border: 2px solid #00d9ff; "
                            "border-radius: 10px; font-size: 16px; padding: 10px;");
    helpBody->setMaximumHeight(130);

    completePlacementButton = new QPushButton("✅ ГОТОВО К БОЮ");
    completePlacementButton->setEnabled(false);
    completePlacementButton->setFixedSize(250, 60);
    completePlacementButton->setCursor(Qt::PointingHandCursor);
    completePlacementButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border-radius: 30px; font-size: 18px; font-weight: bold; } "
                                           "QPushButton:disabled { background-color: #555; color: #aaa; }");

    QPushButton *rndBtn = new QPushButton("🔄 СЛУЧАЙНО");
    rndBtn->setFixedSize(250, 60);
    rndBtn->setCursor(Qt::PointingHandCursor);
    rndBtn->setStyleSheet("background-color: #FF9800; color: white; border-radius: 30px; font-size: 18px; font-weight: bold;");

    connect(completePlacementButton, &QPushButton::clicked, this, &MainWindow::onPlacementComplete);
    connect(rndBtn, &QPushButton::clicked, this, &MainWindow::randomizePlayerShips);
    connect(playerFieldWidget, &GameField::shipPlaced, this, &MainWindow::updatePlacementInfo);

    sideLayout->addWidget(helpTitle);
    sideLayout->addWidget(helpBody);
    sideLayout->addSpacing(20);
    sideLayout->addWidget(completePlacementButton);
    sideLayout->addWidget(rndBtn);
    sideLayout->addStretch();

    contentLayout->addWidget(sidePanel);
    mainLayout->addLayout(contentLayout);
}

void MainWindow::setupGameScreen() {
    gameScreen = new QWidget();
    gameScreen->setStyleSheet("background-color: #1a1a2e;");
    QVBoxLayout *mainLayout = new QVBoxLayout(gameScreen);

    statusLabel = new QLabel("ВАШ ХОД");
    statusLabel->setStyleSheet("background-color: #2e7d32; color: white; font-size: 30px; font-weight: bold; padding: 10px; border-radius: 15px;");
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);

    QHBoxLayout *fieldsLayout = new QHBoxLayout();

    // Поле игрока
    QVBoxLayout *pLayout = new QVBoxLayout();
    QLabel *pTitle = new QLabel("ВАШ ФЛОТ");
    pTitle->setStyleSheet("color: #4CAF50; font-size: 20px; font-weight: bold;");
    pLayout->addWidget(pTitle, 0, Qt::AlignCenter);
    GameField *pView = new GameField(true);
    pView->setField(&playerField);
    pLayout->addWidget(pView);
    fieldsLayout->addLayout(pLayout);

    // Поле компьютера
    QVBoxLayout *cLayout = new QVBoxLayout();
    QLabel *cTitle = new QLabel("ФЛОТ ПРОТИВНИКА");
    cTitle->setStyleSheet("color: #f44336; font-size: 20px; font-weight: bold;");
    cLayout->addWidget(cTitle, 0, Qt::AlignCenter);
    computerFieldWidget = new GameField(false);
    computerFieldWidget->setField(&computerField);
    connect(computerFieldWidget, &GameField::cellClicked, this, &MainWindow::makePlayerShot);
    cLayout->addWidget(computerFieldWidget);
    fieldsLayout->addLayout(cLayout);

    mainLayout->addLayout(fieldsLayout);

    QPushButton *toMenu = new QPushButton("← В ГЛАВНОЕ МЕНЮ");
    toMenu->setFixedSize(250, 50);
    toMenu->setStyleSheet("background-color: #607D8B; color: white; border-radius: 25px; font-weight: bold;");
    connect(toMenu, &QPushButton::clicked, this, &MainWindow::showMainMenu);
    mainLayout->addWidget(toMenu, 0, Qt::AlignCenter);
}

void MainWindow::startPlacementPhase() {
    playerField.clear();
    shipsToPlace = 10;
    playerFieldWidget->setField(&playerField);
    playerFieldWidget->setPlacementMode(true);
    playerFieldWidget->resetShipsToPlace();
    updatePlacementInfo();
    stackedWidget->setCurrentWidget(placementScreen);
}

void MainWindow::updatePlacementInfo() {
    // В GameField есть список размеров, мы считаем количество поставленных кораблей
    // В данном случае shipsToPlace обновляется через сигнал
    if (shipsToPlace > 0) {
        placementInfoLabel->setText(QString("Осталось кораблей: %1").arg(shipsToPlace));
        completePlacementButton->setEnabled(false);
    } else {
        placementInfoLabel->setText("✅ Все корабли расставлены!");
        completePlacementButton->setEnabled(true);
    }
}

void MainWindow::randomizePlayerShips() {
    playerField.clear();
    ShipManager::placeShipsRandomly(playerField);
    shipsToPlace = 0;
    updatePlacementInfo();
    playerFieldWidget->update();
}

void MainWindow::onPlacementComplete() {
    computerField.clear();
    ShipManager::placeShipsRandomly(computerField);
    gameActive = true;
    playerTurn = true;
    statusLabel->setText("ВАШ ХОД");
    statusLabel->setStyleSheet("background-color: #2e7d32; color: white; font-size: 30px; font-weight: bold; padding: 10px; border-radius: 15px;");
    stackedWidget->setCurrentWidget(gameScreen);
}

void MainWindow::makePlayerShot(int x, int y) {
    if (!gameActive || !playerTurn) return;

    if (computerField.receiveShot(x, y)) {
        if (computerField.allShipsSunk()) {
            gameActive = false;
            statusLabel->setText("🏆 ВЫ ПОБЕДИЛИ!");
            statusLabel->setStyleSheet("background-color: #FFD700; color: black; font-size: 35px; font-weight: bold; padding: 10px; border-radius: 15px;");
        }
    } else {
        playerTurn = false;
        statusLabel->setText("⏳ ХОД ПРОТИВНИКА...");
        statusLabel->setStyleSheet("background-color: #c62828; color: white; font-size: 30px; font-weight: bold; padding: 10px; border-radius: 15px;");
        QTimer::singleShot(800, this, &MainWindow::computerTurn);
    }
    computerFieldWidget->update();
}

void MainWindow::computerTurn() {
    if (!gameActive) return;

    int x, y;
    do {
        x = rand() % 10;
        y = rand() % 10;
    } while (playerField.cellState(x, y) == CellState::Hit ||
             playerField.cellState(x, y) == CellState::Miss ||
             playerField.cellState(x, y) == CellState::Sunk);

    if (playerField.receiveShot(x, y)) {
        if (playerField.allShipsSunk()) {
            gameActive = false;
            statusLabel->setText("💀 ВЫ ПРОИГРАЛИ");
            statusLabel->setStyleSheet("background-color: #000000; color: #ff0000; font-size: 35px; font-weight: bold; padding: 10px; border-radius: 15px;");
        } else {
            QTimer::singleShot(800, this, &MainWindow::computerTurn);
        }
    } else {
        playerTurn = true;
        statusLabel->setText("⚔️ ВАШ ХОД");
        statusLabel->setStyleSheet("background-color: #2e7d32; color: white; font-size: 30px; font-weight: bold; padding: 10px; border-radius: 15px;");
    }
    playerFieldWidget->update();
}

void MainWindow::showMainMenu() {
    stackedWidget->setCurrentWidget(menuScreen);
}
