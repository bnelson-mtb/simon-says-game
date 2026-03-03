#ifndef MODEL_H
#define MODEL_H

#include <QObject>


class SimonModel
{

private:

    std::vector<int> moveList;

    void addMove();


signals:

    void flashRed();

    void flashBlue();

    void toggleButtons();

    void gameOver();

    void startGame();

public:

    SimonModel();

    void playSequence();


};

#endif // MODEL_H
