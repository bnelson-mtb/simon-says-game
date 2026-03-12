#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"
#include <QMessageBox>
#include <iostream>
#include <QTimer>
#include <QVideoWidget>

MainWindow::MainWindow(QWidget *parent, SimonModel *model)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //Sets pressed and depressed color of buttons
    ui->redButton->setStyleSheet( QString("QPushButton {background-color: rgb(80,0,0);} QPushButton:pressed {background-color: rgb(255,0,0);}"));
    ui->blueButton->setStyleSheet( QString("QPushButton {background-color: rgb(0,0,80);} QPushButton:pressed {background-color: rgb(0,0,255);}"));

    //Disables buttons
    ui->redButton->setEnabled(false);
    ui->blueButton->setEnabled(false);

    //Loads
    videoPlayer = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);


    videoPlayer->setVideoOutput(ui->videoWidget);
    videoPlayer->setAudioOutput(audioOutput);

    videoPlayer->setSource(QUrl("qrc:/YouLoseVideo.mp4"));
    ui->videoWidget->hide();


    /*
     * First: Pointer to the signaling object
     * Second: Reference to the signal we are connecting
     * Third: Pointer to the receiving object
     * Fourth: Reference to the slot we are connecting
     */

    //From model to view
    connect(model, &SimonModel::toggleRed, this, &MainWindow::handleRedToggle);
    connect(model, &SimonModel::toggleBlue, this, &MainWindow::handleBlueToggle);
    connect(model, &SimonModel::toggleButtons, this, &MainWindow::handleToggleButtons);
    connect(model, &SimonModel::gameOver, this, &MainWindow::handleGameOver);
    connect(model, &SimonModel::updateMogress, this, &MainWindow::updateProgressBar);




    //Signals from view to model
    connect(this, &MainWindow::startPressed, model, &SimonModel::playSequence);
    connect(this, &MainWindow::redPressed, model, &SimonModel::redButtonClicked);
    connect(this, &MainWindow::bluePressed, model, &SimonModel::blueButtonClicked);




}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_redButton_clicked()
{
    emit redPressed();
}


void MainWindow::on_blueButton_clicked()
{
    emit bluePressed();
}


void MainWindow::on_startButton_clicked()
{
    ui->startButton->setEnabled(false);
    handleToggleButtons();
    emit startPressed();
}

// Slots for model ------------------------

void MainWindow::handleRedToggle()
{
    if (redIsLit) {
        ui->redButton->setStyleSheet( QString("QPushButton {background-color: rgb(80,0,0);} QPushButton:pressed {background-color: rgb(255,0,0);}"));
        redIsLit = false;
    } else {
        ui->redButton->setStyleSheet( QString("QPushButton {background-color: rgb(255,0,0);} QPushButton:pressed {background-color: rgb(255,0,0);}"));
        redIsLit = true;
    }
}


void MainWindow::handleBlueToggle()
{
    if (blueIsLit) {
        ui->blueButton->setStyleSheet( QString("QPushButton {background-color: rgb(0,0,80);} QPushButton:pressed {background-color: rgb(0,0,255);}"));
        blueIsLit = false;
    } else {
        ui->blueButton->setStyleSheet( QString("QPushButton {background-color: rgb(0,0,255);} QPushButton:pressed {background-color: rgb(0,0,255);}"));
        blueIsLit = true;
    }
}


void MainWindow::handleToggleButtons()
{
    if (ui->redButton->isEnabled()) {
        ui->redButton->setEnabled(false);
        ui->blueButton->setEnabled(false);
    } else {
        ui->redButton->setEnabled(true);
        ui->blueButton->setEnabled(true);
    }
}

void MainWindow::handleGameOver(){

    ui->videoWidget->show();

    videoPlayer->play();

    //Single shot waits, then uses a lambada to hide the video once it is done, and display game over message
    QTimer::singleShot(8000, this, [this](){ui->videoWidget->hide();
    QMessageBox::information(this, "Game Over", "Game Over");
    ui->startButton->setEnabled(true);
    handleToggleButtons();
    });




    //QMessageBox::information(this, "Game Over", "You suck.");
}


void MainWindow::updateProgressBar(int prog)
{
    ui->progressBar->setValue(prog);
}


