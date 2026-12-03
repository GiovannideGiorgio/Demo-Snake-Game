
#ifndef FOOD_H
#define FOOD_H

#include <utility>
using namespace std;

enum FoodType {
    NORMAL,
    BONUS,
    POISON
};

class Food {
private:
    pair<int, int> position;
    FoodType type;

public:
    Food();

    void spawn();
    pair<int, int> getPosition();
    FoodType getType();

    void setPosition(pair<int, int> p);
    void setType(FoodType t);
};

#endif
