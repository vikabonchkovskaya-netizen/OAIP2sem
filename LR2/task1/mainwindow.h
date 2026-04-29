#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QSpinBox>
#include <QTextStream>
#include <QInputDialog>
#include <QStringConverter>
#include "date.h"
#include <vector>
#include <fstream>
#include <sstream>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;

    QGroupBox *fileGroupBox;
    QPushButton *btnOpenFile;
    QPushButton *btnAddDate;
    QPushButton *btnSaveFile;
    QLineEdit *editFilePath;

    QGroupBox *tableGroupBox;
    QTableWidget *tableDates;

    QGroupBox *calcGroupBox;
    QPushButton *btnNextDay;
    QPushButton *btnPrevDay;
    QPushButton *btnDuration;
    QPushButton *btnDaysToBirthday;

    QLabel *labelBirthday;
    QLineEdit *editBirthday;

    QLabel *labelResult;

    std::vector<Date>* dates;
    QString currentFilePath;

    void setupUI();
    void connectSignals();
    void updateTable();
    Date parseDateFromString(const QString& str);
    void showError(const QString& message);

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpenFile();
    void onAddDate();
    void onSaveFile();
    void onNextDay();
    void onPreviousDay();
    void onDuration();
    void onDaysToBirthday();
};

#endif // MAINWINDOW_H
