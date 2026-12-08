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

// 📁 [FILE HANDLING]
int loadHighScore(){
    int highScore = 0 ;
    ifstream file("highscore.txt", ios::in) ; //opens the file highscore.txt and has an input stream.
        if (file.is_open()){
            file >> highScore;
        }else{
        return highScore; 
    }
}

void saveHighScore(int score, int *highScore){
    if (score > *highScore){
        *highScore = score;
        ofstream file("highscore.txt");

        if (file.is_open()){
            file << *highScore;
            file.close();
        }
    }
}



// [Enemy Counts]
int countRemainingEnemies(const bool enemyAlive[], int index, int total){
    if (index == total){
        return 0;
    }else{
    return (enemyAlive[index] ? 1 : 0) + countRemainingEnemies(enemyAlive, index + 1, total);
    }
}
// 🎮 [Game setup]
void initializeGame(int enemyX[] ,int enemyY[]  )















































void movePlayer(){


}





























// [Terminal Helpers]
//Space Field with all the required characters to make the game, will use 2D arrays.
void spaceField (char field[ROWS][COLS]) {
    for (int i = 0; i <= ROWS; i++) {
        for (int j = 0; j <= COLS; j++){
            cout << " " ;
        }
    }
    for (int i = 0; )
    
    
}
/*the spaceField function built it in memory, the 
upcoming function prints it.*/
void printField() {

}


{
    int key = _getch(); //get character: 
    if (key == 0 || key == 224) {
        int arrow = _getch();
    }
}



int main() {

    int playerX = COLS / 2; 
    int 

    //will add file handling funciton first
    bool menuRunning = true;
    
    while (menuRunning) {


    cout << "         Defending the cosmos" << endl;
    cout << "             Space Invaders" << endl;
    for (int i = 0; i <= 40; i++) {
        cout << "*";
    }

    cout << "\n [ 1 ]: Start Game" << endl;
    cout << " [ 2 ]: How to play" << endl;
    cout << " [ 3 ]: View High Score" << endl;
    cout << " [ 4 ]: Quit Game" << endl;


    int choice;

    switch (choice);

    case 1: 
        gamePlay(highScore);
        break;

    case 2:
        showInstructions()
        break;

    case 3:
        cout << "High Score: " << highScore << "\n";
        cout << "Press any key to return...";
        _getch();
    break;

    case 4:
        menuRunning = false;
    break;

    }
}

    cout << "\033[2J\033[H";
    cout << "See you soon!\n";

    return 0;
}
