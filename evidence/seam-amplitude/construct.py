"""Deterministic CF2291A inputs for fixed two-job orientations. No solver."""
import argparse
import gzip
import hashlib
from pathlib import Path
import sys

HOME = Path(__file__).resolve().parent
CASES = {
    "opt": (2, 3, 4, 10, 25, 250),
    "quality": (2, 10, 250),
    "risk": (2, 10, 250),
    "joint-milli": (2, 10, 250),
    "ties": (2, 10, 250),
    "no-mix": (2, 10, 250),
    "show": (250,),
    "record": (250,),
}


def native(name, k):
    assert name in CASES and 2 <= k <= 250
    n = 2 * k
    priced = name in {"opt", "no-mix", "show", "record"}
    price = {"show": 40, "record": 60}.get(name, 1)
    lines = [f"{n} 1 1000000000000000"]
    for job in range(1, n + 1):
        out = int(priced and job in (2, n))
        pin = price if job in (1, n - 1) else 1
        lines.append(f"0 {out} {pin} 1")
    quality = [["0"] * n for _ in range(n)]
    risk = [["0"] * n for _ in range(n)]
    for i in range(k):
        a, b = 2 * i, 2 * i + 1
        quality[a][b] = quality[b][a] = "100"
        if i == 0 or i == k - 1:
            quality[a][b] = {"quality": "0.001", "joint-milli": "0.001",
                             "risk": "100"}.get(name, "0")
            risk[a][b] = {"quality": "0", "risk": "0.999"}.get(name, "1")
        if i + 1 < k:
            # Old and new tails are b and a, old and new heads are a+2 and b+2.
            quality[b][a+2] = quality[a][b+2] = "100"
            if name in ("risk", "no-mix"):
                quality[a][a+2] = quality[b][b+2] = "100"
            if name not in ("quality", "no-mix"):
                risk[a][a+2] = risk[b][b+2] = "1"
    for matrix in (quality, risk):
        lines.extend(" ".join(row) for row in matrix)
    lines.append("0")
    for a in range(1, n, 2):
        lines.extend([f"{a} {a + 1}"] * 2)
    return ("\n".join(lines) + "\n").encode("ascii")


def main():
    parser = argparse.ArgumentParser()
    task = parser.add_mutually_exclusive_group()
    task.add_argument("--create", action="store_true",
                      help="Create missing .in.gz fixtures, never replace a fixture.")
    task.add_argument("--native", nargs=2, metavar=("CASE", "K"))
    args = parser.parse_args()
    if args.native:
        name, k = args.native
        sys.stdout.buffer.write(native(name, int(k)))
        return
    folder = HOME / "cases"
    if args.create:
        folder.mkdir(exist_ok=True)
    for name, sizes in CASES.items():
        for k in sizes:
            blob = native(name, k)
            file = folder / f"{name}-{k}.in.gz"
            if args.create and not file.exists():
                with file.open("xb") as stream:
                    stream.write(gzip.compress(blob, mtime=0))
            assert gzip.decompress(file.read_bytes()) == blob
            print(file.name, hashlib.sha256(blob).hexdigest())


if __name__ == "__main__":
    main()
