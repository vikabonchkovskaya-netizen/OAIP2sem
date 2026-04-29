#include "task1.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFile>
#include <QTextStream>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>
#include <QLinearGradient>

// ==================== CircularGauge ====================
CircularGauge::CircularGauge(QWidget *parent)
    : QWidget(parent)
    , m_value(0)
    , m_maximum(100)
    , m_label("Value")
    , m_suffix("")
    , m_color(QColor(255, 105, 180))
{
    setMinimumSize(130, 130);
    setMaximumSize(130, 130);
}

void CircularGauge::setValue(double value)
{
    m_value = qBound(0.0, value, m_maximum);
    update();
}

void CircularGauge::setMaximum(double max)
{
    m_maximum = max;
    update();
}

void CircularGauge::setLabel(const QString &text)
{
    m_label = text;
    update();
}

void CircularGauge::setSuffix(const QString &suffix)
{
    m_suffix = suffix;
    update();
}

void CircularGauge::setColor(const QColor &color)
{
    m_color = color;
    update();
}

void CircularGauge::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int centerX = width() / 2;
    int centerY = height() / 2;
    int radius = qMin(width(), height()) / 2 - 10;

    QRadialGradient gradient(centerX, centerY, radius);
    gradient.setColorAt(0, QColor(255, 255, 255));
    gradient.setColorAt(1, QColor(255, 200, 210));

    painter.setBrush(gradient);
    painter.setPen(QPen(QColor(255, 105, 180), 2));
    painter.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);

    double angle = (m_value / m_maximum) * 270 - 135;

    QPen pen(m_color, 12, Qt::SolidLine, Qt::RoundCap);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    if (m_value > 0) {
        painter.drawArc(centerX - radius + 8, centerY - radius + 8,
                        (radius - 8) * 2, (radius - 8) * 2,
                        static_cast<int>(-135 * 16), static_cast<int>((angle + 135) * 16));
    }

    painter.setPen(QColor(139, 69, 19));
    QFont valueFont("Arial", 18, QFont::Bold);
    painter.setFont(valueFont);

    QString valueText = QString::number(static_cast<int>(m_value));
    if (!m_suffix.isEmpty()) {
        valueText += "\n" + m_suffix;
    }

    QRectF valueRect(centerX - radius, centerY - 20, radius * 2, 25);
    painter.drawText(valueRect, Qt::AlignCenter, valueText);

    if (!m_suffix.isEmpty()) {
        QFont suffixFont("Arial", 10);
        painter.setFont(suffixFont);
        QRectF suffixRect(centerX - radius, centerY + 5, radius * 2, 15);
        painter.drawText(suffixRect, Qt::AlignCenter, m_suffix);
    }

    painter.setFont(QFont("Arial", 9, QFont::Bold));
    painter.setPen(QColor(255, 20, 147));
    QRectF labelRect(centerX - radius, height() - 22, radius * 2, 20);
    painter.drawText(labelRect, Qt::AlignCenter, m_label);
}

// ==================== VisualKeyboard ====================
VisualKeyboard::VisualKeyboard(QWidget *parent)
    : QWidget(parent)
    , m_keyWidth(40)
    , m_keyHeight(40)
{
    setMinimumHeight(180);
    setMaximumHeight(220);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void VisualKeyboard::setLayout(const QVector<QString> &rows)
{
    m_rows = rows;
    update();
}

void VisualKeyboard::highlightKey(const QString &key, bool correct)
{
    m_highlights[key] = correct ? QColor(144, 238, 144) : QColor(255, 100, 100);
    update();
}

void VisualKeyboard::resetHighlights()
{
    m_highlights.clear();
    update();
}

void VisualKeyboard::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), QColor(255, 250, 255));

    if (m_rows.isEmpty()) {
        painter.setPen(QColor(200, 200, 200));
        painter.setFont(QFont("Arial", 12));
        painter.drawText(rect(), Qt::AlignCenter, "Выберите язык для отображения клавиатуры");
        return;
    }

    int startY = 10;
    int spacing = 5;

    for (int row = 0; row < m_rows.size(); ++row) {
        const QString &keys = m_rows[row];
        int rowWidth = keys.size() * (m_keyWidth + spacing);
        int startX = (width() - rowWidth) / 2;

        for (int i = 0; i < keys.size(); ++i) {
            QString key = QString(keys[i]);
            int x = startX + i * (m_keyWidth + spacing);
            int y = startY + row * (m_keyHeight + spacing);

            QColor keyColor;
            if (m_highlights.contains(key)) {
                keyColor = m_highlights[key];
            } else {
                keyColor = QColor::fromHsl(340 + (i % 4) * 5, 80, 85 + row * 3);
            }

            QPainterPath path;
            path.addRoundedRect(x, y, m_keyWidth, m_keyHeight, 5, 5);

            QLinearGradient grad(x, y, x, y + m_keyHeight);
            grad.setColorAt(0, keyColor.lighter(115));
            grad.setColorAt(1, keyColor);

            painter.fillPath(path, grad);
            painter.setPen(QPen(QColor(139, 69, 19), 2));
            painter.drawPath(path);

            painter.setPen(QColor(0, 0, 0));
            QFont keyFont("Arial", 12, QFont::Bold);
            painter.setFont(keyFont);

            QRectF keyRect(x, y, m_keyWidth, m_keyHeight);
            painter.drawText(keyRect, Qt::AlignCenter, key);
        }
    }
}

// ==================== Task1 ====================
Task1::Task1(QWidget *parent)
    : QWidget(parent)
    , timer(nullptr)
    , correctChars(0)
    , totalChars(0)
    , isTraining(false)
    , currentLanguage("Русский")
    , isFileLoaded(false)  // ← ИСПРАВЛЕНИЕ: инициализация переменной
{
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Task1::updateTimer);

    initKeyboardLayouts();
    setupLanguageTexts();
    setupUI();

    targetText = generateRandomText(currentLanguage);
    textDisplay->setPlainText(targetText);
}

Task1::~Task1()
{
}

void Task1::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    QLabel *titleLabel = new QLabel("Клавиатурный тренажёр");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { "
                              "font-size: 24px; "
                              "font-weight: bold; "
                              "color: #FF69B4; "
                              "padding: 10px; "
                              "background-color: #FFF0F5; "
                              "border-radius: 10px; "
                              "border: 2px solid #FFB6C1; }");
    titleLabel->setWordWrap(true);
    mainLayout->addWidget(titleLabel);

    QGroupBox *controlGroup = new QGroupBox("Настройки");
    controlGroup->setStyleSheet("QGroupBox { "
                                "font-weight: bold; "
                                "color: #FF1493; "
                                "border: 2px solid #FFB6C1; "
                                "border-radius: 8px; "
                                "margin-top: 8px; }");

    QHBoxLayout *controlLayout = new QHBoxLayout();

    QLabel *langLabel = new QLabel("Язык:");
    langLabel->setStyleSheet("font-weight: bold; color: #C71585;");

    langCombo = new QComboBox();
    langCombo->addItems({"Немецкий", "Французский", "Арабский",
                         "Китайский", "Белорусский", "Иврит", "Русский", "Английский"});
    langCombo->setStyleSheet("QComboBox { "
                             "padding: 6px; "
                             "border: 2px solid #FF69B4; "
                             "border-radius: 5px; "
                             "background-color: white; "
                             "font-weight: bold; "
                             "color: #8B4513; "
                             "min-width: 150px; }");

    startButton = new QPushButton("Старт");
    startButton->setMinimumWidth(100);
    startButton->setStyleSheet("QPushButton { "
                               "background-color: #FF69B4; "
                               "color: white; "
                               "font-weight: bold; "
                               "font-size: 13px; "
                               "padding: 8px; "
                               "border: none; "
                               "border-radius: 5px; }"
                               "QPushButton:hover { background-color: #FF1493; }"
                               "QPushButton:pressed { background-color: #C71585; }");

    openFileButton = new QPushButton("Открыть файл");
    openFileButton->setMinimumWidth(120);
    openFileButton->setStyleSheet("QPushButton { "
                                  "background-color: #FFB6C1; "
                                  "color: white; "
                                  "font-weight: bold; "
                                  "padding: 8px; "
                                  "border: none; "
                                  "border-radius: 5px; }"
                                  "QPushButton:hover { background-color: #FF69B4; }");

    controlLayout->addWidget(langLabel);
    controlLayout->addWidget(langCombo);
    controlLayout->addWidget(startButton);
    controlLayout->addWidget(openFileButton);
    controlGroup->setLayout(controlLayout);

    QGroupBox *statsGroup = new QGroupBox("Статистика");
    statsGroup->setStyleSheet("QGroupBox { "
                              "font-weight: bold; "
                              "color: #FF1493; "
                              "border: 2px solid #FFB6C1; "
                              "border-radius: 8px; }");

    QHBoxLayout *statsLayout = new QHBoxLayout();
    statsLayout->setSpacing(15);
    statsLayout->setContentsMargins(20, 20, 20, 20);

    timeGauge = new CircularGauge();
    timeGauge->setLabel("Время");
    timeGauge->setSuffix("сек");
    timeGauge->setMaximum(300);
    timeGauge->setColor(QColor(255, 105, 180));

    wpmGauge = new CircularGauge();
    wpmGauge->setLabel("Слов/мин");
    wpmGauge->setMaximum(100);
    wpmGauge->setColor(QColor(255, 20, 147));

    accuracyGauge = new CircularGauge();
    accuracyGauge->setLabel("Точность");
    accuracyGauge->setSuffix("%");
    accuracyGauge->setMaximum(100);
    accuracyGauge->setColor(QColor(255, 165, 2));

    statsLayout->addWidget(timeGauge);
    statsLayout->addWidget(wpmGauge);
    statsLayout->addWidget(accuracyGauge);
    statsGroup->setLayout(statsLayout);

    QGroupBox *textGroup = new QGroupBox("Текст для печати");
    textGroup->setStyleSheet("QGroupBox { "
                             "font-weight: bold; "
                             "color: #FF1493; "
                             "border: 2px solid #FFB6C1; "
                             "border-radius: 8px; }");

    QVBoxLayout *textLayout = new QVBoxLayout();

    textDisplay = new QTextEdit();
    textDisplay->setReadOnly(true);
    textDisplay->setMinimumHeight(100);
    textDisplay->setMaximumHeight(150);
    textDisplay->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    textDisplay->setStyleSheet("QTextEdit { "
                               "background-color: white; "
                               "border: 2px solid #FFB6C1; "
                               "border-radius: 5px; "
                               "font-size: 16px; "
                               "padding: 10px; "
                               "color: #8B4513; }");

    textLayout->addWidget(textDisplay);
    textGroup->setLayout(textLayout);

    inputField = new QTextEdit();
    inputField->setPlaceholderText("Начните печатать здесь...");
    inputField->setMinimumHeight(80);
    inputField->setMaximumHeight(120);
    inputField->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    inputField->setStyleSheet("QTextEdit { "
                              "background-color: white; "
                              "border: 3px solid #FF69B4; "
                              "border-radius: 8px; "
                              "font-size: 18px; "
                              "padding: 10px; "
                              "color: #C71585; }");

    QGroupBox *keyboardGroup = new QGroupBox("Клавиатура");
    keyboardGroup->setStyleSheet("QGroupBox { "
                                 "font-weight: bold; "
                                 "color: #FF1493; "
                                 "border: 2px solid #FFB6C1; "
                                 "border-radius: 8px; }");

    QVBoxLayout *keyboardLayout = new QVBoxLayout();

    visualKeyboard = new VisualKeyboard();
    visualKeyboard->setMinimumHeight(180);

    keyboardLayout->addWidget(visualKeyboard);
    keyboardGroup->setLayout(keyboardLayout);

    mainLayout->addWidget(controlGroup);
    mainLayout->addWidget(statsGroup);
    mainLayout->addWidget(textGroup);
    mainLayout->addWidget(inputField);
    mainLayout->addWidget(keyboardGroup);

    setLayout(mainLayout);
    setMinimumSize(1100, 750);

    connect(langCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &Task1::onLanguageChanged);
    connect(startButton, &QPushButton::clicked,
            this, &Task1::onStartButtonClicked);
    connect(openFileButton, &QPushButton::clicked,
            this, &Task1::onOpenFileButtonClicked);
    connect(inputField, &QTextEdit::textChanged,
            this, &Task1::onTextChanged);
}

void Task1::initKeyboardLayouts()
{
    keyboardLayouts["Немецкий"] = {"qwertzuiop", "asdfghjkl", "yxcvbnm"};
    keyboardLayouts["Французский"] = {"azertyuiop", "qsdfghjklm", "wxcvbn"};
    keyboardLayouts["Арабский"] = {"ضصثقفغعهخحجدذ", "شسيبلاتنمكط", "ئءؤرلاىةوزظ"};
    keyboardLayouts["Китайский"] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
    keyboardLayouts["Белорусский"] = {"йцукенгшўзх", "фывапролдж", "ячсмитьбю"};
    keyboardLayouts["Иврит"] = {"/'קראטוןםפ", "שדגכעיחלךף", "זסבהנמצתץ"};
    keyboardLayouts["Русский"] = {"йцукенгшщзхъ", "фывапролджэ", "ячсмитьбю"};
    keyboardLayouts["Английский"] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
}

void Task1::setupLanguageTexts()
{
    languageTexts["Немецкий"] = "Der schnelle braune Fuchs springt über den faulen Hund";
    languageTexts["Французский"] = "Le rapide renard brun saute par-dessus le chien paresseux";
    languageTexts["Арабский"] = "الثعلب البني السريع يقفز فوق الكلب الكسول";
    languageTexts["Китайский"] = "敏捷的棕色狐狸跳过了懒狗";
    languageTexts["Белорусский"] = "Хуткая карычневая ліса пераскочыла праз лянівага сабаку";
    languageTexts["Иврит"] = "השועל החום הזריז קופץ מעל הכלב העצלן";
    languageTexts["Русский"] = "Пара мохито, Пара мохито, Глубокий выдох...Сердце закрыто На вход и выход.Пина-колада,Латте - на сдачу.Плакать не надоИ я не плачу..";
    languageTexts["Английский"] = "The quick brown fox jumps over the lazy dog";
}

QString Task1::generateRandomText(const QString &language)
{
    if (languageTexts.contains(language)) {
        return languageTexts[language];
    }
    return "Practice makes perfect";
}

void Task1::onLanguageChanged(int index)
{
    currentLanguage = langCombo->currentText();
    if (!isTraining) {
        targetText = generateRandomText(currentLanguage);
        textDisplay->setPlainText(targetText);
        isFileLoaded = false;  // ← Сбрасываем флаг при смене языка

        if (keyboardLayouts.contains(currentLanguage)) {
            visualKeyboard->setLayout(keyboardLayouts[currentLanguage]);
        }
    }
}

void Task1::onStartButtonClicked()
{
    if (!isTraining) {
        isTraining = true;
        correctChars = 0;
        totalChars = 0;

        elapsedTimer.start();
        timer->start(100);

        inputField->clear();
        inputField->setFocus();

        // ← ИСПРАВЛЕНИЕ: не генерируем новый текст если файл загружен!
        if (!isFileLoaded) {
            targetText = generateRandomText(currentLanguage);
            textDisplay->setPlainText(targetText);
        }
        // Если файл загружен - оставляем targetText как есть!

        startButton->setText("Стоп");

        visualKeyboard->resetHighlights();

        if (keyboardLayouts.contains(currentLanguage) && !isFileLoaded) {
            visualKeyboard->setLayout(keyboardLayouts[currentLanguage]);
        }
    } else {
        isTraining = false;
        timer->stop();
        calculateWPM();
        startButton->setText("Старт");
    }
}

void Task1::onOpenFileButtonClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Открыть файл с текстом"), "",
                                                    tr("Text Files (*.txt);;All Files (*)"));

    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            targetText = in.readAll();
            textDisplay->setPlainText(targetText);
            file.close();

            isFileLoaded = true;  // ← Помечаем что файл загружен!
        }
    }
}

void Task1::onTextChanged()
{
    if (!isTraining) return;

    QString inputText = inputField->toPlainText();
    highlightText();
    updateKeyboardHighlight();

    totalChars = inputText.length();
    correctChars = 0;

    for (int i = 0; i < inputText.length() && i < targetText.length(); i++) {
        if (inputText[i] == targetText[i]) {
            correctChars++;
        }
    }

    double accuracy = totalChars > 0 ? (correctChars * 100.0 / totalChars) : 0;
    accuracyGauge->setValue(accuracy);

    if (inputText.length() >= targetText.length()) {
        timer->stop();
        isTraining = false;
        calculateWPM();
        startButton->setText("Старт");
    }
}

void Task1::updateKeyboardHighlight()
{
    QString inputText = inputField->toPlainText();
    if (inputText.isEmpty()) {
        visualKeyboard->resetHighlights();
        return;
    }

    QChar lastChar = inputText.back();
    bool correct = false;

    if (inputText.length() <= targetText.length()) {
        correct = (lastChar == targetText[inputText.length() - 1]);
    }

    visualKeyboard->highlightKey(QString(lastChar), correct);
}

void Task1::highlightText()
{
    QString inputText = inputField->toPlainText();
    QString displayText = targetText;

    QString html;
    for (int i = 0; i < displayText.length(); i++) {
        if (i < inputText.length()) {
            if (inputText[i] == displayText[i]) {
                html += QString("<span style='color: #228B22; "
                                "background-color: #90EE90; "
                                "font-weight: bold;'>%1</span>").arg(displayText[i]);
            } else {
                html += QString("<span style='color: #DC143C; "
                                "background-color: #FFB6C1; "
                                "font-weight: bold;'>%1</span>").arg(displayText[i]);
            }
        } else {
            html += displayText[i];
        }
    }

    textDisplay->setHtml(html);
}

void Task1::updateTimer()
{
    qint64 elapsed = elapsedTimer.elapsed() / 1000;
    timeGauge->setValue(elapsed);

    qint64 elapsedMinutes = elapsedTimer.elapsed() / 60000.0;
    if (elapsedMinutes > 0) {
        QString inputText = inputField->toPlainText();
        QStringList parts = inputText.split(' ', Qt::SkipEmptyParts);
        int words = parts.length();
        int wpm = static_cast<int>(words / elapsedMinutes);
        wpmGauge->setValue(wpm);
    }
}

void Task1::calculateWPM()
{
    qint64 elapsedMinutes = elapsedTimer.elapsed() / 60000.0;
    if (elapsedMinutes > 0) {
        QString inputText = inputField->toPlainText();
        QStringList parts = inputText.split(' ', Qt::SkipEmptyParts);
        int words = parts.length();

        int wpm = static_cast<int>(words / elapsedMinutes);
        wpmGauge->setValue(wpm);
    }
}
