#include "mainwindow.h"
#include <QApplication>
#include <QFileDialog>
#include <QDir>
#include <QHBoxLayout>

// Вспомогательная функция для получения имени файла с фамилией
QString MainWindow::getFileName(const QString &suffix) {
    return QDir::currentPath() + "/BonchkovskayaLab20" + suffix;
}

// Функция вывода логов в интерфейс
void MainWindow::log(const QString &text) {
    if(logBox) {
        logBox->append(text);
        logBox->repaint();
        qApp->processEvents();
    }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // --- НАСТРОЙКА ИНТЕРФЕЙСА (РОЗОВЫЙ СТИЛЬ) ---
    this->setWindowTitle("Лабораторная №6: Файлы (Вариант 11) - Бончковская");
    this->resize(900, 700);

    // Основной виджет и компоновка
    QWidget *centralWidget = new QWidget(this);
    this->setCentralWidget(centralWidget);

    // Розовый фон всего окна
    centralWidget->setStyleSheet("background-color: #FFC0CB;");

    // Основная компоновка
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Заголовок
    QLabel *title = new QLabel("Панель управления файлами");
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #C71585; background-color: white; padding: 10px; border-radius: 5px;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    // Горизонтальная компоновка для кнопок и логов
    QHBoxLayout *contentLayout = new QHBoxLayout();

    // Область кнопок (Меню)
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setMinimumWidth(350);
    QWidget *buttonsWidget = new QWidget();
    QVBoxLayout *btnLayout = new QVBoxLayout(buttonsWidget);
    btnLayout->setAlignment(Qt::AlignTop);

    // Стиль кнопок
    QString btnStyle = "QPushButton { "
                       "background-color: #FF69B4; "
                       "color: white; "
                       "border: 2px solid #C71585; "
                       "padding: 12px; "
                       "font-size: 13px; "
                       "border-radius: 8px; "
                       "min-width: 150px;"
                       "} "
                       "QPushButton:hover { background-color: #FF1493; } "
                       "QPushButton:pressed { background-color: #C71585; }";

    // Кнопки меню
    QPushButton *btnTask1 = new QPushButton("📋 Задание 1: Структуры");
    btnTask1->setStyleSheet(btnStyle);
    connect(btnTask1, &QPushButton::clicked, this, &MainWindow::runTask1);
    btnLayout->addWidget(btnTask1);

    btnLayout->addSpacing(10);

    QLabel *lblTask2 = new QLabel("📁 Задание 2: Работа с файлами");
    lblTask2->setStyleSheet("font-weight: bold; color: #C71585; font-size: 14px;");
    btnLayout->addWidget(lblTask2);

    QLabel *lblNote = new QLabel("Файлы: BonchkovskayaLab20*.txt/.bin");
    lblNote->setStyleSheet("color: #8B008B; font-size: 11px;");
    btnLayout->addWidget(lblNote);

    btnLayout->addSpacing(5);

    QPushButton *btn2_1 = new QPushButton("1. Записать абзац (посимвольно)");
    btn2_1->setStyleSheet(btnStyle);
    connect(btn2_1, &QPushButton::clicked, this, &MainWindow::task2_WriteParagraph);
    btnLayout->addWidget(btn2_1);

    QPushButton *btn2_2 = new QPushButton("2. Прочитать абзац");
    btn2_2->setStyleSheet(btnStyle);
    connect(btn2_2, &QPushButton::clicked, this, &MainWindow::task2_ReadParagraph);
    btnLayout->addWidget(btn2_2);

    QPushButton *btn2_3 = new QPushButton("3. Записать массив char ('{')");
    btn2_3->setStyleSheet(btnStyle);
    connect(btn2_3, &QPushButton::clicked, this, &MainWindow::task2_WriteArray);
    btnLayout->addWidget(btn2_3);

    QPushButton *btn2_4 = new QPushButton("4. Прочитать массив char");
    btn2_4->setStyleSheet(btnStyle);
    connect(btn2_4, &QPushButton::clicked, this, &MainWindow::task2_ReadArray);
    btnLayout->addWidget(btn2_4);

    QPushButton *btn2_5 = new QPushButton("5. Дозаписать Структуру в .txt");
    btn2_5->setStyleSheet(btnStyle);
    connect(btn2_5, &QPushButton::clicked, this, &MainWindow::task2_WriteStructText);
    btnLayout->addWidget(btn2_5);

    QPushButton *btn2_6 = new QPushButton("6. Прочитать Структуры из .txt");
    btn2_6->setStyleSheet(btnStyle);
    connect(btn2_6, &QPushButton::clicked, this, &MainWindow::task2_ReadStructText);
    btnLayout->addWidget(btn2_6);

    QPushButton *btn2_7 = new QPushButton("7. Дозаписать Структуру в .bin");
    btn2_7->setStyleSheet(btnStyle);
    connect(btn2_7, &QPushButton::clicked, this, &MainWindow::task2_WriteStructBin);
    btnLayout->addWidget(btn2_7);

    QPushButton *btn2_8 = new QPushButton("8. Прочитать Структуры из .bin");
    btn2_8->setStyleSheet(btnStyle);
    connect(btn2_8, &QPushButton::clicked, this, &MainWindow::task2_ReadStructBin);
    btnLayout->addWidget(btn2_8);

    QPushButton *btn2_9 = new QPushButton("9. Дозаписать предложение");
    btn2_9->setStyleSheet(btnStyle);
    connect(btn2_9, &QPushButton::clicked, this, &MainWindow::task2_WriteLine);
    btnLayout->addWidget(btn2_9);

    QPushButton *btn2_10 = new QPushButton("10. Прочитать предложения");
    btn2_10->setStyleSheet(btnStyle);
    connect(btn2_10, &QPushButton::clicked, this, &MainWindow::task2_ReadLines);
    btnLayout->addWidget(btn2_10);

    btnLayout->addSpacing(10);

    QPushButton *btnExit = new QPushButton("❌ Выход");
    btnExit->setStyleSheet("QPushButton { background-color: #DC143C; color: white; font-weight: bold; padding: 12px; border-radius: 8px; font-size: 14px; } QPushButton:hover { background-color: #8B0000; }");
    connect(btnExit, &QPushButton::clicked, this, &MainWindow::exitApp);
    btnLayout->addWidget(btnExit);

    btnLayout->addStretch();

    scrollArea->setWidget(buttonsWidget);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("border: none; background-color: transparent;");

    contentLayout->addWidget(scrollArea);

    // Поле вывода (Консоль внутри приложения)
    QWidget *logContainer = new QWidget();
    QVBoxLayout *logLayout = new QVBoxLayout(logContainer);
    logLayout->setContentsMargins(0, 0, 0, 0);

    QLabel *logLabel = new QLabel("📊 Результат выполнения:");
    logLabel->setStyleSheet("font-weight: bold; color: #C71585; font-size: 14px; padding: 5px;");
    logLayout->addWidget(logLabel);

    logBox = new QTextEdit();
    logBox->setReadOnly(true);
    logBox->setStyleSheet("background-color: white; color: black; font-family: 'Consolas', 'Courier New', monospace; font-size: 12px; border: 3px solid #FF69B4; border-radius: 5px; padding: 5px;");
    logBox->setPlaceholderText("Здесь будут отображаться результаты выполнения операций...");
    logLayout->addWidget(logBox);

    contentLayout->addWidget(logContainer, 1);

    mainLayout->addLayout(contentLayout);
}

MainWindow::~MainWindow() {}

// =========================================================
// ЗАДАНИЕ 1
// =========================================================
void MainWindow::runTask1() {
    log("\n========== ЗАДАНИЕ 1: Структуры, указатели, ссылки ==========\n");

    // 1. Явная инициализация строкой (агрегатная инициализация)
    Firm f1 = {101, 5000.50, 'A', true, "OOO Romashka", {1, 2, 3}};
    log("1. Явная инициализация:");
    log(QString("   ID: %1 | Budget: %2 | Rating: %3 | Open: %4 | Name: %5 | Codes: [%6,%7,%8]")
            .arg(f1.id).arg(f1.budget).arg(f1.rating)
            .arg(f1.isOpen ? "Yes" : "No")
            .arg(f1.name)
            .arg(f1.codes[0]).arg(f1.codes[1]).arg(f1.codes[2]));

    // 2. Присваивание по отдельности
    Firm f2;
    f2.id = 102;
    f2.budget = 7500.0;
    f2.rating = 'B';
    f2.isOpen = false;
    strcpy(f2.name, "ZAO Vektor");
    f2.codes[0] = 5; f2.codes[1] = 6; f2.codes[2] = 7;

    log("\n2. Присваивание по полям:");
    log(QString("   ID: %1 | Budget: %2 | Rating: %3 | Open: %4 | Name: %5")
            .arg(f2.id).arg(f2.budget).arg(f2.rating)
            .arg(f2.isOpen ? "Yes" : "No")
            .arg(f2.name));

    // 3. Ввод с клавиатуры (в GUI используем диалоги)
    log("\n3. Ввод данных пользователем:");
    bool ok;
    Firm f3;
    f3.id = QInputDialog::getInt(this, "Ввод структуры", "Введите ID фирмы:", 0, 0, 10000, 1, &ok);
    if(!ok) { log("   Отменено пользователем"); return; }

    f3.budget = QInputDialog::getDouble(this, "Ввод структуры", "Введите бюджет:", 0.0, 0.0, 1000000.0, 2, &ok);
    if(!ok) { log("   Отменено пользователем"); return; }

    QString ratingStr = QInputDialog::getText(this, "Ввод структуры", "Введите рейтинг (1 символ):");
    f3.rating = ratingStr.isEmpty() ? ' ' : ratingStr[0].toLatin1();

    f3.isOpen = QInputDialog::getItem(this, "Ввод структуры", "Фирма открыта?", {"Да", "Нет"}, 0, false, &ok) == "Да";
    if(!ok) { log("   Отменено пользователем"); return; }

    QString nameStr = QInputDialog::getText(this, "Ввод структуры", "Введите название фирмы:");
    strcpy(f3.name, nameStr.toLocal8Bit().constData());

    log(QString("   Введено: ID=%1 | Budget=%2 | Rating=%3 | Open=%4 | Name=%5 | Codes=[%6,%7,%8]")
            .arg(f3.id)
            .arg(f3.budget)
            .arg(f3.rating)
            .arg(f3.isOpen ? "Yes" : "No")
            .arg(f3.name)
            .arg(f3.codes[0])
            .arg(f3.codes[1])
            .arg(f3.codes[2]));;

    // 4. Указатель
    log("\n4. Работа с указателем на структуру:");
    Firm f4;
    Firm *ptrF4 = &f4;
    ptrF4->id = 400;
    ptrF4->budget = 999.99;
    ptrF4->rating = 'S';
    ptrF4->isOpen = true;
    strcpy(ptrF4->name, "Pointer Firm");
    ptrF4->codes[0] = 11; ptrF4->codes[1] = 22; ptrF4->codes[2] = 33;

    log(QString("   Через указатель (->): ID=%1 | Name=%2 | Rating=%3")
            .arg(ptrF4->id).arg(ptrF4->name).arg(ptrF4->rating));

    // 5. Ссылка
    log("\n5. Работа со ссылкой на структуру:");
    Firm f5;
    Firm &refF5 = f5;
    refF5.id = 500;
    refF5.budget = 123.45;
    refF5.rating = 'Z';
    refF5.isOpen = false;
    strcpy(refF5.name, "Reference Firm");
    refF5.codes[0] = 77; refF5.codes[1] = 88; refF5.codes[2] = 99;

    log(QString("   Через ссылку (.): ID=%1 | Name=%2 | Budget=%3")
            .arg(refF5.id).arg(refF5.name).arg(refF5.budget));

    log("\n========== Задание 1 выполнено ==========\n");
}

// =========================================================
// ЗАДАНИЕ 2
// =========================================================

// 1. Записать абзац посимвольно (ИСПРАВЛЕНО)
void MainWindow::task2_WriteParagraph() {
    log("\n--- Пункт 2.1: Запись абзаца посимвольно ---");
    QString text = QInputDialog::getMultiLineText(this, "Ввод текста", "Введите абзац текста:");
    if (text.isEmpty()) { log("   Ввод отменен"); return; }

    // ИСПРАВЛЕНИЕ: toLocal8Bit().constData() вместо toStdWString()
    std::ofstream outFile(getFileName(".txt").toLocal8Bit().constData(), std::ios::out);
    if (!outFile) { log("   Ошибка открытия файла для записи!"); return; }

    for (const QChar &ch : text) {
        outFile.put(ch.unicode());
    }
    outFile.close();
    log(QString("   ✓ Текст сохранен в %1").arg(getFileName(".txt")));
    log(QString("   Количество символов: %1").arg(text.length()));
}

// 2. Считать абзац посимвольно (ИСПРАВЛЕНО)
void MainWindow::task2_ReadParagraph() {
    log("\n--- Пункт 2.2: Чтение абзаца посимвольно ---");

    // ИСПРАВЛЕНИЕ: toLocal8Bit().constData() вместо toStdWString()
    std::ifstream inFile(getFileName(".txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: Файл не найден!"); return; }

    QString result = "";
    char ch;
    while (inFile.get(ch)) {
        result += QChar(ch);
    }
    inFile.close();

    log("   ✓ Прочитано из файла:");
    log("   " + result);
    log(QString("   Количество символов: %1").arg(result.length()));
}

// 3. Записать массив char
void MainWindow::task2_WriteArray() {
    log("\n--- Пункт 2.3: Запись массива char ---");
    bool ok;
    int size = QInputDialog::getInt(this, "Массив", "Введите размер массива char:", 5, 1, 100, 1, &ok);
    if (!ok) { log("   Ввод отменен"); return; }

    char *arr = new char[size];
    for(int i=0; i<size; ++i) {
        QString val = QInputDialog::getText(this, "Элемент " + QString::number(i),
                                            QString("Введите символ %1:").arg(i));
        arr[i] = val.isEmpty() ? ' ' : val[0].toLatin1();
    }

    std::ofstream outFile(getFileName("_0.txt").toLocal8Bit().constData(), std::ios::out);
    if (!outFile) { log("   Ошибка открытия файла!"); delete[] arr; return; }

    for(int i=0; i<size; ++i) {
        outFile << arr[i];
        if(i < size - 1) outFile << '{';
    }
    outFile.close();
    delete[] arr;

    log(QString("   ✓ Массив сохранен в %1").arg(getFileName("_0.txt")));
}

// 4. Считать массив char
void MainWindow::task2_ReadArray() {
    log("\n--- Пункт 2.4: Чтение массива char ---");
    std::ifstream inFile(getFileName("_0.txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: Файл не найден!"); return; }

    char ch;
    QString result = "";
    int count = 0;

    while (inFile >> ch) {
        if (ch != '{') {
            result += QString("'%1'(%2) ").arg(ch).arg((int)ch);
            count++;
        }
    }
    inFile.close();

    log("   ✓ Прочитано из файла:");
    log("   " + result);
    log(QString("   Количество элементов: %1").arg(count));
}

// 5. Дозаписать структуру в текст
void MainWindow::task2_WriteStructText() {
    log("\n--- Пункт 2.5: Дозапись структуры в текстовый файл ---");
    Firm f;

    bool ok;
    f.id = QInputDialog::getInt(this, "Структура", "ID фирмы:", 1, 0, 10000, 1, &ok);
    if (!ok) return;

    f.budget = QInputDialog::getDouble(this, "Структура", "Бюджет:", 100.0, 0.0, 1000000.0, 2, &ok);
    if (!ok) return;

    QString r = QInputDialog::getText(this, "Структура", "Рейтинг (1 символ):");
    f.rating = r.isEmpty() ? ' ' : r[0].toLatin1();

    f.isOpen = QInputDialog::getItem(this, "Структура", "Фирма открыта?", {"Да", "Нет"}, 0, false, &ok) == "Да";

    QString nameStr = QInputDialog::getText(this, "Структура", "Название фирмы:");
    strcpy(f.name, nameStr.toLocal8Bit().constData());

    f.codes[0] = QInputDialog::getInt(this, "Структура", "Код 1:", 1);
    f.codes[1] = QInputDialog::getInt(this, "Структура", "Код 2:", 2);
    f.codes[2] = QInputDialog::getInt(this, "Структура", "Код 3:", 3);

    std::ofstream outFile(getFileName("_1.txt").toLocal8Bit().constData(), std::ios::app);
    if (!outFile) { log("   Ошибка открытия файла!"); return; }

    outFile << f.id << " " << f.budget << " " << f.rating << " "
            << (f.isOpen ? 1 : 0) << " " << f.name << " "
            << f.codes[0] << " " << f.codes[1] << " " << f.codes[2] << std::endl;

    outFile.close();
    log(QString("   ✓ Структура дозаписана в %1").arg(getFileName("_1.txt")));
}

// 6. Считать все структуры из текста
void MainWindow::task2_ReadStructText() {
    log("\n--- Пункт 2.6: Чтение структур из текстового файла ---");
    std::ifstream inFile(getFileName("_1.txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: Файл не найден или пуст!"); return; }

    Firm f;
    int count = 0;

    log("   Прочитанные структуры:");

    while (inFile >> f.id >> f.budget >> f.rating >> f.isOpen >> f.name
           >> f.codes[0] >> f.codes[1] >> f.codes[2]) {
        count++;
        QString line = QString("   %1. ID=%2 | Budget=%3 | Rating=%4 | Open=%5 | Name=%6")
                           .arg(count).arg(f.id).arg(f.budget).arg(f.rating)
                           .arg(f.isOpen ? "Yes" : "No").arg(f.name);
        log(line);
    }

    inFile.close();
    log(QString("   ✓ Всего прочитано структур: %1").arg(count));
}

// 7. Дозаписать структуру в бинарный файл
void MainWindow::task2_WriteStructBin() {
    log("\n--- Пункт 2.7: Дозапись структуры в бинарный файл ---");
    Firm f;

    bool ok;
    f.id = QInputDialog::getInt(this, "Бинарник", "ID фирмы:", 999, 0, 10000, 1, &ok);
    if (!ok) return;

    f.budget = QInputDialog::getDouble(this, "Бинарник", "Бюджет:", 555.55, 0.0, 1000000.0, 2, &ok);
    if (!ok) return;

    QString r = QInputDialog::getText(this, "Бинарник", "Рейтинг:");
    f.rating = r.isEmpty() ? 'X' : r[0].toLatin1();

    f.isOpen = QInputDialog::getItem(this, "Бинарник", "Открыта?", {"Да", "Нет"}, 0, false, &ok) == "Нет";

    QString nameStr = QInputDialog::getText(this, "Бинарник", "Название:");
    strcpy(f.name, nameStr.toLocal8Bit().constData());

    f.codes[0]=10; f.codes[1]=20; f.codes[2]=30;

    std::ofstream outFile(getFileName("_2.bin").toLocal8Bit().constData(), std::ios::binary | std::ios::app);
    if (!outFile) { log("   Ошибка открытия бинарного файла!"); return; }

    outFile.write((char*)&f, sizeof(Firm));
    outFile.close();

    log(QString("   ✓ Структура записана в %1").arg(getFileName("_2.bin")));
    log(QString("   Размер структуры: %1 байт").arg(sizeof(Firm)));
}

// 8. Считать структуры из бинарного файла
void MainWindow::task2_ReadStructBin() {
    log("\n--- Пункт 2.8: Чтение структур из бинарного файла ---");
    std::ifstream inFile(getFileName("_2.bin").toLocal8Bit().constData(), std::ios::binary);
    if (!inFile) { log("   Ошибка: Бинарный файл не найден!"); return; }

    Firm f;
    int count = 0;

    log("   Прочитанные структуры:");

    while (inFile.read((char*)&f, sizeof(Firm))) {
        count++;
        QString line = QString("   %1. ID=%2 ; Budget=%3 ; Rating=%4 ; Name=%5")
                           .arg(count).arg(f.id).arg(f.budget).arg(f.rating).arg(f.name);
        log(line);
    }

    inFile.close();
    log(QString("   ✓ Всего прочитано структур: %1").arg(count));
}

// 9. Дозаписать предложение (строку)
void MainWindow::task2_WriteLine() {
    log("\n--- Пункт 2.9: Дозапись предложения в файл ---");
    QString sentence = QInputDialog::getText(this, "Предложение", "Введите предложение:");
    if (sentence.isEmpty()) { log("   Ввод отменен"); return; }

    std::ofstream outFile(getFileName("_3.txt").toLocal8Bit().constData(), std::ios::app);
    if (!outFile) { log("   Ошибка открытия файла!"); return; }

    outFile << sentence.toStdString() << std::endl;
    outFile.close();

    log(QString("   ✓ Предложение добавлено в %1").arg(getFileName("_3.txt")));
}

// 10. Считать построчно
void MainWindow::task2_ReadLines() {
    log("\n--- Пункт 2.10: Чтение предложений построчно ---");
    std::ifstream inFile(getFileName("_3.txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: Файл не найден!"); return; }

    std::string line;
    int count = 0;

    log("   Предложения из файла:");

    while (std::getline(inFile, line)) {
        count++;
        log(QString("   %1. %2").arg(count).arg(QString::fromStdString(line)));
    }

    inFile.close();
    log(QString("   ✓ Всего прочитано строк: %1").arg(count));
}

void MainWindow::exitApp() {
    log("\nЗавершение работы программы...");
    qApp->quit();
}
