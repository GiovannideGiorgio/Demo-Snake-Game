
#include "Food.h"
#include <cstdlib>
#include <ctime>

Food::Food() {
    srand(time(0));
    spawn();
}

void Food::spawn() {
    position = {
        rand() % 18 + 1,
        rand() % 38 + 1
    };

    int r = rand() % 10;

    if (r < 2)
        type = BONUS;
    else if (r < 4)
        type = POISON;
    else
        type = NORMAL;
}

pair<int, int> Food::getPosition() {
    return position;
}

FoodType Food::getType() {
    return type;
}

void Food::setPosition(pair<int, int> p) {
    position = p;
}

void Food::setType(FoodType t) {
    type = t;
}
