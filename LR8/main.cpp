#include <QApplication>
#include "mainwindow.h"
#include <iostream>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Устанавливаем шрифт по умолчанию
    QFont defaultFont("Segoe UI", 10);
    app.setFont(defaultFont);

    MainWindow window;
    window.show();

    return app.exec();
}
