#include "Snake.h"

Snake::Snake() {
    body.push_back({10, 10});
    body.push_back({10, 9});
    body.push_back({10, 8});
    direction='D';
}

void Snake::move(bool grow) {
    int x=body.front().first;
    int y=body.front().second;

    if (direction=='W') x--;
    if (direction=='S') x++;
    if (direction=='A') y--;
    if (direction=='D') y++;

    body.push_front({x, y});

    if (!grow)
        body.pop_back();
}

void Snake::changeDirection(char key) {
    if (key=='W' && direction != 'S') direction='W';
    if (key=='S' && direction != 'W') direction='S';
    if (key=='A' && direction != 'D') direction='A';
    if (key=='D' && direction != 'A') direction='D';
}

bool Snake::checkCollision() {
    auto head=body.front();

    if (head.first <= 0 || head.first >= 20 ||
        head.second <= 0 || head.second >= 40)
        return true;
    for (int i=1; i < (int)body.size(); i++) {
        if (body[i]==head)
            return true;
    }
    return false;
}

void Snake::cutTail() {
    if (body.size() > 3)
        body.pop_back();
}

deque<pair<int, int>> Snake::getBody() {
    return body;
}

char Snake::getDirection() {
    return direction;
}

void Snake::setBody(deque<pair<int, int>> b) {
    body=b;
}

void Snake::setDirection(char d) {
    direction=d;
}
