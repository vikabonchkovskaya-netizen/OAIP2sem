#include <QApplication>
#include "task5.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    Task5 window;
    window.show();
    return app.exec();
}
