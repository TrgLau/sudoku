#ifndef SUDOKU_H
#define SUDOKU_H




#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

int* gen_table(void);
bool is_valid(int grid[9][9],int line,int col,int num);
void shuffle(int *array, int size);
int count_solutions(int grid[9][9], int *count);
bool create_grid(int grid[9][9]);
void make_holes(int grid[9][9], int max_holes);
void random_first_row(int grid[9][9]);
bool check_sudoku_complete(int grid[9][9], int solution[9][9]);

#endif 