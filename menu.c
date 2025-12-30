#include "raylib.h"
#include "menu.h"
#include <stdio.h>

void DrawMenu(Rectangle *btnSudoku, Rectangle *btnSettings, Rectangle *btnQuit)
{
    
    
    
    ClearBackground(RAYWHITE);

    DrawRectangleRec(*btnSudoku, LIGHTGRAY);
    DrawText("Sudoku", btnSudoku->x + 30, btnSudoku->y + 8, 20, BLACK);

    DrawRectangleRec(*btnSettings, LIGHTGRAY);
    DrawText("Paramètres", btnSettings->x + 10, btnSettings->y + 8, 20, BLACK);

    DrawRectangleRec(*btnQuit, LIGHTGRAY);
    DrawText("Quitter", btnQuit->x + 40, btnQuit->y + 8, 20, BLACK);
}
