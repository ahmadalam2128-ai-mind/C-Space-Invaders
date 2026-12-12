// 🚀 Space Invaders Game on Terminal. 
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
int loadHighScore (){
        int* highScore = 0 ;
    fstream file ("highscore.txt", ios::in); //opens the file highscore.txt and has an input stream.
    if (file.is_open()){
        file >> *highScore;
    }
}
void saveHighScore (){
    fstream file ("highscore.txt", ios::in);
        if (file.is_open()){
            file << *highScore;
            file.close();
        }
    }
}

// [Enemy Counts] 👾👾👾
int countRemainingEnemies(const bool enemyAlive[], int index, int total){

    if (index == total)
        return 0;
        
    return (enemyAlive[index] ? 1 : 0) +
    countRemainingEnemies(enemyAlive, index + 1, total);
}

// 🎮 [Game setup]
void initializeGame(int enemyX[] ,int enemyY[] ,bool enemyAlive[] ,int bulletX[],
      
     int bulletY[] ,bool bulletActive[] ,int &playerX ,int &score ,int &lives){
     playerX = COLS /2;
     score = 0;
     lives = 3;
     
     
     for (int i=0; i<ENEMY_COUNT; i++){

        enemyX[i] = 4 + i * 6;
        enemyY[i] = 2;
        enemyAlive[i] = true;
     }

    for(int i =0; i < BULLET_COUNT; i++){
        bulletX[i] = 0;
        bulletY[i] = 0;
        bulletActive[i] = false;
    }

     }


     }

//-----------[Player Movement Keys Defined]-----------
    void movePlayer(int key, int &playerX){
    if ((key == 'a' || key == 'A') && playerX > 1)
        playerX--;
    else if ((key == 'd' || key == 'D') && playerX < COLS - 2)
        playerX++;
}
void fireBullet(int playerX, int bulletX[], int bulletY[], bool bulletActive[]){
    for (int i = 0; i < BULLET_COUNT; i++){
        if (!bulletActive[i]){
            bulletX[i] = playerX;
            bulletY[i] = PLAYER_ROW - 1;
            bulletActive[i] = true;
            return;
        }
    }
}

// -------------------- Bullets --------------------

void moveBullets(int bulletY[], bool bulletActive[])
{
    for (int i = 0; i < BULLET_COUNT; i++)
    {
        if (bulletActive[i])
        {
            bulletY[i]--;

            if (bulletY[i] <= 0)
                bulletActive[i] = false;
        }
    }
}

// -------------------- Enemies --------------------

void moveEnemies(int enemyX[], int enemyY[], bool enemyAlive[],
                 int &direction, int &lives)
{
    bool hitEdge = false;

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        if (enemyAlive[i])
        {
            int nextX = enemyX[i] + direction;

            if (nextX <= 1 || nextX >= COLS - 2)
                hitEdge = true;
        }
    }

    if (hitEdge)
    {
        direction = -direction;

        for (int i = 0; i < ENEMY_COUNT; i++)
        {
            if (enemyAlive[i])
            {
                enemyY[i]++;

                if (enemyY[i] >= PLAYER_ROW - 1)
                {
                    enemyAlive[i] = false;
                    lives--;
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < ENEMY_COUNT; i++)
        {
            if (enemyAlive[i])
                enemyX[i] += direction;
        }
    }
}































// [Terminal Helpers]
//Space Field with all the required characters to make the game, will use 2D arrays.
void spaceField (char field[ROWS][COLS]) {
    for (int i = 0; i <= ROWS; i++) {
        for (int j = 0; j <= COLS; j++){
            cout << " " ;
        }
    }
   
    
    
}
/*the spaceField function built it in memory, the 
upcoming function prints it.*/
void printField() {
    
    {
        int key = _getch(); //get character: 
        if (key == 0 || key == 224) {
            int arrow = _getch();
        }
    }
    
}




int main() {

    int playerX = COLS / 2; 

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

    switch (choice){

    case 1: 
        gamePlay(highScore);
        break;

    case 2:
        showInstructions();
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
