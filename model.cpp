#include "model.h"

SimonModel::SimonModel() {
}



void SimonModel::playSequence() {

    moveList.push_back(0);

    for (size_t i = 0; i < moveList.size(); i++) {
        if (moveList[i] == 0) {
            emit flashRed();
        }
        if (moveList[i] == 1) {
            emit flashBlue();
        }
    };
}
