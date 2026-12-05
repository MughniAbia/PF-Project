#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;
// function prototype
void gotoxy(int x, int y);
char getCharAtxy(short int x, short int y);
int myRandom(int max);
void drawMaze();
void drawPlayer();
void erasePlayer();
void drawEnemy(int x, int y);
void eraseEnemy(int x, int y);
void movePlayer(int dx, int dy);
void moveEnemy(int &x, int &y);
void checkCollision();

// global variables
int playerX = 8, playerY = 4; // inside room 1, row 1

int enemy1X = 75, enemy1Y = 4;  // inside room 2, row 1
int enemy2X = 8, enemy2Y = 17;  // inside room 1, row 2
int enemy3X = 75, enemy3Y = 30; // inside room 2, row 3

int gameOver = 0;
int randomSeed = 7; //

// main funtion
int main()
{
    system("mode con: cols=160 lines=65");// Set the console window size to 160 columns and 65 lines
    system("cls");
    drawMaze();
    drawPlayer();
    drawEnemy(enemy1X, enemy1Y);
    drawEnemy(enemy2X, enemy2Y);
    drawEnemy(enemy3X, enemy3Y);

    int tick = 0; // Initialize a tick counter to control the frequency of enemy movements
    while (gameOver == 0) // Keep running the game loop until the game is over
    {
        if (GetAsyncKeyState(VK_UP) & 1)  // Check if the UP arrow key is pressed
            movePlayer(0, -1);    // Move the player up by calling the movePlayer function with a change in y-coordinate of -1
        if (GetAsyncKeyState(VK_DOWN) & 1) // Check if the DOWN arrow key is pressed
            movePlayer(0, 1);
        if (GetAsyncKeyState(VK_LEFT) & 1)// Check if the LEFT arrow key is pressed
            movePlayer(-1, 0);
        if (GetAsyncKeyState(VK_RIGHT) & 1)// Check if the RIGHT arrow key is pressed
            movePlayer(1, 0);

        checkCollision();  // Check for collisions between the player and enemies after each movement

        tick = tick + 1; // Increment the tick counter to keep track of the number of iterations in the game loop
        if (tick == 4)   // Every 4 ticks, move the enemies and check for collisions
        {
            moveEnemy(enemy1X, enemy1Y);
            moveEnemy(enemy2X, enemy2Y);
            moveEnemy(enemy3X, enemy3Y);

            checkCollision();
            tick = 0;
        }

        Sleep(50);
    }

    gotoxy(65, 57);
    cout << "==================";
    gotoxy(65, 58);
    cout << "     YOU LOST     ";
    gotoxy(65, 59);
    cout << "==================";

    gotoxy(0, 61);
    system("pause");
    return 0;
}

void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

char getCharAtxy(short int x, short int y)
{
    CHAR_INFO ci;
    COORD xy = {0, 0};
    SMALL_RECT rect = {x, y, x, y};
    COORD coordBufSize;
    coordBufSize.X = 1;
    coordBufSize.Y = 1;
    return ReadConsoleOutput(GetStdHandle(STD_OUTPUT_HANDLE), &ci, coordBufSize, xy, &rect) ? ci.Char.AsciiChar
                                                                                            : ' ';
}

// My own random number
int myRandom(int max)  // used instead of rand() 
{
    randomSeed = randomSeed * 7 + 13;
    if (randomSeed < 0)
        randomSeed = -randomSeed;
    return randomSeed % max;
}

// maze (147 wide × 55 tall)
void drawMaze()
{
    gotoxy(0, 0);  // Draw the maze at the given position
    cout << "#######################################################################################################################################################";
    gotoxy(0, 1);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 2);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 3);
    cout << "#      ############################################################      ############################################################                 #";
    gotoxy(0, 4);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 5);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 6);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 7);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 8);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 9);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 10);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 11);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 12);
    cout << "#      #######################             ########################      ########################             #######################                 #";
    gotoxy(0, 13);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 14);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 15);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 16);
    cout << "#      ############################################################      ############################################################                 #";
    gotoxy(0, 17);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 18);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 19);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 20);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 21);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 22);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 23);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 24);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 25);
    cout << "#      #######################             ########################      ########################             #######################                 #";
    gotoxy(0, 26);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 27);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 28);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 29);
    cout << "#      ############################################################      ############################################################                 #";
    gotoxy(0, 30);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 31);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 32);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 33);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 34);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 35);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 36);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 37);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 38);
    cout << "#      #######################              #######################      #######################              #######################                 #";
    gotoxy(0, 39);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 40);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 41);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 42);
    cout << "#      ############################################################      ############################################################                 #";
    gotoxy(0, 43);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 44);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 45);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 46);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 47);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 48);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 49);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 50);
    cout << "#      #                                                          #      #                                                          #                 #";
    gotoxy(0, 51);
    cout << "#      #######################             ########################      ########################             #######################                 #";
    gotoxy(0, 52);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 53);
    cout << "#                                                                                                                                                     #";
    gotoxy(0, 54);
    cout << "#######################################################################################################################################################";
}

// Player Body
void drawPlayer()
{
    gotoxy(playerX, playerY);// Draw the player at the given position
    cout << "(^)";
    gotoxy(playerX, playerY + 1);// Draw the player at the given position
    cout << "[|]";
    gotoxy(playerX, playerY + 2);// Draw the player at the given position
    cout << "/ \\";
}

void erasePlayer() // Pass x and y by reference so that the changes are reflected outside the function
{
    gotoxy(playerX, playerY);// Erase the player at the given position
    cout << "   "; 
    gotoxy(playerX, playerY + 1);// Erase the player at the given position
    cout << "   ";
    gotoxy(playerX, playerY + 2);// Erase the player at the given position
    cout << "   ";
}

// Enemey Body
void drawEnemy(int x, int y) // Pass x and y by reference so that the changes are reflected outside the function
{
    gotoxy(x, y);  // Draw the enemy at the given position
    cout << "\\^/";
    gotoxy(x, y + 1);// Draw the enemy at the given position
    cout << "(@)";
    gotoxy(x, y + 2);// Draw the enemy at the given position
    cout << "/V\\";
}

void eraseEnemy(int x, int y) // Pass x and y by reference so that the changes are reflected outside the function
{
    gotoxy(x, y);  // Erase the enemy at the given position
    cout << "   ";
    gotoxy(x, y + 1); // Erase the enemy at the given position
    cout << "   ";
    gotoxy(x, y + 2);  // Erase the enemy at the given position
    cout << "   ";
}

// Move Player
void movePlayer(int dx, int dy)
{
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX <= 0 || newX + 2 >= 146) // Check if the new position is within the horizontal bounds of the maze
        return;
    if (newY <= 0 || newY + 2 >= 54) // Check if the new position is within the vertical bounds of the maze
        return;

    if (dx == 1)
    {
        if (getCharAtxy(newX + 2, newY) == '#') // Check if the right side of the player collides with a inner wall
            return;
        if (getCharAtxy(newX + 2, newY + 1) == '#')
            return;
        if (getCharAtxy(newX + 2, newY + 2) == '#')
            return;
    }
    else if (dx == -1) // Check if the left side of the player collides with a inner wall
    {
        if (getCharAtxy(newX, newY) == '#')
            return;
        if (getCharAtxy(newX, newY + 1) == '#')
            return;
        if (getCharAtxy(newX, newY + 2) == '#')
            return;
    }
    else if (dy == 1) // Check if the bottom side of the player collides with a inner wall
    {
        if (getCharAtxy(newX, newY + 2) == '#')
            return;
        if (getCharAtxy(newX + 1, newY + 2) == '#')
            return;
        if (getCharAtxy(newX + 2, newY + 2) == '#')
            return;
    }
    else if (dy == -1) // Check if the top side of the player collides with a inner wall
    {
        if (getCharAtxy(newX, newY) == '#')
            return;
        if (getCharAtxy(newX + 1, newY) == '#')
            return;
        if (getCharAtxy(newX + 2, newY) == '#')
            return;
    }

    erasePlayer();
    playerX = newX;
    playerY = newY;
    drawPlayer();
}

// Move Enemey
void moveEnemy(int &x, int &y) // Pass x and y by reference so that the changes are reflected outside the function
{
    int dir = myRandom(4);// 0 = up, 1 = down, 2 = left, 3 = right
    int nx = x;
    int ny = y;

    if (dir == 0)  // Move up
        ny = ny - 1;
    else if (dir == 1) // Move down
        ny = ny + 1;
    else if (dir == 2) // Move left
        nx = nx - 1;
    else             // Move right
        nx = nx + 1;

    if (nx <= 0 || nx + 2 >= 146) // Check if the new position is within the horizontal bounds of the maze
        return;
    if (ny <= 0 || ny + 2 >= 54) // Check if the new position is within the vertical bounds of the maze
        return;

    if (dir == 0)  // Move up
    {
        if (getCharAtxy(nx, ny) == '#') // Check if the top side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx + 1, ny) == '#') // Check if the top side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx + 2, ny) == '#') // Check if the top side of the enemy collides with a inner wall
            return;
    }
    else if (dir == 1)  // Move down
    {
        if (getCharAtxy(nx, ny + 2) == '#') // Check if the bottom side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx + 1, ny + 2) == '#') // Check if the bottom side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx + 2, ny + 2) == '#')// Check if the bottom side of the enemy collides with a inner wall
            return;
    }
    else if (dir == 2)  // Move left
    {
        if (getCharAtxy(nx, ny) == '#') // Check if the left side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx, ny + 1) == '#')// Check if the left side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx, ny + 2) == '#')// Check if the left side of the enemy collides with a inner wall
            return;
    }
    else   // Move right
    {
        if (getCharAtxy(nx + 2, ny) == '#')// Check if the right side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx + 2, ny + 1) == '#')// Check if the right side of the enemy collides with a inner wall
            return;
        if (getCharAtxy(nx + 2, ny + 2) == '#')// Check if the right side of the enemy collides with a inner wall
            return;
    }

    eraseEnemy(x, y);
    x = nx; // Update the enemy's x-coordinate to the new position
    y = ny; // Update the enemy's y-coordinate to the new position
    drawEnemy(x, y);
}

// CheckingCollision
void checkCollision() 
{
    int pCenterX = playerX;   // Center of the player is at the top-left corner of the player body
    int pCenterY = playerY; // Center of the player is at the top-left corner of the player body

    if (pCenterX == enemy1X && pCenterY == enemy1Y) // Check if the player collides with enemy 1
        gameOver = 1;
    if (pCenterX == enemy2X && pCenterY == enemy2Y) // Check if the player collides with enemy 2
        gameOver = 1;
    if (pCenterX == enemy3X && pCenterY == enemy3Y) // Check if the player collides with enemy 3
        gameOver = 1;
}
