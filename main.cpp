// Space Invaders Game on Terminal. 
#include <iostream>
#include <fstream> //library for reading a file & saving it into a file (HighScore.txt).
#include <conio.h> //library for console controls 
#include <windows.h> //Windows OS functions
#include <string> //library for string variables

using namespace std;

//use camelCase for functions & variables, SCREAMING_SNAKE_CASE for const variables & lowercase for file handling.
//Global Variables
const int ROWS = 14;
const int COLS = 36;
const int ENEMY_COUNT = 5;
const int BULLET_COUNT = 5;
const int PLAYER_ROW = ROWS - 2;
const int FRAME_LINES = ROWS + 2;

// [FILE HANDLING]

int loadHighScore() {
        int highScore = 0;
    //we will open the file for input into C++.
    fstream file("highscore.txt", ios::in); //opens the file highscore.txt and has an input stream.
    
    if (file.is_open()) //a simple check to see if file is open.
    {
        file >> highScore; //inputting file content into the highScore variable.
        file.close();
    }

    return highScore;
}

//This function will save the highScore when the current score becomes higher than the highScore.
void saveHighScore(int score, int *highScore) {

        if (score > *highScore){ 
            *highScore = score;
            ofstream file("highscore.txt");
            if(file.is_open()) { //
                file << *highScore;
                file.close();
        }
    }
}

// [Enemy Counts] 
int countRemainingEnemies(const bool enemyAlive[], int index, int total){

    if (index == total)
        return 0;
        
    return (enemyAlive[index] ? 1 : 0) + //if (enemyAlive[index]) {current = 1}; else {current = 0;} 
    countRemainingEnemies(enemyAlive, index + 1, total); //current + countRemainingEnemies(enemyAlive[], index + 1, total)
}

// [Game setup]

void initializeGame(int enemyX[] , int enemyY[], bool enemyAlive[] ,
    int bulletX[], int bulletY[], bool bulletActive[] ,
    int &playerX ,int &score, int &lives){
    //Goal: Initialize player, score and lives to reset after every game end.
    playerX = COLS /2; //player in the middle of the X-axis.
    score = 0;
    lives = 3;
        //Enemies will be positioned.
        for(int i = 0; i < ENEMY_COUNT; i++)
    {
    enemyX[i] = 4 + i * 6; //Enemies positioned at 4, 10, 16, 22, 28.
    enemyY[i] = 2; //Places enemy on 2nd row.
    enemyAlive[i] = true; //Each enemy is true at start of round.
     }
        //This will reset the bullet pool. 
        for(int i = 0; i < BULLET_COUNT; i++){
    bulletX[i] = 0;
    bulletY[i] = 0;
    bulletActive[i] = false;
    }
}    
// Moves the player left (A)or right (D),staying inside the borders.
// [Player]
void movePlayer(int key, int &playerX)
{
    if ((key == 'a' || key == 'A') && playerX > 1)
        playerX--;

    else if ((key == 'd' || key == 'D') && playerX < COLS - 2)
        playerX++;
}

//Fires one bullet from just above the player, if a free slot exists
void fireBullet(int playerX, int bulletX[], int bulletY[], 
                bool bulletActive[])
    {
    for (int i=0; i < BULLET_COUNT; i++)
    {
    if(!bulletActive[i])
    {
    bulletX[i] = playerX;
    bulletY[i] = PLAYER_ROW - 1;
                bulletActive[i] = true;
                return;
            }   
        }

    }

// [Bullets]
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

// [Enemies]

void moveEnemies(int enemyX[0], int enemyY[0], bool enemyAlive[],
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


// ----------- Collision Detection
void checkCollisions(const int enemyX[], const int enemyY[], 
                    bool enemyAlive[], const int bulletX[],
                    const int bulletY[], bool bulletActive[], 
                    int *score)
{                
    for (int b = 0; b < BULLET_COUNT; b++)
    {
        if (bulletActive[b])
        {
            for (int e = 0; e < ENEMY_COUNT; e++)
            {
                if (enemyAlive[e] &&
                    bulletX[b] == enemyX[e] &&
                    bulletY[b] == enemyY[e])
                {
                    enemyAlive[e] = false;
                    bulletActive[b] = false;
                    *score += 10;
                    break;
                }
            }
        }
    }
}                          

// [Terminal Helper]
void moveCursor(int row, int col)
{
    cout << "\033[" << row << ";" << col << "H";
}

// Build one complete board in memory.
// This is our "current frame".
void buildBoard(char board[ROWS][COLS],
                int playerX,
                const int enemyX[],
                const int enemyY[],
                const bool enemyAlive[],
                const int bulletX[],
                const int bulletY[],
                const bool bulletActive[]){
    for (int r = 0; r < ROWS; r++){
        for (int c = 0; c < COLS; c++)
            board[r][c] = ' ';
    }
    // 
    for (int c = 0; c < COLS; c++){
        board[0][c] = '-';
        board[ROWS - 1][c] = '-';
    }
    for (int r = 0; r < ROWS; r++){
        board[r][0] = '|';
        board[r][COLS - 1] = '|';
    }
    // Enemies
    for (int i = 0; i < ENEMY_COUNT; i++){
        if (enemyAlive[i] &&
            enemyY[i] > 0 &&
            enemyY[i] < ROWS - 1)
            {
            board[enemyY[i]][enemyX[i]] = 'W';
        }
    }

    // Bullets
    for (int i = 0; i < BULLET_COUNT; i++){
        if (bulletActive[i] &&
            bulletY[i] > 0 &&
            bulletY[i] < ROWS - 1)
            {
            board[bulletY[i]][bulletX[i]] = '|';
        }
    }

    // Player
    board[PLAYER_ROW][playerX] = 'A';
}
//update only: changes parts of one row
//Prevents frame trails and full-screen flicker.
void updateRow(const char currentRow[], char previousRow[], int row)
{
    int c = 0;

    while (c < COLS)
    {
        if (currentRow[c] == previousRow[c])
        {
            c++;
            continue;
        }

        int start = c;

        while (c < COLS && currentRow[c] != previousRow[c])
            c++;
        
        moveCursor(row + 1, start + 1);

        for (int i = start; i < c; i++)
        {
            cout << currentRow[i];
            previousRow[i] = currentRow[i];
        }
    }
}

void displayBoard(int playerX, 
                const int enemyX[], const int enemyY[], const bool enemyAlive[],
                const int bulletX[], const int bulletY[], const bool bulletActive[], 
                int score, int lives, int highScore, 
                char previousBoard[ROWS][COLS],
                string &previousStatus, string &previousControls)
{
char currentBoard[ROWS][COLS];
//buildBoard will fill currentBoard with borders, spaces, W, A.
buildBoard(currentBoard, playerX, enemyX, enemyY, enemyAlive, 
            bulletX, bulletY, bulletActive);

for (int r = 0; r < ROWS; r++) {
    updateRow(currentBoard[r], previousBoard[r], r);
    }

string status = 
    "Score: " + to_string(score) + 
    " Lives: " + to_string(lives) + 
    " High: " + to_string(highScore);

    string controls = 
    "A/D or arrows: move | SPACE: Fire | Q: Quit";

    if (status != previousStatus)
    {
        moveCursor(ROWS + 1, 1);

        // The status is padded so an older longer status cannot remain.
        string paddedStatus = status;
        while ((int)paddedStatus.length() < COLS)
            paddedStatus += ' ';

        cout << paddedStatus;
        previousStatus = status;
    }

    if (controls != previousControls)
    {
        moveCursor(ROWS + 2, 1);

        string paddedControls = controls;
        while ((int)paddedControls.length() < COLS)
            paddedControls += ' ';

        cout << paddedControls;
        previousControls = controls;
    }

    cout.flush();
}

// [GAME]
//this function will act as the central game engine.
void playGame(int &highScore) {
    int enemyX[ENEMY_COUNT];
    int enemyY[ENEMY_COUNT];
    bool enemyAlive[ENEMY_COUNT];
//allocation of parallel arrays for enemies and bullets.
    int bulletX[BULLET_COUNT]={};
    int bulletY[BULLET_COUNT]={};
    bool bulletActive[BULLET_COUNT];
//create variables taken by game initialization
    int playerX;
    int lives;
    int score;

    int direction = 1;
    bool running = true;
//call the funciton 
    initializeGame(enemyX, enemyY, enemyAlive,
                bulletX, bulletY, bulletActive,
                playerX, score, lives);

                char previousBoard[ROWS][COLS];
                for (int r = 0; r < ROWS; r++) {
                    for (int c = 0; c < COLS; c++) 
                        previousBoard[r][c] = '\0';
                }

    string previousStatus = ""; //remembers the last status line: Score = 0, Lives: 3, HighScore = 0 
    string previousControls = ""; //remembers the last controls line: //"A/D or arrows: move | SPACE: fire | Q: quit"
/* \033[2J clears the screen; \033[H moves the cursor to top-left (1,1).
Done only ONCE before the loop so the game never flickers during play.*/
cout << "\033[2J\033[H";


    DWORD lastEnemyMove = GetTickCount();
    DWORD lastBulletMove = GetTickCount();
/*these are the conditions for the main game loop.
this should exit if the player presses Q or enemies finish or lives end*/
while (running && lives > 0 && countRemainingEnemies(enemyAlive, 0 , ENEMY_COUNT) > 0) 
{
    while (_kbhit()) //_kbhit returns its value in true or false, evaluates to true if key is pressed and is in keyboard buffer.
{
    int key = _getch(); //removes the requirement for pressing "enter" for going to next frame
    //u need a two part code for arrow keys first a 0 or 224 and then 77 or 75.
                
    if (key == 0 || key == 224){ //224
    int arrow = _getch();
    if (arrow == 75) //75 --> left arrow
            movePlayer ('a', playerX);
    else if (arrow == 77) //77 --> right arrow
            movePlayer ('d', playerX);
    }
    else if (key == 'q' || key == 'Q')
    {
        running = false;
    }
    else if (key == ' ')
    {
        fireBullet(playerX, 
        bulletX, bulletY, 
        bulletActive);
    }
    else {
        movePlayer(key, playerX);
    }
}
    if(!running) 
    break;
    DWORD now = GetTickCount();
    if (now - lastBulletMove >= 120){
    moveBullets(bulletY, bulletActive);
    lastBulletMove = now;
    }
    if (now - lastEnemyMove >= 450) {
    moveEnemies(enemyX, enemyY, enemyAlive, 
                direction, lives);
        lastEnemyMove = now;
    }

    checkCollisions(enemyX, enemyY, enemyAlive,
                    bulletX, bulletY, bulletActive,
                    &score);
    
    displayBoard(playerX,enemyX, enemyY, enemyAlive, bulletX, bulletY, bulletActive, 
        score, lives, highScore, previousBoard, previousStatus, previousControls);
                    Sleep(20);    
        }

        saveHighScore(score, &highScore);


        moveCursor(FRAME_LINES + 2, 1);
        cout << "\033[2K";

        if (lives <= 0)
        cout << "[GAME OVER]: UNABLE TO STOP ENEMIES";
        else if(!running)
        cout << "Game Quit with loss" << endl;
        else {
        cout << "ALL ENEMIES ARE DESTROYED" << endl;
        cout << "GAME WON" << endl;
        }
        cout << "Final score: " << score << "\n";
        cout << "Press any key to return to the menu...";
        cout.flush(); // guarantees the frame draws immediately before the next sleep/input cycle

            _getch();
        }
/*enemyX     = {4, 10, 16, 22, 28};
enemyY     = {2, 2, 2, 2, 2};
enemyAlive = {true, true, true, true, true};
direction  = 1;
lives      = 3;*/
//Functions we will use.
/*void fireBullet()
void moveBullets()
void moveEnemies()
void checkCollisions()
void moveCursor()
void buildBoard()
void updateRow()
void displayBoard()
void playGame()
saveHighScore()
moveCursor()
void showInstructions()*/

// [Instructions]

void showInstructions()
{
    cout << "\033[2J\033[H";

    cout << "SPACE SHOOTER - INSTRUCTIONS\n\n";
    cout << "A / Left arrow : Move left\n";
    cout << "D / Right arrow: Move right\n";
    cout << "SPACE          : Fire\n";
    cout << "Q              : Quit current game\n\n";
    cout << "Destroy all five enemies. You have three lives.\n";
    cout << "Press any key to return to the menu...";

    _getch();
}

// [Main Function]
int main() {
    int highScore = loadHighScore();
    bool menuRunning = true;
    
    while (menuRunning) {
    
        cout << "\033[2J\033[H"; //
    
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

        if (!(cin >> choice)){
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Press any key...";
            _getch();
            continue;
        }
        switch (choice){
            case 1:
                playGame(highScore);
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                cout << "High score: " << highScore << "\n";
                cout << "Press any key to return...";
                _getch();
                break;

            case 4:
                menuRunning = false;
                break;

            default:
                cout << "Invalid option. Press any key...";
                _getch();
        }
    }

    cout << "\033[2J\033[H";
    cout << "Thanks for playing!\n";

    return 0;
}

// [Terminal Helpers]
//Space Field with all the required characters to make the game, will use 2D arrays.
void spaceField (char field[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++){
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
