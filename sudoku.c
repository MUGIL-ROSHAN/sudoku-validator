#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define N 9

int sudoku[N][N];
bool rowValid[N], colValid[N], boxValid[N];

// Structure to pass arguments to threads
typedef struct {
    int index;
} Parameters;

// Check a single row
void* checkRow(void* arg) {
    int row = ((Parameters*)arg)->index;
    bool seen[N + 1] = { false };

    for (int col = 0; col < N; ++col) {
        int num = sudoku[row][col];
        if (num < 1 || num > 9 || seen[num]) {
            rowValid[row] = false;
            pthread_exit(NULL);
        }
        seen[num] = true;
    }
    rowValid[row] = true;
    pthread_exit(NULL);
}

// Check a single column
void* checkColumn(void* arg) {
    int col = ((Parameters*)arg)->index;
    bool seen[N + 1] = { false };

    for (int row = 0; row < N; ++row) {
        int num = sudoku[row][col];
        if (num < 1 || num > 9 || seen[num]) {
            colValid[col] = false;
            pthread_exit(NULL);
        }
        seen[num] = true;
    }
    colValid[col] = true;
    pthread_exit(NULL);
}

// Check a 3x3 subgrid
void* checkBox(void* arg) {
    int box = ((Parameters*)arg)->index;
    bool seen[N + 1] = { false };

    int startRow = (box / 3) * 3;
    int startCol = (box % 3) * 3;

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            int num = sudoku[startRow + r][startCol + c];
            if (num < 1 || num > 9 || seen[num]) {
                boxValid[box] = false;
                pthread_exit(NULL);
            }
            seen[num] = true;
        }
    }
    boxValid[box] = true;
    pthread_exit(NULL);
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (!file) {
        printf("Could not open input.txt\n");
        return 1;
    }

    // Read Sudoku grid from file
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            fscanf(file, "%d", &sudoku[i][j]);

    fclose(file);

    pthread_t threads[27];
    Parameters params[27];

    // Create threads
    for (int i = 0; i < N; ++i) {
        params[i].index = i;
        pthread_create(&threads[i], NULL, checkRow, &params[i]);
        pthread_create(&threads[i + 9], NULL, checkColumn, &params[i]);
        pthread_create(&threads[i + 18], NULL, checkBox, &params[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < 27; ++i)
        pthread_join(threads[i], NULL);

    // Check all validation flags
    bool isValid = true;
    for (int i = 0; i < N; ++i)
        if (!rowValid[i] || !colValid[i] || !boxValid[i])
            isValid = false;

    printf("%s\n", isValid ? "Sudoku is VALID " : "Sudoku is INVALID ");
    return 0;
}