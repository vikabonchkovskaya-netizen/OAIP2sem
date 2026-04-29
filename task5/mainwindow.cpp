#include "mainwindow.h"
#include <QDirIterator>
#include <QFileInfo>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Создаем центральный виджет
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Создаем основной layout
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Layout для пути и кнопок
    QHBoxLayout *pathLayout = new QHBoxLayout();

    pathEdit = new QLineEdit(this);
    pathEdit->setPlaceholderText("Выберите папку...");
    pathLayout->addWidget(pathEdit);

    browseButton = new QPushButton("Обзор...", this);
    connect(browseButton, &QPushButton::clicked, this, &MainWindow::onBrowseButtonClicked);
    pathLayout->addWidget(browseButton);

    countButton = new QPushButton("Посчитать", this);
    connect(countButton, &QPushButton::clicked, this, &MainWindow::onCountButtonClicked);
    pathLayout->addWidget(countButton);

    mainLayout->addLayout(pathLayout);

    // Создаем дерево для отображения файлов
    treeWidget = new QTreeWidget(this);
    treeWidget->setHeaderLabels(QStringList() << "Имя" << "Тип" << "Размер");
    treeWidget->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    treeWidget->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    treeWidget->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);

    connect(treeWidget, &QTreeWidget::itemDoubleClicked, this, &MainWindow::onFileDoubleClicked);

    mainLayout->addWidget(treeWidget);

    // Создаем label для информации
    infoLabel = new QLabel("Папка не выбрана", this);
    infoLabel->setStyleSheet("QLabel { font-weight: bold; padding: 5px; }");
    mainLayout->addWidget(infoLabel);

    setWindowTitle("File Explorer - Задание 5");
    resize(800, 600);
}

MainWindow::~MainWindow()
{
    delete centralWidget;
}

void MainWindow::onBrowseButtonClicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку", "",
                                                    QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    if (!dir.isEmpty()) {
        pathEdit->setText(dir);
        treeWidget->clear();

        // Добавляем корневую папку
        QTreeWidgetItem *rootItem = new QTreeWidgetItem(treeWidget);
        rootItem->setText(0, QFileInfo(dir).fileName());
        rootItem->setText(1, "Папка");
        rootItem->setText(2, "");
        rootItem->setExpanded(true);

        // Добавляем файлы и подпапки
        addFilesToTree(dir, rootItem);
    }
}

void MainWindow::onCountButtonClicked()
{
    QString path = pathEdit->text();

    if (path.isEmpty() || !QDir(path).exists()) {
        QMessageBox::warning(this, "Ошибка", "Выберите существующую папку!");
        return;
    }

    int fileCount = 0;
    int folderCount = 0;

    countFilesAndFolders(path, fileCount, folderCount);

    infoLabel->setText(QString("Всего файлов: %1 | Всего папок: %2")
                           .arg(fileCount).arg(folderCount));
}

void MainWindow::countFilesAndFolders(const QString &path, int &fileCount, int &folderCount)
{
    QDir dir(path);

    // Получаем список всех элементов
    QFileInfoList list = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);

    for (const QFileInfo &fileInfo : list) {
        if (fileInfo.isDir()) {
            folderCount++;
            // Рекурсивный вызов для подпапки
            countFilesAndFolders(fileInfo.absoluteFilePath(), fileCount, folderCount);
        } else {
            fileCount++;
        }
    }
}

void MainWindow::addFilesToTree(const QString &path, QTreeWidgetItem *parent)
{
    QDir dir(path);

    // Сначала добавляем подпапки
    QFileInfoList folders = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QFileInfo &folderInfo : folders) {
        QTreeWidgetItem *folderItem = new QTreeWidgetItem(parent);
        folderItem->setText(0, folderInfo.fileName());
        folderItem->setText(1, "Папка");
        folderItem->setText(2, "");


        // Рекурсивно добавляем содержимое подпапки
        addFilesToTree(folderInfo.absoluteFilePath(), folderItem);
    }

    // Затем добавляем файлы
    QFileInfoList files = dir.entryInfoList(QDir::Files, QDir::Name);
    for (const QFileInfo &fileInfo : files) {
        QTreeWidgetItem *fileItem = new QTreeWidgetItem(parent);
        fileItem->setText(0, fileInfo.fileName());
        fileItem->setText(1, "Файл");
        fileItem->setText(2, QString::number(fileInfo.size()) + " байт");
    }
}

void MainWindow::onFileDoubleClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);

    QString path = pathEdit->text();
    if (path.isEmpty()) return;

    // Собираем полный путь к файлу
    QStringList pathParts;
    QTreeWidgetItem *current = item;

    while (current != nullptr) {
        pathParts.prepend(current->text(0));
        current = current->parent();
    }

    // Пропускаем корневую папку (первый элемент)
    if (pathParts.size() > 1) {
        pathParts.removeFirst();
    }

    QString fullPath = path;
    for (const QString &part : pathParts) {
        fullPath += "/" + part;
    }

    // Проверяем, файл ли это
    if (QFileInfo(fullPath).isFile()) {
        // Открываем файл стандартной программой
        QDesktopServices::openUrl(QUrl::fromLocalFile(fullPath));
    }
}

int MainWindow::countSubfolders(const QString &path)
{
    QDir dir(path);
    int count = 0;

    QFileInfoList list = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QFileInfo &fileInfo : list) {
        count++;
        // Рекурсивно считаем подпапки
        count += countSubfolders(fileInfo.absoluteFilePath());
    }

    return count;
}

int MainWindow::countFiles(const QString &path)
{
    QDir dir(path);
    int count = 0;

    // Считаем файлы в текущей папке
    count += dir.entryInfoList(QDir::Files).size();

    // Рекурсивно считаем файлы в подпапках
    QFileInfoList folders = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QFileInfo &folderInfo : folders) {
        count += countFiles(folderInfo.absoluteFilePath());
    }

    return count;
}
