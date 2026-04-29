#include "mainwindow.h"
#include <QApplication>
#include <QHeaderView>
#include <QDateTime>
#include <QTextStream>
#include <QInputDialog>
#include <QStringConverter>
#include <QRegularExpression>
#include <QFileDialog>
#include <QMessageBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QSpinBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {

    dates = new std::vector<Date>();
    currentFilePath = "";

    setupUI();
    connectSignals();

    setWindowTitle("Лабораторная работа №2 - Работа с датами");
    resize(900, 700);
}

MainWindow::~MainWindow() {
    delete dates;
}

// Настройка пользовательского интерфейса
void MainWindow::setupUI() {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    mainLayout = new QVBoxLayout(centralWidget);

    // ===== Группа работы с файлами =====
    fileGroupBox = new QGroupBox("Работа с файлами", this);
    QHBoxLayout *fileLayout = new QHBoxLayout(fileGroupBox);

    btnOpenFile = new QPushButton("Открыть файл", this);
    btnOpenFile->setToolTip("Открыть диалог выбора файла");

    editFilePath = new QLineEdit(this);
    editFilePath->setPlaceholderText("Путь к файлу с датами...");
    editFilePath->setReadOnly(true);

    btnAddDate = new QPushButton("Добавить дату", this);
    btnSaveFile = new QPushButton("Сохранить файл", this);

    fileLayout->addWidget(btnOpenFile);
    fileLayout->addWidget(editFilePath);
    fileLayout->addWidget(btnAddDate);
    fileLayout->addWidget(btnSaveFile);

    // ===== Таблица для отображения дат =====
    tableGroupBox = new QGroupBox("Список дат из файла", this);
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroupBox);

    tableDates = new QTableWidget(this);
    tableDates->setColumnCount(6);
    tableDates->setHorizontalHeaderLabels({
        "№", "Дата", "Следующий день", "Предыдущий день",
        "Високосный год", "Неделя в году"
    });
    tableDates->horizontalHeader()->setStretchLastSection(true);
    tableDates->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableDates->setSelectionMode(QAbstractItemView::SingleSelection);

    tableLayout->addWidget(tableDates);

    // ===== Группа вычислений =====
    calcGroupBox = new QGroupBox("Вычисления", this);
    QVBoxLayout *calcLayout = new QVBoxLayout(calcGroupBox);

    QHBoxLayout *birthdayLayout = new QHBoxLayout();
    labelBirthday = new QLabel("Дата рождения (дд.мм.гггг):", this);
    editBirthday = new QLineEdit(this);
    editBirthday->setPlaceholderText("Пример: 15.05.2000");
    birthdayLayout->addWidget(labelBirthday);
    birthdayLayout->addWidget(editBirthday);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnNextDay = new QPushButton("Следующий день", this);
    btnPrevDay = new QPushButton("Предыдущий день", this);
    btnDuration = new QPushButton("Разница между датами", this);
    btnDaysToBirthday = new QPushButton("Дней до дня рождения", this);

    btnLayout->addWidget(btnNextDay);
    btnLayout->addWidget(btnPrevDay);
    btnLayout->addWidget(btnDuration);
    btnLayout->addWidget(btnDaysToBirthday);

    labelResult = new QLabel("Результат будет отображен здесь", this);
    labelResult->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    labelResult->setMinimumHeight(40);
    labelResult->setAlignment(Qt::AlignCenter);

    calcLayout->addLayout(birthdayLayout);
    calcLayout->addLayout(btnLayout);
    calcLayout->addWidget(labelResult);

    // Добавляем все группы в основной layout
    mainLayout->addWidget(fileGroupBox);
    mainLayout->addWidget(tableGroupBox);
    mainLayout->addWidget(calcGroupBox);
}

// Подключение сигналов и слотов
void MainWindow::connectSignals() {
    connect(btnOpenFile, &QPushButton::clicked, this, &MainWindow::onOpenFile);
    connect(btnAddDate, &QPushButton::clicked, this, &MainWindow::onAddDate);
    connect(btnSaveFile, &QPushButton::clicked, this, &MainWindow::onSaveFile);
    connect(btnNextDay, &QPushButton::clicked, this, &MainWindow::onNextDay);
    connect(btnPrevDay, &QPushButton::clicked, this, &MainWindow::onPreviousDay);
    connect(btnDuration, &QPushButton::clicked, this, &MainWindow::onDuration);
    connect(btnDaysToBirthday, &QPushButton::clicked, this, &MainWindow::onDaysToBirthday);
}

// Обновление таблицы с датами
void MainWindow::updateTable() {
    tableDates->setRowCount(dates->size());

    for (size_t i = 0; i < dates->size(); ++i) {
        Date& date = (*dates)[i];

        QTableWidgetItem *itemNum = new QTableWidgetItem(QString::number(i + 1));
        QTableWidgetItem *itemDate = new QTableWidgetItem(QString::fromStdString(date.toString()));
        QTableWidgetItem *itemNext = new QTableWidgetItem(QString::fromStdString(date.NextDay().toString()));
        QTableWidgetItem *itemPrev = new QTableWidgetItem(QString::fromStdString(date.PreviousDay().toString()));
        QTableWidgetItem *itemLeap = new QTableWidgetItem(date.IsLeap() ? "Да" : "Нет");
        QTableWidgetItem *itemWeek = new QTableWidgetItem(QString::number(date.WeekNumber()));

        tableDates->setItem(i, 0, itemNum);
        tableDates->setItem(i, 1, itemDate);
        tableDates->setItem(i, 2, itemNext);
        tableDates->setItem(i, 3, itemPrev);
        tableDates->setItem(i, 4, itemLeap);
        tableDates->setItem(i, 5, itemWeek);
    }
}

// Парсинг строки в дату
Date MainWindow::parseDateFromString(const QString& str) {
    QStringList parts = str.split(".");
    if (parts.size() != 3) {
        throw std::invalid_argument("Неверный формат даты. Используйте дд.мм.гггг");
    }

    bool ok1, ok2, ok3;
    int day = parts[0].toInt(&ok1);
    int month = parts[1].toInt(&ok2);
    int year = parts[2].toInt(&ok3);

    if (!ok1 || !ok2 || !ok3) {
        throw std::invalid_argument("Некорректные числа в дате");
    }

    return Date(day, month, year);
}

// Показ ошибки
void MainWindow::showError(const QString& message) {
    QMessageBox::critical(this, "Ошибка", message);
}

// ===== РЕАЛИЗАЦИЯ СЛОТОВ =====

// Открытие файла через диалог
void MainWindow::onOpenFile() {
    try {
        QString fileName = QFileDialog::getOpenFileName(
            this,
            tr("Открыть файл с датами"),
            "",
            tr("Текстовые файлы (*.txt);;Все файлы (*)")
            );

        if (fileName.isEmpty()) {
            return;
        }

        dates->clear();

        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            throw std::runtime_error("Не удалось открыть файл");
        }

        QTextStream in(&file);
        // В Qt 6 по умолчанию UTF-8, setCodec удалён

        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.isEmpty()) continue;

            QStringList dateStrings = line.split(" ", Qt::SkipEmptyParts);

            for (const QString& dateStr : dateStrings) {
                try {
                    Date date = parseDateFromString(dateStr);
                    dates->push_back(date);
                } catch (const std::exception& e) {
                    QMessageBox::warning(this, "Предупреждение",
                                         QString("Пропущена некорректная дата: %1\n%2")
                                             .arg(dateStr).arg(e.what()));
                }
            }
        }

        file.close();

        currentFilePath = fileName;
        editFilePath->setText(fileName);
        updateTable();

        QMessageBox::information(this, "Успех",
                                 QString("Загружено дат: %1").arg(dates->size()));

    } catch (const std::exception& e) {
        showError(QString("Ошибка при открытии файла: %1").arg(e.what()));
    }
}

// Добавление новой даты
void MainWindow::onAddDate() {
    try {
        bool ok;
        QString dateStr = QInputDialog::getText(
            this,
            "Добавить дату",
            "Введите дату в формате дд.мм.гггг:",
            QLineEdit::Normal,  // ✅ Обязательный параметр для Qt 6
            "",
            &ok
            );

        if (ok && !dateStr.isEmpty()) {
            Date newDate = parseDateFromString(dateStr);
            dates->push_back(newDate);
            updateTable();

            if (!currentFilePath.isEmpty()) {
                QFile file(currentFilePath);
                if (file.open(QIODevice::Append | QIODevice::Text)) {
                    QTextStream out(&file);
                    // В Qt 6 по умолчанию UTF-8
                    out << " " << QString::fromStdString(newDate.toString());
                    file.close();
                }
            }

            QMessageBox::information(this, "Успех", "Дата добавлена");
        }
    } catch (const std::exception& e) {
        showError(QString("Ошибка: %1").arg(e.what()));
    }
}

// Сохранение файла
void MainWindow::onSaveFile() {
    if (dates->empty()) {
        showError("Нет данных для сохранения");
        return;
    }

    try {
        QString fileName;
        if (currentFilePath.isEmpty()) {
            fileName = QFileDialog::getSaveFileName(
                this,
                tr("Сохранить файл"),
                "",
                tr("Текстовые файлы (*.txt)")
                );
        } else {
            fileName = currentFilePath;
        }

        if (fileName.isEmpty()) return;

        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            throw std::runtime_error("Не удалось создать файл");
        }

        QTextStream out(&file);
        // В Qt 6 по умолчанию UTF-8

        for (size_t i = 0; i < dates->size(); ++i) {
            if (i > 0) out << " ";
            out << QString::fromStdString((*dates)[i].toString());
        }

        file.close();
        currentFilePath = fileName;
        editFilePath->setText(fileName);

        QMessageBox::information(this, "Успех", "Файл сохранен");

    } catch (const std::exception& e) {
        showError(QString("Ошибка сохранения: %1").arg(e.what()));
    }
}

// Вычисление следующего дня
void MainWindow::onNextDay() {
    int row = tableDates->currentRow();
    if (row < 0) {
        showError("Выберите строку в таблице");
        return;
    }

    try {
        Date currentDate = (*dates)[row];
        Date nextDate = currentDate.NextDay();

        labelResult->setText(QString("Текущая дата: %1\nСледующий день: %2")
                                 .arg(QString::fromStdString(currentDate.toString()))
                                 .arg(QString::fromStdString(nextDate.toString())));

    } catch (const std::exception& e) {
        showError(e.what());
    }
}

// Вычисление предыдущего дня
void MainWindow::onPreviousDay() {
    int row = tableDates->currentRow();
    if (row < 0) {
        showError("Выберите строку в таблице");
        return;
    }

    try {
        Date currentDate = (*dates)[row];
        Date prevDate = currentDate.PreviousDay();

        labelResult->setText(QString("Текущая дата: %1\nПредыдущий день: %2")
                                 .arg(QString::fromStdString(currentDate.toString()))
                                 .arg(QString::fromStdString(prevDate.toString())));

    } catch (const std::exception& e) {
        showError(e.what());
    }
}

// Вычисление разницы между датами
void MainWindow::onDuration() {
    int row = tableDates->currentRow();
    if (row < 0) {
        showError("Выберите первую дату в таблице");
        return;
    }

    try {
        Date date1 = (*dates)[row];

        bool ok;
        QString dateStr = QInputDialog::getText(
            this,
            "Вторая дата",
            "Введите вторую дату (дд.мм.гггг):",
            QLineEdit::Normal,  // ✅ Обязательный параметр для Qt 6
            "",
            &ok
            );

        if (!ok || dateStr.isEmpty()) return;

        Date date2 = parseDateFromString(dateStr);
        int days = date1.Duration(date2);

        labelResult->setText(QString("Дата 1: %1\nДата 2: %2\n"
                                     "Разница: %3 дн.")
                                 .arg(QString::fromStdString(date1.toString()))
                                 .arg(QString::fromStdString(date2.toString()))
                                 .arg(days));

    } catch (const std::exception& e) {
        showError(e.what());
    }
}

// Дней до дня рождения
void MainWindow::onDaysToBirthday() {
    int row = tableDates->currentRow();
    if (row < 0) {
        showError("Выберите дату в таблице (текущую дату)");
        return;
    }

    try {
        Date currentDate = (*dates)[row];

        if (editBirthday->text().isEmpty()) {
            showError("Введите дату рождения в поле выше");
            return;
        }

        Date birthday = parseDateFromString(editBirthday->text());
        int days = currentDate.DaysTillYourBirthday(birthday);

        labelResult->setText(QString("Текущая дата: %1\nДата рождения: %2\n"
                                     "Дней до дня рождения: %3")
                                 .arg(QString::fromStdString(currentDate.toString()))
                                 .arg(QString::fromStdString(birthday.toString()))
                                 .arg(days));

    } catch (const std::exception& e) {
        showError(e.what());
    }
}
