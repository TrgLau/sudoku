#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "files.h"

size_t get_file_size(FILE *fptr)
{
    if (!fptr) return 0;
    if (fseek(fptr, 0, SEEK_END) != 0) return 0;
    long size = ftell(fptr);
    if (size < 0) return 0;
    rewind(fptr);
    return (size_t)size;
}

unsigned char* read_file(FILE *fptr, size_t *out_size)
{
    if (!fptr) return NULL;
    if (fseek(fptr, 0, SEEK_END) != 0) return NULL;
    long size = ftell(fptr);
    if (size <= 0) return NULL;
    rewind(fptr);

    unsigned char *buffer = malloc((size_t)size);
    if (!buffer) return NULL;

    size_t read_size = fread(buffer, 1, (size_t)size, fptr);
    if (read_size != (size_t)size)
    {
        free(buffer);
        return NULL;
    }

    if (out_size) *out_size = (size_t)size;
    return buffer;
}

int write_file(const char *path, const unsigned char *data, size_t size)
{
    if (!path || !data || size == 0) return 0;

    FILE *fptr = fopen(path, "wb");
    if (!fptr) return 0;

    size_t written = fwrite(data, 1, size, fptr);
    if (written != size)
    {
        fclose(fptr);
        return 0;
    }

    fflush(fptr);
    fclose(fptr);
    return 1;
}


void initialize(GameSettings *settings)
{
    FILE *f = fopen("data.dat", "rb");

    if (!f)
    {
        
        settings->difficulty = 1;  
        settings->holes = 35;  
        settings->screenWidth = 800;
        settings->screenHeight = 600;
        strcpy(settings->title, "Sudoku");

        memset(settings->sudokuGrid, 0, sizeof(settings->sudokuGrid));
        memset(settings->initialGrid, 0, sizeof(settings->initialGrid));
        memset(settings->solutionGrid, 0, sizeof(settings->solutionGrid));

        settings->hasSavedGame = 0;
        return;
    }

    fread(settings, sizeof(GameSettings), 1, f);
    fclose(f);
}


void saveSettings(GameSettings *settings)
{
    FILE *f = fopen("data.dat", "wb");
    if (!f)
    {
        perror("Erreur sauvegarde");
        return;
    }

    fwrite(settings, sizeof(GameSettings), 1, f);
    fclose(f);
}
