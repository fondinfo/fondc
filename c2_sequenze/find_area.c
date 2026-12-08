/*
 * Recursive flood-fill on a 2D grid stored in a 1D array.
 * C version of c11_findarea.py (no malloc, no nested functions).
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_CELLS 400

static const int DX[4] = {1, 0, -1, 0};
static const int DY[4] = {0, 1, 0, -1};

int find_area(const int board[], int w, int h, int x, int y, int val,
              bool visited[]) {
    if (x < 0 || x >= w || y < 0 || y >= h) {
        return 0;
    }
    int i = x + y * w;
    if (visited[i] || board[i] != val) {
        return 0;
    }
    visited[i] = true;
    int count = 1;
    for (int d = 0; d < 4; d++) {
        count += find_area(board, w, h, x + DX[d], y + DY[d], val, visited);
    }
    return count;
}

int main(void) {
    const int w = 4;
    const int h = 4;
    const int board[16] = {
        0, 1, 0, 0,
        0, 1, 1, 0,
        1, 0, 1, 1,
        0, 0, 0, 0
    };

    bool visited[MAX_CELLS] = {false};
    int area = find_area(board, w, h, 1, 0, 1, visited);
    assert(area == 5);

    printf("Area starting at (1, 0): %d cells\n", area);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            printf("%c ", visited[x + y * w] ? '*' : '.');
        }
        printf("\n");
    }
    return 0;
}
