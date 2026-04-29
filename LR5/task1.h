#ifndef TASK1_H
#define TASK1_H

#include <QWidget>
#include <QTimer>
#include <QElapsedTimer>
#include <QTextEdit>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QFileDialog>
#include <QMap>
#include <QVector>
#include <QStringList>

class CircularGauge : public QWidget
{
    Q_OBJECT
public:
    explicit CircularGauge(QWidget *parent = nullptr);
    void setValue(double value);
    void setMaximum(double max);
    void setLabel(const QString &text);
    void setSuffix(const QString &suffix);
    void setColor(const QColor &color);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double m_value;
    double m_maximum;
    QString m_label;
    QString m_suffix;
    QColor m_color;
};

class VisualKeyboard : public QWidget
{
    Q_OBJECT
public:
    explicit VisualKeyboard(QWidget *parent = nullptr);
    void setLayout(const QVector<QString> &rows);
    void highlightKey(const QString &key, bool correct);
    void resetHighlights();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<QString> m_rows;
    QMap<QString, QColor> m_highlights;
    int m_keyWidth;
    int m_keyHeight;
};

class Task1 : public QWidget
{
    Q_OBJECT

public:
    explicit Task1(QWidget *parent = nullptr);
    ~Task1();

private slots:
    void onLanguageChanged(int index);
    void onStartButtonClicked();
    void onOpenFileButtonClicked();
    void onTextChanged();
    void updateTimer();
    void calculateWPM();

private:
    void setupLanguageTexts();
    void highlightText();
    QString generateRandomText(const QString &language);
    void initKeyboardLayouts();
    void setupUI();
    void updateKeyboardHighlight();

    QTimer *timer;
    QElapsedTimer elapsedTimer;
    int correctChars;
    int totalChars;
    bool isTraining;

    QMap<QString, QString> languageTexts;
    QMap<QString, QVector<QString>> keyboardLayouts;

    QString currentLanguage;
    QString targetText;

    QComboBox *langCombo;
    QTextEdit *textDisplay;
    QTextEdit *inputField;
    QLabel *timerLabel;
    QPushButton *startButton;
    QPushButton *openFileButton;

    CircularGauge *timeGauge;
    CircularGauge *wpmGauge;
    CircularGauge *accuracyGauge;

    VisualKeyboard *visualKeyboard;

    bool isFileLoaded;
};

#endif // TASK1_H
