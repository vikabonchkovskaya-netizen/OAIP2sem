#include "mainwindow.h"
#include <QApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // Установка локали для корректного отображения русского текста
    QTranslator translator;
    translator.load(QLocale(), QLatin1String(""), QLatin1String(""),
                    QLatin1String(":/translations"));
    a.installTranslator(&translator);

    MainWindow w;
    w.show();

    return a.exec();
}
