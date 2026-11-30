#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define MAX 21

int maze[MAX][MAX];
int h, w, px, py, moves;

int dx[4] = {-2, 2, 0, 0};
int dy[4] = {0, 0, -2, 2};

/* Console colours */
void color(int c)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), c);
}

/* Generate maze paths randomly */
void carve(int x, int y)
{
    int d[4] = {0, 1, 2, 3};
    int i, j, t, nx, ny;

    for (i = 3; i > 0; i--)
    {
        j = rand() % (i + 1);
        t = d[i];
        d[i] = d[j];
        d[j] = t;
    }

    for (i = 0; i < 4; i++)
    {
        nx = x + dx[d[i]];
        ny = y + dy[d[i]];

        if (nx > 0 && nx < h - 1 &&
            ny > 0 && ny < w - 1 &&
            maze[nx][ny] == 1)
        {
            maze[x + dx[d[i]] / 2]
                [y + dy[d[i]] / 2] = 0;

            maze[nx][ny] = 0;

            carve(nx, ny);
        }
    }
}

/* Create a new maze */
void newMaze(int level)
{
    int i, j;

    if (level == 1)
        h = w = 11;
    else if (level == 2)
        h = w = 15;
    else
        h = w = 19;

    for (i = 0; i < h; i++)
    {
        for (j = 0; j < w; j++)
        {
            maze[i][j] = 1;
        }
    }

    maze[1][1] = 0;

    carve(1, 1);

    px = 1;
    py = 1;
    moves = 0;
}

/* Display maze */
void draw(int level, int seconds)
{
    int i, j;

    system("cls");

    color(11);

    printf("\n       MAZEMIND - ");

    if (level == 1)
        printf("EASY LEVEL\n\n");
    else if (level == 2)
        printf("MEDIUM LEVEL\n\n");
    else
        printf("HARD LEVEL\n\n");

    color(7);

    for (i = 0; i < h; i++)
    {
        for (j = 0; j < w; j++)
        {
            if (i == px && j == py)
            {
                color(10);
                printf("@ ");
            }
            else if (i == h - 2 && j == w - 2)
            {
                color(14);
                printf("X ");
            }
            else if (maze[i][j] == 1)
            {
                color(8);
                printf("# ");
            }
            else
            {
                printf("  ");
            }
        }

        printf("\n");
    }

    color(10);
    printf("\nPlayer: @    Destination: X\n");

    color(11);
    printf("Moves: %d       Time: %d sec\n",
           moves, seconds);

    color(7);
    printf("\nArrow keys: Move | ESC: Main Menu\n");
}

/* Play one maze */
int play(int level)
{
    int key, nx, ny, won = 0;

    time_t start = time(NULL);

    while (!won)
    {
        draw(level, (int)(time(NULL) - start));

        key = getch();

        if (key == 27)
            return 0;

        if (key == 0 || key == 224)
        {
            key = getch();

            nx = px;
            ny = py;

            if (key == 72)
                nx--;
            else if (key == 80)
                nx++;
            else if (key == 75)
                ny--;
            else if (key == 77)
                ny++;

            if (nx >= 0 && nx < h &&
                ny >= 0 && ny < w &&
                maze[nx][ny] == 0)
            {
                px = nx;
                py = ny;
                moves++;
            }
        }

        if (px == h - 2 && py == w - 2)
            won = 1;
    }

    draw(level, (int)(time(NULL) - start));

    color(10);

    printf("\n================================\n");
    printf("       CONGRATULATIONS!\n");
    printf("          YOU WON!\n");
    printf("================================\n");

    printf("\nTotal moves: %d\n", moves);

    printf("Time taken: %d seconds\n",
           (int)(time(NULL) - start));

    color(14);

    printf("\n1. Restart Same Maze\n");
    printf("2. Next Level\n");

    color(7);

    printf("\nEnter your choice: ");

    do
    {
        key = getch();
    }
    while (key != '1' && key != '2');

    printf("%c\n", key);

    return key;
}

/* Instructions */
void instructions(void)
{
    system("cls");

    color(11);
    printf("\n       MAZEMIND - INSTRUCTIONS\n\n");

    color(7);

    printf(" @  - Player\n");
    printf(" X  - Destination\n");
    printf(" #  - Wall\n");
    printf("Space - Empty path\n\n");

    printf("Use arrow keys to move the player.\n");
    printf("Walls block your movement.\n");
    printf("Reach X to complete the maze.\n\n");

    printf("Easy, Medium and Hard levels are available.\n");
    printf("Restart repeats the same maze.\n");
    printf("Next creates a new maze and level.\n");
    printf("Press ESC during the game to return to menu.\n\n");

    printf("Press any key to return...");
    getch();
}

/* Main function */
int main(void)
{
    int choice, level, result;

    srand((unsigned int)time(NULL));

    while (1)
    {
        system("cls");

        color(11);

        printf("\n");
        printf("================================\n");
        printf("          MAZEMIND\n");
        printf("================================\n");

        color(7);

        printf("\n1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Exit\n");

        printf("\nEnter your choice: ");

        choice = getch();
        printf("%c\n", choice);

        if (choice == '3')
            break;

        if (choice == '2')
        {
            instructions();
            continue;
        }

        if (choice == '1')
        {
            level = 1;

            newMaze(level);

            while (level <= 3)
            {
                result = play(level);

                if (result == 0)
                    break;

                if (result == '1')
                {
                    px = 1;
                    py = 1;
                    moves = 0;
                    continue;
                }

                if (result == '2')
                {
                    if (level == 3)
                    {
                        system("cls");

                        color(10);

                        printf("\n================================\n");
                        printf("   YOU COMPLETED MAZEMIND!\n");
                        printf("================================\n");

                        color(7);

                        printf("\nPress any key to return...");
                        getch();

                        break;
                    }

                    level++;
                    newMaze(level);
                }
            }
        }
    }

    system("cls");

    color(11);
    printf("\nThank you for playing MazeMind!\n");

    color(7);

    return 0;
}
