#include "model.h"
#include <QTimer>
#include <iostream>
#include <ctime>
#include <cstdlib>

SimonModel::SimonModel() {
    //Sets the seed of random to the time
    srand(time(nullptr));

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

        int progress = (int)(((double)currentStep / moveList.size()) * 100);

        emit updateMogress(progress);


        QTimer::singleShot(800, this, &SimonModel::playSequence);

    } else {
        isDisplaying = false;
        emit toggleButtons();
        currentStep = 0;

        emit updateMogress(0);

    }
}

//1 is blue
void SimonModel::blueButtonClicked(){


        playerList.push_back(1);




        if(!(moveList[currentStep] == playerList[currentStep])){

            //Game over logic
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
            //Correct button clicked logic
            currentStep++;

            int playerMoves = moveList.size();
            int progress = (int)(((double)currentStep / playerMoves) * 100);

            emit updateMogress(progress);

            if(currentStep >= (int)moveList.size()){
                //End of players turn logic
                emit toggleButtons();

                currentStep = 0;
                moveList.push_back(rand()%2);
                playerList.clear();
                QTimer::singleShot(800, this, [this](){emit toggleButtons();});
                QTimer::singleShot(800, this, &SimonModel::playSequence);

                QTimer::singleShot(600, this, [this](){emit updateMogress(0);});
            }


        }



}

//0 is red
void SimonModel::redButtonClicked(){



        playerList.push_back(0);




        if(!(moveList[currentStep] == playerList[currentStep])){
            //Game over logic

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
            //Correct button clicked logic
            currentStep++;

            int playerMoves = moveList.size();
            int progress = (int)(((double)currentStep / playerMoves) * 100);

            emit updateMogress(progress);

            if(currentStep >= (int)moveList.size()){
                //End of players turn logic
                currentStep = 0;
                moveList.push_back(rand()%2);
                playerList.clear();

                emit toggleButtons();
                QTimer::singleShot(800, this, [this](){emit toggleButtons();});

                QTimer::singleShot(800, this, &SimonModel::playSequence);
                QTimer::singleShot(600, this, [this](){emit updateMogress(0);});

            }
        }



}




