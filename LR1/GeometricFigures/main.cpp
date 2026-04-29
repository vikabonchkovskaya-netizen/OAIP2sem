#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.setWindowTitle("Геометрические фигуры");
    window.resize(1200, 700);
    window.show();
    return app.exec();
}
