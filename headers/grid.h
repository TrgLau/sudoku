#ifndef GRID_H
#define GRID_H

#include "raylib.h"
#include "files.h"
#include <stdio.h>

typedef struct Grid {
    int rows;
    int cols;
    float cellSize;
    Vector2 position;
} Grid;

void UpdateGameButtons(GameSettings *settings, Rectangle *checkButton, Rectangle *newGridButton);

Grid InitGrid(int rows, int cols, int screenWidth, int screenHeight, float scale);

void DrawSudokuGrid(Grid *grid); 

void DrawNumberColumn(Grid *grid);

void DrawSudokuGridNumbers(Grid *grid, int sudoku[9][9], int initial[9][9]);

int GetNumberUnderMouse(Grid *grid);

bool GetGridCellUnderMouse(Grid *grid, int *row, int *col);

void GenerateNewGrid(GameSettings *s);

void RefreshLayout(GameSettings* settings,
                   Rectangle* btnSudoku,
                   Rectangle* btnSettings,
                   Rectangle* btnQuit,
                   Rectangle* checkButton,
                   Rectangle* newGridButton,
                   Grid* grid);

void RefreshSettingsMenu(GameSettings* settings, Rectangle* combo, Rectangle* back);

#endif 
