
#ifndef SAVELOAD_H
#define SAVELOAD_H

#include "Snake.h"
#include "Food.h"

class SaveLoad 
{
public:
    static void save(Snake &snake, Food &food, int score);
    static bool load(Snake &snake, Food &food, int &score);
    static void saveScore(int score);
};

#endif
