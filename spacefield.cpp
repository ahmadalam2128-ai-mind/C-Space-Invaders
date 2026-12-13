//spaceField is basically the function which will be building the board in memory 
const int ROWS = 14;
const int COLS = 36;
const int ENEMY_COUNT = 5;
const int BULLET_COUNT = 5;
const int PLAYER_ROW = ROWS - 2;
const int FRAME_LINES = ROWS + 2;

void spaceField (char board[ROWS][COLS],
                int playerX, const int enemyX[], const int enemyY[],
                const bool enemyAlive[], 
                const int bulletX[], const int bulletY[]
                const bool bulletActive[]){
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = ' ';
        }
    }

    for (int c = 0; c < COLS; c++) {
        board[0][c] = '-'; 
        board[ROWS - 1][c] = '-'; //On the 2nd last row on the board, make a ------- 
    }
    for (int r = 0; r < ROWS; r++){
        board[r][0] = '|';
        board[r][COLS - 1] = '|';
    }
    for (int i = 0; i < ENEMY_COUNT; i++){
        
    }
}
