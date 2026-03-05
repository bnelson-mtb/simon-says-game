#include "model.h"
#include <QTimer>


SimonModel::SimonModel() {
}



void SimonModel::playSequence() {

    moveList.push_back(0);

    for (size_t i = 0; i < moveList.size(); i++) {
        if (moveList[i] == 0) {
            emit toggleRed();
            QTimer::singleShot(500, this, [this](){emit toggleRed();});

        }
        if (moveList[i] == 1) {
            emit toggleBlue();
        }
    };
}



