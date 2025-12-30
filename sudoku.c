#include "sudoku.h"

void shuffle(int *array, int size)
{
    for (int i = size - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }
}

int count_solutions(int grid[9][9], int *count)
{
    if (*count >= 2)
        return *count;

    for (int x = 0; x < 9; x++)
    {
        for (int y = 0; y < 9; y++)
        {
            if (grid[x][y] == 0)
            {
                int nums[9] = {1,2,3,4,5,6,7,8,9};
                shuffle(nums, 9);

                for (int i = 0; i < 9; i++)
                {
                    int num = nums[i];
                    if (is_valid(grid, x, y, num))
                    {
                        grid[x][y] = num;
                        count_solutions(grid, count);
                        grid[x][y] = 0;

                        if (*count >= 2)
                            return *count;
                    }
                }
                return *count;
            }
        }
    }
    (*count)++;
    return *count;
}

bool is_valid(int grid[9][9],int line,int col,int num)
{
    for (int x=0;x<9;x++){
        if(grid[line][x] == num ) return false;
    }

    for (int y=0;y<9;y++){
        if(grid[y][col] == num) return false;
    }

    int start_line = line - (line % 3);
    int start_col = col - (col % 3);

    for ( int i=0;i<3;i++){
        for ( int j=0;j<3;j++){
            if (grid[i+start_line][j+start_col] == num) return false;
        }
    }
    return true;
}

bool create_grid(int grid[9][9])
{
    for (int x = 0; x < 9; x++)
    {
        for (int y = 0; y < 9; y++)
        {
            if (grid[x][y] == 0)
            {
                int *nums = gen_table();
                if (!nums) return false;

                for (int i = 0; i < 9; i++)
                {
                    int num = nums[i];
                    if (is_valid(grid, x, y, num))
                    {
                        grid[x][y] = num;

                        if (create_grid(grid))
                        {
                            free(nums);
                            return true;
                        }

                        grid[x][y] = 0;
                    }
                }

                free(nums);
                return false;
            }
        }
    }
    return true;
}

void make_holes(int grid[9][9], int max_holes)
{
    int holes = 0;
    int positions[81];
    for (int i = 0; i < 81; i++)
        positions[i] = i;

    shuffle(positions, 81);

    for (int i = 0; i < 81 && holes < max_holes; i++)
    {
        int r = positions[i] / 9;
        int c = positions[i] % 9;

        int r2 = 8 - r;
        int c2 = 8 - c;

        if (grid[r][c] == 0)
            continue;

        int backup1 = grid[r][c];
        int backup2 = grid[r2][c2];

        grid[r][c] = 0;
        grid[r2][c2] = 0;

        int copy[9][9];
        memcpy(copy, grid, sizeof(copy));

        int count = 0;
        count_solutions(copy, &count);

        int removed = (r == r2 && c == c2) ? 1 : 2;

        if (count != 1 || holes + removed > max_holes)
        {
            grid[r][c] = backup1;
            grid[r2][c2] = backup2;
        }
        else
        {
            holes += removed;
        }
    }
}

int* gen_table() {
    int* tableau = malloc(9 * sizeof(int));
    if (tableau == NULL) return NULL;
    for (int i = 0; i < 9; i++) {
        tableau[i] = i + 1;
    }

    for (int i = 8; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = tableau[i];
        tableau[i] = tableau[j];
        tableau[j] = temp;
    }
    return tableau;
}

void random_first_row(int grid[9][9])
{
    int *row = gen_table();
    if (!row) return;

    for (int col = 0; col < 9; col++)
        grid[0][col] = row[col];

    free(row);
}

bool check_sudoku_complete(int grid[9][9], int solution[9][9])
{
    
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if (grid[i][j] == 0)
                return false;
        }
    }

    
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if (grid[i][j] != solution[i][j])
                return false;
        }
    }

    
    
    int tempGrid[9][9];
    memcpy(tempGrid, grid, sizeof(tempGrid));
    
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            int num = tempGrid[i][j];
            tempGrid[i][j] = 0; 
            
            if (!is_valid(tempGrid, i, j, num))
            {
                return false;
            }
            
            tempGrid[i][j] = num; 
        }
    }

    return true;
}