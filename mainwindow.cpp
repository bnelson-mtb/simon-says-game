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
    ui->redButton->setEnabled(false);
    ui->blueButton->setEnabled(false);

    connect(model, &SimonModel::flashRed, this, &MainWindow::handleRedFlash);
    connect(model, &SimonModel::flashBlue, this, &MainWindow::handleBlueFlash);
    connect(model, &SimonModel::playSequence, this, &MainWindow::on_startButton_clicked);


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

void MainWindow::handleRedFlash()
{

}


void MainWindow::handleBlueFlash()
{

}


void MainWindow::on_startButton_clicked()
{
    emit playSequence();
}

