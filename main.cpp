//Space Invaders Game on Terminal.
#include <iostream>
#include <fstream> //library for reading a file & saving it into a file (HighScore.txt).
#include <conio.h> //library for console controls 
#include <windows.h> //Windows OS functions
#include <string> //library for string variables

using namespace std;

//use camelCase for functions & variables, SCREAMING_SNAKE_CASE for const variables & lowercase for file handling.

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




























//Space Field with all the required characters to make the game, will use 2D arrays.
void spaceField () {

    
}





int main() {

    cout << "           Defending the cosmos" << endl;
    cout << "               Space Invaders" << endl;
    for (int i = 0; i <= 20; i++) {
        cout << "*"
    }

    cout << " [ 1 ]: Start Game" << endl;
    cout << " [ 2 ]: How to play" << endl;
    cout << " [ 3 ]: View High Score" << endl;
    cout << " [ 4 ]: Quit Game" << endl;

    int choice;

    switch (choice);

    case 1: 

    break;

    case 2:

    break;

    case 3:

    break;

    case 4:

    break;


    return 0;
}
