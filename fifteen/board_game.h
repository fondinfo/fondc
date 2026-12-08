#ifndef BOARD_GAME_H
#define BOARD_GAME_H

#include <stdbool.h>

#define BG_MAX_COLS 10   /* a bigger board takes too long to shuffle */
#define BG_MAX_ROWS 10
#define BG_MAX_TEXT 64   /* capacity of a text (cell or status), with '\0' */

/*
 * C version of the Python class BoardGame, with the game Fifteen
 * (the Python version is in c09_fifteen.py): same operations, same names.
 * Cell (x, y): x is the column, y is the row; (0, 0) is the top-left cell.
 * Texts are copied into a buffer provided by the caller. They must not
 * contain line breaks; the text of a cell must not contain commas either
 * (they are separators in the text protocol of main.c).
 *
 * Precondition of all the functions: bg_init has been called successfully.
 */

/* Starts a new game, with shuffled tiles. Uses rand: the caller should
 * call srand once, at the start of the program.
 * config: "COLSxROWS", e.g. "4x3"; NULL or "" means the default, "4x4".
 * Returns false, leaving the current game unchanged, if config is not valid
 * or sizes are not in 1..BG_MAX_COLS and 1..BG_MAX_ROWS. */
bool bg_init(const char *config);

/* Slides the tile in cell (x, y) into the blank cell, if they are adjacent.
 * Any other play (cell outside the grid, not adjacent...) is ignored.
 * Precondition: action != NULL. The action is not used in this game. */
void bg_play(int x, int y, const char *action);

/* Copies into out the text of cell (x, y): the number of the tile, or ""
 * for the blank cell and for a cell outside the grid.
 * Precondition: out != NULL and max_len > 0.
 * A longer text is truncated to max_len - 1 characters. */
void bg_read(int x, int y, char *out, int max_len);

int bg_cols(void);
int bg_rows(void);

/* True when all the tiles are sorted, with the blank in the last cell. */
bool bg_finished(void);

/* Copies into out a one-line message: "Playing" or "Puzzle solved!"
 * (same preconditions and truncation as bg_read). */
void bg_status(char *out, int max_len);

#endif
