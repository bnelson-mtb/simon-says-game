#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model.h"
#include <QMediaPlayer>
#include <QAudioOutput>

/*
 * By Parker Hollingsed, and Brady Nelson
 * 03-12-2026
 *
 * MainWindow inherits QMainWindow and handles all UI Elements
 */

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



    //Signals emitted from MainWindow for the Model to recieve
    void redPressed();
    void bluePressed();
    void startPressed();


private slots:

    //Slot for the UI Red Button
    void on_redButton_clicked();

    //Slot for the UI Blue Button
    void on_blueButton_clicked();

    //Slot for the UI Start Button
    void on_startButton_clicked();

    //Slot for the Model to update progress bar
    void updateProgressBar(int prog);


    //Slot for the Model to toggle red button color
    void handleRedToggle();

    //Slot for Model to toggle blue button color
    void handleBlueToggle();

    //Slot to toggle the Enabled state of red and blue buttons
    void handleToggleButtons();

    //Slot for model that runs when model emits gameOver
    void handleGameOver();




private:
    Ui::MainWindow *ui;

    QMediaPlayer *videoPlayer;
    QAudioOutput *audioOutput;

    bool redIsLit = false;
    bool blueIsLit = false;
};
#endif // MAINWINDOW_H
