#ifndef TASK3_H
#define TASK3_H

#include <QWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QScrollArea>
#include <QSpinBox>
#include <vector>
#include <cstdint>
#include <string>

class BitSet {
private:
    std::vector<uint64_t> data;
    size_t numBits;

public:
    BitSet(size_t size = 64);
    BitSet(const BitSet& other);
    BitSet& operator=(const BitSet& other);
    ~BitSet();

    // Операторы доступа
    bool& operator[](size_t index);
    bool operator[](size_t index) const;

    // Основные методы
    bool all() const;
    bool any() const;
    size_t count() const;
    void flip();
    void flip(size_t pos);
    bool none() const;
    void reset();
    void reset(size_t pos);
    void set();
    void set(size_t pos);
    size_t size() const;
    bool test(size_t pos) const;
    std::string to_string() const;
    unsigned long long to_ullong() const;
    unsigned long to_ulong() const;

    // Побитовые операции
    BitSet& operator&=(const BitSet& other);
    BitSet& operator|=(const BitSet& other);
    BitSet operator~() const;

    BitSet operator&(const BitSet& other) const;
    BitSet operator|(const BitSet& other) const;
    BitSet operator^(const BitSet& other) const;

private:
    size_t getBlockIndex(size_t pos) const { return pos / 64; }
    size_t getBitIndex(size_t pos) const { return pos % 64; }
    uint64_t getMask(size_t pos) const { return 1ULL << getBitIndex(pos); }
};

class Task3 : public QWidget
{
    Q_OBJECT

public:
    explicit Task3(QWidget *parent = nullptr);
    ~Task3();

private slots:
    void onTestAll();
    void onTestAny();
    void onTestCount();
    void onTestFlip();
    void onTestFlipPos();
    void onTestNone();
    void onTestReset();
    void onTestResetPos();
    void onTestSet();
    void onTestSetPos();
    void onTestSize();
    void onTestTest();
    void onTestToString();
    void onTestToUllong();
    void onTestToUlong();
    void onTestOperators();
    void onBitChanged();
    void onClearBits();
    void onSetAllBits();

private:
    void setupUI();
    void updateBitSetDisplay();
    void appendResult(const QString &text);
    void clearResult();

    QTextEdit *outputText;
    BitSet bitSet;
    std::vector<QCheckBox*> bitCheckboxes;
    QLabel *bitInfoLabel;
};

#endif // TASK3_H
