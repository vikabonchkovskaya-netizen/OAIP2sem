#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QDesktopServices>
#include <QUrl>
#include <QDir>
#include <QFileInfo>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onBrowseButtonClicked();
    void onFileDoubleClicked(QTreeWidgetItem *item, int column);
    void onCountButtonClicked();

private:
    void countFilesAndFolders(const QString &path, int &fileCount, int &folderCount);
    void addFilesToTree(const QString &path, QTreeWidgetItem *parent);
    int countSubfolders(const QString &path);
    int countFiles(const QString &path);

    QTreeWidget *treeWidget;
    QLabel *infoLabel;
    QPushButton *browseButton;
    QPushButton *countButton;
    QLineEdit *pathEdit;
    QWidget *centralWidget;
};

#endif // MAINWINDOW_H
