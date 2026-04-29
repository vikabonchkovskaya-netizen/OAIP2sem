#include "gameoverdialog.h"
#include <QVBoxLayout>

GameOverDialog::GameOverDialog(bool playerWon, QWidget *parent)
    : QDialog(parent)
    , m_playerWon(playerWon)
{
    setWindowTitle(m_playerWon ? "🎉 ПОБЕДА!" : "😔 ПОРАЖЕНИЕ");
    setMinimumSize(500, 350);
    setModal(true);

    setupUI();
}

void GameOverDialog::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(30);

    m_messageLabel = new QLabel(
        m_playerWon ? "🎉 ПОЗДРАВЛЯЕМ! ВЫ ПОБЕДИЛИ!" : "😔 ВЫ ПРОИГРАЛИ",
        this
        );
    m_messageLabel->setAlignment(Qt::AlignCenter);
    m_messageLabel->setStyleSheet(
        m_playerWon ?
            "QLabel { color: #4CAF50; font-size: 42px; font-weight: bold; }" :
            "QLabel { color: #F44336; font-size: 42px; font-weight: bold; }"
        );
    layout->addWidget(m_messageLabel);

    layout->addStretch(1);

    m_playAgainButton = new QPushButton("🔄 ИГРАТЬ СНОВА", this);
    m_playAgainButton->setMinimumSize(250, 60);
    m_playAgainButton->setCursor(Qt::PointingHandCursor);
    m_playAgainButton->setStyleSheet(
        "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "stop:0 #4CAF50, stop:1 #45a049); color: white; border: none; "
        "border-radius: 30px; font-size: 24px; font-weight: bold; padding: 15px; } "
        "QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "stop:0 #66BB6A, stop:1 #5cb85c); }"
        );
    connect(m_playAgainButton, &QPushButton::clicked, this, &GameOverDialog::onPlayAgain);
    layout->addWidget(m_playAgainButton, 0, Qt::AlignCenter);

    m_mainMenuButton = new QPushButton("📋 В МЕНЮ", this);
    m_mainMenuButton->setMinimumSize(250, 60);
    m_mainMenuButton->setCursor(Qt::PointingHandCursor);
    m_mainMenuButton->setStyleSheet(
        "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "stop:0 #607D8B, stop:1 #546E7A); color: white; border: none; "
        "border-radius: 30px; font-size: 24px; font-weight: bold; padding: 15px; } "
        "QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "stop:0 #78909C, stop:1 #607D8B); }"
        );
    connect(m_mainMenuButton, &QPushButton::clicked, this, &GameOverDialog::onMainMenu);
    layout->addWidget(m_mainMenuButton, 0, Qt::AlignCenter);

    layout->addStretch(1);

    setStyleSheet("QDialog { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
                  "stop:0 #1a2a6c, stop:1 #16213e); }");
}

void GameOverDialog::onPlayAgain()
{
    accept();
}

void GameOverDialog::onMainMenu()
{
    reject();
}
