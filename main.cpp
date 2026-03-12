#include "mainwindow.h"
#include <QApplication>

/*
 * Team: Parker Hollingsed, and Brady Nelson
 * Github usernames: prkholl24, and bnelson-mtb
 * https://github.com/UofU-CS3505/cs3505-assignment6-bnelson-mtb.git
 *
 * Creative Element: We thought a propper game should have a video/animation
 * That plays when you lose, so that is exactly what we did.
 * We added a short, you lose, video that plays when the game ends.
 */


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    SimonModel m;

    MainWindow w(nullptr,&m);
    w.show();
    return a.exec();
}
