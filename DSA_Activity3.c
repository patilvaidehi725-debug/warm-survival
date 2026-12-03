#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 12
#define COL 20
#define MAX 240
#define FOOD 4

int qx[MAX], qy[MAX];
int front = 0, count = 0;

int foodX[FOOD], foodY[FOOD];
int wall[ROW][COL] = {0};

int score = 0;
char direction = 'R';

/* ENQUEUE */
void enqueue(int x, int y)
{
    int rear = (front + count) % MAX;

    qx[rear] = x;
    qy[rear] = y;
    count++;
}

/* DEQUEUE */
void dequeue()
{
    front = (front + 1) % MAX;
    count--;
}

/* CHECK POSITION */
int occupied(int x, int y)
{
    for (int i = 0; i < count; i++)
    {
        int p = (front + i) % MAX;

        if (qx[p] == x && qy[p] == y)
            return 1;
    }
    return 0;
}

/* PLACE FOOD */
void placeFood(int n)
{
    int valid;

    do
    {
        valid = 1;

        foodX[n] = rand() % COL;
        foodY[n] = rand() % ROW;

        if (occupied(foodX[n], foodY[n]) ||
            wall[foodY[n]][foodX[n]])
            valid = 0;

        for (int i = 0; i < FOOD; i++)
        {
            if (i != n &&
                foodX[i] == foodX[n] &&
                foodY[i] == foodY[n])
                valid = 0;
        }

    } while (!valid);
}

/* ADD WALL */
void addWall()
{
    int x, y, valid;

    do
    {
        valid = 1;
        x = rand() % COL;
        y = rand() % ROW;

        if (occupied(x, y) || wall[y][x])
            valid = 0;

        for (int i = 0; i < FOOD; i++)
        {
            if (foodX[i] == x && foodY[i] == y)
                valid = 0;
        }

    } while (!valid);

    wall[y][x] = 1;
}

/* DISPLAY GAME */
void display()
{
    printf("\n========== WORM SURVIVAL ==========\n");

    for (int j = 0; j < COL + 2; j++)
        printf("#");
    printf("\n");

    for (int i = 0; i < ROW; i++)
    {
        printf("#");

        for (int j = 0; j < COL; j++)
        {
            int printed = 0;

            for (int k = 0; k < count; k++)
            {
                int p = (front + k) % MAX;

                if (qx[p] == j && qy[p] == i)
                {
                    printf(k == count - 1 ? "H" : "O");
                    printed = 1;
                    break;
                }
            }

            if (!printed && wall[i][j])
            {
                printf("#");
                printed = 1;
            }

            for (int k = 0; k < FOOD && !printed; k++)
            {
                if (foodX[k] == j && foodY[k] == i)
                {
                    printf("*");
                    printed = 1;
                }
            }

            if (!printed)
                printf(" ");
        }

        printf("#\n");
    }

    for (int j = 0; j < COL + 2; j++)
        printf("#");

    printf("\nScore: %d", score);
    printf("\nWorm Length: %d", count);
    printf("\nFood Balls: %d", FOOD);
    printf("\n");
}

/* GAME LOGIC */
int logic()
{
    int nx = qx[(front + count - 1) % MAX];
    int ny = qy[(front + count - 1) % MAX];

    if (direction == 'W') ny--;
    if (direction == 'S') ny++;
    if (direction == 'A') nx--;
    if (direction == 'D') nx++;

    if (nx < 0 || nx >= COL ||
        ny < 0 || ny >= ROW)
        return 0;

    if (wall[ny][nx])
    {
        dequeue();

        if (count == 0)
            return 0;

        return 1;
    }

    int ate = -1;

    for (int i = 0; i < FOOD; i++)
    {
        if (nx == foodX[i] && ny == foodY[i])
        {
            ate = i;
            break;
        }
    }

    /* Remove tail if no food is eaten */
    if (ate == -1)
        dequeue();

    if (occupied(nx, ny))
        return 0;

    /* Add new head */
    enqueue(nx, ny);

    if (ate != -1)
    {
        score += 10;
        placeFood(ate);
        addWall();
    }

    return 1;
}

/* MAIN FUNCTION */
int main()
{
    char key;

    srand(time(NULL));

    enqueue(5, 5);
    enqueue(6, 5);
    enqueue(7, 5);
    enqueue(8, 5);

    for (int i = 0; i < FOOD; i++)
        placeFood(i);

    printf("WELCOME TO WORM SURVIVAL GAME\n");
    printf("Queue Data Structure - FIFO\n");
    printf("\nControls:");
    printf("\nW = UP");
    printf("\nS = DOWN");
    printf("\nA = LEFT");
    printf("\nD = RIGHT");
    printf("\nQ = EXIT");

    while (1)
    {
        display();

        printf("\nEnter direction: ");
        scanf(" %c", &key);

        if (key == 'Q' || key == 'q')
            break;

        if ((key == 'W' || key == 'w') && direction != 'S')
            direction = 'W';
        else if ((key == 'S' || key == 's') && direction != 'W')
            direction = 'S';
        else if ((key == 'A' || key == 'a') && direction != 'D')
            direction = 'A';
        else if ((key == 'D' || key == 'd') && direction != 'A')
            direction = 'D';

        if (!logic())
        {
            printf("\nGAME OVER!");
            break;
        }
    }

    printf("\n\nFinal Score: %d", score);
    printf("\nFinal Worm Length: %d\n", count);

    return 0;
}
