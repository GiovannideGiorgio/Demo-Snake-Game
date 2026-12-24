
#ifndef MAP_H
#define MAP_H

#include "Snake.h"
#include "Food.h"

class Map 
{
public:
    static void draw(Snake &snake, Food &food, int score);
};

#endif
