void initializeGame(int enemyX[], int enemyY[], bool enemyAlive[],
                    int bulletX[], int bulletY[], bool bulletActive[],
                    int &playerX, int &score, int &lives)
{
    playerX = COLS / 2;
    score = 0;
    lives = 3;

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        enemyX[i] = 4 + i * 6;
        enemyY[i] = 2;
        enemyAlive[i] = true;
    }

    for (int i = 0; i < BULLET_COUNT; i++)
    {
        bulletX[i] = 0;
        bulletY[i] = 0;
        bulletActive[i] = false;
    }
}