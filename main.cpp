#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    model m;

    MainWindow w(nullptr,&m);
    w.show();
    return a.exec();
}
