#include "Game.h"
#include "Map.h"
#include "SaveLoad.h"

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <chrono>

using namespace std;
using namespace chrono;

Game::Game() {
    score = 0;
    speed = 150;
}

void Game::start(int mode, bool loadGame) {
    if (loadGame) {
        if (!SaveLoad::load(snake, food, score)) {
            cout << "Khong tim thay savegame!\n";
            Sleep(1500);
            return;
        }
    }

    auto startTime = steady_clock::now();
    auto lastMove = startTime;
    auto bonusTime = startTime;

    bool running = true;
    bool bonusActive = (food.getType() == BONUS);

    const int target = 20;
    const int timeLimit = 60;

    while (running) {
        auto now = steady_clock::now();

        // Thoi gian che do Time
        int elapsed = duration_cast<seconds>(
            now - startTime).count();

        if (mode == 2 && elapsed >= timeLimit) {
            cout << "\nHet gio!\n";
            break;
        }

        // Gioi han thoi gian cua moi vang
        if (bonusActive &&
            duration_cast<seconds>(now - bonusTime).count() >= 5) {
            food.spawn();
            bonusActive = (food.getType() == BONUS);
            bonusTime = now;
        }

        // Nhan phim
        if (_kbhit()) {
            char key = toupper(_getch());

            if (key == 'P') {
                system("cls");
                cout << "1. Tiep tuc\n";
                cout << "2. Luu va thoat\n";

                char choice = _getch();

                if (choice == '2') {
                    SaveLoad::save(snake, food, score);
                    return;
                }
            }
            else {
                snake.changeDirection(key);
            }
        }

        // Toc do di chuyen
        if (duration_cast<milliseconds>(
            now - lastMove).count() >= speed) {

            auto head = snake.getBody().front();
            bool grow = false;

            if (head == food.getPosition()) {
                FoodType type = food.getType();

                if (type == NORMAL) {
                    score += 1;
                    grow = true;
                }
                else if (type == BONUS) {
                    score += 3;
                    grow = true;
                }
                else {
                    score -= 2;
                    if (score < 0) score = 0;

                    snake.cutTail();
                    speed = min(250, speed + 40);
                }

                food.spawn();
                bonusActive = (food.getType() == BONUS);
                bonusTime = now;
            }

            snake.move(grow);

            if (snake.checkCollision()) {
                running = false;
            }

            lastMove = now;
        }

        Map::draw(snake, food, score);

        cout << "Mode: "
             << (mode == 1 ? "Classic" : "Time") << "\n";

        if (mode == 2) {
            cout << "Time: " << timeLimit - elapsed
                 << " seconds\n";
            cout << "Target: " << target << " points\n";
        }

        Sleep(10);

        // Dat muc tieu
        if (mode == 2 && score == target) {
            cout << "\nCHIEN THANG!\n";
            break;
        }

        if (mode == 2 && score > target) {
            cout << "\nVuot qua diem muc tieu!\n";
            break;
        }
    }

    cout << "\nGAME OVER!\n";
    cout << "Final Score: " << score << "\n";

    SaveLoad::saveScore(score);

    system("pause");
}

void Game::menu() {
    int choice, mode;

    do {
        system("cls");

        cout << "============================\n";
        cout << "       SNAKE GAME\n";
        cout << "============================\n";
        cout << "1. Choi Classic\n";
        cout << "2. Choi Time (60 seconds)\n";
        cout << "3. Load Game\n";
        cout << "4. Thoat\n";
        cout << "============================\n";
        cout << "Lua chon: ";

        cin >> choice;

        switch (choice) {
        case 1:
            start(1);
            break;

        case 2:
            start(2);
            break;

        case 3:
            cout << "1. Classic | 2. Time: ";
            cin >> mode;

            if (mode == 1 || mode == 2)
                start(mode, true);
            break;

        case 4:
            cout << "Tam biet!\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
            Sleep(1000);
        }

    } while (choice != 4);
}
