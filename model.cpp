#include "model.h"
#include <QTimer>
#include <iostream>


SimonModel::SimonModel() {


    int a = rand()%2;
    moveList.push_back(a);
     a = rand()%2;
    moveList.push_back(a);

}





void SimonModel::playSequence() {

    if(currentStep == 0){
        emit toggleButtons();
    }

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
        currentStep = 0;
    }
}

//1 is blue
void SimonModel::blueButtonClicked(){

    //std::cout << "In Blue Button" << std::endl;




       // std::cout << "Current Step Is: " << curentStep <<;
        playerList.push_back(1);

       std::cout << "moveList: " << moveList[currentStep] << " playerList: " <<playerList[currentStep] << std::endl;

        std::cout << "playerList blue" << std::endl;
        for (auto e : playerList){

            std::cout << e << ", ";

        }
        std::cout<< std::endl;


        if(!(moveList[currentStep] == playerList[currentStep])){

            moveList.clear();
            playerList.clear();


            int a = rand()%2;
            moveList.push_back(a);
            a = rand()%2;
            moveList.push_back(a);


            currentStep = 0;
            emit updateMogress(0);
            emit gameOver();

        } else {
            currentStep++;

            int playerMoves = moveList.size();
            int progress = (int)(((double)currentStep / playerMoves) * 100);

            emit updateMogress(progress);

            if(currentStep >= (int)moveList.size()){
                currentStep = 0;
                moveList.push_back(rand()%2);
                playerList.clear();
                QTimer::singleShot(800, this, &SimonModel::playSequence);
                QTimer::singleShot(800, this, [this](){emit updateMogress(0);});
            }


        }



}

//0 is red
void SimonModel::redButtonClicked(){
     //std::cout << "In red Button" << std::endl;


        playerList.push_back(0);

        std::cout << "moveList: " << moveList[currentStep] << " playerList: " <<playerList[currentStep] << std::endl;

        std::cout << "playerList red" << std::endl;
        for (auto e : playerList){

            std::cout << e << ", ";

        }
        std::cout<< std::endl;


        if(!(moveList[currentStep] == playerList[currentStep])){

            moveList.clear();
            playerList.clear();


            int a = rand()%2;
            moveList.push_back(a);
            a = rand()%2;
            moveList.push_back(a);


            currentStep = 0;
            emit updateMogress(0);
            emit gameOver();


        } else {
            currentStep++;

            int playerMoves = moveList.size();
            int progress = (int)(((double)currentStep / playerMoves) * 100);

            emit updateMogress(progress);

            if(currentStep >= (int)moveList.size()){
                currentStep = 0;
                moveList.push_back(rand()%2);
                playerList.clear();

                QTimer::singleShot(800, this, &SimonModel::playSequence);
                QTimer::singleShot(800, this, [this](){emit updateMogress(0);});

            }
        }



}




