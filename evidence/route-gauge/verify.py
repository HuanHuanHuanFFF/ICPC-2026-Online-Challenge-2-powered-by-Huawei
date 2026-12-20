"""Replay the exact witnesses and check the retained output without rewriting it."""
import hashlib
from pathlib import Path
import subprocess
import sys


ROOT = Path(__file__).resolve().parent
RUNS = [
    ("check_spaces.py", "spaces.txt"),
    ("check_cases.py", "cases.txt"),
    ("check_cases.py --data", "inputs.jsonl"),
    ("check_stability.py", "stability.txt"),
    ("check_realization.py", "realization.txt"),
    ("check_legal.py", "legal.txt"),
    ("check_windows.py", "windows.txt"),
]


if __name__ == "__main__":
    for command, filename in RUNS:
        data = subprocess.run([sys.executable, "-B", *command.split()], cwd=ROOT,
                              check=True, capture_output=True, text=True).stdout
        expected = (ROOT / filename).read_text(encoding="utf-8")
        if data != expected:
            raise SystemExit(f"replay mismatch {filename}")
        print(f"replay {filename} OK")
    if "--panel" in sys.argv:
        for line in (ROOT / "panel-input-sha.tsv").read_text(encoding="utf-8").splitlines()[1:]:
            name, wanted = line.split("\t")
            if hashlib.sha256((ROOT.parent / "given-routes" / name).read_bytes()).hexdigest() != wanted:
                raise SystemExit(f"external input hash mismatch {name}")
        for filename in ("check_panel.py", "check_ordinal.py", "check_shared.py"):
            subprocess.run([sys.executable, "-B", filename], cwd=ROOT, check=True)
        data = subprocess.run([sys.executable, "-B", "check_ranges.py"], cwd=ROOT,
                              check=True, capture_output=True, text=True).stdout
        if data != (ROOT / "ranges.txt").read_text(encoding="utf-8"):
            raise SystemExit("replay mismatch ranges.txt")
        print("panel and parity cases OK")
    manifest = ROOT / "SHA256SUMS"
    for record in manifest.read_text(encoding="utf-8").splitlines():
        wanted, name = record.split("  ", 1)
        if hashlib.sha256((ROOT / name).read_bytes()).hexdigest() != wanted:
            raise SystemExit(f"hash mismatch {name}")
    print("manifest OK")
