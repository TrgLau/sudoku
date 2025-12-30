#ifndef FILES_H
#define FILES_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define TITLE_MAX 32

typedef struct GameSettings
{
    int holes;
    int difficulty;  
    int screenWidth;
    int screenHeight;

    char title[TITLE_MAX];

    int sudokuGrid[9][9];
    int initialGrid[9][9];
    int solutionGrid[9][9];

    int hasSavedGame;
} GameSettings;

size_t get_file_size(FILE *fptr);

unsigned char* read_file(FILE *fptr, size_t *out_size);

int write_file(const char *path,const unsigned char *data,size_t size);

void initialize(GameSettings* settings);

void saveSettings(GameSettings* settings);

#endif 
