#include <QApplication>

#include "mainwindow.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    EatSnake::MainWindow window;
    window.show();
    return application.exec();
}
