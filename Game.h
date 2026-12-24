
#ifndef GAME_H
#define GAME_H

#include "Snake.h"
#include "Food.h"

class Game {
private:
    Snake snake;
    Food food;
    int score;
    int speed;

public:
    Game();

    void start(int mode, bool loadGame = false);
    void menu();
};

#endif
