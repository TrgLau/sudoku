#ifndef MAIN_H
#define MAIN_H

#include "raylib.h"
#include "grid.h"
#include "sudoku.h"
#include "files.h"

#include <string.h>
#include <time.h>

#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 600
#define TITLE ""

void UpdateGameButtons(GameSettings *settings, Rectangle *checkButton, Rectangle *newGridButton);

#endif 