
#ifndef SNAKE_H
#define SNAKE_H
#include <iostream>
#include <deque>
using namespace std;

class Snake {
private:
    deque<pair<int, int>> body;
    char direction;

public:
    Snake();

    void move(bool grow=false);
    void changeDirection(char key);
    bool checkCollision();
    void cutTail();

    deque<pair<int, int>> getBody();
    char getDirection();

    void setBody(deque<pair<int, int>> b);
    void setDirection(char d);
};

#endif
