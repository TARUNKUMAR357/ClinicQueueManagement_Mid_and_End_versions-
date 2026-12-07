#include "MainWindow.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Clinic Queue and Token Management System");
    MainWindow window;
    window.show();
    return app.exec();
}
