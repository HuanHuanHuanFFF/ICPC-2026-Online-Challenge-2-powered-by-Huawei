"""Offline, sequential reproduction from the repository root.
`python -B research/experiments/blankC13/reproduce.py` checks the plain binary.
`--all` also runs the controls, assertions, cost fallback and a second seed.
"""
import argparse
from pathlib import Path
import subprocess
import sys

here = Path("research/experiments/blankC13")
parser = argparse.ArgumentParser()
parser.add_argument("--all", action="store_true")
parser.add_argument("--prefix", default="redo")
args = parser.parse_args()
prefix = args.prefix
if not prefix.replace("-", "").replace("_", "").isalnum():
    raise ValueError(prefix)

def run(script, *params):
    subprocess.run([sys.executable, "-B", here / script, *params], check=True)

def stages(*specs, group="01", audit=False):
    names = [prefix + "-" + spec for spec in specs]
    run("run.py", *names, "--set", group, *(["--audit"] if audit else []))
    run("metrics.py", *(name.partition(":")[0] for name in names))

stages("release")
if args.all:
    stages("construct:0:0:0", "quarter:1.17:0:0")
    stages("checked:0.50:0:17", "price:2:4:0", audit=True)
    stages("second:4.68:0:7", "nobeam:4.68:2:7", group="0")
    run("compare.py", prefix+"-construct", prefix+"-quarter", prefix+"-release")
    run("compare.py", prefix+"-nobeam", prefix+"-second")
