#include "task3.h"
#include <QScrollBar>
#include <QSpinBox>
#include <sstream>
#include <iomanip>

// ==================== BitSet ====================
BitSet::BitSet(size_t size) : numBits(size) {
    size_t numBlocks = (size + 63) / 64;
    data.resize(numBlocks, 0);
}

BitSet::BitSet(const BitSet& other)
    : data(other.data), numBits(other.numBits) {}

BitSet& BitSet::operator=(const BitSet& other) {
    if (this != &other) {
        data = other.data;
        numBits = other.numBits;
    }
    return *this;
}

BitSet::~BitSet() {}

bool& BitSet::operator[](size_t index) {
    static bool dummy = false;
    if (index >= numBits) return dummy;
    size_t block = getBlockIndex(index);
    size_t bit = getBitIndex(index);
    bool* bitRef = reinterpret_cast<bool*>(&data[block]);
    return bitRef[bit];
}

bool BitSet::operator[](size_t index) const {
    if (index >= numBits) return false;
    size_t block = getBlockIndex(index);
    return (data[block] & getMask(index)) != 0;
}

bool BitSet::all() const {
    for (size_t i = 0; i < numBits; ++i) {
        if (!test(i)) return false;
    }
    return true;
}

bool BitSet::any() const {
    for (size_t i = 0; i < numBits; ++i) {
        if (test(i)) return true;
    }
    return false;
}

size_t BitSet::count() const {
    size_t cnt = 0;
    for (size_t i = 0; i < numBits; ++i) {
        if (test(i)) ++cnt;
    }
    return cnt;
}

void BitSet::flip() {
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] = ~data[i];
    }
    size_t extraBits = data.size() * 64 - numBits;
    if (extraBits > 0) {
        data.back() &= (1ULL << (64 - extraBits)) - 1;
    }
}

void BitSet::flip(size_t pos) {
    if (pos < numBits) {
        data[getBlockIndex(pos)] ^= getMask(pos);
    }
}

bool BitSet::none() const {
    return !any();
}

void BitSet::reset() {
    for (auto& block : data) {
        block = 0;
    }
}

void BitSet::reset(size_t pos) {
    if (pos < numBits) {
        data[getBlockIndex(pos)] &= ~getMask(pos);
    }
}

void BitSet::set() {
    for (auto& block : data) {
        block = ~0ULL;
    }
    size_t extraBits = data.size() * 64 - numBits;
    if (extraBits > 0) {
        data.back() &= (1ULL << (64 - extraBits)) - 1;
    }
}

void BitSet::set(size_t pos) {
    if (pos < numBits) {
        data[getBlockIndex(pos)] |= getMask(pos);
    }
}

size_t BitSet::size() const {
    return numBits;
}

bool BitSet::test(size_t pos) const {
    if (pos >= numBits) return false;
    return (data[getBlockIndex(pos)] & getMask(pos)) != 0;
}

std::string BitSet::to_string() const {
    std::string result;
    for (size_t i = 0; i < numBits; ++i) {
        result += test(i) ? '1' : '0';
    }
    return result;
}

unsigned long long BitSet::to_ullong() const {
    unsigned long long result = 0;
    for (size_t i = 0; i < numBits && i < 64; ++i) {
        if (test(i)) {
            result |= (1ULL << i);
        }
    }
    return result;
}

unsigned long BitSet::to_ulong() const {
    return static_cast<unsigned long>(to_ullong());
}

BitSet& BitSet::operator&=(const BitSet& other) {
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] &= other.data[i];
    }
    return *this;
}

BitSet& BitSet::operator|=(const BitSet& other) {
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] |= other.data[i];
    }
    return *this;
}

BitSet BitSet::operator~() const {
    BitSet result = *this;
    result.flip();
    return result;
}

BitSet BitSet::operator&(const BitSet& other) const {
    BitSet result = *this;
    result &= other;
    return result;
}

BitSet BitSet::operator|(const BitSet& other) const {
    BitSet result = *this;
    result |= other;
    return result;
}

BitSet BitSet::operator^(const BitSet& other) const {
    BitSet result(*this);
    for (size_t i = 0; i < result.data.size(); ++i) {
        result.data[i] ^= other.data[i];
    }
    return result;
}

// ==================== Task3 ====================
Task3::Task3(QWidget *parent)
    : QWidget(parent)
    , bitSet(16)
{
    setupUI();
    updateBitSetDisplay();
}

Task3::~Task3()
{
}

void Task3::setupUI()
{
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);

    QWidget *scrollWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(scrollWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);

    // Заголовок
    QLabel *titleLabel = new QLabel("🔢 КЛАСС BITSET");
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

    // Информация о битах
    bitInfoLabel = new QLabel();
    bitInfoLabel->setAlignment(Qt::AlignCenter);
    bitInfoLabel->setStyleSheet("QLabel { "
                                "font-size: 16px; "
                                "font-weight: bold; "
                                "color: #C71585; "
                                "background-color: #FFE4F0; "
                                "padding: 10px; "
                                "border-radius: 8px; "
                                "border: 2px solid #FFB6C1; }");
    mainLayout->addWidget(bitInfoLabel);

    // Визуализация битов
    QGroupBox *bitsGroup = new QGroupBox();
    bitsGroup->setTitle("📊 ВИЗУАЛИЗАЦИЯ БИТОВ (16 бит)");
    bitsGroup->setStyleSheet("QGroupBox { "
                             "background-color: #FFF0F5; "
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

    QHBoxLayout *bitsLayout = new QHBoxLayout();
    bitsLayout->setSpacing(8);
    bitsLayout->setContentsMargins(10, 30, 10, 10);

    for (int i = 0; i < 16; ++i) {
        QCheckBox *cb = new QCheckBox(QString::number(i));
        cb->setMinimumSize(35, 35);  // ← СТАЛО 35x35
        cb->setMaximumSize(35, 35);  // ← Добавил максимум
        cb->setStyleSheet("QCheckBox { "
                          "font-weight: bold; "
                          "font-size: 11px; "
                          "color: #000000; "
                          "background-color: #FFB6C1; "
                          "border: 2px solid #FF69B4; "
                          "border-radius: 5px; "
                          "padding: 2px; }"
                          "QCheckBox:checked { "
                          "background-color: #FF1493; "
                          "color: #FFFFFF; }"
                          "QCheckBox::indicator { "
                          "width: 0px; "
                          "height: 0px; }");
        connect(cb, &QCheckBox::stateChanged, this, &Task3::onBitChanged);
        bitCheckboxes.push_back(cb);
        bitsLayout->addWidget(cb);
    }

    bitsGroup->setLayout(bitsLayout);

    // Панель выбора бита
    QGroupBox *selectGroup = new QGroupBox("🎯 ВЫБОР НОМЕРА БИТА");
    selectGroup->setStyleSheet("QGroupBox { "
                               "background-color: #FFE4F0; "
                               "border: 3px solid #FF1493; "
                               "border-radius: 8px; "
                               "margin-top: 10px; "
                               "padding: 10px; "
                               "font-weight: bold; }"
                               "QGroupBox::title { "
                               "subcontrol-origin: margin; "
                               "left: 10px; "
                               "padding: 5px 10px; "
                               "color: #FF1493; "
                               "font-size: 14px; }");

    QHBoxLayout *selectLayout = new QHBoxLayout();

    QLabel *selectLabel = new QLabel("🔢 Выберите номер бита (0-15):");
    selectLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #C71585;");

    QSpinBox *bitSpinBox = new QSpinBox();
    bitSpinBox->setRange(0, 15);
    bitSpinBox->setValue(5);
    bitSpinBox->setMinimumHeight(30);
    bitSpinBox->setStyleSheet("QSpinBox { "
                              "padding: 5px; "
                              "border: 2px solid #FF69B4; "
                              "border-radius: 6px; "
                              "background-color: white; "
                              "font-size: 13px; "
                              "font-weight: bold; "
                              "color: #000000; "
                              "min-width: 100px; }");

    selectLayout->addWidget(selectLabel);
    selectLayout->addWidget(bitSpinBox);
    selectGroup->setLayout(selectLayout);

    // Кнопки управления
    QGroupBox *controlGroup = new QGroupBox("🎛️ Управление");
    controlGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *controlLayout = new QHBoxLayout();

    QPushButton *btnClear = new QPushButton("🗑️ Очистить");
    btnClear->setMinimumHeight(28);
    btnClear->setStyleSheet("QPushButton { background-color: #FFB6C1; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF69B4; color: #FFFFFF; }");

    QPushButton *btnSetAll = new QPushButton("✅ Все биты");
    btnSetAll->setMinimumHeight(28);
    btnSetAll->setStyleSheet("QPushButton { background-color: #FFB6C1; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF69B4; color: #FFFFFF; }");

    controlLayout->addWidget(btnClear);
    controlLayout->addWidget(btnSetAll);
    controlGroup->setLayout(controlLayout);

    // Кнопки с выбором бита
    QGroupBox *posGroup = new QGroupBox("⚡ Операции с выбранным битом");
    posGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *posLayout = new QHBoxLayout();

    QPushButton *btnSetPos2 = new QPushButton("set(pos)");
    btnSetPos2->setMinimumHeight(28);
    btnSetPos2->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnResetPos2 = new QPushButton("reset(pos)");
    btnResetPos2->setMinimumHeight(28);
    btnResetPos2->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnFlipPos2 = new QPushButton("flip(pos)");
    btnFlipPos2->setMinimumHeight(28);
    btnFlipPos2->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnTestPos = new QPushButton("test(pos)");
    btnTestPos->setMinimumHeight(28);
    btnTestPos->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    posLayout->addWidget(btnSetPos2);
    posLayout->addWidget(btnResetPos2);
    posLayout->addWidget(btnFlipPos2);
    posLayout->addWidget(btnTestPos);
    posGroup->setLayout(posLayout);

    // Кнопки тестирования - Группа 1
    QGroupBox *testGroup1 = new QGroupBox("📌 Основные методы");
    testGroup1->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *testLayout1 = new QHBoxLayout();

    QPushButton *btnAll = new QPushButton("all()");
    btnAll->setMinimumHeight(28);
    btnAll->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnAny = new QPushButton("any()");
    btnAny->setMinimumHeight(28);
    btnAny->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnNone = new QPushButton("none()");
    btnNone->setMinimumHeight(28);
    btnNone->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnCount = new QPushButton("count()");
    btnCount->setMinimumHeight(28);
    btnCount->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnSize = new QPushButton("size()");
    btnSize->setMinimumHeight(28);
    btnSize->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    testLayout1->addWidget(btnAll);
    testLayout1->addWidget(btnAny);
    testLayout1->addWidget(btnNone);
    testLayout1->addWidget(btnCount);
    testLayout1->addWidget(btnSize);
    testGroup1->setLayout(testLayout1);

    // Кнопки тестирования - Группа 2
    QGroupBox *testGroup2 = new QGroupBox("🔄 Изменение всех битов");
    testGroup2->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *testLayout2 = new QHBoxLayout();

    QPushButton *btnSet = new QPushButton("set()");
    btnSet->setMinimumHeight(28);
    btnSet->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnReset = new QPushButton("reset()");
    btnReset->setMinimumHeight(28);
    btnReset->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnFlip = new QPushButton("flip()");
    btnFlip->setMinimumHeight(28);
    btnFlip->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    testLayout2->addWidget(btnSet);
    testLayout2->addWidget(btnReset);
    testLayout2->addWidget(btnFlip);
    testGroup2->setLayout(testLayout2);

    // Кнопки тестирования - Группа 3
    QGroupBox *testGroup3 = new QGroupBox("📤 Преобразования");
    testGroup3->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *testLayout3 = new QHBoxLayout();

    QPushButton *btnToString = new QPushButton("to_string()");
    btnToString->setMinimumHeight(28);
    btnToString->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnToUllong = new QPushButton("to_ullong()");
    btnToUllong->setMinimumHeight(28);
    btnToUllong->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    QPushButton *btnToUlong = new QPushButton("to_ulong()");
    btnToUlong->setMinimumHeight(28);
    btnToUlong->setStyleSheet("QPushButton { background-color: #FF69B4; color: #000000; font-weight: bold; font-size: 10px; border: 2px solid #C71585; border-radius: 5px; padding: 3px; } QPushButton:hover { background-color: #FF1493; color: #FFFFFF; }");

    testLayout3->addWidget(btnToString);
    testLayout3->addWidget(btnToUllong);
    testLayout3->addWidget(btnToUlong);
    testGroup3->setLayout(testLayout3);

    // Кнопки тестирования - Группа 4
    QGroupBox *testGroup4 = new QGroupBox("⚡ Побитовые операции");
    testGroup4->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    QHBoxLayout *testLayout4 = new QHBoxLayout();

    QPushButton *btnOperators = new QPushButton("Операторы (&, |, ~, ^)");
    btnOperators->setMinimumHeight(32);
    btnOperators->setStyleSheet("QPushButton { background-color: #FF1493; color: #000000; font-weight: bold; font-size: 11px; border: 2px solid #C71585; border-radius: 5px; padding: 5px; } QPushButton:hover { background-color: #C71585; color: #FFFFFF; }");

    testLayout4->addWidget(btnOperators);
    testGroup4->setLayout(testLayout4);

    // Результаты
    QGroupBox *resultGroup = new QGroupBox("📊 Результаты тестирования");
    resultGroup->setStyleSheet("QGroupBox { border: 3px solid #FFB6C1; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 3px 8px; color: #FF1493; font-size: 14px; }");

    outputText = new QTextEdit();
    outputText->setReadOnly(true);
    outputText->setMinimumHeight(450);
    outputText->setMaximumHeight(600);
    outputText->setStyleSheet("QTextEdit { background-color: #FFF0F5; border: 2px solid #FFB6C1; border-radius: 8px; font-size: 13px; padding: 15px; color: #000000; font-family: 'Courier New', monospace; }");
    outputText->setPlaceholderText("👇 Результаты тестов будут отображаться здесь 👇");

    resultGroup->setLayout(new QVBoxLayout());
    resultGroup->layout()->addWidget(outputText);

    // Добавляем всё
    mainLayout->addWidget(bitsGroup);
    mainLayout->addWidget(selectGroup);
    mainLayout->addWidget(controlGroup);
    mainLayout->addWidget(posGroup);
    mainLayout->addWidget(testGroup1);
    mainLayout->addWidget(testGroup2);
    mainLayout->addWidget(testGroup3);
    mainLayout->addWidget(testGroup4);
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
    connect(btnClear, &QPushButton::clicked, this, &Task3::onClearBits);
    connect(btnSetAll, &QPushButton::clicked, this, &Task3::onSetAllBits);
    connect(btnSetPos2, &QPushButton::clicked, this, &Task3::onTestSetPos);
    connect(btnResetPos2, &QPushButton::clicked, this, &Task3::onTestResetPos);
    connect(btnFlipPos2, &QPushButton::clicked, this, &Task3::onTestFlipPos);
    connect(btnTestPos, &QPushButton::clicked, this, [this, bitSpinBox]() {
        int pos = bitSpinBox->value();
        clearResult();
        appendResult("═══════════════════════════════════════");
        appendResult(QString("📌 ТЕСТ: test(%1)").arg(pos));
        appendResult("═══════════════════════════════════════\n");
        appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
        appendResult(QString("\ntest(%1) = %2").arg(pos).arg(bitSet.test(pos) ? "true" : "false"));
        appendResult("═══════════════════════════════════════\n");
    });
    connect(btnAll, &QPushButton::clicked, this, &Task3::onTestAll);
    connect(btnAny, &QPushButton::clicked, this, &Task3::onTestAny);
    connect(btnNone, &QPushButton::clicked, this, &Task3::onTestNone);
    connect(btnCount, &QPushButton::clicked, this, &Task3::onTestCount);
    connect(btnSize, &QPushButton::clicked, this, &Task3::onTestSize);
    connect(btnSet, &QPushButton::clicked, this, &Task3::onTestSet);
    connect(btnReset, &QPushButton::clicked, this, &Task3::onTestReset);
    connect(btnFlip, &QPushButton::clicked, this, &Task3::onTestFlip);
    connect(btnToString, &QPushButton::clicked, this, &Task3::onTestToString);
    connect(btnToUllong, &QPushButton::clicked, this, &Task3::onTestToUllong);
    connect(btnToUlong, &QPushButton::clicked, this, &Task3::onTestToUlong);
    connect(btnOperators, &QPushButton::clicked, this, &Task3::onTestOperators);
}

void Task3::updateBitSetDisplay()
{
    for (size_t i = 0; i < bitCheckboxes.size() && i < bitSet.size(); ++i) {
        bitCheckboxes[i]->blockSignals(true);
        bitCheckboxes[i]->setChecked(bitSet.test(i));
        bitCheckboxes[i]->blockSignals(false);
    }

    QString info = QString("Биты: %1 | Установлено: %2 | to_ulong: %3")
                       .arg(QString::fromStdString(bitSet.to_string()))
                       .arg(bitSet.count())
                       .arg(bitSet.to_ulong());
    bitInfoLabel->setText(info);
}

void Task3::appendResult(const QString &text)
{
    outputText->append(text);
    outputText->verticalScrollBar()->setValue(outputText->verticalScrollBar()->maximum());
}

void Task3::clearResult()
{
    outputText->clear();
}

void Task3::onBitChanged()
{
    for (size_t i = 0; i < bitCheckboxes.size() && i < bitSet.size(); ++i) {
        if (bitCheckboxes[i]->isChecked()) {
            bitSet.set(i);
        } else {
            bitSet.reset(i);
        }
    }
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 БИТ ИЗМЕНЁН ВРУЧНУЮ");
    appendResult("═══════════════════════════════════════");
    appendResult(QString("Текущее состояние: %1")
                     .arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("Установлено битов: %1").arg(bitSet.count()));
    appendResult(QString("to_ulong: %1").arg(bitSet.to_ulong()));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onClearBits()
{
    bitSet.reset();
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("🗑️ ВСЕ БИТЫ ОЧИЩЕНЫ");
    appendResult("═══════════════════════════════════════");
    appendResult(QString("Состояние: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onSetAllBits()
{
    bitSet.set();
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("✅ ВСЕ БИТЫ УСТАНОВЛЕНЫ");
    appendResult("═══════════════════════════════════════");
    appendResult(QString("Состояние: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestAll()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: all()");
    appendResult("═══════════════════════════════════════\n");

    bool result = bitSet.all();

    appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("\nРезультат: %1").arg(result ? "true" : "false"));
    appendResult(result ? "➡️ Все биты равны 1" : "➡️ Не все биты равны 1");
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestAny()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: any()");
    appendResult("═══════════════════════════════════════\n");

    bool result = bitSet.any();

    appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("\nРезультат: %1").arg(result ? "true" : "false"));
    appendResult(result ? "➡️ Хотя бы один бит равен 1" : "➡️ Все биты равны 0");
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestNone()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: none()");
    appendResult("═══════════════════════════════════════\n");

    bool result = bitSet.none();

    appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("\nРезультат: %1").arg(result ? "true" : "false"));
    appendResult(result ? "➡️ Все биты равны 0" : "➡️ Есть биты равные 1");
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestCount()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: count()");
    appendResult("═══════════════════════════════════════\n");

    size_t count = bitSet.count();

    appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("\nКоличество установленных битов: %1").arg(count));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestSize()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: size()");
    appendResult("═══════════════════════════════════════\n");

    size_t size = bitSet.size();

    appendResult(QString("Общий размер bitset: %1 бит").arg(size));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestSet()
{
    bitSet.set();
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: set() - установить все биты");
    appendResult("═══════════════════════════════════════\n");

    appendResult(QString("Результат: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult("✅ Все биты установлены в 1");
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestSetPos()
{
    QSpinBox *spinBox = findChild<QSpinBox*>();
    int pos = spinBox ? spinBox->value() : 5;

    bitSet.set(pos);
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult(QString("📌 ТЕСТ: set(%1)").arg(pos));
    appendResult("═══════════════════════════════════════\n");

    appendResult(QString("Результат: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("✅ Бит %1 установлен в 1").arg(pos));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestReset()
{
    bitSet.reset();
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: reset() - сбросить все биты");
    appendResult("═══════════════════════════════════════\n");

    appendResult(QString("Результат: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult("✅ Все биты сброшены в 0");
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestResetPos()
{
    QSpinBox *spinBox = findChild<QSpinBox*>();
    int pos = spinBox ? spinBox->value() : 5;

    bitSet.reset(pos);
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult(QString("📌 ТЕСТ: reset(%1)").arg(pos));
    appendResult("═══════════════════════════════════════\n");

    appendResult(QString("Результат: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("✅ Бит %1 сброшен в 0").arg(pos));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestFlip()
{
    bitSet.flip();
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: flip() - инвертировать все биты");
    appendResult("═══════════════════════════════════════\n");

    appendResult(QString("Результат: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult("✅ Все биты инвертированы");
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestFlipPos()
{
    QSpinBox *spinBox = findChild<QSpinBox*>();
    int pos = spinBox ? spinBox->value() : 5;

    bitSet.flip(pos);
    updateBitSetDisplay();

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult(QString("📌 ТЕСТ: flip(%1)").arg(pos));
    appendResult("═══════════════════════════════════════\n");

    appendResult(QString("Результат: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("✅ Бит %1 инвертирован").arg(pos));
    appendResult("═══════════════════════════════════════\n");
}
void Task3::onTestTest()
{
    QSpinBox *spinBox = findChild<QSpinBox*>();
    int pos = spinBox ? spinBox->value() : 0;

    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult(QString("📌 ТЕСТ: test(%1)").arg(pos));
    appendResult("═══════════════════════════════════════\n");

    appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("\ntest(%1) = %2").arg(pos).arg(bitSet.test(pos) ? "true" : "false"));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestToString()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: to_string()");
    appendResult("═══════════════════════════════════════\n");

    std::string str = bitSet.to_string();

    appendResult(QString("Биты: %1").arg(QString::fromStdString(str)));
    appendResult(QString("Длина строки: %1").arg(str.length()));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestToUllong()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: to_ullong()");
    appendResult("═══════════════════════════════════════\n");

    unsigned long long value = bitSet.to_ullong();

    appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("\nЗначение (unsigned long long): %1").arg(value));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestToUlong()
{
    clearResult();
    appendResult("═══════════════════════════════════════");
    appendResult("📌 ТЕСТ: to_ulong()");
    appendResult("═══════════════════════════════════════\n");

    unsigned long value = bitSet.to_ulong();

    appendResult(QString("Биты: %1").arg(QString::fromStdString(bitSet.to_string())));
    appendResult(QString("\nЗначение (unsigned long): %1").arg(value));
    appendResult("═══════════════════════════════════════\n");
}

void Task3::onTestOperators()
{
    clearResult();
    appendResult("╔═══════════════════════════════════════╗");
    appendResult("║  ⚡ ТЕСТ ПОБИТОВЫХ ОПЕРАЦИЙ  ⚡       ║");
    appendResult("╚═══════════════════════════════════════╝\n");

    BitSet bs1(16);
    BitSet bs2(16);

    bs1.set(0);
    bs1.set(2);
    bs1.set(4);
    bs1.set(6);

    bs2.set(1);
    bs2.set(2);
    bs2.set(4);
    bs2.set(5);

    appendResult("📌 Исходные данные:");
    appendResult(QString("   bs1: %1").arg(QString::fromStdString(bs1.to_string())));
    appendResult(QString("   bs2: %1").arg(QString::fromStdString(bs2.to_string())));

    appendResult("\n📌 ОПЕРАЦИЯ AND (&):");
    BitSet bsAnd = bs1 & bs2;
    appendResult(QString("   bs1 & bs2 = %1").arg(QString::fromStdString(bsAnd.to_string())));
    appendResult("   ➡️ Биты установленные в обоих");

    appendResult("\n📌 ОПЕРАЦИЯ OR (|):");
    BitSet bsOr = bs1 | bs2;
    appendResult(QString("   bs1 | bs2 = %1").arg(QString::fromStdString(bsOr.to_string())));
    appendResult("   ➡️ Биты установленные хотя бы в одном");

    appendResult("\n📌 ОПЕРАЦИЯ XOR (^):");
    BitSet bsXor = bs1 ^ bs2;
    appendResult(QString("   bs1 ^ bs2 = %1").arg(QString::fromStdString(bsXor.to_string())));
    appendResult("   ➡️ Биты установленные только в одном");

    appendResult("\n📌 ОПЕРАЦИЯ NOT (~):");
    BitSet bsNot = ~bs1;
    appendResult(QString("   ~bs1 = %1").arg(QString::fromStdString(bsNot.to_string())));
    appendResult("   ➡️ Все биты инвертированы");

    appendResult("\n╔═══════════════════════════════════════╗");
    appendResult("║     ✅ ВСЕ ОПЕРАЦИИ ВЫПОЛНЕНЫ!       ║");
    appendResult("╚═══════════════════════════════════════╝");
}
