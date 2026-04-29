#include "task5.h"
#include <QTextEdit>
#include <QVBoxLayout>
#include <QPushButton>
#include <QHBoxLayout>
#include <QLabel>
#include <QDateTime>
#include <QGroupBox>
#include <QScrollArea>

Task5::Task5(QWidget *parent) : QMainWindow(parent) {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // Заголовок
    QLabel *title = new QLabel("Таск 5: Вектор + Пары");
    title->setStyleSheet("font-size: 18px; font-weight: bold; color: #2c3e50;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    // Инициализация данных
    data = new OuterPair();
    data->first.push_back(10);
    data->first.push_back(20);
    data->first.push_back(30);
    data->second.push_back(InnerPair(1, 1.5));
    data->second.push_back(InnerPair(2, 2.5));
    data->second.push_back(InnerPair(3, 3.5));

    // ========== Группа: Методы Vector ==========
    QGroupBox *grpMethods = new QGroupBox("Методы Vector (Таск 4)");
    QVBoxLayout *grpLayout = new QVBoxLayout(grpMethods);

    // Ряд 1 кнопок
    QHBoxLayout *btnLayout1 = new QHBoxLayout();
    QPushButton *btn1 = new QPushButton("push_back");
    QPushButton *btn2 = new QPushButton("pop_back");
    QPushButton *btn3 = new QPushButton("insert");
    QPushButton *btn4 = new QPushButton("erase");
    btnLayout1->addWidget(btn1);
    btnLayout1->addWidget(btn2);
    btnLayout1->addWidget(btn3);
    btnLayout1->addWidget(btn4);
    connect(btn1, SIGNAL(clicked()), this, SLOT(on_btnPushBack_clicked()));
    connect(btn2, SIGNAL(clicked()), this, SLOT(on_btnPopBack_clicked()));
    connect(btn3, SIGNAL(clicked()), this, SLOT(on_btnInsert_clicked()));
    connect(btn4, SIGNAL(clicked()), this, SLOT(on_btnErase_clicked()));
    grpLayout->addLayout(btnLayout1);

    // Ряд 2 кнопок
    QHBoxLayout *btnLayout2 = new QHBoxLayout();
    QPushButton *btn5 = new QPushButton("clear");
    QPushButton *btn6 = new QPushButton("swap");
    QPushButton *btn7 = new QPushButton("resize");
    QPushButton *btn8 = new QPushButton("assign");
    btnLayout2->addWidget(btn5);
    btnLayout2->addWidget(btn6);
    btnLayout2->addWidget(btn7);
    btnLayout2->addWidget(btn8);
    connect(btn5, SIGNAL(clicked()), this, SLOT(on_btnClear_clicked()));
    connect(btn6, SIGNAL(clicked()), this, SLOT(on_btnSwap_clicked()));
    connect(btn7, SIGNAL(clicked()), this, SLOT(on_btnResize_clicked()));
    connect(btn8, SIGNAL(clicked()), this, SLOT(on_btnAssign_clicked()));
    grpLayout->addLayout(btnLayout2);

    // Ряд 3 кнопок
    QHBoxLayout *btnLayout3 = new QHBoxLayout();
    QPushButton *btn9 = new QPushButton("reserve");
    QPushButton *btn10 = new QPushButton("Обновить");
    btnLayout3->addWidget(btn9);
    btnLayout3->addWidget(btn10);
    connect(btn9, SIGNAL(clicked()), this, SLOT(on_btnReserve_clicked()));
    connect(btn10, SIGNAL(clicked()), this, SLOT(on_btnRefresh_clicked()));
    grpLayout->addLayout(btnLayout3);

    mainLayout->addWidget(grpMethods);

    // ========== Матрица 1: Vector<int> ==========
    QLabel *lblMatrix1 = new QLabel("Матрица 1: Vector<int> (первый аргумент Pair)");
    lblMatrix1->setStyleSheet("font-weight: bold; color: #2980b9;");
    mainLayout->addWidget(lblMatrix1);

    QTextEdit *output1 = new QTextEdit();
    output1->setObjectName("output1");
    output1->setReadOnly(true);
    output1->setMaximumHeight(120);
    output1->setStyleSheet("background-color: #ecf0f1; font-family: Consolas; font-size: 12px;");
    mainLayout->addWidget(output1);

    // ========== Матрица 2: Vector<Pair<int,double>> ==========
    QLabel *lblMatrix2 = new QLabel("Матрица 2: Vector<Pair<int,double>> (второй аргумент Pair)");
    lblMatrix2->setStyleSheet("font-weight: bold; color: #2980b9;");
    mainLayout->addWidget(lblMatrix2);

    QTextEdit *output2 = new QTextEdit();
    output2->setObjectName("output2");
    output2->setReadOnly(true);
    output2->setMaximumHeight(120);
    output2->setStyleSheet("background-color: #ecf0f1; font-family: Consolas; font-size: 12px;");
    mainLayout->addWidget(output2);

    // ========== Статистика ==========
    QLabel *lblStats = new QLabel();
    lblStats->setObjectName("lblStats");
    lblStats->setStyleSheet("background-color: #3498db; color: white; padding: 10px; font-weight: bold; font-size: 11px;");
    mainLayout->addWidget(lblStats);

    // ========== Лог операций ==========
    QLabel *lblLog = new QLabel("Журнал операций:");
    lblLog->setStyleSheet("font-weight: bold; color: #2980b9;");
    mainLayout->addWidget(lblLog);

    QTextEdit *logOutput = new QTextEdit();
    logOutput->setObjectName("logOutput");
    logOutput->setReadOnly(true);
    logOutput->setMaximumHeight(150);
    logOutput->setStyleSheet("background-color: #2c3e50; color: #ecf0f1; font-family: Consolas; font-size: 11px;");
    mainLayout->addWidget(logOutput);

    // ========== Демонстрация nested pair ==========
    QLabel *lblNested = new QLabel("Демонстрация: pair<pair<T,T>, pair<T,T>>");
    lblNested->setStyleSheet("font-weight: bold; color: #e74c3c;");
    mainLayout->addWidget(lblNested);

    QTextEdit *nestedOutput = new QTextEdit();
    nestedOutput->setObjectName("nestedOutput");
    nestedOutput->setReadOnly(true);
    nestedOutput->setMaximumHeight(80);
    nestedOutput->setStyleSheet("background-color: #f39c12; color: white; font-family: Consolas; font-size: 11px;");
    mainLayout->addWidget(nestedOutput);

    // Показать демонстрацию nested pair
    typedef Pair<int, int> SimplePair;
    typedef Pair<SimplePair, SimplePair> NestedPair;
    NestedPair nested;
    nested.first = SimplePair(100, 200);
    nested.second = SimplePair(300, 400);

    QString nestedText = QString("pair<pair<int,int>, pair<int,int>>:\n") +
                         QString("  first.first = %1, first.second = %2\n").arg(nested.first.first).arg(nested.first.second) +
                         QString("  second.first = %1, second.second = %2").arg(nested.second.first).arg(nested.second.second);
    nestedOutput->setText(nestedText);

    updateDisplay();
    log("Программа запущена");

    setGeometry(100, 100, 850, 750);
    setWindowTitle("Лабораторная работа 4 - Таск 5");
}

Task5::~Task5() {
    delete data;
}

void Task5::log(const QString& text) {
    QTextEdit *logOutput = this->findChild<QTextEdit*>("logOutput");
    if (logOutput) {
        QString time = QDateTime::currentDateTime().toString("hh:mm:ss");
        logOutput->append(time + " - " + text);
        logOutput->moveCursor(QTextCursor::End);
    }
}

void Task5::updateDisplay() {
    QTextEdit *output1 = this->findChild<QTextEdit*>("output1");
    QTextEdit *output2 = this->findChild<QTextEdit*>("output2");
    QLabel *lblStats = this->findChild<QLabel*>("lblStats");

    if (!output1 || !output2 || !lblStats) return;

    // Матрица 1
    QString m1 = "";
    for (unsigned int i = 0; i < data->first.size(); i++) {
        m1 += QString::number(data->first[i]) + " ";
    }
    output1->setText(m1.isEmpty() ? "(пусто)" : m1);

    // Матрица 2
    QString m2 = "";
    for (unsigned int i = 0; i < data->second.size(); i++) {
        m2 += "(" + QString::number(data->second[i].first) + ", " +
              QString::number(data->second[i].second) + ") ";
    }
    output2->setText(m2.isEmpty() ? "(пусто)" : m2);

    // Статистика
    lblStats->setText(QString("Vector1: размер=%1, вместимость=%2 | Vector2: размер=%3, вместимость=%4")
                          .arg(data->first.size())
                          .arg(data->first.capacity())
                          .arg(data->second.size())
                          .arg(data->second.capacity()));
}

void Task5::on_btnPushBack_clicked() {
    data->first.push_back(rand() % 100);
    data->second.push_back(InnerPair(rand() % 10, rand() % 100 / 10.0));
    log("push_back: добавлены элементы в оба вектора");
    updateDisplay();
}

void Task5::on_btnPopBack_clicked() {
    if (!data->first.empty()) {
        data->first.pop_back();
        data->second.pop_back();
        log("pop_back: удалены последние элементы");
        updateDisplay();
    } else {
        log("pop_back: векторы пустые");
    }
}

void Task5::on_btnInsert_clicked() {
    if (data->first.size() > 0) {
        data->first.insert(0, 999);
        data->second.insert(0, InnerPair(99, 9.9));
        log("insert: добавлены элементы в позицию 0");
        updateDisplay();
    } else {
        log("insert: векторы пустые");
    }
}

void Task5::on_btnErase_clicked() {
    if (data->first.size() > 0) {
        data->first.erase(0);
        data->second.erase(0);
        log("erase: удалён элемент из позиции 0");
        updateDisplay();
    } else {
        log("erase: векторы пустые");
    }
}

void Task5::on_btnClear_clicked() {
    data->first.clear();
    data->second.clear();
    log("clear: векторы полностью очищены");
    updateDisplay();
}

void Task5::on_btnSwap_clicked() {
    Vector<int> temp1;
    Vector<InnerPair> temp2;
    temp1.push_back(111);
    temp1.push_back(222);
    temp2.push_back(InnerPair(11, 1.1));

    data->first.swap(temp1);
    data->second.swap(temp2);
    log("swap: обмен с тестовыми данными");
    updateDisplay();
}

void Task5::on_btnResize_clicked() {
    data->first.resize(5, 777);
    log("resize: размер изменён на 5 (заполнено 777)");
    updateDisplay();
}

void Task5::on_btnAssign_clicked() {
    data->first.assign(3, 555);
    log("assign: вектор заполнен 3 элементами (555)");
    updateDisplay();
}

void Task5::on_btnReserve_clicked() {
    data->first.reserve(50);
    log("reserve: зарезервировано место на 50 элементов");
    updateDisplay();
}

void Task5::on_btnRefresh_clicked() {
    log("refresh: обновление отображения");
    updateDisplay();
}
