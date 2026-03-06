#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr, SimonModel* model = nullptr);
    ~MainWindow();

signals:

    void redPressed();
    void bluePressed();
    void startPressed();


private slots:

    //Slots for UI buttons
    void on_redButton_clicked();

    void on_blueButton_clicked();

    void on_startButton_clicked();

    void updateProgressBar(int prog);


    //Slots for model
    void handleRedToggle();

    void handleBlueToggle();

    void handleToggleButtons();

    void handleGameOver();




private:
    Ui::MainWindow *ui;

    bool redIsLit = false;
    bool blueIsLit = false;
};
#endif // MAINWINDOW_H
