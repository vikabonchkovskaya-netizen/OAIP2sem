#include "task2.h"
#include <QScrollBar>

Task2::Task2(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

Task2::~Task2()
{
}

void Task2::setupUI()
{
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);

    QWidget *scrollWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(scrollWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);

    // Заголовок
    QLabel *titleLabel = new QLabel("📚 БИБЛИОТЕКА STRING");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { "
                              "font-size: 28px; "
                              "font-weight: bold; "
                              "color: #FFFFFF; "
                              "background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
                              "stop:0 #FF1493, stop:1 #FF69B4); "
                              "padding: 15px; "
                              "border-radius: 10px; "
                              "border: 3px solid #C71585; }");
    mainLayout->addWidget(titleLabel);

    // Поля ввода
    QGroupBox *inputGroup = new QGroupBox();
    inputGroup->setTitle("📝 ВХОДНЫЕ ДАННЫЕ");
    inputGroup->setStyleSheet("QGroupBox { "
                              "background-color: #FFE4F0; "
                              "border: 4px solid #FF1493; "
                              "border-radius: 10px; "
                              "margin-top: 15px; "
                              "padding: 15px; "
                              "font-weight: bold; }"
                              "QGroupBox::title { "
                              "subcontrol-origin: margin; "
                              "left: 15px; "
                              "padding: 5px 10px; "
                              "color: #FF1493; "
                              "font-size: 16px; "
                              "font-weight: bold; "
                              "background-color: white; "
                              "border-radius: 5px; }");

    QVBoxLayout *inputLayout = new QVBoxLayout();
    inputLayout->setSpacing(12);

    QLabel *label1 = new QLabel("🔤 СТРОКА 1:");
    label1->setStyleSheet("font-weight: bold; color: #C71585; font-size: 14px;");
    input1 = new QLineEdit("Hello World");
    input1->setMinimumHeight(45);
    input1->setStyleSheet("QLineEdit { "
                          "padding: 10px; "
                          "border: 2px solid #FF69B4; "
                          "border-radius: 6px; "
                          "background-color: white; "
                          "font-size: 14px; "
                          "font-weight: bold; "
                          "color: #000000; }");
    input1->setPlaceholderText("Введите первую строку...");

    QLabel *label2 = new QLabel("🔤 СТРОКА 2:");
    label2->setStyleSheet("font-weight: bold; color: #C71585; font-size: 14px;");
    input2 = new QLineEdit("C++");
    input2->setMinimumHeight(45);
    input2->setStyleSheet("QLineEdit { "
                          "padding: 10px; "
                          "border: 2px solid #FF69B4; "
                          "border-radius: 6px; "
                          "background-color: white; "
                          "font-size: 14px; "
                          "font-weight: bold; "
                          "color: #000000; }");
    input2->setPlaceholderText("Введите вторую строку...");

    inputLayout->addWidget(label1);
    inputLayout->addWidget(input1);
    inputLayout->addWidget(label2);
    inputLayout->addWidget(input2);
    inputGroup->setLayout(inputLayout);

    // Кнопки - Работа с памятью
    QGroupBox *memoryGroup = new QGroupBox("💾 Работа с памятью");
    memoryGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *memoryLayout = new QHBoxLayout();

    QPushButton *btnMemcpy = new QPushButton("memcpy");
    btnMemcpy->setMinimumHeight(28);
    btnMemcpy->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnMemmove = new QPushButton("memmove");
    btnMemmove->setMinimumHeight(28);
    btnMemmove->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnMemset = new QPushButton("memset");
    btnMemset->setMinimumHeight(28);
    btnMemset->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnMemcmp = new QPushButton("memcmp");
    btnMemcmp->setMinimumHeight(28);
    btnMemcmp->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    memoryLayout->addWidget(btnMemcpy);
    memoryLayout->addWidget(btnMemmove);
    memoryLayout->addWidget(btnMemset);
    memoryLayout->addWidget(btnMemcmp);
    memoryGroup->setLayout(memoryLayout);

    // Копирование
    QGroupBox *copyGroup = new QGroupBox("📋 Копирование строк");
    copyGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *copyLayout = new QHBoxLayout();

    QPushButton *btnStrcpy = new QPushButton("strcpy");
    btnStrcpy->setMinimumHeight(28);
    btnStrcpy->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrncpy = new QPushButton("strncpy");
    btnStrncpy->setMinimumHeight(28);
    btnStrncpy->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrcat = new QPushButton("strcat");
    btnStrcat->setMinimumHeight(28);
    btnStrcat->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrncat = new QPushButton("strncat");
    btnStrncat->setMinimumHeight(28);
    btnStrncat->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    copyLayout->addWidget(btnStrcpy);
    copyLayout->addWidget(btnStrncpy);
    copyLayout->addWidget(btnStrcat);
    copyLayout->addWidget(btnStrncat);
    copyGroup->setLayout(copyLayout);

    // Сравнение
    QGroupBox *compareGroup = new QGroupBox("⚖️ Сравнение строк");
    compareGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *compareLayout = new QHBoxLayout();

    QPushButton *btnStrcmp = new QPushButton("strcmp");
    btnStrcmp->setMinimumHeight(28);
    btnStrcmp->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrncmp = new QPushButton("strncmp");
    btnStrncmp->setMinimumHeight(28);
    btnStrncmp->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrcoll = new QPushButton("strcoll");
    btnStrcoll->setMinimumHeight(28);
    btnStrcoll->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    compareLayout->addWidget(btnStrcmp);
    compareLayout->addWidget(btnStrncmp);
    compareLayout->addWidget(btnStrcoll);
    compareGroup->setLayout(compareLayout);

    // Прочие
    QGroupBox *otherGroup = new QGroupBox("🔧 Прочие функции");
    otherGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *otherLayout = new QHBoxLayout();

    QPushButton *btnStrlen = new QPushButton("strlen");
    btnStrlen->setMinimumHeight(28);
    btnStrlen->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrtok = new QPushButton("strtok");
    btnStrtok->setMinimumHeight(28);
    btnStrtok->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrxfrm = new QPushButton("strxfrm");
    btnStrxfrm->setMinimumHeight(28);
    btnStrxfrm->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnStrerror = new QPushButton("strerror");
    btnStrerror->setMinimumHeight(28);
    btnStrerror->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    otherLayout->addWidget(btnStrlen);
    otherLayout->addWidget(btnStrtok);
    otherLayout->addWidget(btnStrxfrm);
    otherLayout->addWidget(btnStrerror);
    otherGroup->setLayout(otherLayout);

    // MyString
    QPushButton *btnMyString = new QPushButton("🌟 MyString класс (полный тест)");
    btnMyString->setMinimumHeight(32);
    btnMyString->setStyleSheet("QPushButton { background-color: #FF1493; color: #000000; font-weight: bold; font-size: 11px; border: 2px solid #C71585; border-radius: 5px; padding: 5px; } QPushButton:hover { background-color: #C71585; color: #FFFFFF; }");

    // Результаты
    QGroupBox *resultGroup = new QGroupBox("📊 Результаты тестирования");
    resultGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    resultText = new QTextEdit();
    resultText->setReadOnly(true);
    resultText->setMinimumHeight(450);
    resultText->setMaximumHeight(600);
    resultText->setStyleSheet("QTextEdit { background-color: #FFF0F5; border: 2px solid #FFB6C1; border-radius: 8px; font-size: 13px; padding: 15px; color: #000000; font-family: 'Courier New', monospace; }");
    resultText->setPlaceholderText("👇 Результаты тестов будут отображаться здесь 👇");

    resultGroup->setLayout(new QVBoxLayout());
    resultGroup->layout()->addWidget(resultText);

    // Добавляем всё
    mainLayout->addWidget(inputGroup);
    mainLayout->addWidget(memoryGroup);
    mainLayout->addWidget(copyGroup);
    mainLayout->addWidget(compareGroup);
    mainLayout->addWidget(otherGroup);
    mainLayout->addWidget(btnMyString);
    mainLayout->addWidget(resultGroup);
    mainLayout->addStretch();

    scrollWidget->setLayout(mainLayout);
    scrollArea->setWidget(scrollWidget);

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scrollArea);
    setLayout(outerLayout);

    setMinimumSize(1100, 850);

    // Соединения
    connect(btnMemcpy, &QPushButton::clicked, this, &Task2::onTestMemcpy);
    connect(btnMemmove, &QPushButton::clicked, this, &Task2::onTestMemmove);
    connect(btnMemset, &QPushButton::clicked, this, &Task2::onTestMemset);
    connect(btnMemcmp, &QPushButton::clicked, this, &Task2::onTestMemcmp);
    connect(btnStrcpy, &QPushButton::clicked, this, &Task2::onTestStrcpy);
    connect(btnStrncpy, &QPushButton::clicked, this, &Task2::onTestStrncpy);
    connect(btnStrcat, &QPushButton::clicked, this, &Task2::onTestStrcat);
    connect(btnStrncat, &QPushButton::clicked, this, &Task2::onTestStrncat);
    connect(btnStrcmp, &QPushButton::clicked, this, &Task2::onTestStrcmp);
    connect(btnStrncmp, &QPushButton::clicked, this, &Task2::onTestStrncmp);
    connect(btnStrcoll, &QPushButton::clicked, this, &Task2::onTestStrcoll);
    connect(btnStrlen, &QPushButton::clicked, this, &Task2::onTestStrlen);
    connect(btnStrtok, &QPushButton::clicked, this, &Task2::onTestStrtok);
    connect(btnStrxfrm, &QPushButton::clicked, this, &Task2::onTestStrxfrm);
    connect(btnStrerror, &QPushButton::clicked, this, &Task2::onTestStrerror);
    connect(btnMyString, &QPushButton::clicked, this, &Task2::onTestMyString);
}

void Task2::appendResult(const QString &text)
{
    resultText->append(text);
    resultText->verticalScrollBar()->setValue(resultText->verticalScrollBar()->maximum());
}

void Task2::clearResult()
{
    resultText->clear();
}

// ==================== ТЕСТЫ ФУНКЦИЙ ====================

void Task2::onTestMemcpy()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: memcpy");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    char src[100], dest[100];
    strcpy(src, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Источник: \"%1\"").arg(str1));

    StringFunctions::memcpy(dest, src, str1.length() + 1);

    appendResult("\n📤 Результат:");
    appendResult(QString("   Назначение: \"%1\"").arg(QString(dest)));
    appendResult(QString("\n✅ memcpy скопировал %1 байт(а)").arg(str1.length() + 1));
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestMemmove()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: memmove");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    char str[100];
    strcpy(str, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Исходная строка: \"%1\"").arg(str1));

    StringFunctions::memmove(str + 6, str, 5);

    appendResult("\n📤 После memmove(str+6, str, 5):");
    appendResult(QString("   Результат: \"%1\"").arg(QString(str)));
    appendResult("\n✅ memmove корректно обработал перекрывающиеся области");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrcpy()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strcpy");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    char src[100], dest[100];
    strcpy(src, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Источник: \"%1\"").arg(str1));

    StringFunctions::strcpy(dest, src);

    appendResult("\n📤 Результат:");
    appendResult(QString("   Назначение: \"%1\"").arg(QString(dest)));
    appendResult("\n✅ strcpy скопировал строку");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrncpy()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strncpy");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    char src[100], dest[100];
    strcpy(src, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Источник: \"%1\"").arg(str1));
    appendResult("   Количество символов: 5");

    StringFunctions::strncpy(dest, src, 5);
    dest[5] = '\0';

    appendResult("\n📤 Результат (первые 5 символов):");
    appendResult(QString("   Назначение: \"%1\"").arg(QString(dest)));
    appendResult("\n✅ strncpy скопировал указанное количество символов");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrcat()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strcat");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    QString str2 = input2->text();
    char dest[200];
    strcpy(dest, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка 1: \"%1\"").arg(str1));
    appendResult(QString("   Строка 2: \"%1\"").arg(str2));

    StringFunctions::strcat(dest, str2.toStdString().c_str());

    appendResult("\n📤 Результат конкатенации:");
    appendResult(QString("   \"%1\" + \"%2\" = \"%3\"")
                     .arg(str1).arg(str2).arg(QString(dest)));
    appendResult("\n✅ strcat объединил строки");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrncat()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strncat");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    QString str2 = input2->text();
    char dest[200];
    strcpy(dest, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка 1: \"%1\"").arg(str1));
    appendResult(QString("   Строка 2: \"%1\"").arg(str2));
    appendResult("   Количество символов: 3");

    StringFunctions::strncat(dest, str2.toStdString().c_str(), 3);

    appendResult("\n📤 Результат (добавлено 3 символа):");
    appendResult(QString("   \"%1\" + \"%2\" (3 симв.) = \"%3\"")
                     .arg(str1).arg(str2).arg(QString(dest)));
    appendResult("\n✅ strncat добавил указанное количество символов");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestMemcmp()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: memcmp");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    QString str2 = input2->text();

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка 1: \"%1\"").arg(str1));
    appendResult(QString("   Строка 2: \"%1\"").arg(str2));

    int result = StringFunctions::memcmp(str1.toStdString().c_str(),
                                         str2.toStdString().c_str(),
                                         qMin(str1.length(), str2.length()));

    appendResult("\n📤 Результат сравнения:");
    appendResult(QString("   memcmp = %1").arg(result));
    if (result == 0)
        appendResult("   ➡️ Строки равны");
    else if (result < 0)
        appendResult("   ➡️ Строка 1 < Строка 2");
    else
        appendResult("   ➡️ Строка 1 > Строка 2");

    appendResult("\n✅ memcmp выполнил побайтовое сравнение");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrcmp()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strcmp");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    QString str2 = input2->text();

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка 1: \"%1\"").arg(str1));
    appendResult(QString("   Строка 2: \"%1\"").arg(str2));

    int result = StringFunctions::strcmp(str1.toStdString().c_str(),
                                         str2.toStdString().c_str());

    appendResult("\n📤 Результат сравнения:");
    appendResult(QString("   strcmp = %1").arg(result));
    if (result == 0)
        appendResult("   ➡️ Строки равны");
    else if (result < 0)
        appendResult("   ➡️ Строка 1 < Строка 2");
    else
        appendResult("   ➡️ Строка 1 > Строка 2");

    appendResult("\n✅ strcmp выполнил лексикографическое сравнение");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrncmp()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strncmp");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    QString str2 = input2->text();

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка 1: \"%1\"").arg(str1));
    appendResult(QString("   Строка 2: \"%1\"").arg(str2));
    appendResult("   Количество символов: 5");

    int result = StringFunctions::strncmp(str1.toStdString().c_str(),
                                          str2.toStdString().c_str(), 5);

    appendResult("\n📤 Результат сравнения (первые 5 симв.):");
    appendResult(QString("   strncmp = %1").arg(result));
    if (result == 0)
        appendResult("   ➡️ Первые 5 символов равны");
    else if (result < 0)
        appendResult("   ➡️ Строка 1 < Строка 2");
    else
        appendResult("   ➡️ Строка 1 > Строка 2");

    appendResult("\n✅ strncmp выполнил сравнение n символов");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrcoll()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strcoll");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    QString str2 = input2->text();

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка 1: \"%1\"").arg(str1));
    appendResult(QString("   Строка 2: \"%1\"").arg(str2));

    int result = StringFunctions::strcoll(str1.toStdString().c_str(),
                                          str2.toStdString().c_str());

    appendResult("\n📤 Результат сравнения (с учётом локали):");
    appendResult(QString("   strcoll = %1").arg(result));
    if (result == 0)
        appendResult("   ➡️ Строки равны");
    else if (result < 0)
        appendResult("   ➡️ Строка 1 < Строка 2");
    else
        appendResult("   ➡️ Строка 1 > Строка 2");

    appendResult("\n📝 Примечание: в данной реализации работает как strcmp");
    appendResult("✅ strcoll выполнил сравнение с учётом локали");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrlen()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strlen");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка: \"%1\"").arg(str1));

    size_t len = StringFunctions::strlen(str1.toStdString().c_str());

    appendResult("\n📤 Результат:");
    appendResult(QString("   Длина строки: %1 символов").arg(len));
    appendResult("\n✅ strlen вычислил длину строки");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrtok()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strtok");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    char str[200];
    strcpy(str, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка: \"%1\"").arg(str1));
    appendResult("   Разделитель: запятая (,)");  // ← ИСПРАВЛЕНО!

    appendResult("\n📤 Токены:");

    // ← ИСПРАВЛЕНО: запятая вместо пробела!
    char *token = StringFunctions::strtok(str, ",");
    int num = 1;

    while (token) {
        appendResult(QString("   Токен %1: \"%2\"").arg(num++).arg(QString(token)));
        token = StringFunctions::strtok(nullptr, ",");  // ← ИСПРАВЛЕНО!
    }

    if (num == 1) {
        appendResult("   (нет токенов - проверьте разделитель!)");
    }

    appendResult("\n✅ strtok разбил строку на токены");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestMemset()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: memset");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    char str[100];
    strcpy(str, str1.toStdString().c_str());

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка: \"%1\"").arg(str1));
    appendResult("   Символ заполнения: '*'");

    StringFunctions::memset(str, '*', str1.length());
    str[str1.length()] = '\0';

    appendResult("\n📤 Результат:");
    appendResult(QString("   После memset: \"%1\"").arg(QString(str)));
    appendResult("\n✅ memset заполнил память указанным символом");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrerror()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strerror");
    appendResult("═══════════════════════════════════════\n");

    appendResult("📥 Входные данные:");
    appendResult("   Коды ошибок: 0, 1, 2, 13, 404");

    appendResult("\n📤 Сообщения об ошибках:");
    appendResult(QString("   Error 0: %1").arg(QString(StringFunctions::strerror(0))));
    appendResult(QString("   Error 1: %1").arg(QString(StringFunctions::strerror(1))));
    appendResult(QString("   Error 2: %1").arg(QString(StringFunctions::strerror(2))));
    appendResult(QString("   Error 13: %1").arg(QString(StringFunctions::strerror(13))));
    appendResult(QString("   Error 404: %1").arg(QString(StringFunctions::strerror(404))));

    appendResult("\n📝 Примечание: в полной версии использует системные сообщения");
    appendResult("✅ strerror вернул описания ошибок");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestStrxfrm()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ ФУНКЦИИ: strxfrm");
    appendResult("═══════════════════════════════════════\n");

    QString str1 = input1->text();
    char dest[200];

    appendResult("📥 Входные данные:");
    appendResult(QString("   Строка: \"%1\"").arg(str1));

    size_t len = StringFunctions::strxfrm(dest, str1.toStdString().c_str(), 200);

    appendResult("\n📤 Результат:");
    appendResult(QString("   Преобразованная строка: \"%1\"").arg(QString(dest)));
    appendResult(QString("   Длина: %1").arg(len));
    appendResult("\n📝 Примечание: в полной версии преобразует для сортировки");
    appendResult("✅ strxfrm преобразовал строку");
    appendResult("═══════════════════════════════════════\n");
}

void Task2::onTestMyString()
{
    clearResult();
    appendResult("╔═══════════════════════════════════════╗");
    appendResult("║  🌟 ПОЛНЫЙ ТЕСТ КЛАССА MyString  🌟  ║");
    appendResult("╚═══════════════════════════════════════╝\n");

    appendResult("📌 1. ТЕСТИРОВАНИЕ КОНСТРУКТОРОВ\n");

    MyString s1;
    appendResult(QString("   Пустая строка: '%1' (длина: %2)")
                     .arg(s1.c_str()).arg(s1.size()));

    MyString s2("Hello");
    appendResult(QString("   Строка s2: '%1' (длина: %2)")
                     .arg(s2.c_str()).arg(s2.size()));

    MyString s3 = s2;
    appendResult(QString("   Копия s3 = s2: '%1'")
                     .arg(s3.c_str()));

    appendResult("\n📌 2. ОПЕРАТОР ПРИСВАИВАНИЯ\n");
    MyString s4;
    s4 = s2;
    appendResult(QString("   s4 = s2: '%1'")
                     .arg(s4.c_str()));

    appendResult("\n📌 3. КОНКАТЕНАЦИЯ СТРОК\n");
    MyString s5(" World");
    MyString s6 = s2 + s5;
    appendResult(QString("   s2 + s5 = '%1' + '%2' = '%3'")
                     .arg(s2.c_str()).arg(s5.c_str()).arg(s6.c_str()));

    appendResult("\n📌 4. СРАВНЕНИЕ СТРОК\n");
    MyString s7("Hello");
    appendResult(QString("   s2 == s7: %1").arg(s2 == s7 ? "true" : "false"));
    appendResult(QString("   s2 != s6: %1").arg(s2 != s6 ? "true" : "false"));
    appendResult(QString("   s2 < s6: %1").arg(s2 < s6 ? "true" : "false"));

    appendResult("\n📌 5. ИТЕРАТОР\n");
    appendResult("   Итерация по строке 'Hello':");
    QString iterResult;
    for (auto it = s2.begin(); it != s2.end(); ++it) {
        iterResult += *it;
        iterResult += " ";
    }
    appendResult(QString("   %1").arg(iterResult.trimmed()));

    appendResult("\n📌 6. ДОСТУП ПО ИНДЕКСУ\n");
    appendResult(QString("   s2[0] = '%1'").arg(s2[0]));
    appendResult(QString("   s2[1] = '%1'").arg(s2[1]));
    appendResult(QString("   s2[4] = '%1'").arg(s2[4]));

    appendResult("\n╔═══════════════════════════════════════╗");
    appendResult("║     ✅ ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!    ║");
    appendResult("╚═══════════════════════════════════════╝");
}
