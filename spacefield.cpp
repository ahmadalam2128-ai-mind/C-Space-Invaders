//spaceField is basically the function which will be building the board in memory 
const int ROWS = 14;
const int COLS = 36;
const int ENEMY_COUNT = 5;
const int BULLET_COUNT = 5;
const int PLAYER_ROW = ROWS - 2;
const int FRAME_LINES = ROWS + 2;
//Building the board on memory.
void buildBoard(char board[ROWS][COLS],
                int playerX, 
                const int enemyX[], const int enemyY[],
                const bool enemyAlive[], 
                const int bulletX[], const int bulletY[]
                const bool bulletActive[]){
//print the full grid by traversing the board array.
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = ' ';
        }
    }
//Creates a lower border
    for (int c = 0; c < COLS; c++) {
        board[0][c] = '-'; 
        board[ROWS - 1][c] = '-'; //On the 2nd last row on the board, make a ------- 
    }
//Creates the left and right borders 
    for (int r = 0; r < ROWS; r++){
        board[r][0] = '|';
        board[r][COLS - 1] = '|';
    }
    for (int i = 0; i < ENEMY_COUNT; i++){
        if(enemyAlive[i] && enemyY[i] > 0 && enemyY[i] < ROWS - 1) {
            board[enemyY[i]][enemyX[i]] = 'W';
        }
    }
    for (int i = 0; i < BULLET_COUNT; i++){
        if (bulletActive[i] && 
        bulletX[i] > 0 &&
    bulletY[i] < ROWS - 1) {
        board[bulletX[i]][bulletY[i]] = '|';
    }
    }
    board
}
