"""Smoke-test boundary values and a flat landscape with 5000 precedence arcs."""
import pathlib
import random
import subprocess
import time

root = pathlib.Path(__file__).resolve().parents[3] / "build" / "cf2291"
work = root / "blankD13"


def validate(path):
    out = path.with_suffix(".out")
    start = time.perf_counter()
    with path.open("rb") as fin, out.open("wb") as fout:
        subprocess.run([work / "candidate.exe"], stdin=fin, stdout=fout, check=True, timeout=8,
                       creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0))
    elapsed = time.perf_counter() - start
    res = subprocess.run([root / "score.exe", path, out], capture_output=True, text=True)
    print(path.stem, f"{elapsed:.4f}s", " ".join((res.stdout + res.stderr).splitlines()))


unit = work / "one.in"
unit.write_text("1 1 1\n0 0 1 1\n0\n0\n0\n1 1\n")
validate(unit)

big = work / "flat.in"
n, m = 500, 5000
rng = random.Random(2291)
order = list(range(n))
rng.shuffle(order)
pos = [0] * n
for i, x in enumerate(order, 1):
    pos[x] = i
arcs = set()
while len(arcs) < m:
    a, b = sorted(rng.sample(range(n), 2))
    arcs.add((order[a] + 1, order[b] + 1))
budget = 10000 * (n * (200000 + 50000) + 50000 * n * (n - 1) // 2)
with big.open("w") as f:
    print(n, 200000, budget, file=f)
    f.write("100 50000 10000 10000\n" * n)
    f.write((" ".join(["0"] * n) + "\n") * (2 * n))
    print(m, file=f)
    for a, b in sorted(arcs):
        print(a, b, file=f)
    for x in pos:
        print(max(1, x - rng.randrange(1, 201)), min(n, x + rng.randrange(1, 201)), file=f)
validate(big)
