#ifndef GAMEOVERDIALOG_H
#define GAMEOVERDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>

class GameOverDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GameOverDialog(bool playerWon, QWidget *parent = nullptr);

private slots:
    void onPlayAgain();
    void onMainMenu();

private:
    QLabel *m_messageLabel;
    QPushButton *m_playAgainButton;
    QPushButton *m_mainMenuButton;
    bool m_playerWon;

    void setupUI();
};

#endif // GAMEOVERDIALOG_H
