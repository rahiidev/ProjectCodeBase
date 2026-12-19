#include <cstdio>
#include <cstdlib>
#include <conio.h>
#include <windows.h>
#include <ctime>

#define WIDTH 30
#define HEIGHT 15
#define MAX_LENGTH 100

int gameOver;
int score;

int x, y;
int foodX, foodY;
int tailX[MAX_LENGTH];
int tailY[MAX_LENGTH];
int tailLength;

enum Direction {
    STOP, LEFT, RIGHT, UP, DOWN
};

enum Direction dir;

void setup() {
    gameOver = 0;
    score = 0;
    tailLength = 0;
    dir = STOP;

    x = WIDTH / 2;
    y = HEIGHT / 2;

    std::srand((unsigned int)std::time(NULL));

    foodX = std::rand() % WIDTH;
    foodY = std::rand() % HEIGHT;
}

void draw() {
    int i, j, k;
    int printed;

    system("cls");

    for (i = 0; i < HEIGHT + 2; i++) {
        for (j = 0; j < WIDTH + 2; j++) {

            if (i == 0 || i == HEIGHT + 1 ||
                j == 0 || j == WIDTH + 1) {
                std::printf("#");
            }
            else if (i - 1 == y && j - 1 == x) {
                std::printf("O");
            }
            else if (i - 1 == foodY && j - 1 == foodX) {
                std::printf("*");
            }
            else {
                printed = 0;

                for (k = 0; k < tailLength; k++) {
                    if (tailX[k] == j - 1 &&
                        tailY[k] == i - 1) {
                        std::printf("o");
                        printed = 1;
                        break;
                    }
                }

                if (!printed)
                    std::printf(" ");
            }
        }
        std::printf("\n");
    }

    std::printf("\nScore: %d\n", score);
    std::printf("Controls: W = Up, S = Down\n");
    std::printf("          A = Left, D = Right\n");
    std::printf("          X = Exit\n");
}

void input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'a':
            case 'A':
                if (dir != RIGHT)
                    dir = LEFT;
                break;

            case 'd':
            case 'D':
                if (dir != LEFT)
                    dir = RIGHT;
                break;

            case 'w':
            case 'W':
                if (dir != DOWN)
                    dir = UP;
                break;

            case 's':
            case 'S':
                if (dir != UP)
                    dir = DOWN;
                break;

            case 'x':
            case 'X':
                gameOver = 1;
                break;
        }
    }
}

void logic() {
    int i;

    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;

    if (tailLength > 0) {
        tailX[0] = x;
        tailY[0] = y;
    }

    for (i = 1; i < tailLength; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];

        tailX[i] = prevX;
        tailY[i] = prevY;

        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        default:
            break;
    }

    if (x < 0 || x >= WIDTH ||
        y < 0 || y >= HEIGHT) {
        gameOver = 1;
    }

    for (i = 0; i < tailLength; i++) {
        if (tailX[i] == x && tailY[i] == y) {
            gameOver = 1;
        }
    }

    if (x == foodX && y == foodY) {
        score += 10;

        if (tailLength < MAX_LENGTH)
            tailLength++;

        foodX = std::rand() % WIDTH;
        foodY = std::rand() % HEIGHT;
    }
}

int main() {
    setup();

    while (!gameOver) {
        draw();
        input();

        if (!gameOver) {
            logic();
            Sleep(120);
        }
    }

    system("cls");
    std::printf("GAME OVER!\n");
    std::printf("Your Final Score: %d\n", score);
    std::printf("Thanks for playing!\n");

    getch();
    return 0;
}