#include <conio.h>
#include <iostream>
#include <windows.h>
#include <cstdlib> // for rand()
using namespace std;
// height and width of the boundary
const int width = 80;
const int height = 20;
// Snake head coordinates of snake (x-axis, y-axis)
int x, y;
// Food coordinates
int fruitCordX = width / 2, fruitCordY = height / 2;
// variable to store the score of the player
int playerScore;
// Array to store the coordinates of snake tail (x-axis, y-axis)
int snakeTailX[100], snakeTailY[100];
// variable to store the length of the snake's tail
int snakeTailLen;
// for storing snake's moving direction
enum snakesDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
// snakesDirection variable
snakesDirection sDir;
// boolean variable for checking game is over or not
bool isGameOver;
// Function to initialize game variables
void GameInit() {
    isGameOver = false;
    sDir = STOP;
    x = width / 2;
    y = height / 2;
    fruitCordX = width / 2;
    fruitCordY = height / 2;
    playerScore = 0;
    snakeTailLen = 0;
}
// Function for creating the game board & rendering
void GameRender(string playerName) {
    // Clears the screen by printing new lines
    cout << string(100, '\n');
    // Creating top walls with '-'
    for (int i = 0; i < width + 2; i++)
        cout << "\033[K";
    cout << endl;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j <= width; j++) {
            // Creating side walls with '|'
            if (j == 0 || j == width)
                cout << "|";
            else if (i == y && j == x)
                cout << "\033[32mB\033[0m"; // Snake's head
            else if (i == fruitCordY && j == fruitCordX)
                cout << "\033[31m#\033[0m"; // Fruit
            else {
                bool prTail = false;
                for (int k = 0; k < snakeTailLen; k++) {
                    if (snakeTailX[k] == j && snakeTailY[k] == i) {
                        cout << "o"; // Snake tail
                        prTail = true;
                        break;
                    }
                }
                if (!prTail)
                    cout << " ";
            }
        }
        cout << endl;
    }
    // Creating bottom walls with '-'
    for (int i = 0; i < width + 2; i++)
        cout << "-";
    cout << endl;
    cout << "\033[34m" << playerName << "'s Score: " << playerScore << "\033[0m" << endl;
}
// Function for updating the game state
void UpdateGame() {
    int prevX = snakeTailX[0];
    int prevY = snakeTailY[0];
    int prev2X, prev2Y;
    snakeTailX[0] = x;
    snakeTailY[0] = y;
    for (int i = 1; i < snakeTailLen; i++) {
        prev2X = snakeTailX[i];
        prev2Y = snakeTailY[i];
        snakeTailX[i] = prevX;
        snakeTailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    switch (sDir) {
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
    // Checks for snake's collision with the wall (|)
    if (x >= width || x < 0 || y >= height || y < 0)
        isGameOver = true;
    // Checks for collision with the tail (o)
    for (int i = 0; i < snakeTailLen; i++) {
        if (snakeTailX[i] == x && snakeTailY[i] == y)
            isGameOver = true;
    }
    // Checks for snake's collision with the food (#)
    if (x == fruitCordX && y == fruitCordY) {
        playerScore += 10;
        fruitCordX = rand() % (width - 1);
        fruitCordY = rand() % (height - 1);
        snakeTailLen++;
    }
}
// Function to set the game difficulty level
int SetDifficulty() {
    int dfc;
    int choice;
    cout << "\nSET DIFFICULTY\n1: Easy\n2: Medium\n3: Hard\n"
         << "NOTE: If invalid choice, difficulty will be Medium\n"
         << "Choose difficulty level: ";
    cin >> choice;
    switch (choice) {
    case 1:
        dfc = 150; // slower = easier
        break;
    case 2:
        dfc = 100;
        break;
    case 3:
        dfc = 50; // faster = harder
        break;
    default:
        dfc = 100;
    }
    return dfc;
}
// Function to handle user input
void UserInput() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
            sDir = LEFT; break;
        case 'd':
            sDir = RIGHT; break;
        case 'w':
            sDir = UP; break;
        case 's':
            sDir = DOWN; break;
        case 'x':
            isGameOver = true; break;
        }
    }
}
// Main function / game loop
int main() {
    string playerName;
    cout << "Enter your name: ";
    cin >> playerName;
    int dfc = SetDifficulty();
    GameInit();
    while (!isGameOver) {
        GameRender(playerName);
        UserInput();
        UpdateGame();
        Sleep(dfc);
    }
    cout << "\nGame over! :Your silly score" << playerScore << endl;
    _getch();
    return 0;
}
