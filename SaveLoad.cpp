#include "SaveLoad.h"
#include <fstream>

using namespace std;

void SaveLoad::save(Snake &snake, Food &food, int score) {
    ofstream file("savegame.txt");

    if (!file) return;

    auto body = snake.getBody();
    auto pos = food.getPosition();

    file << score << "\n";
    file << snake.getDirection() << "\n";
    file << body.size() << "\n";

    for (auto p : body)
        file << p.first << " " << p.second << "\n";

    file << pos.first << " " << pos.second << "\n";
    file << food.getType() << "\n";

    file.close();
}

bool SaveLoad::load(Snake &snake, Food &food, int &score) {
    ifstream file("savegame.txt");

    if (!file) return false;

    char direction;
    int size, type;

    file >> score >> direction >> size;

    deque<pair<int, int>> body;

    for (int i = 0; i < size; i++) {
        int x, y;
        file >> x >> y;
        body.push_back({x, y});
    }

    int x, y;
    file >> x >> y >> type;

    if (!file) return false;

    snake.setBody(body);
    snake.setDirection(direction);

    food.setPosition({x, y});
    food.setType((FoodType)type);

    return true;
}

void SaveLoad::saveScore(int score) {
    ofstream file("scores.txt", ios::app);
    file << score << "\n";
    file.close();
}
