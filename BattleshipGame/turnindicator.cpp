#include "turnindicator.h"
#include <QVBoxLayout>

TurnIndicator::TurnIndicator(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_label = new QLabel("ВАШ ХОД", this);
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setStyleSheet(
        "QLabel { "
        "    color: #4CAF50; "
        "    font-size: 36px; "
        "    font-weight: bold; "
        "    padding: 20px; "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 rgba(0, 100, 0, 200), stop:1 rgba(0, 50, 0, 200)); "
        "    border-radius: 20px; "
        "    border: 3px solid #4CAF50; "
        "}"
        );

    layout->addWidget(m_label);
}

void TurnIndicator::setPlayerTurn(bool isPlayerTurn)
{
    if (isPlayerTurn) {
        m_label->setText("⚔️ ВАШ ХОД");
        m_label->setStyleSheet(
            "QLabel { color: #4CAF50; font-size: 36px; font-weight: bold; "
            "padding: 20px; background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
            "stop:0 rgba(0, 100, 0, 200), stop:1 rgba(0, 50, 0, 200)); "
            "border-radius: 20px; border: 3px solid #4CAF50; }"
            );
    } else {
        m_label->setText("🎯 ХОД ПРОТИВНИКА");
        m_label->setStyleSheet(
            "QLabel { color: #F44336; font-size: 36px; font-weight: bold; "
            "padding: 20px; background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
            "stop:0 rgba(100, 0, 0, 200), stop:1 rgba(50, 0, 0, 200)); "
            "border-radius: 20px; border: 3px solid #F44336; }"
            );
    }
}
