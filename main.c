#include "raylib.h"
#include "grid.h"
#include "sudoku.h"
#include "menu.h"
#include "files.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TITLE "Sudoku"



typedef struct {
    int w;
    int h;
} Resolution;

static Resolution resolutions[] = {
    {800, 600},
    {1024, 768},
    {1280, 720},
    {1600, 900},
    {1920, 1080}
};

#define RES_COUNT (sizeof(resolutions)/sizeof(resolutions[0]))

typedef enum {
    DIFFICULTY_EASY = 0,
    DIFFICULTY_NORMAL = 1,
    DIFFICULTY_HARD = 2
} Difficulty;

static const char* difficultyNames[] = {"Facile", "Normal", "Difficile"};
static const int difficultyHoles[] = {25, 35, 50};
#define DIFFICULTY_COUNT (sizeof(difficultyNames)/sizeof(difficultyNames[0]))

typedef enum {
    MENU_MAIN,
    MENU_SETTINGS,
    MENU_GAME
} MenuState;






int main(void)
{
    GameSettings settings;
    initialize(&settings);

    InitWindow(settings.screenWidth, settings.screenHeight, settings.title);
    SetTargetFPS(60);
    SetExitKey(0);

    MenuState menuState = MENU_MAIN;
    bool shouldClose = false;

    Rectangle btnSudoku, btnSettings, btnQuit;
    bool comboOpen = false;
    bool difficultyComboOpen = false;
    int selectedRes = 0;
    int selectedDifficulty = settings.difficulty;
    
    
    if (selectedDifficulty >= 0 && selectedDifficulty < DIFFICULTY_COUNT)
    {
        settings.holes = difficultyHoles[selectedDifficulty];
    }

    for (unsigned long long i = 0; i < RES_COUNT; i++)
    {
        if (resolutions[i].w == settings.screenWidth &&
            resolutions[i].h == settings.screenHeight)
        {
            selectedRes = i;
            break;
        }
    }

    Grid grid;
    bool gameInitialized = false;
    int draggedNumber = -1;
    Rectangle checkButton;
    Rectangle newGridButton;
    const char* checkMessage = NULL;
    float checkMessageTimer = 0.0f;

    RefreshLayout(&settings,
                  &btnSudoku, &btnSettings, &btnQuit,
                  &checkButton, &newGridButton,
                  NULL);

    while (!WindowShouldClose())
    {
        
        if (IsWindowResized())
        {
            settings.screenWidth = GetScreenWidth();
            settings.screenHeight = GetScreenHeight();
            
            RefreshLayout(&settings,
                          &btnSudoku, &btnSettings, &btnQuit,
                          &checkButton, &newGridButton,
                          gameInitialized ? &grid : NULL);
        }

        Vector2 mouse = GetMousePosition();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        
        if (menuState == MENU_MAIN)
        {
            DrawMenu(&btnSudoku, &btnSettings, &btnQuit);

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(mouse, btnSudoku))
            {
                menuState = MENU_GAME;
            }

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(mouse, btnSettings))
            {
                menuState = MENU_SETTINGS;
            }

            if ((IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(mouse, btnQuit)) ||
                IsKeyPressed(KEY_ESCAPE))
            {
                shouldClose = true;
            }
        }

        
        else if (menuState == MENU_SETTINGS)
        {
            
            const char* titleText = "Paramètres";
            int fontSize = 30;
            int textWidth = MeasureText(titleText, fontSize);
            int textX = settings.screenWidth / 2 - textWidth / 2;
            int textY = settings.screenHeight / 10;
            DrawText(titleText, textX, textY, fontSize, BLACK);

            
            
            Rectangle combo = {settings.screenWidth / 2 - 220, settings.screenHeight / 3, 200, 30};
            DrawRectangleRec(combo, LIGHTGRAY);

            char resText[32];
            snprintf(resText, sizeof(resText), "%dx%d",
                     resolutions[selectedRes].w, resolutions[selectedRes].h);
            DrawText(resText, combo.x + 10, combo.y + 7, 16, BLACK);

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(mouse, combo))
            {
                comboOpen = !comboOpen;
                difficultyComboOpen = false;
            }

            if (comboOpen)
            {
                for (unsigned long long i = 0; i < RES_COUNT; i++)
                {
                    Rectangle item = {combo.x, combo.y + (i + 1) * combo.height, combo.width, combo.height};
                    DrawRectangleRec(item, i == (unsigned long long)selectedRes ? GRAY : LIGHTGRAY);

                    char txt[32];
                    snprintf(txt, sizeof(txt), "%dx%d", resolutions[i].w, resolutions[i].h);
                    DrawText(txt, item.x + 10, item.y + 7, 16, BLACK);

                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                        CheckCollisionPointRec(mouse, item))
                    {
                        selectedRes = i;
                        comboOpen = false;

                        settings.screenWidth  = resolutions[i].w;
                        settings.screenHeight = resolutions[i].h;
                        SetWindowSize(settings.screenWidth, settings.screenHeight);

                        RefreshLayout(&settings,
                                      &btnSudoku, &btnSettings, &btnQuit,
                                      &checkButton, &newGridButton,
                                      &grid);
                    }
                }
            }

            
            Rectangle difficultyCombo = {settings.screenWidth / 2 + 20, settings.screenHeight / 3, 200, 30};
            DrawRectangleRec(difficultyCombo, LIGHTGRAY);
            DrawText(difficultyNames[selectedDifficulty], difficultyCombo.x + 10, difficultyCombo.y + 7, 16, BLACK);

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(mouse, difficultyCombo))
            {
                difficultyComboOpen = !difficultyComboOpen;
                comboOpen = false;
            }

            if (difficultyComboOpen)
            {
                for (unsigned long long i = 0; i < DIFFICULTY_COUNT; i++)
                {
                    Rectangle item = {difficultyCombo.x, difficultyCombo.y + (i + 1) * difficultyCombo.height, difficultyCombo.width, difficultyCombo.height};
                    DrawRectangleRec(item, i == (unsigned long long)selectedDifficulty ? GRAY : LIGHTGRAY);
                    DrawText(difficultyNames[i], item.x + 10, item.y + 7, 16, BLACK);

                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                        CheckCollisionPointRec(mouse, item))
                    {
                        selectedDifficulty = i;
                        difficultyComboOpen = false;
                        settings.difficulty = i;
                        settings.holes = difficultyHoles[i];
                    }
                }
            }

            
            Rectangle back = {settings.screenWidth / 2 - 100, settings.screenHeight - 100, 200, 40};
            DrawRectangleRec(back, LIGHTGRAY);
            DrawText("Retour", back.x + 60, back.y + 10, 20, BLACK);

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(mouse, back))
            {
                comboOpen = false;
                menuState = MENU_MAIN;
            }

            if (IsKeyPressed(KEY_ESCAPE))
            {
                comboOpen = false;
                difficultyComboOpen = false;
                menuState = MENU_MAIN;
            }
        }

        
        else if (menuState == MENU_GAME)
        {
            if (IsKeyPressed(KEY_ESCAPE))
                menuState = MENU_MAIN;

            if (!gameInitialized)
            {
                if (!settings.hasSavedGame)
                {
                    srand(time(NULL));
                    bool ok = false;
                    for (int t = 0; t < 1000 && !ok; t++)
                    {
                        memset(settings.sudokuGrid, 0, sizeof(settings.sudokuGrid));
                        random_first_row(settings.sudokuGrid);
                        ok = create_grid(settings.sudokuGrid);
                    }
                    make_holes(settings.sudokuGrid, settings.holes);
                    memcpy(settings.initialGrid, settings.sudokuGrid, sizeof(settings.sudokuGrid));
                    memcpy(settings.solutionGrid, settings.sudokuGrid, sizeof(settings.sudokuGrid));
                    create_grid(settings.solutionGrid);
                }

                grid = InitGrid(9, 9, settings.screenWidth, settings.screenHeight - 60, 0.7f);
                UpdateGameButtons(&settings, &checkButton, &newGridButton);

                gameInitialized = true;
            }

            DrawSudokuGrid(&grid);
            DrawSudokuGridNumbers(&grid, settings.sudokuGrid, settings.initialGrid);
            DrawNumberColumn(&grid);

            if (draggedNumber == -1 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                int n = GetNumberUnderMouse(&grid);
                if (n != -1) draggedNumber = n;
            }

            if (draggedNumber != -1 && IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
            {
                int r, c;
                if (GetGridCellUnderMouse(&grid, &r, &c))
                {
                    if (settings.initialGrid[r][c] == 0)
                        settings.sudokuGrid[r][c] = draggedNumber;
                }
                draggedNumber = -1;
            }

            if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
            {
                int r, c;
                if (GetGridCellUnderMouse(&grid, &r, &c))
                {
                    if (settings.initialGrid[r][c] == 0)
                        settings.sudokuGrid[r][c] = 0;
                }
            }

            DrawRectangleRec(newGridButton, LIGHTGRAY);
            DrawText("Nouvelle grille", newGridButton.x + 10, newGridButton.y + 6, 18, BLACK);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse, newGridButton))
            {
                settings.hasSavedGame = 0;
                gameInitialized = false;
            }

            DrawRectangleRec(checkButton, LIGHTGRAY);
            DrawText("Vérifier", checkButton.x + 10, checkButton.y + 6, 18, BLACK);
            
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse, checkButton))
            {
                if (check_sudoku_complete(settings.sudokuGrid, settings.solutionGrid))
                {
                    checkMessage = "Bravo ! Grille completee correctement !";
                }
                else
                {
                    
                    bool hasZeros = false;
                    bool hasErrors = false;
                    
                    for (int i = 0; i < 9; i++)
                    {
                        for (int j = 0; j < 9; j++)
                        {
                            if (settings.sudokuGrid[i][j] == 0)
                            {
                                hasZeros = true;
                            }
                            else if (settings.sudokuGrid[i][j] != settings.solutionGrid[i][j])
                            {
                                hasErrors = true;
                            }
                        }
                    }
                    
                    if (hasZeros)
                    {
                        checkMessage = "La grille n'est pas completee.";
                    }
                    else if (hasErrors)
                    {
                        checkMessage = "Il y a des erreurs dans la grille.";
                    }
                    else
                    {
                        checkMessage = "La grille n'est pas valide.";
                    }
                }
                checkMessageTimer = 3.0f; 
            }
            
            
            if (checkMessage != NULL && checkMessageTimer > 0.0f)
            {
                int fontSize = 24;
                int textWidth = MeasureText(checkMessage, fontSize);
                int textX = settings.screenWidth / 2 - textWidth / 2 ;
                int textY = 50;
                
                Color msgColor = (strstr(checkMessage, "Bravo") != NULL) ? GREEN : RED;
                DrawText(checkMessage, textX, textY, fontSize, msgColor);
                
                checkMessageTimer -= GetFrameTime();
                if (checkMessageTimer <= 0.0f)
                {
                    checkMessage = NULL;
                }
            }
        }

        EndDrawing();
        if (shouldClose) break;
    }

    settings.hasSavedGame = 1;
    saveSettings(&settings);

    CloseWindow();
    return 0;
}
