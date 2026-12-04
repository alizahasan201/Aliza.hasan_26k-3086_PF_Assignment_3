#include <stdio.h>
#include <stdlib.h>

void freeGrid(int **grid, int rows)
{
    int i;

    if (grid != NULL) {
        for (i = 0; i < rows; i++) {
            free(grid[i]);
        }
        free(grid);
    }
}

int **allocateGrid(int n)
{
    int **grid = malloc(n * sizeof(int *));
    int i;

    if (grid == NULL) {
        return NULL;
    }

    for (i = 0; i < n; i++) {
        grid[i] = malloc(n * sizeof(int));
        if (grid[i] == NULL) {
            freeGrid(grid, i);
            return NULL;
        }
    }

    return grid;
}

int readGrid(FILE *file, int **grid, int n)
{
    int row, col;

    for (row = 0; row < n; row++) {
        for (col = 0; col < n; col++) {
            /* Read one digit, so both 010 and 0 1 0 work. */
            if (fscanf(file, "%1d", &grid[row][col]) != 1 ||
                (grid[row][col] != 0 && grid[row][col] != 1)) {
                return 0;
            }
        }
    }

    return 1;
}

int countNeighbors(int **grid, int n, int row, int col)
{
    int r, c;
    int count = 0;

    for (r = row - 1; r <= row + 1; r++) {
        for (c = col - 1; c <= col + 1; c++) {
            if (r >= 0 && r < n && c >= 0 && c < n) {
                if (r != row || c != col) {
                    count = count + grid[r][c];
                }
            }
        }
    }

    return count;
}

void makeNextGeneration(int **curr_grid, int **next_grid, int n)
{
    int row, col, neighbors;

    for (row = 0; row < n; row++) {
        for (col = 0; col < n; col++) {
            neighbors = countNeighbors(curr_grid, n, row, col);

            if (neighbors == 3 ||
                (curr_grid[row][col] == 1 && neighbors == 2)) {
                next_grid[row][col] = 1;
            } else {
                next_grid[row][col] = 0;
            }
        }
    }
}

void printGrid(int **grid, int n)
{
    int row, col;

    for (row = 0; row < n; row++) {
        for (col = 0; col < n; col++) {
            if (col > 0) {
                printf(" ");
            }
            printf("%d", grid[row][col]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[])
{
    FILE *file;
    int n, generations, g;
    int **curr_grid, **next_grid, **temp;

    if (argc != 2) {
        printf("Error: provide one input filename.\n");
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open %s.\n", argv[1]);
        return 1;
    }

    if (fscanf(file, "%d%d", &n, &generations) != 2 ||
        n <= 0 || generations < 0) {
        printf("Error: invalid grid size or generation count.\n");
        fclose(file);
        return 1;
    }

    curr_grid = allocateGrid(n);
    next_grid = allocateGrid(n);
    if (curr_grid == NULL || next_grid == NULL) {
        printf("Error: could not allocate both grids.\n");
        fclose(file);
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        return 1;
    }

    if (!readGrid(file, curr_grid, n)) {
        printf("Error: the grid must contain %d by %d cells of 0 or 1.\n", n, n);
        fclose(file);
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        return 1;
    }
    fclose(file);

    for (g = 0; g < generations; g++) {
        makeNextGeneration(curr_grid, next_grid, n);

        /* Swap only after every cell in the new grid is ready. */
        temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
    }

    printf("Grid after %d generation(s):\n", generations);
    printGrid(curr_grid, n);

    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);

    return 0;
}
