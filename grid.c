#include "grid.h"
#include "files.h"
#include "sudoku.h"

#include <stdio.h>
#include <string.h>

Color colors[9] = {
        RED, ORANGE, GOLD, GREEN, BLUE, VIOLET, PINK, BROWN, DARKGRAY
};

Grid InitGrid(int rows, int cols, int screenWidth, int screenHeight, float scale)
{
    Grid grid;
    grid.rows = rows;
    grid.cols = cols;

    float maxGridSize = (screenWidth < screenHeight ? screenWidth : screenHeight) * scale;
    grid.cellSize = maxGridSize / rows;

    grid.position.x = (screenWidth - (grid.cellSize * cols)) / 2.0f;
    grid.position.y = (screenHeight - (grid.cellSize * rows)) / 2.0f;

    return grid;
}

void DrawSudokuGrid(Grid *grid)
{

    for (int row = 0; row < grid->rows; row++)
    {
        for (int col = 0; col < grid->cols; col++)
        {
            float x = grid->position.x + col * grid->cellSize;
            float y = grid->position.y + row * grid->cellSize;
            DrawRectangleLines((int)x, (int)y, (int)grid->cellSize, (int)grid->cellSize, BLACK);
        }
    }

    Color blockColor = BLACK;
    int thickness = 3;      

    for (int i = 1; i < 3; i++)
    {
        float y = grid->position.y + i * 3 * grid->cellSize - thickness/2;
        DrawRectangle((int)grid->position.x, (int)y, (int)(grid->cols * grid->cellSize), thickness, blockColor);

        float x = grid->position.x + i * 3 * grid->cellSize - thickness/2;
        DrawRectangle((int)x, (int)grid->position.y, thickness, (int)(grid->rows * grid->cellSize), blockColor);
    }
}


void DrawNumberColumn(Grid *grid)
{

    float x = grid->position.x + grid->cols * grid->cellSize + 50; 
    float yStart = grid->position.y;

    for (int i = 0; i < 9; i++)
    {
        float y = yStart + i * grid->cellSize;
        DrawRectangleLines((int)x, (int)y, (int)grid->cellSize, (int)grid->cellSize, DARKGRAY);

        char numText[2];
        snprintf(numText, sizeof(numText), "%d", i + 1);

        int fontSize = (int)(grid->cellSize * 0.6f);
        Vector2 textSize = MeasureTextEx(GetFontDefault(), numText, fontSize, 0);

        DrawText(numText,
                 (int)(x + (grid->cellSize - textSize.x)/2),
                 (int)(y + (grid->cellSize - textSize.y)/2),
                 fontSize,
                 colors[i]);
    }
}

void DrawSudokuGridNumbers(Grid *grid, int sudoku[9][9], int initial[9][9])
{
    Color colors[9] = { RED, ORANGE, GOLD, GREEN, BLUE, VIOLET, PINK, BROWN, DARKGRAY };

    for (int row = 0; row < grid->rows; row++)
    {
        for (int col = 0; col < grid->cols; col++)
        {
            int val = sudoku[row][col];
            if (val == 0) continue;

            float x = grid->position.x + col * grid->cellSize;
            float y = grid->position.y + row * grid->cellSize;

            if (initial[row][col] == 0)
                DrawRectangle((int)x, (int)y, (int)grid->cellSize, (int)grid->cellSize, LIGHTGRAY);

            char numText[2];
            snprintf(numText, sizeof(numText), "%d", val);

            int fontSize = (int)(grid->cellSize * 0.6f);
            Vector2 textSize = MeasureTextEx(GetFontDefault(), numText, fontSize, 0);

            DrawText(numText,
                     (int)(x + (grid->cellSize - textSize.x)/2),
                     (int)(y + (grid->cellSize - textSize.y)/2),
                     fontSize,
                     colors[val - 1]);
        }
    }
}

int GetNumberUnderMouse(Grid *grid)
{
    float x = grid->position.x + grid->cols * grid->cellSize + 50;
    float yStart = grid->position.y;

    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 9; i++)
    {
        float y = yStart + i * grid->cellSize;
        if (mouse.x >= x && mouse.x <= x + grid->cellSize &&
            mouse.y >= y && mouse.y <= y + grid->cellSize)
        {
            return i + 1;
        }
    }
    return -1;
}

bool GetGridCellUnderMouse(Grid *grid, int *row, int *col)
{
    Vector2 mouse = GetMousePosition();
    if (mouse.x < grid->position.x || mouse.x > grid->position.x + grid->cols * grid->cellSize ||
        mouse.y < grid->position.y || mouse.y > grid->position.y + grid->rows * grid->cellSize)
        return false;

    *col = (int)((mouse.x - grid->position.x) / grid->cellSize);
    *row = (int)((mouse.y - grid->position.y) / grid->cellSize);
    return true;
}

void GenerateNewGrid(GameSettings *s)
{
    memset(s->sudokuGrid, 0, sizeof(s->sudokuGrid));

    bool ok = false;
    for (int i = 0; i < 1000 && !ok; i++)
    {
        random_first_row(s->sudokuGrid);
        ok = create_grid(s->sudokuGrid);
    }

    make_holes(s->sudokuGrid, s->holes);

    memcpy(s->initialGrid, s->sudokuGrid, sizeof(s->sudokuGrid));
    memcpy(s->solutionGrid, s->sudokuGrid, sizeof(s->sudokuGrid));
    create_grid(s->solutionGrid);

    s->hasSavedGame = 1;
}

void RefreshSettingsMenu(GameSettings* settings, Rectangle* combo, Rectangle* back)
{
    *combo = (Rectangle){settings->screenWidth/2 - 100, settings->screenHeight/3, 200, 30};
    *back  = (Rectangle){settings->screenWidth/2 - 100, settings->screenHeight - 100, 200, 40};
}

void RefreshLayout(GameSettings* settings,
                   Rectangle* btnSudoku,
                   Rectangle* btnSettings,
                   Rectangle* btnQuit,
                   Rectangle* checkButton,
                   Rectangle* newGridButton,
                   Grid* grid)
{
    int w = settings->screenWidth;
    int h = settings->screenHeight;

    
    btnSudoku->width  = 200; btnSudoku->height = 50; btnSudoku->x = w/2 - 100; btnSudoku->y = 150;
    btnSettings->width = 200; btnSettings->height = 50; btnSettings->x = w/2 - 100; btnSettings->y = 220;
    btnQuit->width = 200; btnQuit->height = 50; btnQuit->x = w/2 - 100; btnQuit->y = h - 100;

    
    UpdateGameButtons(settings, checkButton, newGridButton);

    
    if (grid)
    {
        *grid = InitGrid(9, 9, w, h - 60, 0.7f);
    }
}

void UpdateGameButtons(GameSettings *settings, Rectangle *checkButton, Rectangle *newGridButton)
{
    *checkButton = (Rectangle){settings->screenWidth/2 - 60,
                               settings->screenHeight - 40, 120, 30};
    *newGridButton = (Rectangle){20, settings->screenHeight - 40, 160, 30};
}
