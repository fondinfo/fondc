Fifteen in C, with the same interface as the Python class BoardGame
===================================================================

The game is Fifteen (the sliding puzzle), ported from c09_fifteen.py:
same algorithm, same names, same behaviour. Read the two files side by side.

Files
-----
board_game.h / board_game.c   The game module (C). Interface = header.
main.c                        Text front-end: talks through stdin/stdout.
test_board_game.c             Unit tests of the C module, with assert.
Makefile                      make, make test, make test-py, make clean
c09_fifteen.py                Fifteen in Python (course file, unchanged)
boardgame.py                  Python BoardGame, console_play (course file)
boardgamegui.py               Python BoardGameGui, gui_play (course file, needs g2d.py)
c_boardgame.py                CBoardGame: a Python BoardGame backed by the C program
c_play.py                     Play the C game from Python: console or GUI
test_fifteen.py               Python unittest tests: the same tests run on
                              Python Fifteen and on the C program, plus
                              tests of the text protocol

Build and test
--------------
    make                      builds ./board_game
    make test                 C tests (assert)
    make test-py              Python tests (unittest) of the compiled program
    make clean

Without make:
    gcc -std=c11 -Wall -Wextra -pedantic main.c board_game.c -o board_game

Try it by hand
--------------
    ./board_game 3x2
    play 1 0                  (type it, then Enter; Ctrl-D to end)

    printf 'play 1 0\nplay 0 1\n' | ./board_game 3x2

Play from Python (g2d.py must be in this folder for the GUI)
------------------------------------------------------------
    python3 c_play.py               console, 4x4
    python3 c_play.py 3x3           console, 3x3
    python3 c_play.py gui 3x3       GUI: click a tile to slide it
    python3 c09_fifteen.py          the Python version, with the GUI

In the console, type "x y action": the action is not used in this game,
so any word is fine, e.g. "1 0 go".

The game
--------
Tiles 1 .. w*h-1 and a blank cell. A play on a cell adjacent to the blank
slides that tile into the blank; any other play is ignored. The puzzle is
solved when the tiles are sorted, with the blank in the last cell.
The board is shuffled at the start, with a random walk of the blank, until
the tile 1 gets to the last cell. Sizes: from 1x1 to 10x10 (a bigger board
takes too long to shuffle, with this method).

Python <-> C
------------
    Python Fifteen / BoardGame       C module
    play(x, y, action)               void bg_play(int x, int y, const char *action)
    read(x, y) -> str                void bg_read(int x, int y, char *out, int max_len)
    cols() / rows()                  int bg_cols(void) / int bg_rows(void)
    finished() -> bool               bool bg_finished(void)
    status() -> str                  void bg_status(char *out, int max_len)
    Fifteen(w, h)                    bool bg_init(const char *config)   e.g. "4x4"
    self._bd (single list)           static int board[] (single array)
    self._x0, self._y0               static int blank_x, blank_y
    random.choice(...)               rand() % 4, with the arrays DX and DY
    random seed (automatic)          srand(time(NULL)) in main

Text protocol (stdin / stdout)
------------------------------
The program is started as   ./board_game [COLSxROWS]   (default 4x4).
If the argument is not valid, it prints "Usage: ..." on stderr and exits
with code 1.

Requests: one line each, on stdin.
    play X Y [ACTION]       ACTION is optional: "play 1 0" and
                            "play 1 0 go" are the same, in this game.
    quit                    stops the program (end of input does the same)

Replies: a "frame" on stdout, printed once at start and then after EVERY
line read, whatever the line is. A frame is:
    COLS,ROWS,FINISHED,STATUS
                            first line. FINISHED is 0 or 1. Only the first
                            three commas separate the fields: STATUS is the
                            rest of the line, and it may contain commas.
                            In this game: "Playing" or "Puzzle solved!"
    ROWS lines              each one with COLS cells separated by commas;
                            a cell is the number of the tile, or an empty
                            string for the blank. A cell never contains
                            commas (nor line breaks).

Example, after starting with 3x2:
    3,2,0,Playing
    3,2,5
    4,,1

Rules:
- Frames are the only thing on stdout; diagnostics (e.g. "Bad command: ...")
  go to stderr.
- Text of cells and status never contain line breaks.
- A line which is not a valid request changes nothing: the program reports
  it on stderr and still replies with a frame (so a client never waits
  forever).
- The program flushes stdout after each frame.
