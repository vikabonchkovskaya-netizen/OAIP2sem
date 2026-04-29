#include "mainwindow.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QFont>
#include <QColor>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Лабораторная работа N8: Деревья и хеш-таблицы");
    setMinimumSize(1400, 900);

    bstMap = new TreeType();
    heap = new HeapType();

    QWidget* central = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);

    // Заголовок
    QLabel* titleLabel = new QLabel("Бинарное дерево поиска и бинарная куча");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #d63384; padding: 10px;");
    mainLayout->addWidget(titleLabel);

    // Вкладки
    QTabWidget* tabWidget = new QTabWidget();
    tabWidget->setStyleSheet(R"(
        QTabWidget::pane {
            border: 2px solid #ffb6c1;
            border-radius: 10px;
            background: rgba(255, 255, 255, 0.6);
        }
        QTabBar::tab {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #ffb6c1, stop:1 #ff69b4);
            color: white;
            padding: 10px 20px;
            margin-right: 5px;
            border: 2px solid #ff1493;
            border-bottom: none;
            border-radius: 5px;
            font-weight: bold;
        }
        QTabBar::tab:selected {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #ff69b4, stop:1 #ff1493);
        }
        QTabBar::tab:hover:!selected {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #ffc0cb, stop:1 #ff85a2);
        }
    )");

    // === ВКЛАДКА 1: BST ===
    QWidget* bstTab = new QWidget();
    QVBoxLayout* bstLayout = new QVBoxLayout(bstTab);
    bstLayout->setSpacing(10);
    bstLayout->setContentsMargins(15, 15, 15, 15);

    // Панель управления BST
    QGroupBox* bstControlGroup = new QGroupBox("Панель управления - Бинарное дерево поиска");
    QVBoxLayout* bstControlLayout = new QVBoxLayout(bstControlGroup);
    bstControlLayout->setSpacing(10);

    // Поля ввода BST
    QHBoxLayout* bstInputLayout = new QHBoxLayout();
    bstInputLayout->setSpacing(10);
    bstInputLayout->addWidget(new QLabel("Ключ:"));
    bstKeyInput = new QLineEdit();
    bstKeyInput->setPlaceholderText("Введите ключ (число)");
    bstKeyInput->setFixedWidth(180);
    bstInputLayout->addWidget(bstKeyInput);

    bstInputLayout->addWidget(new QLabel("Значение:"));
    bstValueInput = new QLineEdit();
    bstValueInput->setPlaceholderText("Введите значение");
    bstValueInput->setFixedWidth(180);
    bstInputLayout->addWidget(bstValueInput);
    bstInputLayout->addStretch();
    bstControlLayout->addLayout(bstInputLayout);

    // Кнопки BST
    QHBoxLayout* bstButtonsLayout = new QHBoxLayout();
    bstButtonsLayout->setSpacing(8);

    QPushButton* btnAddBST = new QPushButton("Добавить");
    btnAddBST->setFixedWidth(130);
    QPushButton* btnRemBST = new QPushButton("Удалить");
    btnRemBST->setFixedWidth(130);
    QPushButton* btnFindBST = new QPushButton("Найти");
    btnFindBST->setFixedWidth(130);
    QPushButton* btnTraverse = new QPushButton("Обход");
    btnTraverse->setFixedWidth(130);

    bstButtonsLayout->addWidget(btnAddBST);
    bstButtonsLayout->addWidget(btnRemBST);
    bstButtonsLayout->addWidget(btnFindBST);
    bstButtonsLayout->addWidget(btnTraverse);
    bstButtonsLayout->addStretch();
    bstControlLayout->addLayout(bstButtonsLayout);

    bstLayout->addWidget(bstControlGroup);

    // Инфо BST
    bstInfoLabel = new QLabel("Элементов в дереве: 0");
    bstInfoLabel->setStyleSheet("font-size: 13px; color: #6f42c1; background: #ffe6f2; padding: 8px; border-radius: 5px;");
    bstLayout->addWidget(bstInfoLabel);

    // Статус BST
    bstStatusLabel = new QLabel("Готово к работе с деревом");
    bstStatusLabel->setStyleSheet("font-size: 12px; color: #d63384; background: #fff0f6; padding: 8px; border-radius: 5px;");
    bstLayout->addWidget(bstStatusLabel);

    // Визуализация BST
    bstScene = new QGraphicsScene();
    bstScene->setSceneRect(-2000, -2000, 4000, 4000);
    bstView = new QGraphicsView(bstScene);
    bstView->setRenderHint(QPainter::Antialiasing);
    bstView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    bstView->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    bstView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    bstView->setMinimumHeight(400);
    bstLayout->addWidget(bstView);

    tabWidget->addTab(bstTab, "Бинарное дерево поиска");

    // === ВКЛАДКА 2: HEAP ===
    QWidget* heapTab = new QWidget();
    QVBoxLayout* heapLayout = new QVBoxLayout(heapTab);
    heapLayout->setSpacing(10);
    heapLayout->setContentsMargins(15, 15, 15, 15);

    // Панель управления Heap
    QGroupBox* heapControlGroup = new QGroupBox("Панель управления - Бинарная куча (Max Heap)");
    QVBoxLayout* heapControlLayout = new QVBoxLayout(heapControlGroup);
    heapControlLayout->setSpacing(10);

    // Поле ввода Heap
    QHBoxLayout* heapInputLayout = new QHBoxLayout();
    heapInputLayout->setSpacing(10);
    heapInputLayout->addWidget(new QLabel("Значение:"));
    heapInput = new QLineEdit();
    heapInput->setPlaceholderText("Введите число");
    heapInput->setFixedWidth(200);
    heapInputLayout->addWidget(heapInput);
    heapInputLayout->addStretch();
    heapControlLayout->addLayout(heapInputLayout);

    // Кнопки Heap
    QHBoxLayout* heapButtonsLayout = new QHBoxLayout();
    heapButtonsLayout->setSpacing(8);

    QPushButton* btnAddHeap = new QPushButton("Добавить");
    btnAddHeap->setFixedWidth(130);
    QPushButton* btnPopHeap = new QPushButton("Удалить максимум");
    btnPopHeap->setFixedWidth(150);
    QPushButton* btnFindHeap = new QPushButton("Найти");
    btnFindHeap->setFixedWidth(130);
    QPushButton* btnClearHeap = new QPushButton("Очистить кучу");
    btnClearHeap->setFixedWidth(150);

    heapButtonsLayout->addWidget(btnAddHeap);
    heapButtonsLayout->addWidget(btnPopHeap);
    heapButtonsLayout->addWidget(btnFindHeap);
    heapButtonsLayout->addWidget(btnClearHeap);
    heapButtonsLayout->addStretch();
    heapControlLayout->addLayout(heapButtonsLayout);

    heapLayout->addWidget(heapControlGroup);

    // Инфо Heap
    heapInfoLabel = new QLabel("Элементов в куче: 0 | Максимум: -");
    heapInfoLabel->setStyleSheet("font-size: 13px; color: #6f42c1; background: #ffe6f2; padding: 8px; border-radius: 5px;");
    heapLayout->addWidget(heapInfoLabel);

    // Статус Heap
    heapStatusLabel = new QLabel("Готово к работе с кучей");
    heapStatusLabel->setStyleSheet("font-size: 12px; color: #d63384; background: #fff0f6; padding: 8px; border-radius: 5px;");
    heapLayout->addWidget(heapStatusLabel);

    // Визуализация Heap (таблица + дерево)
    QHBoxLayout* heapVisualLayout = new QHBoxLayout();

    // Таблица с массивом
    QGroupBox* arrayGroup = new QGroupBox("Массив (представление кучи)");
    QVBoxLayout* arrayLayout = new QVBoxLayout(arrayGroup);
    heapTable = new QTableWidget(1, 10);
    heapTable->setHorizontalHeaderLabels({"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"});
    heapTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    heapTable->verticalHeader()->setVisible(false);
    heapTable->setMaximumHeight(100);
    arrayLayout->addWidget(heapTable);
    heapVisualLayout->addWidget(arrayGroup, 1);

    // Дерево кучи
    heapScene = new QGraphicsScene();
    heapScene->setSceneRect(-2000, -2000, 4000, 4000);
    heapView = new QGraphicsView(heapScene);
    heapView->setRenderHint(QPainter::Antialiasing);
    heapView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    heapView->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    heapView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    heapView->setMinimumWidth(500);
    heapVisualLayout->addWidget(heapView, 2);

    heapLayout->addLayout(heapVisualLayout);

    tabWidget->addTab(heapTab, "Бинарная куча");

    mainLayout->addWidget(tabWidget);

    // Нижняя панель с кнопками
    QHBoxLayout* bottomLayout = new QHBoxLayout();
    QPushButton* btnClearAll = new QPushButton("Очистить все");
    btnClearAll->setFixedWidth(150);
    QPushButton* btnAbout = new QPushButton("О программе");
    btnAbout->setFixedWidth(150);
    bottomLayout->addWidget(btnClearAll);
    bottomLayout->addWidget(btnAbout);
    bottomLayout->addStretch();
    mainLayout->addLayout(bottomLayout);

    setCentralWidget(central);

    // Подключение сигналов BST
    connect(btnAddBST, &QPushButton::clicked, this, &MainWindow::onAddToBST);
    connect(btnRemBST, &QPushButton::clicked, this, &MainWindow::onRemoveFromBST);
    connect(btnFindBST, &QPushButton::clicked, this, &MainWindow::onFindInBST);
    connect(btnTraverse, &QPushButton::clicked, this, &MainWindow::onTraverseBST);

    // Подключение сигналов Heap
    connect(btnAddHeap, &QPushButton::clicked, this, &MainWindow::onAddToHeap);
    connect(btnPopHeap, &QPushButton::clicked, this, &MainWindow::onPopFromHeap);
    connect(btnFindHeap, &QPushButton::clicked, this, &MainWindow::onFindInHeap);
    connect(btnClearHeap, &QPushButton::clicked, this, &MainWindow::onClearHeap);

    // Общие сигналы
    connect(btnClearAll, &QPushButton::clicked, this, &MainWindow::onClearAll);
    connect(btnAbout, &QPushButton::clicked, this, &MainWindow::onAbout);

    applyPinkStyle();
}

MainWindow::~MainWindow() {
    delete bstMap;
    delete heap;
}

void MainWindow::applyPinkStyle() {
    setStyleSheet(R"(
        QMainWindow {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                stop:0 #fff0f6, stop:0.5 #ffe6f2, stop:1 #ffd6e7);
        }
        QGroupBox {
            font-weight: bold;
            color: #d63384;
            border: 2px solid #ffb6c1;
            border-radius: 10px;
            margin-top: 12px;
            padding-top: 10px;
            background: rgba(255, 255, 255, 0.6);
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 15px;
            padding: 0 8px;
            color: #d63384;
        }
        QPushButton {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #ffb6c1, stop:1 #ff69b4);
            color: white;
            border: 2px solid #ff1493;
            border-radius: 8px;
            padding: 8px 15px;
            font-weight: bold;
            font-size: 12px;
        }
        QPushButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #ff69b4, stop:1 #ff1493);
        }
        QPushButton:pressed {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #ff1493, stop:1 #c71585);
        }
        QLineEdit {
            border: 2px solid #ffb6c1;
            border-radius: 6px;
            padding: 6px;
            background: white;
            color: #d63384;
            selection-background-color: #ffb6c1;
        }
        QLineEdit:focus {
            border: 2px solid #ff69b4;
        }
        QLabel {
            color: #880e4f;
        }
        QGraphicsView {
            border: 3px solid #ffb6c1;
            border-radius: 10px;
            background: rgba(255, 255, 255, 0.8);
        }
        QTableWidget {
            border: 2px solid #ffb6c1;
            border-radius: 6px;
            background: white;
            gridline-color: #ffb6c1;
        }
        QTableWidget::item {
            padding: 5px;
            color: #d63384;
        }
        QTableWidget::item:selected {
            background: #ffb6c1;
            color: white;
        }
    )");
}

// === BST МЕТОДЫ ===

void MainWindow::drawBSTNode(std::shared_ptr<typename TreeType::Node> node,
                             qreal x, qreal y, qreal dx, qreal level) {
    if (!node) return;

    qreal radius = 25;
    auto* ellipse = bstScene->addEllipse(x - radius, y - radius,
                                         2*radius, 2*radius,
                                         QPen(QColor("#ff1493"), 2),
                                         QBrush(QColor("#ffb6c1")));
    ellipse->setZValue(1);

    QString text = QString("%1:\n%2").arg(node->data.first)
                       .arg(node->data.second);
    auto* textItem = bstScene->addText(text);
    textItem->setDefaultTextColor(QColor("#880e4f"));
    textItem->setFont(QFont("Arial", 9, QFont::Bold));
    textItem->setPos(x - textItem->boundingRect().width()/2,
                     y - textItem->boundingRect().height()/2);
    textItem->setZValue(2);

    qreal nextY = y + 70;
    if (node->left) {
        bstScene->addLine(x, y, x - dx, nextY, QPen(QColor("#ff69b4"), 2));
        drawBSTNode(node->left, x - dx, nextY, dx / 2.5, level + 1);
    }
    if (node->right) {
        bstScene->addLine(x, y, x + dx, nextY, QPen(QColor("#ff69b4"), 2));
        drawBSTNode(node->right, x + dx, nextY, dx / 2.5, level + 1);
    }
}

void MainWindow::drawBST() {
    bstScene->clear();
    if (!bstMap->empty()) {
        auto root = bstMap->getRoot();
        drawBSTNode(root, 0, 0, 300, 0);

        QRectF sceneRect = bstScene->itemsBoundingRect();
        sceneRect.adjust(-50, -50, 50, 50);
        bstScene->setSceneRect(sceneRect);
        bstView->fitInView(sceneRect, Qt::KeepAspectRatio);
    } else {
        bstScene->setSceneRect(-500, -500, 1000, 1000);
        bstView->fitInView(-500, -500, 1000, 1000, Qt::KeepAspectRatio);
    }

    bstInfoLabel->setText(QString("Элементов в дереве: %1").arg(bstMap->size()));
}

void MainWindow::onAddToBST() {
    bool okKey;
    int key = bstKeyInput->text().toInt(&okKey);
    QString value = bstValueInput->text();

    if (!okKey) {
        bstStatusLabel->setText("Ошибка: ключ должен быть числом!");
        return;
    }

    if (value.isEmpty()) {
        bstStatusLabel->setText("Ошибка: введите значение!");
        return;
    }

    if (bstMap->add(key, value)) {
        bstStatusLabel->setText(QString("Добавлено: %1 -> \"%2\"").arg(key).arg(value));
        drawBST();
        bstKeyInput->clear();
        bstValueInput->clear();
    } else {
        bstStatusLabel->setText("Такой ключ уже существует!");
    }
}

void MainWindow::onRemoveFromBST() {
    bool ok;
    int key = bstKeyInput->text().toInt(&ok);
    if (!ok) {
        bstStatusLabel->setText("Ошибка: ключ должен быть числом!");
        return;
    }

    if (bstMap->remove(key)) {
        bstStatusLabel->setText(QString("Удален ключ: %1").arg(key));
        drawBST();
        bstKeyInput->clear();
    } else {
        bstStatusLabel->setText("Ключ не найден!");
    }
}

void MainWindow::onFindInBST() {
    bool ok;
    int key = bstKeyInput->text().toInt(&ok);
    if (!ok) {
        bstStatusLabel->setText("Ошибка: ключ должен быть числом!");
        return;
    }

    QString value;
    if (bstMap->find(key, value)) {
        bstStatusLabel->setText(QString("Найдено: %1 -> \"%2\"").arg(key).arg(value));
    } else {
        bstStatusLabel->setText("Ключ не найден!");
    }
}

void MainWindow::onTraverseBST() {
    if (bstMap->empty()) {
        bstStatusLabel->setText("Дерево пусто!");
        return;
    }

    QString result = "Обход (in-order):\n";
    int count = 0;
    bstMap->traverseInOrder([&result, &count](const int& k, const QString& v) {
        result += QString("  %1 -> \"%2\"\n").arg(k).arg(v);
        count++;
        if (count > 20) {
            result += "  ... и еще элементы\n";
            return;
        }
    });

    QMessageBox::information(this, "Обход дерева", result);
    bstStatusLabel->setText("Выполнен обход дерева");
}

// === HEAP МЕТОДЫ ===

void MainWindow::drawHeapTree() {
    heapScene->clear();
    if (heap->empty()) {
        heapScene->setSceneRect(-500, -500, 1000, 1000);
        heapView->fitInView(-500, -500, 1000, 1000, Qt::KeepAspectRatio);
        return;
    }

    auto levels = heap->getLevels();
    if (levels.empty()) return;

    qreal startX = 0;
    qreal startY = 50;
    qreal dx = 300;

    int nodeIndex = 0;
    std::function<void(int, qreal, qreal, qreal)> drawNode = [&](int idx, qreal x, qreal y, qreal offset) {
        if (idx >= (int)heap->size()) return;

        qreal radius = 25;
        auto* ellipse = heapScene->addEllipse(x - radius, y - radius,
                                              2*radius, 2*radius,
                                              QPen(QColor("#ff1493"), 2),
                                              QBrush(QColor("#ffb6c1")));
        ellipse->setZValue(1);

        QString text = QString::number(heap->toArray()[idx]);
        auto* textItem = heapScene->addText(text);
        textItem->setDefaultTextColor(QColor("#880e4f"));
        textItem->setFont(QFont("Arial", 10, QFont::Bold));
        textItem->setPos(x - textItem->boundingRect().width()/2,
                         y - textItem->boundingRect().height()/2);
        textItem->setZValue(2);

        int leftChild = 2 * idx + 1;
        int rightChild = 2 * idx + 2;
        qreal nextY = y + 70;

        if (leftChild < (int)heap->size()) {
            heapScene->addLine(x, y, x - offset, nextY, QPen(QColor("#ff69b4"), 2));
            drawNode(leftChild, x - offset, nextY, offset / 2.5);
        }
        if (rightChild < (int)heap->size()) {
            heapScene->addLine(x, y, x + offset, nextY, QPen(QColor("#ff69b4"), 2));
            drawNode(rightChild, x + offset, nextY, offset / 2.5);
        }
    };

    drawNode(0, startX, startY, dx);

    QRectF sceneRect = heapScene->itemsBoundingRect();
    sceneRect.adjust(-50, -50, 50, 50);
    heapScene->setSceneRect(sceneRect);
    heapView->fitInView(sceneRect, Qt::KeepAspectRatio);
}

void MainWindow::updateHeapTable() {
    auto arr = heap->toArray();
    heapTable->setColumnCount(std::max(10, (int)arr.size()));

    for (int i = 0; i < (int)arr.size(); ++i) {
        heapTable->setHorizontalHeaderItem(i, new QTableWidgetItem(QString::number(i)));
        auto* item = new QTableWidgetItem(QString::number(arr[i]));
        item->setTextAlignment(Qt::AlignCenter);
        heapTable->setItem(0, i, item);
    }

    for (int i = arr.size(); i < heapTable->columnCount(); ++i) {
        auto* item = new QTableWidgetItem("-");
        item->setTextAlignment(Qt::AlignCenter);
        heapTable->setItem(0, i, item);
    }
}

void MainWindow::drawHeap() {
    drawHeapTree();
    updateHeapTable();

    QString maxVal = heap->empty() ? "-" : QString::number(heap->top());
    heapInfoLabel->setText(QString("Элементов в куче: %1 | Максимум: %2")
                               .arg(heap->size()).arg(maxVal));
}

void MainWindow::onAddToHeap() {
    bool ok;
    int value = heapInput->text().toInt(&ok);

    if (!ok) {
        heapStatusLabel->setText("Ошибка: введите число!");
        return;
    }

    heap->push(value);
    heapStatusLabel->setText(QString("Добавлено: %1").arg(value));
    drawHeap();
    heapInput->clear();
}

void MainWindow::onPopFromHeap() {
    if (heap->empty()) {
        heapStatusLabel->setText("Ошибка: куча пуста!");
        return;
    }

    int maxVal = heap->top();
    heap->pop();
    heapStatusLabel->setText(QString("Удален максимум: %1").arg(maxVal));
    drawHeap();
}

void MainWindow::onFindInHeap() {
    bool ok;
    int value = heapInput->text().toInt(&ok);

    if (!ok) {
        heapStatusLabel->setText("Ошибка: введите число!");
        return;
    }

    if (heap->contains(value)) {
        heapStatusLabel->setText(QString("Найдено: %1").arg(value));
    } else {
        heapStatusLabel->setText(QString("Не найдено: %1").arg(value));
    }
}

void MainWindow::onClearHeap() {
    heap->clear();
    heapStatusLabel->setText("Куча очищена");
    drawHeap();
}

// === ОБЩИЕ МЕТОДЫ ===

void MainWindow::onClearAll() {
    bstMap->clear();
    heap->clear();
    bstScene->clear();
    heapScene->clear();
    bstStatusLabel->setText("Все очищено!");
    heapStatusLabel->setText("Все очищено!");
    bstInfoLabel->setText("Элементов в дереве: 0");
    heapInfoLabel->setText("Элементов в куче: 0 | Максимум: -");
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "О программе",
                       "<h2>Лабораторная работа N8</h2>"
                       "<p><b>Тема:</b> Внешние модули пользователя</p>"
                       "<p><b>Реализовано:</b></p>"
                       "<ul>"
                       "<li><b>Задание 1:</b> Бинарное дерево поиска (BST)</li>"
                       "<li><b>Задание 2:</b> Бинарная куча на массиве</li>"
                       "<li><b>Задание 3:</b> Map на основе BST</li>"
                       "</ul>"
                       "<p><i>Выполнила: Бончковская Вика</i></p>");
}
