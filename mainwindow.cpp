#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"

MainWindow::MainWindow(QWidget *parent, SimonModel *model)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //Sets pressed and depressed color of buttons
    ui->redButton->setStyleSheet( QString("QPushButton {background-color: rgb(80,0,0);} QPushButton:pressed {background-color: rgb(255,0,0);}"));
    ui->blueButton->setStyleSheet( QString("QPushButton {background-color: rgb(0,0,80);} QPushButton:pressed {background-color: rgb(0,0,255);}"));

    //Disables buttons
    ui->redButton->setEnabled(true);
    ui->blueButton->setEnabled(true);

    /*
     * First: Pointer to the signaling object
     * Second: Reference to the signal we are connecting
     * Third: Pointer to the receiving object
     * Fourth: Reference to the slot we are connecting
     */

    connect(model, &SimonModel::toggleRed, this, &MainWindow::handleRedToggle);
    connect(model, &SimonModel::toggleBlue, this, &MainWindow::handleBlueToggle);
    connect(model, &SimonModel::toggleButtons, this, &MainWindow::handleToggleButtons);


    connect(this, &MainWindow::startPressed, model, &SimonModel::playSequence);



}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_redButton_clicked()
{

}


void MainWindow::on_blueButton_clicked()
{

}


void MainWindow::on_startButton_clicked()
{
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



