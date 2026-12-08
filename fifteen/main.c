/* Text front-end of the board game, for programs (or people) talking to it
 * through the standard streams. Protocol: see README.txt.
 *
 * Requests, one per line on stdin:   play X Y [ACTION]   |   quit
 * Replies on stdout, one "frame" at start and one after EVERY line read:
 *     COLS,ROWS,FINISHED,STATUS   (FINISHED is 0 or 1; STATUS is the rest of
 *                                  the line, so it may contain commas)
 *     ROWS lines, each with COLS cells separated by commas
 *                                 (an empty cell is an empty text)
 * Cells never contain commas. Diagnostics go to stderr, never to stdout.
 */
#include "board_game.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE 100

static void print_frame(void) {
    char text[BG_MAX_TEXT];

    bg_status(text, sizeof(text));
    printf("%d,%d,%d,%s\n", bg_cols(), bg_rows(), bg_finished(), text);
    for (int y = 0; y < bg_rows(); y++) {
        for (int x = 0; x < bg_cols(); x++) {
            if (x > 0) {
                putchar(',');
            }
            bg_read(x, y, text, sizeof(text));
            printf("%s", text);
        }
        printf("\n");
    }
    fflush(stdout);   /* the other program is waiting for the whole frame */
}

/* Executes one request line; returns false when it is time to stop. */
static bool handle_line(const char *line) {
    char cmd[16] = "";
    char action[32] = "";
    int x = 0;
    int y = 0;
    int n = sscanf(line, "%15s %d %d %31s", cmd, &x, &y, action);
    bool running = true;

    if (strcmp(cmd, "quit") == 0) {
        running = false;
    } else if (strcmp(cmd, "play") == 0 && n >= 3) {
        bg_play(x, y, action);
        print_frame();
    } else {
        fprintf(stderr, "Bad command: %s", line);
        print_frame();   /* always reply, with the unchanged state */
    }
    return running;
}

int main(int argc, char *argv[]) {
    const char *config = (argc > 1) ? argv[1] : "";
    srand(time(NULL));   /* once, at the start: the game shuffles the tiles */
    if (!bg_init(config)) {
        fprintf(stderr, "Usage: %s [COLSxROWS]\n", argv[0]);
        return 1;
    }
    print_frame();

    char line[MAX_LINE];
    bool running = true;
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        running = handle_line(line);
    }
    return 0;
}
