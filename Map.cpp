
#include "Map.h"
#include <iostream>
#include <windows.h>
#include <deque>
#include <utility>
using namespace std;

void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

#define GREEN 10
#define RED 12
#define YELLOW 14
#define ORANGE 6
#define RESET 7

void Map::draw(Snake &snake, Food &food, int score) {
    system("cls");

    deque<pair<int, int>> body = snake.getBody();
    pair<int, int> pos = food.getPosition();

    setColor(15);
    cout << "========== SNAKE GAME ==========\n";

    setColor(RESET);
    cout << "Score: " << score << "\n";

    for (int i = 0; i <= 21; i++) {
        for (int j = 0; j <= 41; j++) {
            if (i == 0 || i == 21 || j == 0 || j == 41) {
                setColor(RESET);
                cout << "#";
            }
            else {
                bool printed = false;
                for (int k = 0; k < (int)body.size(); k++) {
                    if (body[k].first == i && body[k].second == j) {

                        setColor(GREEN);

                        if (k == 0) {
                            cout << "O"; // Dau ran
                        }
                        else {
                            cout << "o"; // Than ran
                        }

                        printed = true;
                        break;
                    }
                }

                if (printed) {
                    continue;
                }
                if (pos.first == i && pos.second == j) {

                    if (food.getType() == BONUS) {
                        setColor(YELLOW);
                        cout << "$";
                    }
                    else if (food.getType() == POISON) {
                        setColor(RED);
                        cout << "X";
                    }
                    else {
                        setColor(ORANGE);
                        cout << "*";
                    }
                }
                else {
                    setColor(RESET);
                    cout << " ";
                }
            }
        }
        cout << endl;
    }
    setColor(RESET);
}
