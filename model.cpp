#include "model.h"
#include <QTimer>
#include <iostream>


SimonModel::SimonModel() {
}



// void SimonModel::playSequence() {

//     std::cout << "ruh" << std::endl;

//     moveList.push_back(0);
//     moveList.push_back(1);
//     moveList.push_back(0);
//     moveList.push_back(1);
//     moveList.push_back(1);
//     moveList.push_back(1);
//     moveList.push_back(0);
//     moveList.push_back(1);

//     emit toggleButtons();

//     for (size_t i = 0; i < moveList.size(); i++) {
//         if (moveList[i] == 0) {
//             emit toggleRed();
//             QTimer::singleShot(500, this, [this](){emit toggleRed();});

//         }
//         if (moveList[i] == 1) {
//             emit toggleBlue();
//             QTimer::singleShot(500, this, [this](){emit toggleBlue();});
//         }
//     };

//     emit toggleButtons();
// }


