#include "model.h"
#include <QTimer>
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

    //If the computer is still reciting the moveList
    if (currentStep < (int)moveList.size()) {
        //If movelist is 0, then red button must be lit, else blue button
        if (moveList[currentStep] == 0) {
            emit toggleRed();
            QTimer::singleShot(500, this, [this](){emit toggleRed();});
        } else {
            emit toggleBlue();
            QTimer::singleShot(500, this, [this](){emit toggleBlue();});
        }

        currentStep++;

        //Calculate progress
        int progress = (int)(((double)currentStep / moveList.size()) * 100);

        //Update progress bar
        emit updateMogress(progress);

        //As QTimer is async, must wait before calling play sequence again
        //This waits 300ms after a button is dim again before playing next move
        QTimer::singleShot(800, this, &SimonModel::playSequence);

    } else {
        //Give user control
        emit toggleButtons();
        currentStep = 0;
        emit updateMogress(0);

    }
}

//1 is blue
void SimonModel::blueButtonClicked(){

        //Push back what user clicked
        playerList.push_back(1);

        //If the user clicked the wrong button, go to game over logic, else continue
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

            //If users turn is over, give controll back to computer
            if(currentStep >= (int)moveList.size()){
                //End of players turn logic
                emit toggleButtons();

                currentStep = 0;

                //Adds another move to the moveList before the computer goes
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

        //Push back what user clicked
        playerList.push_back(0);

        //If the user clicked the wrong button, go to game over logic, else continue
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

            //If users turn is over, give control back to the computer
            if(currentStep >= (int)moveList.size()){
                //End of players turn logic
                currentStep = 0;
                //Adds another move to the moveList before computer goes
                moveList.push_back(rand()%2);
                playerList.clear();

                emit toggleButtons();
                QTimer::singleShot(800, this, [this](){emit toggleButtons();});
                QTimer::singleShot(800, this, &SimonModel::playSequence);
                QTimer::singleShot(600, this, [this](){emit updateMogress(0);});

            }
        }



}




