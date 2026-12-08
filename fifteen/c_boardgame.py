#!/usr/bin/env python3
"""
A BoardGame implemented by a C program, which is run as a child process
and talks through its standard streams (protocol: see README.txt).
"""

import subprocess
from pathlib import Path

from boardgame import BoardGame

DEFAULT_EXE = str(Path(__file__).with_name("board_game"))


def parse_header(line: str) -> tuple[int, int, bool, str]:
    """Parse "COLS,ROWS,FINISHED,STATUS". Only the first 3 commas separate
    fields: the rest of the line is the status, which may contain commas."""
    cols, rows, finished, status = line.rstrip("\n").split(",", 3)
    return int(cols), int(rows), finished == "1", status


class CBoardGame(BoardGame):
    def __init__(self, exe: str = DEFAULT_EXE, config: str = ""):
        args = [exe, config] if config else [exe]
        self._proc = subprocess.Popen(args, stdin=subprocess.PIPE,
                                      stdout=subprocess.PIPE, text=True)
        self._cols, self._rows = 0, 0
        self._finished = False
        self._status = ""
        self._cells: list[list[str]] = []
        try:
            self._read_frame()  # the C program sends a frame at start
        except EOFError:
            self.close()
            raise ValueError(f"Cannot start {exe} with config {config!r}")

    def play(self, x: int, y: int, action: str):
        self._send(f"play {x} {y} {action}".strip())

    def read(self, x: int, y: int) -> str:
        if 0 <= x < self._cols and 0 <= y < self._rows:
            return self._cells[y][x]
        return ""

    def cols(self) -> int:
        return self._cols

    def rows(self) -> int:
        return self._rows

    def finished(self) -> bool:
        return self._finished

    def status(self) -> str:
        return self._status

    def close(self):
        # Closing stdin means end of input: the C program terminates
        self._proc.stdin.close()
        self._proc.stdout.close()
        self._proc.wait()

    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        self.close()

    def _send(self, request: str):
        self._proc.stdin.write(request + "\n")
        self._proc.stdin.flush()
        self._read_frame()  # the C program always answers with a frame

    def _read_frame(self):
        out = self._proc.stdout
        header = out.readline()
        if header == "":
            raise EOFError("The C program has stopped")
        self._cols, self._rows, self._finished, self._status = \
            parse_header(header)
        # Cells are separated by commas; an empty cell is an empty string
        self._cells = [out.readline().rstrip("\n").split(",")
                       for _ in range(self._rows)]
