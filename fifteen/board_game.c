#include "board_game.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_COLS 4
#define DEFAULT_ROWS 4

/* The four moves of the blank cell: up, right, down, left */
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

/* Private state of the (single) game in this module.
 * All the tiles are in a single array, row after row: the cell (x, y)
 * is at index x + y * cols. Tiles are 1 .. cols * rows - 1, and the blank
 * cell holds the number cols * rows. */
static int cols = DEFAULT_COLS;
static int rows = DEFAULT_ROWS;
static int board[BG_MAX_COLS * BG_MAX_ROWS];
static int blank_x = DEFAULT_COLS - 1;
static int blank_y = DEFAULT_ROWS - 1;
static bool won = false;

static bool inside(int x, int y) {
    return 0 <= x && x < cols && 0 <= y && y < rows;
}

static bool is_sorted(void) {
    bool sorted = true;
    for (int i = 0; i < cols * rows; i++) {
        if (board[i] != i + 1) {
            sorted = false;
        }
    }
    return sorted;
}

bool bg_init(const char *config) {
    int w = DEFAULT_COLS;
    int h = DEFAULT_ROWS;
    bool valid = true;
    if (config != NULL && config[0] != '\0') {
        valid = sscanf(config, "%dx%d", &w, &h) == 2;
    }
    valid = valid && 1 <= w && w <= BG_MAX_COLS && 1 <= h && h <= BG_MAX_ROWS;

    if (valid) {
        cols = w;
        rows = h;
        /* init board with sorted tiles: 1 2 ... w*h - 1, blank is w*h */
        for (int i = 0; i < cols * rows; i++) {
            board[i] = i + 1;
        }
        blank_x = cols - 1;
        blank_y = rows - 1;
        won = true;

        /* then, random walk of the blank tile, until most tiles change */
        while (cols * rows > 1 && board[cols * rows - 1] != 1) {
            int d = rand() % 4;
            bg_play(blank_x + DX[d], blank_y + DY[d], "");
        }
    }
    return valid;
}

void bg_play(int x, int y, const char *action) {
    assert(action != NULL);
    if (inside(x, y) && abs(x - blank_x) + abs(y - blank_y) == 1) {
        board[blank_x + blank_y * cols] = board[x + y * cols];   /* swap tiles */
        board[x + y * cols] = cols * rows;
        blank_x = x;
        blank_y = y;
        won = is_sorted();
    }
}

void bg_read(int x, int y, char *out, int max_len) {
    assert(out != NULL && max_len > 0);
    if (inside(x, y) && board[x + y * cols] != cols * rows) {
        snprintf(out, max_len, "%d", board[x + y * cols]);
    } else {
        out[0] = '\0';
    }
}

int bg_cols(void) {
    return cols;
}

int bg_rows(void) {
    return rows;
}

bool bg_finished(void) {
    return won;
}

void bg_status(char *out, int max_len) {
    assert(out != NULL && max_len > 0);
    snprintf(out, max_len, "%s", won ? "Puzzle solved!" : "Playing");
}
