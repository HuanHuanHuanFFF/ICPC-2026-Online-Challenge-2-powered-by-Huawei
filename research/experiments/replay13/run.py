"""Offline, sequential only. Invoke from repository root with python -B."""
import os
import subprocess
import sys
from pathlib import Path

SRC = Path(__file__).resolve().parent
BUILD = SRC.parents[2] / "build" / "cf2291"
OUT = BUILD / "replay13"
EXE = OUT / "replay.exe"
CASES = "chains cluster corr cost dense fixed mix risk small sparse tight wide".split()


def compile_experiment(census=False):
    env = dict(os.environ)
    for k in ("TEMP", "TMP", "TMPDIR"):
        env[k] = str(OUT)
    target = OUT / "census.exe" if census else EXE
    source = "census.cpp" if census else "experiment.cpp"
    subprocess.run(["g++", "-std=c++17", "-O3", "-Wall", "-Wextra",
                    str(SRC / source), "-o", str(target)], check=True, env=env)


def run(action, rep, names):
    assert rep in (2, 3) and all(x in CASES for x in names)
    directory = OUT / f"{action}{rep}"
    directory.mkdir(exist_ok=True)
    for name in names:
        i = CASES.index(name)
        root = f"bench0-{name}"
        start = BUILD / "core13" / "scope9" / f"{root}.0.{rep}.out"
        master = 229113000 + 100 * rep + i
        count = 1 if action == "smoke" else (16 if name in ("wide", "cost") else 32)
        exe = OUT / "census.exe" if action == "census" else EXE
        cmd = [str(exe), action, str(start), str(directory / name), str(master), str(count)]
        if action == "pair":
            cmd += ["128", "100000"]
        if action == "race":
            order = "ABCR" if rep == 2 else "RCBA"
            cmd += [order[i % 4:] + order[:i % 4], "5"]
        print(name, flush=True)
        with (BUILD / (root + ".in")).open("rb") as f:
            proc = subprocess.run(cmd, stdin=f, stdout=subprocess.PIPE, check=True, text=True)
        print(proc.stdout.rstrip(), flush=True)
        (directory / f"{name}.log").write_text(proc.stdout)


if __name__ == "__main__":
    OUT.mkdir(exist_ok=True)
    mode = sys.argv[1]
    if mode in ("compile", "compile-census"):
        compile_experiment(mode=="compile-census")
    else:
        assert mode in ("smoke", "pair", "race", "census")
        run(mode, int(sys.argv[2]), sys.argv[3:] or CASES)
