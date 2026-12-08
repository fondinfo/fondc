#!/usr/bin/env python3
"""
Play the C game from Python.
Usage: python3 c_play.py [gui] [COLSxROWS]
"""

import sys

from boardgame import console_play
from c_boardgame import CBoardGame


def main():
    args = sys.argv[1:]
    use_gui = "gui" in args
    configs = [a for a in args if a != "gui"]
    config = configs[0] if configs else ""
    with CBoardGame(config=config) as game:
        if use_gui:
            from boardgamegui import gui_play  # needs g2d
            gui_play(game)
        else:
            console_play(game)


if __name__ == "__main__":
    main()
