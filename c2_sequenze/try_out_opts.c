/*
 * Reusable template for logical lookahead hints in binary-mark BoardGame puzzles.
 * Replaces Python's copy.deepcopy(self) with value-copy of struct Game.
 */
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define BG_MAX_COLS 20
#define BG_MAX_ROWS 20

#define CELL_EMPTY 0
#define CELL_OPT1  (-1) /* e.g. black / action "" */
#define CELL_OPT2  (-2) /* e.g. flag  / action "flag" */

typedef struct {
    int cols;
    int rows;
    int board[BG_MAX_COLS * BG_MAX_ROWS];
} Game;

static Game game = {0};

static int cell_index(int x, int y) {
    return x + y * game.cols;
}

static void bg_play(int x, int y, const char *action) {
    if (0 <= x && x < game.cols && 0 <= y && y < game.rows) {
        int i = cell_index(x, y);
        if (strcmp(action, "flag") == 0) {
            game.board[i] = CELL_OPT2;
        } else {
            game.board[i] = CELL_OPT1;
        }
    }
}

static void autocomplete(void) {
    /* play all forced moves */
}

static bool wrong(void) {
    /* is some rule violated by some sign, right now? */
    return false;
}

static void try_out_opts(int x, int y) {
    if (wrong()) {
        return;
    }

    Game saved = game;          /* snapshot of current state */

    bg_play(x, y, "");          /* play option 1 */
    autocomplete();
    bool w1 = wrong();
    Game copy1 = game;

    game = saved;               /* restore before trying option 2 */
    bg_play(x, y, "flag");      /* play option 2 */
    autocomplete();
    bool w2 = wrong();
    Game copy2 = game;

    game = saved;               /* restore real state */

    if (w1 && w2) {
        return;
    } else if (w1) {
        bg_play(x, y, "flag");  /* play option 2 */
    } else if (w2) {
        bg_play(x, y, "");      /* play option 1 */
    } else {
        /* find unavoidable outcome in some other cell @ (xo, yo) */
        for (int yo = 0; yo < game.rows; yo++) {
            for (int xo = 0; xo < game.cols; xo++) {
                int i = cell_index(xo, yo);
                int v1 = copy1.board[i];
                int v2 = copy2.board[i];
                if (game.board[i] == CELL_EMPTY && v1 == v2 && v1 != CELL_EMPTY) {
                    const char *action = (v1 == CELL_OPT2) ? "flag" : "";
                    bg_play(xo, yo, action);
                }
            }
        }
    }
}

static void try_out_all_opts(void) {
    for (int y = 0; y < game.rows; y++) {
        for (int x = 0; x < game.cols; x++) {
            if (game.board[cell_index(x, y)] == CELL_EMPTY) {
                try_out_opts(x, y);
            }
        }
    }
}

int main(void) {
    game.cols = 5;
    game.rows = 5;
    try_out_all_opts();
    printf("try_out_opts template OK (%dx%d)\n", game.cols, game.rows);
    return 0;
}
