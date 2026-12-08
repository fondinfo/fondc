/* Unit tests of the C module, with assert. Run with: make test */
#include "board_game.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

/* The tile in cell (x, y), as a number; 0 for the blank cell */
static int tile_at(int x, int y) {
    char text[BG_MAX_TEXT];
    int tile = 0;
    bg_read(x, y, text, sizeof(text));
    if (text[0] != '\0') {
        int n = sscanf(text, "%d", &tile);
        assert(n == 1);
    }
    return tile;
}

static void find_blank(int *out_x, int *out_y) {
    for (int y = 0; y < bg_rows(); y++) {
        for (int x = 0; x < bg_cols(); x++) {
            if (tile_at(x, y) == 0) {
                *out_x = x;
                *out_y = y;
            }
        }
    }
}

static void status_is(const char *expected) {
    char text[BG_MAX_TEXT];
    bg_status(text, sizeof(text));
    assert(strcmp(text, expected) == 0);
}

/* Copies all the tiles, row after row, into v */
static void snapshot(int v[]) {
    for (int y = 0; y < bg_rows(); y++) {
        for (int x = 0; x < bg_cols(); x++) {
            v[x + y * bg_cols()] = tile_at(x, y);
        }
    }
}

static void test_init(void) {
    assert(bg_init("3x2"));
    assert(bg_cols() == 3 && bg_rows() == 2);
    assert(!bg_finished());
    status_is("Playing");

    /* exactly one blank, and each tile 1..5 exactly once */
    int seen[6] = {0};
    for (int y = 0; y < 2; y++) {
        for (int x = 0; x < 3; x++) {
            int t = tile_at(x, y);
            assert(0 <= t && t <= 5);
            seen[t]++;
        }
    }
    for (int t = 0; t <= 5; t++) {
        assert(seen[t] == 1);
    }

    /* the shuffle ends when tile 1 reaches the last cell */
    assert(tile_at(2, 1) == 1);
}

static void test_outside(void) {
    char text[BG_MAX_TEXT];
    assert(bg_init("3x2"));
    bg_read(3, 0, text, sizeof(text));
    assert(strcmp(text, "") == 0);
    bg_read(0, -1, text, sizeof(text));
    assert(strcmp(text, "") == 0);
}

static void test_init_config(void) {
    assert(bg_init("2x2"));
    assert(bg_init(""));
    assert(bg_cols() == 4 && bg_rows() == 4);
    assert(bg_init("2x2"));
    assert(bg_init(NULL));
    assert(bg_cols() == 4 && bg_rows() == 4);

    assert(!bg_init("abc"));
    assert(!bg_init("4,4"));
    assert(!bg_init("0x3"));
    assert(!bg_init("11x3"));
    assert(!bg_init("3x11"));
    assert(bg_cols() == 4 && bg_rows() == 4);   /* unchanged */

    assert(bg_init("1x1"));
    assert(bg_finished());   /* no tiles to shuffle */
    status_is("Puzzle solved!");
    assert(tile_at(0, 0) == 0);
}

static void test_slide(void) {
    assert(bg_init("3x3"));
    int bx = 0, by = 0;
    find_blank(&bx, &by);

    for (int d = 0; d < 4; d++) {
        int x = bx + DX[d];
        int y = by + DY[d];
        if (0 <= x && x < 3 && 0 <= y && y < 3) {
            int tile = tile_at(x, y);
            bg_play(x, y, "");   /* the tile slides into the blank */
            assert(tile_at(bx, by) == tile);
            assert(tile_at(x, y) == 0);
            bg_play(bx, by, "any action");   /* and back */
            assert(tile_at(x, y) == tile);
            assert(tile_at(bx, by) == 0);
        }
    }
}

static void test_ignored_plays(void) {
    int before[9], after[9];
    assert(bg_init("3x3"));
    int bx = 0, by = 0;
    find_blank(&bx, &by);
    snapshot(before);

    bg_play(bx, by, "");           /* the blank itself */
    bg_play(bx + 1, by + 1, "");   /* diagonal */
    bg_play(bx + 2, by, "");       /* two cells away */
    bg_play(-1, 0, "");            /* outside the grid */
    bg_play(0, 3, "");
    bg_play(3, 3, "");
    snapshot(after);
    assert(memcmp(before, after, sizeof(before)) == 0);
}

static void test_solved(void) {
    srand(1);
    assert(bg_init("2x2"));
    assert(!bg_finished());

    /* random walk of the blank: sooner or later the tiles are sorted */
    int moves = 0;
    while (!bg_finished() && moves < 100000) {
        int bx = 0, by = 0;
        find_blank(&bx, &by);
        int d = rand() % 4;
        bg_play(bx + DX[d], by + DY[d], "");
        moves++;
    }
    assert(bg_finished());
    status_is("Puzzle solved!");
    assert(tile_at(0, 0) == 1 && tile_at(1, 0) == 2);
    assert(tile_at(0, 1) == 3 && tile_at(1, 1) == 0);

    bg_play(1, 0, "");   /* moving a tile breaks the order */
    assert(!bg_finished());
    status_is("Playing");
}

static void test_truncation(void) {
    char tiny[4];
    assert(bg_init("2x2"));
    bg_status(tiny, sizeof(tiny));
    assert(strcmp(tiny, "Pla") == 0);
}

int main(void) {
    srand(1);   /* any seed: the tests do not depend on the shuffle */
    test_init();
    test_outside();
    test_init_config();
    test_slide();
    test_ignored_plays();
    test_solved();
    test_truncation();
    printf("All tests passed.\n");
    return 0;
}
