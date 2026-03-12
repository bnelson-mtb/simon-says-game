#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <QTimer>

/*
 * By Parker Hollingsed, and Brady Nelson
 * 03-12-2026
 *
 * SimonModel inherits QObject, and runs all game logic
 * emitting signals when UI state needs to change.
 */


class SimonModel : public QObject
{

    Q_OBJECT

private:

    std::vector<int> moveList;
    std::vector<int> playerList;

    //Keeps track of the current position in the moveList as playSequence, and users turn
    //plays back the moves
    int currentStep = 0;



public slots:

    //Slot which picks up when the start button from the UI has been pressed
    void playSequence();

    //Slot which picks up when the Blue Button has been clicked
    void blueButtonClicked();

    //Slot which picks up when the Red Button has been clicked
    void redButtonClicked();


signals:


    void toggleRed();

    void toggleBlue();

    void toggleButtons();

    void gameOver();

    void startGame();

    //Updates progress bar, passing an int 0-100 indicating what move it is on.
    void updateMogress(int prog);

public:

    SimonModel();

};

#endif // MODEL_H
