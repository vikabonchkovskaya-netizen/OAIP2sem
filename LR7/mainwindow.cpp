#include "mainwindow.h"
#include <QPalette>
#include <QColor>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_task1Queue = new Task1<int>();
    m_task2Tree = new Task2<int, QString>();
    m_task3Hash = new Task3<int, int>();
    m_task4Hash = new Task4<int, QString>();
    m_task5Deque = new Task5<int>();

    createUI();
}

MainWindow::~MainWindow()
{
    delete m_task1Queue;
    delete m_task2Tree;
    delete m_task3Hash;
    delete m_task4Hash;
    delete m_task5Deque;
}

void MainWindow::createUI()
{
    setWindowTitle("ЛР7 - Лабораторная работа");
    resize(1200, 800);

    // Устанавливаем нежный розовый фон для главного окна
    QPalette palette;
    QColor softPink(255, 240, 245); // Lavender Blush - очень нежный розовый
    palette.setColor(QPalette::Window, softPink);
    palette.setColor(QPalette::Base, QColor(255, 250, 250)); // Snow white
    setPalette(palette);
    setAutoFillBackground(true);

    m_tabWidget = new QTabWidget(this);

    // Стилизация вкладок
    m_tabWidget->setStyleSheet(
        "QTabWidget::pane { "
        "    border: 2px solid #FFB6C1; "
        "    background: #FFF0F5; "
        "    border-radius: 10px; "
        "} "
        "QTabBar::tab { "
        "    background: #FFD1DC; "
        "    color: #8B4513; "
        "    padding: 10px 20px; "
        "    margin-right: 5px; "
        "    border-top-left-radius: 8px; "
        "    border-top-right-radius: 8px; "
        "    font-weight: bold; "
        "} "
        "QTabBar::tab:selected { "
        "    background: #FFB6C1; "
        "    color: #8B0000; "
        "} "
        "QTabBar::tab:hover { "
        "    background: #FFC0CB; "
        "}"
        );

    setCentralWidget(m_tabWidget);

    createTask1Tab();
    createTask2Tab();
    createTask3Tab();
    createTask4Tab();
    createTask5Tab();
}

void MainWindow::createTask1Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    // Фон вкладки
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(255, 245, 250));
    tab->setPalette(palette);
    tab->setAutoFillBackground(true);

    m_task1ListWidget = new QListWidget();
    m_task1ListWidget->setStyleSheet(
        "QListWidget { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 5px; "
        "    font-size: 14px; "
        "} "
        "QListWidget::item { "
        "    padding: 5px; "
        "    border-radius: 4px; "
        "} "
        "QListWidget::item:selected { "
        "    background: #FFD1DC; "
        "    color: #8B0000; "
        "} "
        "QListWidget::item:hover { "
        "    background: #FFE4E1; "
        "}"
        );
    mainLayout->addWidget(m_task1ListWidget);

    QHBoxLayout* controlsLayout = new QHBoxLayout();

    controlsLayout->addWidget(new QLabel("Количество:"));
    m_task1CountSpinBox = new QSpinBox();
    m_task1CountSpinBox->setRange(1, 100);
    m_task1CountSpinBox->setValue(10);
    m_task1CountSpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    controlsLayout->addWidget(m_task1CountSpinBox);

    controlsLayout->addWidget(new QLabel("Мин:"));
    m_task1MinSpinBox = new QSpinBox();
    m_task1MinSpinBox->setRange(-100, 100);
    m_task1MinSpinBox->setValue(-50);
    m_task1MinSpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    controlsLayout->addWidget(m_task1MinSpinBox);

    controlsLayout->addWidget(new QLabel("Макс:"));
    m_task1MaxSpinBox = new QSpinBox();
    m_task1MaxSpinBox->setRange(-100, 100);
    m_task1MaxSpinBox->setValue(50);
    m_task1MaxSpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    controlsLayout->addWidget(m_task1MaxSpinBox);

    m_task1GenerateButton = new QPushButton("Сгенерировать");
    m_task1GenerateButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFB6C1, stop:1 #FF69B4); "
        "    color: white; "
        "    border: 2px solid #FF1493; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF69B4, stop:1 #FF1493); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF1493, stop:1 #C71585); "
        "}"
        );
    controlsLayout->addWidget(m_task1GenerateButton);

    m_task1RemoveNegativeButton = new QPushButton("Удалить отрицательные");
    m_task1RemoveNegativeButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFA07A, stop:1 #FF6347); "
        "    color: white; "
        "    border: 2px solid #CD5C5C; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF6347, stop:1 #FF4500); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF4500, stop:1 #DC143C); "
        "}"
        );
    controlsLayout->addWidget(m_task1RemoveNegativeButton);

    m_task1ClearButton = new QPushButton("Очистить");
    m_task1ClearButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DDA0DD, stop:1 #DA70D6); "
        "    color: white; "
        "    border: 2px solid #BA55D3; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DA70D6, stop:1 #9370DB); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #9370DB, stop:0 #8A2BE2); "
        "}"
        );
    controlsLayout->addWidget(m_task1ClearButton);

    mainLayout->addLayout(controlsLayout);

    m_task1SizeLabel = new QLabel("Размер: 0");
    m_task1SizeLabel->setStyleSheet(
        "QLabel { "
        "    background: #FFF0F5; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 8px; "
        "    font-weight: bold; "
        "    font-size: 14px; "
        "    color: #8B0000; "
        "}"
        );
    mainLayout->addWidget(m_task1SizeLabel);

    connect(m_task1GenerateButton, &QPushButton::clicked, this, &MainWindow::on_task1GenerateButton_clicked);
    connect(m_task1RemoveNegativeButton, &QPushButton::clicked, this, &MainWindow::on_task1RemoveNegativeButton_clicked);
    connect(m_task1ClearButton, &QPushButton::clicked, this, &MainWindow::on_task1ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 1: Очередь");
}

void MainWindow::createTask2Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(255, 245, 250));
    tab->setPalette(palette);
    tab->setAutoFillBackground(true);

    m_task2TreeWidget = new QTreeWidget();
    m_task2TreeWidget->setColumnCount(2);
    m_task2TreeWidget->setHeaderLabels(QStringList() << "Ключ" << "Значение");
    m_task2TreeWidget->setStyleSheet(
        "QTreeWidget { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 5px; "
        "    font-size: 14px; "
        "} "
        "QTreeWidget::item { "
        "    padding: 5px; "
        "    border-radius: 4px; "
        "} "
        "QTreeWidget::item:selected { "
        "    background: #FFD1DC; "
        "    color: #8B0000; "
        "} "
        "QTreeWidget::item:hover { "
        "    background: #FFE4E1; "
        "} "
        "QHeaderView::section { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFB6C1, stop:1 #FF69B4); "
        "    color: white; "
        "    border: 1px solid #FF1493; "
        "    padding: 5px; "
        "    font-weight: bold; "
        "}"
        );
    mainLayout->addWidget(m_task2TreeWidget);

    QHBoxLayout* controlsLayout = new QHBoxLayout();

    controlsLayout->addWidget(new QLabel("Ключ:"));
    m_task2KeySpinBox = new QSpinBox();
    m_task2KeySpinBox->setRange(-1000, 1000);
    m_task2KeySpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    controlsLayout->addWidget(m_task2KeySpinBox);

    controlsLayout->addWidget(new QLabel("Значение:"));
    m_task2ValueEdit = new QLineEdit();
    m_task2ValueEdit->setStyleSheet(
        "QLineEdit { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QLineEdit:hover { "
        "    border: 2px solid #FF69B4; "
        "} "
        "QLineEdit:focus { "
        "    border: 2px solid #FF1493; "
        "}"
        );
    controlsLayout->addWidget(m_task2ValueEdit);

    m_task2InsertButton = new QPushButton("Вставить");
    m_task2InsertButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFB6C1, stop:1 #FF69B4); "
        "    color: white; "
        "    border: 2px solid #FF1493; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF69B4, stop:1 #FF1493); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF1493, stop:1 #C71585); "
        "}"
        );
    controlsLayout->addWidget(m_task2InsertButton);

    m_task2DeleteMaxLeftButton = new QPushButton("Удалить макс. из левой ветви");
    m_task2DeleteMaxLeftButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFA07A, stop:1 #FF6347); "
        "    color: white; "
        "    border: 2px solid #CD5C5C; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF6347, stop:1 #FF4500); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF4500, stop:1 #DC143C); "
        "}"
        );
    controlsLayout->addWidget(m_task2DeleteMaxLeftButton);

    m_task2BalanceButton = new QPushButton("Сбалансировать");
    m_task2BalanceButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #98FB98, stop:1 #3CB371); "
        "    color: #006400; "
        "    border: 2px solid #2E8B57; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #3CB371, stop:1 #2E8B57); "
        "    color: white; "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #2E8B57, stop:1 #006400); "
        "}"
        );
    controlsLayout->addWidget(m_task2BalanceButton);

    m_task2ClearButton = new QPushButton("Очистить");
    m_task2ClearButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DDA0DD, stop:1 #DA70D6); "
        "    color: white; "
        "    border: 2px solid #BA55D3; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DA70D6, stop:1 #9370DB); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #9370DB, stop:0 #8A2BE2); "
        "}"
        );
    controlsLayout->addWidget(m_task2ClearButton);

    mainLayout->addLayout(controlsLayout);

    m_task2SizeLabel = new QLabel("Размер: 0");
    m_task2SizeLabel->setStyleSheet(
        "QLabel { "
        "    background: #FFF0F5; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 8px; "
        "    font-weight: bold; "
        "    font-size: 14px; "
        "    color: #8B0000; "
        "}"
        );
    mainLayout->addWidget(m_task2SizeLabel);

    connect(m_task2InsertButton, &QPushButton::clicked, this, &MainWindow::on_task2InsertButton_clicked);
    connect(m_task2DeleteMaxLeftButton, &QPushButton::clicked, this, &MainWindow::on_task2DeleteMaxLeftButton_clicked);
    connect(m_task2BalanceButton, &QPushButton::clicked, this, &MainWindow::on_task2BalanceButton_clicked);
    connect(m_task2ClearButton, &QPushButton::clicked, this, &MainWindow::on_task2ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 2: Дерево");
}

void MainWindow::createTask3Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(255, 245, 250));
    tab->setPalette(palette);
    tab->setAutoFillBackground(true);

    m_task3Memo = new QListWidget();
    m_task3Memo->setStyleSheet(
        "QListWidget { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 5px; "
        "    font-size: 14px; "
        "} "
        "QListWidget::item { "
        "    padding: 5px; "
        "    border-radius: 4px; "
        "} "
        "QListWidget::item:selected { "
        "    background: #FFD1DC; "
        "    color: #8B0000; "
        "} "
        "QListWidget::item:hover { "
        "    background: #FFE4E1; "
        "}"
        );
    mainLayout->addWidget(m_task3Memo);

    QHBoxLayout* controlsLayout = new QHBoxLayout();

    controlsLayout->addWidget(new QLabel("Ключ:"));
    m_task3KeySpinBox = new QSpinBox();
    m_task3KeySpinBox->setRange(0, 1000);
    m_task3KeySpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    controlsLayout->addWidget(m_task3KeySpinBox);

    controlsLayout->addWidget(new QLabel("Значение:"));
    m_task3ValueSpinBox = new QSpinBox();
    m_task3ValueSpinBox->setRange(0, 1000);
    m_task3ValueSpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    controlsLayout->addWidget(m_task3ValueSpinBox);

    m_task3InsertButton = new QPushButton("Вставить");
    m_task3InsertButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFB6C1, stop:1 #FF69B4); "
        "    color: white; "
        "    border: 2px solid #FF1493; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF69B4, stop:1 #FF1493); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF1493, stop:1 #C71585); "
        "}"
        );
    controlsLayout->addWidget(m_task3InsertButton);

    m_task3CountAboveAverageButton = new QPushButton("Посчитать выше среднего");
    m_task3CountAboveAverageButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #87CEEB, stop:1 #4682B4); "
        "    color: white; "
        "    border: 2px solid #4169E1; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #4682B4, stop:1 #4169E1); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #4169E1, stop:1 #0000CD); "
        "}"
        );
    controlsLayout->addWidget(m_task3CountAboveAverageButton);

    m_task3ClearButton = new QPushButton("Очистить");
    m_task3ClearButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DDA0DD, stop:1 #DA70D6); "
        "    color: white; "
        "    border: 2px solid #BA55D3; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DA70D6, stop:1 #9370DB); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #9370DB, stop:0 #8A2BE2); "
        "}"
        );
    controlsLayout->addWidget(m_task3ClearButton);

    mainLayout->addLayout(controlsLayout);

    m_task3SizeLabel = new QLabel("Размер: 0");
    m_task3SizeLabel->setStyleSheet(
        "QLabel { "
        "    background: #FFF0F5; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 8px; "
        "    font-weight: bold; "
        "    font-size: 14px; "
        "    color: #8B0000; "
        "}"
        );
    mainLayout->addWidget(m_task3SizeLabel);

    connect(m_task3InsertButton, &QPushButton::clicked, this, &MainWindow::on_task3InsertButton_clicked);
    connect(m_task3CountAboveAverageButton, &QPushButton::clicked, this, &MainWindow::on_task3CountAboveAverageButton_clicked);
    connect(m_task3ClearButton, &QPushButton::clicked, this, &MainWindow::on_task3ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 3: Хеш-таблица");
}

void MainWindow::createTask4Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(255, 245, 250));
    tab->setPalette(palette);
    tab->setAutoFillBackground(true);

    QHBoxLayout* insertLayout = new QHBoxLayout();
    insertLayout->addWidget(new QLabel("Ключ:"));
    m_task4KeySpinBox = new QSpinBox();
    m_task4KeySpinBox->setRange(0, 1000);
    m_task4KeySpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    insertLayout->addWidget(m_task4KeySpinBox);

    insertLayout->addWidget(new QLabel("Значение:"));
    m_task4ValueEdit = new QLineEdit();
    m_task4ValueEdit->setStyleSheet(
        "QLineEdit { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QLineEdit:hover { "
        "    border: 2px solid #FF69B4; "
        "} "
        "QLineEdit:focus { "
        "    border: 2px solid #FF1493; "
        "}"
        );
    insertLayout->addWidget(m_task4ValueEdit);

    m_task4InsertButton = new QPushButton("Вставить");
    m_task4InsertButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFB6C1, stop:1 #FF69B4); "
        "    color: white; "
        "    border: 2px solid #FF1493; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF69B4, stop:1 #FF1493); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF1493, stop:1 #C71585); "
        "}"
        );
    insertLayout->addWidget(m_task4InsertButton);
    mainLayout->addLayout(insertLayout);

    QHBoxLayout* searchLayout = new QHBoxLayout();
    searchLayout->addWidget(new QLabel("Ключ поиска:"));
    m_task4SearchKeySpinBox = new QSpinBox();
    m_task4SearchKeySpinBox->setRange(0, 1000);
    m_task4SearchKeySpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    searchLayout->addWidget(m_task4SearchKeySpinBox);

    m_task4CompareHashButton = new QPushButton("Сравнить хеши");
    m_task4CompareHashButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFD700, stop:1 #FFA500); "
        "    color: #8B4513; "
        "    border: 2px solid #FF8C00; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFA500, stop:1 #FF8C00); "
        "    color: white; "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF8C00, stop:1 #FF6347); "
        "}"
        );
    searchLayout->addWidget(m_task4CompareHashButton);

    m_task4ClearButton = new QPushButton("Очистить");
    m_task4ClearButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DDA0DD, stop:1 #DA70D6); "
        "    color: white; "
        "    border: 2px solid #BA55D3; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DA70D6, stop:1 #9370DB); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #9370DB, stop:0 #8A2BE2); "
        "}"
        );
    searchLayout->addWidget(m_task4ClearButton);
    mainLayout->addLayout(searchLayout);

    m_task4InfoLabel = new QLabel("Размер: 0, Вместимость: 16, Коэфф. загрузки: 0.00");
    m_task4InfoLabel->setStyleSheet(
        "QLabel { "
        "    background: #FFF0F5; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 10px; "
        "    font-weight: bold; "
        "    font-size: 14px; "
        "    color: #8B0000; "
        "}"
        );
    mainLayout->addWidget(m_task4InfoLabel);

    connect(m_task4InsertButton, &QPushButton::clicked, this, &MainWindow::on_task4InsertButton_clicked);
    connect(m_task4CompareHashButton, &QPushButton::clicked, this, &MainWindow::on_task4CompareHashButton_clicked);
    connect(m_task4ClearButton, &QPushButton::clicked, this, &MainWindow::on_task4ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 4: Открытая адресация");
}

void MainWindow::createTask5Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(255, 245, 250));
    tab->setPalette(palette);
    tab->setAutoFillBackground(true);

    m_task5ListWidget = new QListWidget();
    m_task5ListWidget->setStyleSheet(
        "QListWidget { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 5px; "
        "    font-size: 14px; "
        "} "
        "QListWidget::item { "
        "    padding: 5px; "
        "    border-radius: 4px; "
        "} "
        "QListWidget::item:selected { "
        "    background: #FFD1DC; "
        "    color: #8B0000; "
        "} "
        "QListWidget::item:hover { "
        "    background: #FFE4E1; "
        "}"
        );
    mainLayout->addWidget(m_task5ListWidget);

    QHBoxLayout* controlsLayout = new QHBoxLayout();

    controlsLayout->addWidget(new QLabel("Значение:"));
    m_task5ValueSpinBox = new QSpinBox();
    m_task5ValueSpinBox->setRange(-1000, 1000);
    m_task5ValueSpinBox->setStyleSheet(
        "QSpinBox { "
        "    background: #FFFFFF; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 5px; "
        "    padding: 5px; "
        "    font-size: 12px; "
        "} "
        "QSpinBox:hover { "
        "    border: 2px solid #FF69B4; "
        "}"
        );
    controlsLayout->addWidget(m_task5ValueSpinBox);

    m_task5PushBackButton = new QPushButton("В конец");
    m_task5PushBackButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #98FB98, stop:1 #3CB371); "
        "    color: #006400; "
        "    border: 2px solid #2E8B57; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #3CB371, stop:1 #2E8B57); "
        "    color: white; "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #2E8B57, stop:1 #006400); "
        "}"
        );
    controlsLayout->addWidget(m_task5PushBackButton);

    m_task5PushFrontButton = new QPushButton("В начало");
    m_task5PushFrontButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #87CEEB, stop:1 #4682B4); "
        "    color: white; "
        "    border: 2px solid #4169E1; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #4682B4, stop:1 #4169E1); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #4169E1, stop:1 #0000CD); "
        "}"
        );
    controlsLayout->addWidget(m_task5PushFrontButton);

    m_task5PopBackButton = new QPushButton("Удалить с конца");
    m_task5PopBackButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFA07A, stop:1 #FF6347); "
        "    color: white; "
        "    border: 2px solid #CD5C5C; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF6347, stop:1 #FF4500); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF4500, stop:1 #DC143C); "
        "}"
        );
    controlsLayout->addWidget(m_task5PopBackButton);

    m_task5PopFrontButton = new QPushButton("Удалить с начала");
    m_task5PopFrontButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FFA07A, stop:1 #FF6347); "
        "    color: white; "
        "    border: 2px solid #CD5C5C; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF6347, stop:1 #FF4500); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #FF4500, stop:1 #DC143C); "
        "}"
        );
    controlsLayout->addWidget(m_task5PopFrontButton);

    m_task5ClearButton = new QPushButton("Очистить");
    m_task5ClearButton->setStyleSheet(
        "QPushButton { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DDA0DD, stop:1 #DA70D6); "
        "    color: white; "
        "    border: 2px solid #BA55D3; "
        "    border-radius: 8px; "
        "    padding: 8px 15px; "
        "    font-weight: bold; "
        "    font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #DA70D6, stop:1 #9370DB); "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #9370DB, stop:0 #8A2BE2); "
        "}"
        );
    controlsLayout->addWidget(m_task5ClearButton);

    mainLayout->addLayout(controlsLayout);

    m_task5SizeLabel = new QLabel("Размер: 0");
    m_task5SizeLabel->setStyleSheet(
        "QLabel { "
        "    background: #FFF0F5; "
        "    border: 2px solid #FFB6C1; "
        "    border-radius: 8px; "
        "    padding: 8px; "
        "    font-weight: bold; "
        "    font-size: 14px; "
        "    color: #8B0000; "
        "}"
        );
    mainLayout->addWidget(m_task5SizeLabel);

    connect(m_task5PushBackButton, &QPushButton::clicked, this, &MainWindow::on_task5PushBackButton_clicked);
    connect(m_task5PushFrontButton, &QPushButton::clicked, this, &MainWindow::on_task5PushFrontButton_clicked);
    connect(m_task5PopBackButton, &QPushButton::clicked, this, &MainWindow::on_task5PopBackButton_clicked);
    connect(m_task5PopFrontButton, &QPushButton::clicked, this, &MainWindow::on_task5PopFrontButton_clicked);
    connect(m_task5ClearButton, &QPushButton::clicked, this, &MainWindow::on_task5ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 5: Дек");
}

void MainWindow::updateTask1Display()
{
    m_task1ListWidget->clear();
    m_task1Queue->forEach([this](int val) {
        m_task1ListWidget->addItem(QString::number(val));
    });
    m_task1SizeLabel->setText(QString("Размер: %1").arg(m_task1Queue->size()));
}

void MainWindow::updateTask2Display()
{
    m_task2TreeWidget->clear();
    m_task2Tree->inorder([this](int key, const QString& val) {
        QTreeWidgetItem* item = new QTreeWidgetItem();
        item->setText(0, QString::number(key));
        item->setText(1, val);
        m_task2TreeWidget->addTopLevelItem(item);
    });
    m_task2SizeLabel->setText(QString("Размер: %1").arg(m_task2Tree->size()));
}

void MainWindow::updateTask3Display()
{
    m_task3Memo->clear();
    auto lines = m_task3Hash->printToMemo();
    for (const auto& line : lines)
        m_task3Memo->addItem(QString::fromStdString(line));
    m_task3SizeLabel->setText(QString("Размер: %1").arg(m_task3Hash->size()));
}

void MainWindow::updateTask4Display()
{
    m_task4InfoLabel->setText(QString("Размер: %1, Вместимость: %2, Коэфф. загрузки: %3")
                                  .arg(m_task4Hash->size())
                                  .arg(m_task4Hash->capacity())
                                  .arg(m_task4Hash->getLoadFactor(), 0, 'f', 2));
}

void MainWindow::updateTask5Display()
{
    m_task5ListWidget->clear();
    for (size_t i = 0; i < m_task5Deque->size(); ++i)
        m_task5ListWidget->addItem(QString::number((*m_task5Deque)[i]));
    m_task5SizeLabel->setText(QString("Размер: %1").arg(m_task5Deque->size()));
}

void MainWindow::on_task1GenerateButton_clicked()
{
    int count = m_task1CountSpinBox->value();
    int min = m_task1MinSpinBox->value();
    int max = m_task1MaxSpinBox->value();
    m_task1Queue->generateRandomIntegers(count, min, max);
    updateTask1Display();
}

void MainWindow::on_task1RemoveNegativeButton_clicked()
{
    m_task1Queue->removeNegativeElements();
    updateTask1Display();
}

void MainWindow::on_task1ClearButton_clicked()
{
    m_task1Queue->clear();
    updateTask1Display();
}

void MainWindow::on_task2InsertButton_clicked()
{
    int key = m_task2KeySpinBox->value();
    QString val = m_task2ValueEdit->text();
    m_task2Tree->insert(key, val);
    updateTask2Display();
}

void MainWindow::on_task2DeleteMaxLeftButton_clicked()
{
    m_task2Tree->deleteMaxFromLeftBranch();
    updateTask2Display();
}

void MainWindow::on_task2BalanceButton_clicked()
{
    m_task2Tree->balance();
    updateTask2Display();
}

void MainWindow::on_task2ClearButton_clicked()
{
    m_task2Tree->clear();
    updateTask2Display();
}

void MainWindow::on_task3InsertButton_clicked()
{
    int key = m_task3KeySpinBox->value();
    int val = m_task3ValueSpinBox->value();
    m_task3Hash->insert(key, val);
    updateTask3Display();
}

void MainWindow::on_task3CountAboveAverageButton_clicked()
{
    size_t cnt = m_task3Hash->countElementsAboveAverage();
    QMessageBox::information(this, "Результат", QString("Элементов выше среднего: %1").arg(cnt));
}

void MainWindow::on_task3ClearButton_clicked()
{
    m_task3Hash->clear();
    updateTask3Display();
}

void MainWindow::on_task4InsertButton_clicked()
{
    int key = m_task4KeySpinBox->value();
    QString val = m_task4ValueEdit->text();
    if (!m_task4Hash->insert(key, val))
        QMessageBox::warning(this, "Предупреждение", "Хеш-таблица заполнена");
    updateTask4Display();
}

void MainWindow::on_task4CompareHashButton_clicked()
{
    int key = m_task4SearchKeySpinBox->value();
    long long t1 = m_task4Hash->searchTimeMultiplicative(key);
    long long t2 = m_task4Hash->searchTimeModular(key);
    QMessageBox::information(this, "Сравнение",
                             QString("Мультипликативный хеш: %1 нс\nМодульный хеш: %2 нс").arg(t1).arg(t2));
}

void MainWindow::on_task4ClearButton_clicked()
{
    m_task4Hash->clear();
    updateTask4Display();
}

void MainWindow::on_task5PushBackButton_clicked()
{
    int val = m_task5ValueSpinBox->value();
    m_task5Deque->push_back(val);
    updateTask5Display();
}

void MainWindow::on_task5PushFrontButton_clicked()
{
    int val = m_task5ValueSpinBox->value();
    m_task5Deque->push_front(val);
    updateTask5Display();
}

void MainWindow::on_task5PopBackButton_clicked()
{
    try { m_task5Deque->pop_back(); updateTask5Display(); }
    catch (...) { QMessageBox::warning(this, "Предупреждение", "Дек пуст"); }
}

void MainWindow::on_task5PopFrontButton_clicked()
{
    try { m_task5Deque->pop_front(); updateTask5Display(); }
    catch (...) { QMessageBox::warning(this, "Предупреждение", "Дек пуст"); }
}

void MainWindow::on_task5ClearButton_clicked()
{
    m_task5Deque->clear();
    updateTask5Display();
}
