"""Read-only batch for the fixed four-triangle evidence and its extensions."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys


def verify(path):
    lines = path.read_text(encoding="utf-8-sig").splitlines()
    for row in lines:
        digest, relative = row.split("  ", 1)
        candidate = path.parent/relative
        if sha256(candidate.read_bytes()).hexdigest() != digest:
            raise ValueError(f"checksum mismatch for {candidate}")
    return len(lines)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("assertions must be enabled")
    root = Path(__file__).resolve().parent
    master = root/"ALL-SHA256SUMS"
    verify(master)
    sections = [root/row.split("  ", 1)[1] for row in master.read_text(encoding="utf-8-sig").splitlines()
                if row.endswith("SHA256SUMS")]
    print(len(sections), "manifests and", sum(verify(x) for x in sections), "entries verified", flush=True)
    for directory in (root, root/"quantized"):
        subprocess.run([sys.executable, "-B", "replay.py"], cwd=directory, check=True)
    tasks = ["match", "mixed/verify", "mixed/pair", "mixed/delta",
             "ordinary/minimum", "ordinary/transfer", "ordinary/reversal",
             "eventual/discrete", "eventual/physical", "eventual/two", "eventual/two_panel",
             "eventual/three", "eventual/missing", "eventual/transition",
             "eventual/second", "eventual/second_panel"]
    for name in tasks:
        stem = root/name
        result = subprocess.run([sys.executable, "-B", stem.name+".py"], cwd=stem.parent,
                                stdout=subprocess.PIPE, encoding="utf-8", check=True)
        expected = stem.with_suffix(".txt").read_text(encoding="utf-8")
        if result.stdout != expected:
            raise ValueError(name+" output mismatch")
        print(name, "OK", flush=True)
