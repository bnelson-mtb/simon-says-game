#include "model.h"
#include <QTimer>
#include <iostream>


SimonModel::SimonModel() {

}





void SimonModel::playSequence() {

    std::cout << "ruh" << std::endl;
    moveList.push_back(0);
    moveList.push_back(1);
    moveList.push_back(0);
    moveList.push_back(1);
    moveList.push_back(1);
    moveList.push_back(1);
    moveList.push_back(0);
    moveList.push_back(1);

    if (currentStep < (int)moveList.size()) {
        if (moveList[currentStep] == 0) {
            emit toggleRed();
            QTimer::singleShot(500, this, [this](){emit toggleRed();});
        }
        if (moveList[currentStep] == 1) {
            emit toggleBlue();
            QTimer::singleShot(500, this, [this](){emit toggleBlue();});
        }

        currentStep++;

        QTimer::singleShot(800, this, &SimonModel::playSequence);

    } else {
        isDisplaying = false;
        emit toggleButtons();
    }
};


