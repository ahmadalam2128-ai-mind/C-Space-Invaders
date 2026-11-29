#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
#include <conio.h>

using namespace std;

//Funtions for the whole game

const int ROWS = 14;
const int COLS = 36;
const int ENEMY_COUNT = 5;
const int BULLET_COUNT = 5;
const int PLAYER_ROW = ROWS - 2;
const int FRAME_LINES = ROWS + 2;





//-----------Enemy Counts-------------
int countRemainingEnemies(const bool enemyAlive[], int index, int total){
    if (index == total)
        return 0;
    return (enemyAlive[index] ? 1 : 0) +
    countRemainingEnemies(enemyAlive, index + 1, total);
}

























int main() {

    return 0;
}
