#!/usr/bin/env python3
"""
Tests of the game Fifteen, written once and run on both implementations:
- the Python class Fifteen (c09_fifteen.py)
- the C program (board_game), through the CBoardGame wrapper
Then, tests of the raw text protocol of the C program.
Run with: make test-py
"""

import contextlib
import io
import subprocess
import unittest
from collections import deque

from boardgame import BoardGame, print_game
from c09_fifteen import Fifteen
from c_boardgame import CBoardGame, DEFAULT_EXE, parse_header

MOVES = [(0, -1), (1, 0), (0, 1), (-1, 0)]


def tiles(game: BoardGame) -> list[int]:
    """All the tiles, row after row. The blank is the number cols * rows."""
    cols, rows = game.cols(), game.rows()
    return [int(game.read(x, y) or cols * rows)
            for y in range(rows) for x in range(cols)]


def blank(game: BoardGame) -> tuple[int, int]:
    for y in range(game.rows()):
        for x in range(game.cols()):
            if game.read(x, y) == "":
                return x, y
    raise ValueError("No blank cell")


def solve(start: list[int], cols: int, rows: int) -> list[tuple[int, int]]:
    """Breadth-first search: the cells to click, to sort the tiles."""
    goal = tuple(range(1, cols * rows + 1))
    state0 = tuple(start)
    queue = deque([(state0, [])])
    seen = {state0}
    while queue:
        state, path = queue.popleft()
        if state == goal:
            return path
        i = state.index(cols * rows)
        bx, by = i % cols, i // cols
        for dx, dy in MOVES:
            x, y = bx + dx, by + dy
            if 0 <= x < cols and 0 <= y < rows:
                nxt = list(state)
                nxt[i], nxt[x + y * cols] = nxt[x + y * cols], nxt[i]
                if tuple(nxt) not in seen:
                    seen.add(tuple(nxt))
                    queue.append((tuple(nxt), path + [(x, y)]))
    raise ValueError("No solution")


class FifteenContract:
    """Tests shared by all the implementations of Fifteen."""

    def make_game(self, w: int, h: int) -> BoardGame:
        raise NotImplementedError("Abstract method")

    def test_shuffled_board(self):
        for w, h in [(2, 2), (3, 2), (4, 4)]:
            with self.subTest(size=(w, h)):
                game = self.make_game(w, h)
                self.assertEqual((game.cols(), game.rows()), (w, h))
                self.assertEqual(sorted(tiles(game)), list(range(1, w * h + 1)))
                self.assertEqual(game.read(w - 1, h - 1), "1")
                self.assertFalse(game.finished())
                self.assertEqual(game.status(), "Playing")

    def test_read_outside(self):
        game = self.make_game(3, 2)
        for x, y in [(-1, 0), (3, 0), (0, -1), (0, 2)]:
            self.assertEqual(game.read(x, y), "")

    def test_slide(self):
        game = self.make_game(3, 3)
        for dx, dy in MOVES:
            bx, by = blank(game)
            x, y = bx + dx, by + dy
            if 0 <= x < 3 and 0 <= y < 3:
                tile = game.read(x, y)
                game.play(x, y, "flag")  # the action is not used
                self.assertEqual(game.read(bx, by), tile)
                self.assertEqual(game.read(x, y), "")

    def test_ignored_plays(self):
        game = self.make_game(3, 3)
        before = tiles(game)
        bx, by = blank(game)
        for x, y in [(bx, by), (bx + 1, by + 1), (bx + 2, by),
                     (-1, 0), (0, 3), (3, 3)]:
            game.play(x, y, "")
        self.assertEqual(tiles(game), before)

    def test_solve(self):
        for w, h in [(2, 1), (1, 2), (2, 2), (3, 2)]:
            with self.subTest(size=(w, h)):
                game = self.make_game(w, h)
                for x, y in solve(tiles(game), w, h):
                    self.assertFalse(game.finished())
                    game.play(x, y, "")
                self.assertTrue(game.finished())
                self.assertEqual(game.status(), "Puzzle solved!")
                self.assertEqual(tiles(game), list(range(1, w * h + 1)))

    def test_one_cell_board(self):
        game = self.make_game(1, 1)
        self.assertTrue(game.finished())
        self.assertEqual(game.status(), "Puzzle solved!")
        self.assertEqual(game.read(0, 0), "")

    def test_print_game(self):
        game = self.make_game(1, 1)
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            print_game(game)
        self.assertEqual(output.getvalue(), "·\nPuzzle solved!\n")


class PythonFifteenTest(FifteenContract, unittest.TestCase):
    def make_game(self, w: int, h: int) -> BoardGame:
        return Fifteen(w, h)


class CFifteenTest(FifteenContract, unittest.TestCase):
    def make_game(self, w: int, h: int) -> BoardGame:
        game = CBoardGame(DEFAULT_EXE, f"{w}x{h}")
        self.addCleanup(game.close)
        return game


def run_c(args: list[str], text: str) -> subprocess.CompletedProcess:
    return subprocess.run([DEFAULT_EXE] + args, input=text, timeout=5,
                          capture_output=True, text=True)


class ParseHeaderTest(unittest.TestCase):
    def test_fields(self):
        self.assertEqual(parse_header("3,2,0,Playing\n"),
                         (3, 2, False, "Playing"))
        self.assertEqual(parse_header("1,1,1,Puzzle solved!\n"),
                         (1, 1, True, "Puzzle solved!"))

    def test_status_with_commas(self):
        header = "4,4,0,Well, that was a good move, wasn't it?\n"
        self.assertEqual(parse_header(header),
                         (4, 4, False, "Well, that was a good move, wasn't it?"))

    def test_empty_status(self):
        self.assertEqual(parse_header("2,2,0,\n"), (2, 2, False, ""))


class ProtocolTest(unittest.TestCase):
    def test_one_cell_frame(self):
        result = run_c(["1x1"], "")
        self.assertEqual(result.returncode, 0)
        self.assertEqual(result.stdout, "1,1,1,Puzzle solved!\n\n")

    def test_initial_frame(self):
        lines = run_c(["3x2"], "").stdout.split("\n")
        self.assertEqual(lines[0], "3,2,0,Playing")
        rows = [line.split(",") for line in lines[1:3]]
        self.assertEqual([len(row) for row in rows], [3, 3])
        cells = sorted(cell for row in rows for cell in row)
        self.assertEqual(cells, ["", "1", "2", "3", "4", "5"])
        self.assertEqual(rows[1][2], "1")

    def test_default_size(self):
        result = run_c([], "")
        self.assertTrue(result.stdout.startswith("4,4,0,Playing\n"))

    def test_frame_after_each_request(self):
        result = run_c(["2x2"], "play 0 0\nplay 1 1 anything\n")
        self.assertEqual(len(result.stdout.splitlines()), 3 * 3)  # 3 frames

    def test_quit(self):
        result = run_c(["2x2"], "quit\nplay 1 0\n")
        self.assertEqual(len(result.stdout.splitlines()), 3)  # 1 frame

    def test_bad_requests_get_a_reply(self):
        result = run_c(["2x2"], "hello\nplay 1\n\nplay 1 0\n")
        self.assertEqual(len(result.stdout.splitlines()), 5 * 3)  # 5 frames
        self.assertEqual(result.stderr.count("Bad command"), 3)

    def test_bad_config(self):
        for config in ["abc", "4,4", "0x3", "11x3"]:
            with self.subTest(config=config):
                result = run_c([config], "")
                self.assertEqual(result.returncode, 1)
                self.assertEqual(result.stdout, "")
                self.assertIn("Usage", result.stderr)


if __name__ == "__main__":
    unittest.main()
