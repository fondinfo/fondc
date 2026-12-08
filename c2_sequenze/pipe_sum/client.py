#!/usr/bin/env python3
"""Minimal Python client driving ./engine over stdin/stdout pipes."""
import subprocess

with subprocess.Popen(
    ["./engine"],
    stdin=subprocess.PIPE,
    stdout=subprocess.PIPE,
    text=True,
) as proc:
    for req in ["3 4", "10 25", "bad input", "quit"]:
        proc.stdin.write(req + "\n")
        proc.stdin.flush()
        if req != "quit":
            reply = proc.stdout.readline().strip()
            print(f"{req} -> {reply}")
