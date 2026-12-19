#include <iostream>
#include <string>
using namespace std;
const int ROWS = 14;
const int COLS = 36;
const int ENEMY_COUNT = 5;
const int BULLET_COUNT = 5;
const int PLAYER_ROW = ROWS - 2;
const int FRAME_LINES = ROWS + 2;

void playGame(int &highScore) {
    int enemyX[ENEMY_COUNT];
    int enemyY[ENEMY_COUNT];
    bool enemyAlive[ENEMY_COUNT];

    int bulletX[BULLET_COUNT];
    int bulletY[BULLET_COUNT];
    bool bulletActive[BULLET_COUNT];

    int playerX;
    int lives;
    int score;

    int direction = 1;
    bool running = true;

    initializeGame(enemyX, enemyY, enemyAlive,
                bulletX, bulletY, bulletActive,
                playerX, score, lives);

                char previousBoard[ROWS][COLS];
                for (int r = 0; r < ROWS; r++) {
                    for (int c = 0; c < COLS; c++) {
                        previousBoard 
                    }
                }


}
int main() {}