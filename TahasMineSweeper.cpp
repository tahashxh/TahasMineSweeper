#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")

#include <iostream>
#include "raylib.h"
#include <math.h>
#include <ctime>
#include <fstream>

using namespace std;

bool isGameLoaded = false;



bool firstClickDone = false;


struct Cell
{
    bool isMine;
    bool isFlagged;
    int nCount;
    bool isOpen;
};

int rows;
int cols;
int noOfMines;

int openedCellsCount = 0;

time_t gameStartTime;

Cell** grid;


Sound clickSound;
Sound flagSound;
Sound boomSound;
Sound winSound;

Music bgMusic;

Font bodyFont;
Texture2D tileTexture;


Color bgColor = { 33, 30, 27, 255 };

Color panelColor = { 48, 44, 40, 255 };

Color mainText = { 237, 231, 220, 255 };

Color mutedText = { 156, 148, 136, 255 };

Color yellowHeading = { 214, 178, 94, 255 };

Color blueAccent = { 65, 105, 225, 255 };

Color redAccent = { 214, 106, 88, 255 };

Color greenAccent = { 143, 178, 122, 255 };

Color openTile = { 224, 217, 202, 255 };

Color borderTile = { 74, 68, 60, 255 };

Color whitePure = { 250, 248, 244, 255 };

Color blackElement = { 32, 29, 26, 255 };

Color colorHover = { 255, 250, 240, 90 };

Color colorError = { 214, 106, 88, 90 };


Color colorTwo = { 143, 178, 122, 255 };

Color colorFour = { 139, 118, 168, 255 };

Color colorFive = { 176, 108, 74, 255 };

Color colorMax = { 168, 122, 146, 255 };


void myDrawText(Font font, const char* text, int x, int y, int fontSize, Color color)
{
    Vector2 pos;
    pos.x = (float)x;
    pos.y = (float)y;

    DrawTextEx(font, text, pos, (float)fontSize, 1.0f, color);
}


void drawCenteredText(Font font, const char* text, int y, int fontSize, Color color, int scrnW)
{
    float tWidth = MeasureTextEx(font, text, (float)fontSize, 1.0f).x;

    Vector2 pos;
    pos.x = (scrnW - tWidth) / 2.0f;
    pos.y = (float)y;

    DrawTextEx(font, text, pos, (float)fontSize, 1.0f, color);
}


void startTimer()
{
    gameStartTime = time(0);
}


int getElapsedTime()
{
    time_t currentTime = time(0);

    return currentTime - gameStartTime;
}


bool isInputAvailable()
{
    return false;
}


bool loadGame()
{
    ifstream rdr("savedgame.bin", ios::binary);

    if (!rdr)
    {
        return false;
    }

    rdr.read((char*)&rows, sizeof(rows));

    rdr.read((char*)&cols, sizeof(cols));

    rdr.read((char*)&noOfMines, sizeof(noOfMines));

    rdr.read((char*)&openedCellsCount, sizeof(openedCellsCount));


    int elapsed;

    rdr.read((char*)&elapsed, sizeof(elapsed));

    gameStartTime = time(0) - elapsed;


    grid = new Cell * [rows];

    for (int i = 0; i < rows; i++)
    {
        grid[i] = new Cell[cols];

        for (int j = 0; j < cols; j++)
        {
            rdr.read((char*)&grid[i][j], sizeof(Cell));
        }
    }

    rdr.close();

    return true;
}


void saveGame()
{
    ofstream writer("savedgame.bin", ios::binary);


    writer.write((char*)&rows, sizeof(rows));

    writer.write((char*)&cols, sizeof(cols));

    writer.write((char*)&noOfMines, sizeof(noOfMines));

    writer.write((char*)&openedCellsCount, sizeof(openedCellsCount));


    int elapsed = getElapsedTime();

    writer.write((char*)&elapsed, sizeof(elapsed));


    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            writer.write((char*)&grid[i][j], sizeof(Cell));
        }
    }

    writer.close();
}


int getHighScore()
{
    ifstream rdr("highscore.txt");

    int hs = 9999;

    if (rdr)
    {
        rdr >> hs;

        rdr.close();
    }

    return hs;
}


void saveHighScore(int timeElapsed)
{
    int currentHigh = 9999;

    ifstream rdr("highscore.txt");

    if (rdr)
    {
        rdr >> currentHigh;

        rdr.close();
    }

    if (timeElapsed < currentHigh)
    {
        ofstream wtr("highscore.txt");

        wtr << timeElapsed;

        wtr.close();
    }
}


void createGrid(int level)
{
    if (level == 4)
    {
        if (loadGame() == true)
        {
            isGameLoaded = true;

            return;
        }
        else
        {
            level = 1;
        }
    }

    if (level == 1)
    {
        rows = 9;

        cols = 9;

        noOfMines = 10;
    }
    else if (level == 2)
    {
        rows = 16;

        cols = 16;

        noOfMines = 40;
    }
    else if (level == 3)
    {
        rows = 16;

        cols = 30;

        noOfMines = 99;
    }
    else
    {
        rows = 9;

        cols = 9;

        noOfMines = 10;
    }

    grid = new Cell * [rows];

    for (int i = 0; i < rows; i++)
    {
        grid[i] = new Cell[cols];
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            grid[i][j].isMine = false;

            grid[i][j].isFlagged = false;

            grid[i][j].nCount = 0;

            grid[i][j].isOpen = false;
        }
    }
}


void destroyGrid()
{
    for (int i = 0; i < rows; i++)
    {
        delete[] grid[i];
    }

    delete[] grid;

    grid = nullptr;
}


void placeMines(int excludeR, int excludeC)
{
    int mCount = 0;

    while (mCount < noOfMines)
    {
        int r = GetRandomValue(0, rows - 1);

        int c = GetRandomValue(0, cols - 1);


        if (grid[r][c].isMine == false)
        {
            if (r == excludeR && c == excludeC)
            {
                continue;
            }

            grid[r][c].isMine = true;

            mCount++;
        }
    }
}


bool isValidCell(int r, int c)
{
    if (r < 0 or r >= rows or c < 0 or c >= cols)
    {
        return false;
    }

    return true;
}


void updateNeighborCounts()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (grid[i][j].isMine == true)
            {
                for (int r = i - 1; r <= i + 1; r++)
                {
                    for (int c = j - 1; c <= j + 1; c++)
                    {
                        if (r == i && c == j)
                        {
                            continue;
                        }

                        if (isValidCell(r, c) == true && grid[r][c].isMine == false)
                        {
                            grid[r][c].nCount++;
                        }
                    }
                }
            }
        }
    }
}


struct Coordinate
{
    int row;

    int col;
};


void cascadeOpenCells(int startRow, int startCol)
{
    int capacity = 10;

    Coordinate* pendingList = new Coordinate[capacity];

    int head = 0;

    int tail = 0;


    pendingList[tail].row = startRow;

    pendingList[tail].col = startCol;

    tail++;


    while (head < tail)
    {
        int currRow = pendingList[head].row;

        int currCol = pendingList[head].col;

        head++;


        if (grid[currRow][currCol].nCount == 0)
        {
            for (int rOffset = -1; rOffset <= 1; rOffset++)
            {
                for (int cOffset = -1; cOffset <= 1; cOffset++)
                {
                    if (rOffset == 0 && cOffset == 0)
                    {
                        continue;
                    }

                    int nRow = currRow + rOffset;

                    int nCol = currCol + cOffset;


                    if (isValidCell(nRow, nCol) == true)
                    {
                        if (grid[nRow][nCol].isOpen == false && grid[nRow][nCol].isFlagged == false && grid[nRow][nCol].isMine == false)
                        {
                            grid[nRow][nCol].isOpen = true;

                            openedCellsCount++;


                            if (tail == capacity)
                            {
                                int newCapacity = capacity * 2;

                                Coordinate* newList = new Coordinate[newCapacity];


                                for (int i = head; i < tail; i++)
                                {
                                    newList[i - head].row = pendingList[i].row;

                                    newList[i - head].col = pendingList[i].col;
                                }

                                delete[] pendingList;

                                pendingList = newList;


                                tail = tail - head;

                                head = 0;

                                capacity = newCapacity;
                            }

                            pendingList[tail].row = nRow;

                            pendingList[tail].col = nCol;

                            tail++;
                        }
                    }
                }
            }
        }
    }

    delete[] pendingList;
}


void openCell(int r, int c)
{
    if (grid[r][c].isFlagged == true || grid[r][c].isOpen == true)
    {
        return;
    }

    grid[r][c].isOpen = true;

    openedCellsCount++;


    if (grid[r][c].nCount == 0 && grid[r][c].isMine == false)
    {
        cascadeOpenCells(r, c);
    }
}


void chordClick(int r, int c)
{
    if (grid[r][c].isOpen == false || grid[r][c].nCount == 0)
    {
        return;
    }


    int flagCount = 0;

    for (int rOffset = -1; rOffset <= 1; rOffset++)
    {
        for (int cOffset = -1; cOffset <= 1; cOffset++)
        {
            int nRow = r + rOffset;

            int nCol = c + cOffset;


            if (isValidCell(nRow, nCol) == true && grid[nRow][nCol].isFlagged == true)
            {
                flagCount++;
            }
        }
    }

    if (flagCount == grid[r][c].nCount)
    {
        for (int rOffset = -1; rOffset <= 1; rOffset++)
        {
            for (int cOffset = -1; cOffset <= 1; cOffset++)
            {
                int nRow = r + rOffset;

                int nCol = c + cOffset;


                if (isValidCell(nRow, nCol) == true && grid[nRow][nCol].isFlagged == false && grid[nRow][nCol].isOpen == false)
                {
                    if (grid[nRow][nCol].isMine == true)
                    {
                        grid[nRow][nCol].isOpen = true;
                    }
                    else
                    {
                        openCell(nRow, nCol);
                    }
                }
            }
        }
    }
}


bool checkWinCondition()
{
    int totalSafeCells = (rows * cols) - noOfMines;

    if (openedCellsCount == totalSafeCells)
    {
        return true;
    }

    return false;
}


void toggleFlag(int r, int c)
{
    if (grid[r][c].isOpen == true)
    {
        return;
    }

    if (grid[r][c].isFlagged == true)
    {
        grid[r][c].isFlagged = false;
    }
    else
    {
        grid[r][c].isFlagged = true;
    }
}


void displayGrid(int offX, int offY, bool isGameOver, int mouse_X, int mouse_Y)
{
    DrawRectangle(offX - 6, offY - 6, cols * 30 + 12, rows * 30 + 12, panelColor);

    int hovC = -1;

    int hovR = -1;


    if (mouse_X >= offX && mouse_X < offX + cols * 30)
    {
        hovC = (mouse_X - offX) / 30;
    }

    if (mouse_Y >= offY && mouse_Y < offY + rows * 30)
    {
        hovR = (mouse_Y - offY) / 30;
    }


    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int x = offX + j * 30;

            int y = offY + i * 30;


            if (grid[i][j].isOpen == false)
            {
                Rectangle source;
                source.x = 0.0f;
                source.y = 0.0f;
                source.width = (float)tileTexture.width;
                source.height = (float)tileTexture.height;

                Rectangle dest;
                dest.x = (float)x;
                dest.y = (float)y;
                dest.width = 30.0f;
                dest.height = 30.0f;

                Vector2 origin;
                origin.x = 0.0f;
                origin.y = 0.0f;

                DrawTexturePro(tileTexture, source, dest, origin, 0.0f, whitePure);


                if (i == hovR && j == hovC && isGameOver == false)
                {
                    DrawRectangle(x, y, 30, 30, colorHover);
                }


                if (isGameOver == true && grid[i][j].isFlagged == true && grid[i][j].isMine == false)
                {
                    DrawRectangle(x, y, 30, 30, colorError);

                    DrawRectangle(x + 10, y + 6, 2, 16, blackElement);


                    Vector2 pt1;
                    pt1.x = (float)(x + 12);
                    pt1.y = (float)(y + 6);

                    Vector2 pt2;
                    pt2.x = (float)(x + 12);
                    pt2.y = (float)(y + 14);

                    Vector2 pt3;
                    pt3.x = (float)(x + 22);
                    pt3.y = (float)(y + 10);

                    DrawTriangle(pt1, pt2, pt3, redAccent);
                }
                else if (grid[i][j].isFlagged == true)
                {
                    DrawRectangle(x + 10, y + 6, 2, 16, blackElement);


                    Vector2 pt1;
                    pt1.x = (float)(x + 12);
                    pt1.y = (float)(y + 6);

                    Vector2 pt2;
                    pt2.x = (float)(x + 12);
                    pt2.y = (float)(y + 14);

                    Vector2 pt3;
                    pt3.x = (float)(x + 22);
                    pt3.y = (float)(y + 10);

                    DrawTriangle(pt1, pt2, pt3, redAccent);
                }
            }
            else
            {
                DrawRectangle(x, y, 30, 30, openTile);

                DrawRectangleLines(x, y, 30, 30, borderTile);


                if (grid[i][j].isMine == true)
                {
                    DrawCircle(x + 15, y + 15, 8, blackElement);

                    DrawLine(x + 15, y + 15, x + 22, y + 8, redAccent);
                }
                else if (grid[i][j].nCount > 0)
                {
                    Color numColor = blueAccent;


                    if (grid[i][j].nCount == 2)
                    {
                        numColor = colorTwo;
                    }
                    else if (grid[i][j].nCount == 3)
                    {
                        numColor = redAccent;
                    }
                    else if (grid[i][j].nCount == 4)
                    {
                        numColor = colorFour;
                    }
                    else if (grid[i][j].nCount == 5)
                    {
                        numColor = colorFive;
                    }
                    else if (grid[i][j].nCount > 5)
                    {
                        numColor = colorMax;
                    }


                    myDrawText(bodyFont, TextFormat("%d", grid[i][j].nCount), x + 8, y + 4, 24, numColor);
                }
            }
        }
    }
}


void resetGame()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            grid[i][j].isMine = false;

            grid[i][j].isFlagged = false;

            grid[i][j].nCount = 0;

            grid[i][j].isOpen = false;
        }
    }

    openedCellsCount = 0;

    firstClickDone = false;

    startTimer();
}


int runGameLoop()
{
    bool gameOver = false;

    bool gameWon = false;

    int revealR = 0;

    int revealC = 0;


    if (isGameLoaded == false)
    {
        startTimer();
    }

    while (WindowShouldClose() == false)
    {
        UpdateMusicStream(bgMusic);

        int scrnW = GetScreenWidth();

        int scrnH = GetScreenHeight();


        int gridOffsetX = (scrnW - (cols * 30)) / 2;

        int gridOffsetY = (scrnH - (rows * 30)) / 2;


        if (gameOver == true)
        {
            bool foundThisFrame = false;

            while (revealR < rows && foundThisFrame == false)
            {
                if (grid[revealR][revealC].isMine == true && grid[revealR][revealC].isOpen == false && grid[revealR][revealC].isFlagged == false)
                {
                    grid[revealR][revealC].isOpen = true;

                    foundThisFrame = true;
                }

                revealC++;

                if (revealC >= cols)
                {
                    revealC = 0;

                    revealR++;
                }
            }
        }

        BeginDrawing();

        ClearBackground(bgColor);


        int leftPanelX = 60;

        myDrawText(bodyFont, "RULES", leftPanelX, gridOffsetY - 15, 36, mainText);

        DrawRectangle(leftPanelX, gridOffsetY + 30, 200, 3, panelColor);

        myDrawText(bodyFont, "1. Click a safe tile\n   to reveal it.", leftPanelX, gridOffsetY + 55, 22, mutedText);

        myDrawText(bodyFont, "2. The number shows\n   how many mines\n   touch that tile.", leftPanelX, gridOffsetY + 125, 22, mutedText);

        myDrawText(bodyFont, "3. Flag all mines\n   and open all safe\n   spaces to win!", leftPanelX, gridOffsetY + 225, 22, mutedText);

        myDrawText(bodyFont, "4. Do NOT click\n   a mine!", leftPanelX, gridOffsetY + 325, 22, redAccent);


        int rightPanelX = scrnW - 360;

        myDrawText(bodyFont, "CONTROLS", rightPanelX, gridOffsetY - 15, 36, mainText);

        DrawRectangle(rightPanelX, gridOffsetY + 30, 220, 3, panelColor);

        myDrawText(bodyFont, "[Left Click]", rightPanelX, gridOffsetY + 55, 24, yellowHeading);

        myDrawText(bodyFont, "Reveal a Tile", rightPanelX, gridOffsetY + 85, 22, mutedText);

        myDrawText(bodyFont, "[Right Click]", rightPanelX, gridOffsetY + 135, 24, yellowHeading);

        myDrawText(bodyFont, "Place/Remove Flag", rightPanelX, gridOffsetY + 165, 22, mutedText);

        myDrawText(bodyFont, "[Left Click Number]", rightPanelX, gridOffsetY + 215, 24, yellowHeading);

        myDrawText(bodyFont, "Chord Reveal", rightPanelX, gridOffsetY + 245, 22, mutedText);

        myDrawText(bodyFont, "[ S ] Key", rightPanelX, gridOffsetY + 305, 24, yellowHeading);

        myDrawText(bodyFont, "Save and Quit", rightPanelX, gridOffsetY + 335, 22, mutedText);

        myDrawText(bodyFont, "[ R ] Key", rightPanelX, gridOffsetY + 395, 24, yellowHeading);

        myDrawText(bodyFont, "Restart Game", rightPanelX, gridOffsetY + 425, 22, mutedText);

        myDrawText(bodyFont, "[ M ] Key", rightPanelX, gridOffsetY + 485, 24, yellowHeading);

        myDrawText(bodyFont, "Main Menu", rightPanelX, gridOffsetY + 515, 22, mutedText);


        if (gameOver == false && gameWon == false)
        {
            const char* safeText = TextFormat("Safe Areas Found: %d / %d", openedCellsCount, (rows * cols) - noOfMines);

            drawCenteredText(bodyFont, safeText, gridOffsetY - 85, 28, yellowHeading, scrnW);


            const char* timeText = TextFormat("Time: %ds", getElapsedTime());

            drawCenteredText(bodyFont, timeText, gridOffsetY - 45, 28, yellowHeading, scrnW);
        }
        else if (gameOver == true)
        {
            drawCenteredText(bodyFont, "GAME OVER! Press 'R' to Restart", gridOffsetY - 75, 46, redAccent, scrnW);
        }
        else if (gameWon == true)
        {
            drawCenteredText(bodyFont, "YOU WIN! Press 'R' to Restart", gridOffsetY - 75, 46, greenAccent, scrnW);
        }


        displayGrid(gridOffsetX, gridOffsetY, gameOver, GetMouseX(), GetMouseY());


        if (IsKeyPressed(KEY_R))
        {
            resetGame();

            gameOver = false;

            gameWon = false;

            revealR = 0;

            revealC = 0;

            PlaySound(clickSound);
        }

        if (IsKeyPressed(KEY_M))
        {
            return 1;
        }

        if (gameOver == false && gameWon == false)
        {
            if (IsKeyPressed(KEY_S))
            {
                saveGame();

                return 0;
            }

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                int mouseX = GetMouseX();

                int mouseY = GetMouseY();

                if (mouseX >= gridOffsetX && mouseX < gridOffsetX + (cols * 30) && mouseY >= gridOffsetY && mouseY < gridOffsetY + (rows * 30))
                {
                    int c = (mouseX - gridOffsetX) / 30;

                    int r = (mouseY - gridOffsetY) / 30;

                    if (isValidCell(r, c) == true && grid[r][c].isFlagged == false)
                    {
                        if (firstClickDone == false)
                        {
                            placeMines(r, c);

                            updateNeighborCounts();

                            firstClickDone = true;
                        }

                        if (grid[r][c].isOpen == true && grid[r][c].nCount > 0)
                        {
                            chordClick(r, c);

                            PlaySound(clickSound);


                            for (int i = 0; i < rows; i++)
                            {
                                for (int j = 0; j < cols; j++)
                                {
                                    if (grid[i][j].isOpen == true && grid[i][j].isMine == true)
                                    {
                                        gameOver = true;
                                    }
                                }
                            }

                            if (gameOver == true)
                            {
                                PlaySound(boomSound);
                            }
                        }
                        else if (grid[r][c].isMine == true)
                        {
                            grid[r][c].isOpen = true;

                            remove("savedgame.bin");

                            gameOver = true;

                            PlaySound(boomSound);
                        }
                        else
                        {
                            openCell(r, c);

                            PlaySound(clickSound);
                        }

                        if (checkWinCondition() == true && gameOver == false)
                        {
                            saveHighScore(getElapsedTime());

                            remove("savedgame.bin");

                            gameWon = true;

                            PlaySound(winSound);
                        }
                    }
                }
            }
            else if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
            {
                int mouseX = GetMouseX();

                int mouseY = GetMouseY();

                if (mouseX >= gridOffsetX && mouseX < gridOffsetX + (cols * 30) && mouseY >= gridOffsetY && mouseY < gridOffsetY + (rows * 30))
                {
                    int c = (mouseX - gridOffsetX) / 30;

                    int r = (mouseY - gridOffsetY) / 30;

                    if (isValidCell(r, c) == true)
                    {
                        toggleFlag(r, c);

                        PlaySound(flagSound);
                    }
                }
            }
        }

        EndDrawing();
    }

    return 0;
}


int main()
{
    srand(time(0));

    SetConfigFlags(FLAG_WINDOW_MAXIMIZED | FLAG_WINDOW_RESIZABLE);

    InitWindow(1280, 720, "Taha's Minesweeper");

    InitAudioDevice();

    SetTargetFPS(60);


    bodyFont = LoadFont("font2.ttf");

    tileTexture = LoadTexture("tile.png");


    clickSound = LoadSound("click.wav");

    flagSound = LoadSound("flag.wav");

    boomSound = LoadSound("explosion.wav");

    winSound = LoadSound("win.wav");


    bgMusic = LoadMusicStream("bgm.mp3");

    SetMusicVolume(bgMusic, 0.4f);

    PlayMusicStream(bgMusic);


    while (WindowShouldClose() == false)
    {
        int selectedLevel = 0;

        int highScore = getHighScore();


        while (WindowShouldClose() == false && selectedLevel == 0)
        {
            UpdateMusicStream(bgMusic);


            int scrnW = GetScreenWidth();

            int scrnH = GetScreenHeight();

            int menuY = scrnH / 2 - 250;


            BeginDrawing();

            ClearBackground(bgColor);


            drawCenteredText(bodyFont, "Taha's Minesweeper", menuY, 60, yellowHeading, scrnW);


            if (highScore != 9999)
            {
                const char* scoreText = TextFormat("CURRENT BEST TIME: %d Seconds", highScore);

                drawCenteredText(bodyFont, scoreText, menuY + 80, 24, greenAccent, scrnW);
            }

            drawCenteredText(bodyFont, "Select Difficulty Level:", menuY + 160, 32, mainText, scrnW);

            drawCenteredText(bodyFont, "Press 1 - Easy   (9x9, 10 Mines)", menuY + 220, 26, mutedText, scrnW);

            drawCenteredText(bodyFont, "Press 2 - Medium (16x16, 40 Mines)", menuY + 270, 26, mutedText, scrnW);

            drawCenteredText(bodyFont, "Press 3 - Hard   (16x30, 99 Mines)", menuY + 320, 26, mutedText, scrnW);

            drawCenteredText(bodyFont, "Press 4 - Load Saved Game", menuY + 390, 26, yellowHeading, scrnW);


            if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1))
            {
                selectedLevel = 1;
            }

            if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2))
            {
                selectedLevel = 2;
            }

            if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3))
            {
                selectedLevel = 3;
            }

            if (IsKeyPressed(KEY_FOUR) || IsKeyPressed(KEY_KP_4))
            {
                selectedLevel = 4;
            }

            EndDrawing();
        }

        if (selectedLevel == 0)
        {
            break;
        }

        createGrid(selectedLevel);


        if (isGameLoaded == true)
        {
            firstClickDone = true;
        }

        int action = runGameLoop();

        destroyGrid();

        isGameLoaded = false;

        firstClickDone = false;

        openedCellsCount = 0;


        if (action == 0)
        {
            break;
        }
    }


    UnloadFont(bodyFont);

    UnloadTexture(tileTexture);


    UnloadSound(clickSound);

    UnloadSound(flagSound);

    UnloadSound(boomSound);

    UnloadSound(winSound);

    UnloadMusicStream(bgMusic);

    CloseAudioDevice();

    CloseWindow();


    return 0;
}