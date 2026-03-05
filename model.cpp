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

    std::cout << "In Blue Button" << std::endl;

    if (currentStep < (int)moveList.size()-1){

       // std::cout << "Current Step Is: " << curentStep <<;
        playerList.push_back(1);

        if(!(moveList[currentStep] == playerList[currentStep])){
            //You lose pops up.
            std::cout << "You lose fat ass" << std::endl;


        } else {
            currentStep++;
        }

    }else{
        currentStep = 0;
        moveList.push_back(rand()%2);

        playSequence();
    }


}

//0 is red
void SimonModel::redButtonClicked(){
     std::cout << "In red Button" << std::endl;

    if (currentStep < (int)moveList.size()-1){
        playerList.push_back(0);

        if(!(moveList[currentStep] == playerList[currentStep])){
            std::cout << "You lose fat ass" << std::endl;

        } else {
            currentStep++;
        }

    } else{
        currentStep = 0;
        moveList.push_back(rand()%2);

        playSequence();
    }

}




