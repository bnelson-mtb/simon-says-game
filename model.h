#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <QTimer>


class SimonModel : public QObject
{

    Q_OBJECT

private:

    std::vector<int> moveList;
    std::vector<int> playerList;

    void addMove();

    int currentStep = 0;

    bool isDisplaying; // the model is showing sequence

public slots:

    void playSequence();

    void blueButtonClicked();

    void redButtonClicked();


signals:

    void toggleRed();

    void toggleBlue();

    void toggleButtons();

    void gameOver();

    void startGame();

    void updateMogress(int prog);

public:

    SimonModel();



};

#endif // MODEL_H
