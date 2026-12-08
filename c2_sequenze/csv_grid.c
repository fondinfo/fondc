/*
 * Reading and writing a regular CSV grid of integers.
 * C version of c10_csvfile.py (uses fscanf and struct return by value).
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_COLS  20
#define MAX_ROWS  20
#define MAX_CELLS (MAX_COLS * MAX_ROWS)

typedef struct {
    int cols;
    int rows;
    int values[MAX_CELLS];
} Grid;

/* Loads a regular CSV grid of integers; returns a Grid with cols == 0 on error. */
Grid read_csv(const char *filename) {
    Grid g = {0};
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return g;
    }
    int val = 0;
    int count = 0;
    char sep = '\0';
    while (count < MAX_CELLS && fscanf(f, "%d%c", &val, &sep) >= 1) {
        g.values[count] = val;
        count++;
        if (g.cols == 0 && (sep == '\n' || sep == '\r')) {
            g.cols = count;
        }
    }
    fclose(f);

    if (g.cols == 0 && count > 0) {
        g.cols = count;
    }
    g.rows = (g.cols > 0) ? count / g.cols : 0;
    if (g.cols <= 0 || g.cols > MAX_COLS ||
        g.rows <= 0 || g.rows > MAX_ROWS ||
        count != g.cols * g.rows) {
        g.cols = 0;
    }
    return g;
}

bool write_csv(const char *filename, Grid g) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return false;
    }
    for (int y = 0; y < g.rows; y++) {
        for (int x = 0; x < g.cols; x++) {
            char sep = (x == g.cols - 1) ? '\n' : ',';
            fprintf(f, "%d%c", g.values[x + y * g.cols], sep);
        }
    }
    fclose(f);
    return true;
}

int main(void) {
    Grid sample = {
        .cols = 4,
        .rows = 3,
        .values = {
            1, 2, 3, 4,
            5, 6, 7, 8,
            9, 10, 11, 12
        }
    };

    assert(write_csv("_data.csv", sample));
    Grid loaded = read_csv("_data.csv");
    assert(loaded.cols == 4 && loaded.rows == 3);
    for (int i = 0; i < loaded.cols * loaded.rows; i++) {
        assert(loaded.values[i] == sample.values[i]);
    }
    printf("CSV round-trip OK (%dx%d)\n", loaded.cols, loaded.rows);
    return 0;
}
