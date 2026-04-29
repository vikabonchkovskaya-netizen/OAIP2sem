#include "mainwindow.h"
#include <QGraphicsView>
#include <QFormLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QScrollArea>
#include <QSplitter>
#include <QTabWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setupUI();
    setupConnections();
    onUpdateScene();
}

MainWindow::~MainWindow() {
    qDeleteAll(figures);
    figures.clear();
}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Левая часть: сцена (занимает больше места)
    QWidget *leftWidget = new QWidget();
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);

    QGraphicsView *graphicsView = new QGraphicsView();
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 800, 600);
    graphicsView->setScene(scene);
    graphicsView->setRenderHint(QPainter::Antialiasing);
    graphicsView->setMinimumSize(800, 600);
    leftLayout->addWidget(graphicsView);

    // Статусная строка
    statusLabel = new QLabel("Готово");
    statusLabel->setStyleSheet("QLabel { color: blue; font-size: 12px; }");
    leftLayout->addWidget(statusLabel);

    // Правая часть: информация и управление (компактная)
    rightPanel = new QWidget();
    rightPanel->setFixedWidth(350);
    rightPanel->setStyleSheet("background-color: #f0f0f0;");

    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);

    // Вкладки: информация и управление
    QTabWidget *tabWidget = new QTabWidget();

    // Вкладка "Информация"
    QWidget *infoTab = new QWidget();
    QVBoxLayout *infoLayout = new QVBoxLayout(infoTab);

    QLabel *infoTitle = new QLabel("Информация о фигуре:");
    infoTitle->setStyleSheet("font-weight: bold; font-size: 14px; margin-bottom: 10px;");
    infoLayout->addWidget(infoTitle);

    areaLabel = new QLabel("Площадь: ");
    perimeterLabel = new QLabel("Периметр: ");
    centroidLabel = new QLabel("Центр масс: ");

    areaLabel->setStyleSheet("padding: 2px;");
    perimeterLabel->setStyleSheet("padding: 2px;");
    centroidLabel->setStyleSheet("padding: 2px;");

    infoLayout->addWidget(areaLabel);
    infoLayout->addWidget(perimeterLabel);
    infoLayout->addWidget(centroidLabel);

    infoLayout->addStretch();

    // Вкладка "Управление"
    QWidget *controlTab = new QWidget();
    QVBoxLayout *controlLayout = new QVBoxLayout(controlTab);

    // Группа создания
    creationGroup = new QGroupBox("Создание фигуры");
    QFormLayout *creationLayout = new QFormLayout();

    figureTypeComboBox = new QComboBox();
    figureTypeComboBox->addItems({
        "Круг", "Прямоугольник", "Квадрат",
        "Треугольник", "Ромб", "Шестиугольник", "Звезда", "Трапеция"
    });

    radiusSpinBox = new QDoubleSpinBox();
    radiusSpinBox->setRange(10.0, 100.0);
    radiusSpinBox->setValue(30.0);
    radiusSpinBox->setSingleStep(5.0);

    widthSpinBox = new QDoubleSpinBox();
    widthSpinBox->setRange(10.0, 200.0);
    widthSpinBox->setValue(60.0);
    widthSpinBox->setSingleStep(5.0);

    heightSpinBox = new QDoubleSpinBox();
    heightSpinBox->setRange(10.0, 200.0);
    heightSpinBox->setValue(40.0);
    heightSpinBox->setSingleStep(5.0);

    sideSpinBox = new QDoubleSpinBox();
    sideSpinBox->setRange(10.0, 200.0);
    sideSpinBox->setValue(50.0);
    sideSpinBox->setSingleStep(5.0);

    creationLayout->addRow("Фигура:", figureTypeComboBox);
    creationLayout->addRow("Радиус:", radiusSpinBox);
    creationLayout->addRow("Ширина:", widthSpinBox);
    creationLayout->addRow("Высота:", heightSpinBox);
    creationLayout->addRow("Сторона:", sideSpinBox);

    addButton = new QPushButton("Добавить");
    creationLayout->addWidget(addButton);

    creationGroup->setLayout(creationLayout);

    // Группа преобразований
    transformationGroup = new QGroupBox("Преобразования");
    QFormLayout *transformLayout = new QFormLayout();

    angleSpinBox = new QDoubleSpinBox();
    angleSpinBox->setRange(-360.0, 360.0);
    angleSpinBox->setValue(30.0);
    angleSpinBox->setSingleStep(15.0);

    scaleSpinBox = new QDoubleSpinBox();
    scaleSpinBox->setRange(0.1, 3.0);
    scaleSpinBox->setValue(1.0);
    scaleSpinBox->setSingleStep(0.1);

    moveXSpinBox = new QDoubleSpinBox();
    moveXSpinBox->setRange(-200.0, 200.0);
    moveXSpinBox->setValue(20.0);
    moveXSpinBox->setSingleStep(10.0);

    moveYSpinBox = new QDoubleSpinBox();
    moveYSpinBox->setRange(-200.0, 200.0);
    moveYSpinBox->setValue(20.0);
    moveYSpinBox->setSingleStep(10.0);

    transformLayout->addRow("Угол (°):", angleSpinBox);
    rotateButton = new QPushButton("Повернуть");
    transformLayout->addWidget(rotateButton);

    transformLayout->addRow("Масштаб:", scaleSpinBox);
    scaleButton = new QPushButton("Масштабировать");
    transformLayout->addWidget(scaleButton);

    transformLayout->addRow("ΔX:", moveXSpinBox);
    transformLayout->addRow("ΔY:", moveYSpinBox);
    moveButton = new QPushButton("Переместить");
    transformLayout->addWidget(moveButton);

    transformationGroup->setLayout(transformLayout);

    controlLayout->addWidget(creationGroup);
    controlLayout->addWidget(transformationGroup);
    controlLayout->addStretch();

    tabWidget->addTab(infoTab, "Информация");
    tabWidget->addTab(controlTab, "Управление");

    rightLayout->addWidget(tabWidget);

    // Разделитель между левой и правой частями
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    splitter->addWidget(leftWidget);
    splitter->addWidget(rightPanel);
    splitter->setSizes({800, 350}); // Больше места для сцены

    mainLayout->addWidget(splitter);
    setCentralWidget(centralWidget);

    setWindowTitle("Геометрические фигуры");

    updateInputFieldsForFigure(figureTypeComboBox->currentText());
}

void MainWindow::setupConnections() {
    connect(figureTypeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onFigureSelected);
    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddFigure);
    connect(rotateButton, &QPushButton::clicked, this, &MainWindow::onRotate);
    connect(scaleButton, &QPushButton::clicked, this, &MainWindow::onScale);
    connect(moveButton, &QPushButton::clicked, this, &MainWindow::onMove);
}

void MainWindow::updateInputFieldsForFigure(const QString& figureType) {
    // Скрыть все поля
    radiusSpinBox->parentWidget()->hide();
    widthSpinBox->parentWidget()->hide();
    heightSpinBox->parentWidget()->hide();
    sideSpinBox->parentWidget()->hide();

    // Показать нужные поля
    if (figureType == "Круг") {
        radiusSpinBox->parentWidget()->show();
    } else if (figureType == "Прямоугольник") {
        widthSpinBox->parentWidget()->show();
        heightSpinBox->parentWidget()->show();
    } else if (figureType == "Трапеция") {
        widthSpinBox->parentWidget()->show();   // основание 1
        heightSpinBox->parentWidget()->show();  // высота
        sideSpinBox->parentWidget()->show();    // основание 2
    } else {
        sideSpinBox->parentWidget()->show();
    }
}

void MainWindow::onFigureSelected(int index) {
    QString figureType = figureTypeComboBox->itemText(index);
    updateInputFieldsForFigure(figureType);
}

void MainWindow::onAddFigure() {
    QString figureType = figureTypeComboBox->currentText();

    // Расположение в сетке 3x3 (в центре сцены)
    int total = figures.size();
    int row = total / 3;
    int col = total % 3;
    double x = 200 + col * 180;
    double y = 150 + row * 160;
    QPointF center(x, y);

    try {
        if (figureType == "Круг") {
            Circle* circle = new Circle(radiusSpinBox->value(), center, this);
            figures.append(circle);
            scene->addItem(circle);
            connect(circle, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Круг добавлен");
        } else if (figureType == "Прямоугольник") {
            Rectangle* rect = new Rectangle(widthSpinBox->value(), heightSpinBox->value(), center, this);
            figures.append(rect);
            scene->addItem(rect);
            connect(rect, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Прямоугольник добавлен");
        } else if (figureType == "Квадрат") {
            Square* square = new Square(sideSpinBox->value(), center, this);
            figures.append(square);
            scene->addItem(square);
            connect(square, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Квадрат добавлен");
        } else if (figureType == "Треугольник") {
            Triangle* triangle = new Triangle(sideSpinBox->value(), center, this);
            figures.append(triangle);
            scene->addItem(triangle);
            connect(triangle, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Треугольник добавлен");
        } else if (figureType == "Ромб") {
            Rhombus* rhombus = new Rhombus(sideSpinBox->value(), center, this);
            figures.append(rhombus);
            scene->addItem(rhombus);
            connect(rhombus, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Ромб добавлен");
        } else if (figureType == "Шестиугольник") {
            Hexagon* hexagon = new Hexagon(sideSpinBox->value(), center, this);
            figures.append(hexagon);
            scene->addItem(hexagon);
            connect(hexagon, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Шестиугольник добавлен");
        } else if (figureType == "Звезда") {
            Star* star = new Star(sideSpinBox->value(), center, Star::PENTAGRAM, this);
            figures.append(star);
            scene->addItem(star);
            connect(star, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Звезда добавлена");
        } else if (figureType == "Трапеция") {
            Trapezoid* trapezoid = new Trapezoid(
                widthSpinBox->value(),
                sideSpinBox->value(),
                heightSpinBox->value(),
                center, this);
            figures.append(trapezoid);
            scene->addItem(trapezoid);
            connect(trapezoid, &Figure::updated, this, &MainWindow::onFigureUpdated);
            statusLabel->setText("Трапеция добавлена");
        }

        currentFigure = figures.last();
        updateFigureInfo();
        onUpdateScene();
        clearInputFields();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", QString("Не удалось создать фигуру: %1").arg(e.what()));
        statusLabel->setText("Ошибка создания фигуры");
        statusLabel->setStyleSheet("QLabel { color: red; font-size: 12px; }");
    }
}

void MainWindow::onRotate() {
    if (!currentFigure) {
        statusLabel->setText("Фигура не выбрана");
        return;
    }
    currentFigure->startRotation(angleSpinBox->value(), currentFigure->centroid(), 1000);
    statusLabel->setText("Поворот начат...");
}

void MainWindow::onScale() {
    if (!currentFigure) {
        statusLabel->setText("Фигура не выбрана");
        return;
    }
    currentFigure->startScaling(scaleSpinBox->value(), currentFigure->centroid(), 1000);
    statusLabel->setText("Масштабирование начато...");
}

void MainWindow::onMove() {
    if (!currentFigure) {
        statusLabel->setText("Фигура не выбрана");
        return;
    }
    QPointF delta(moveXSpinBox->value(), moveYSpinBox->value());
    currentFigure->startMoving(delta, 1000);
    statusLabel->setText("Перемещение начато...");
}

void MainWindow::onUpdateScene() {
    scene->update();
}

void MainWindow::clearInputFields() {
    radiusSpinBox->setValue(30.0);
    widthSpinBox->setValue(60.0);
    heightSpinBox->setValue(40.0);
    sideSpinBox->setValue(50.0);
}

void MainWindow::updateFigureInfo() {
    if (currentFigure) {
        double area = currentFigure->area();
        double perimeter = currentFigure->perimeter();
        QPointF centroid = currentFigure->centroid();

        areaLabel->setText(QString("Площадь: %1").arg(area, 0, 'f', 2));
        perimeterLabel->setText(QString("Периметр: %1").arg(perimeter, 0, 'f', 2));
        centroidLabel->setText(QString("Центр масс: (%1, %2)")
                                   .arg(centroid.x(), 0, 'f', 2)
                                   .arg(centroid.y(), 0, 'f', 2));
    } else {
        areaLabel->setText("Площадь: ");
        perimeterLabel->setText("Периметр: ");
        centroidLabel->setText("Центр масс: ");
    }
}

void MainWindow::onFigureUpdated() {
    updateFigureInfo();
}
