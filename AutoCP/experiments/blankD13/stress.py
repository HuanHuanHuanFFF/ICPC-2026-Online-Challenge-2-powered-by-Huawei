"""Independent exact-cost adversaries. Their budgets have literally zero slack."""
import itertools
import pathlib
import random
import subprocess
import sys


root = pathlib.Path(__file__).resolve().parents[3] / "build" / "cf2291"
work = root / "blankD13"


def create(q, count, seed):
    rng = random.Random(seed)
    n = q * count
    ids = list(range(n))
    rng.shuffle(ids)
    order = list(range(count)) * q
    rng.shuffle(order)
    window = []
    for t, i in enumerate(order):
        window.append((max(1, t + 1 - rng.randrange(1, 30)),
                       min(n, t + 1 + rng.randrange(1, 30))))
    price = [rng.randrange(1, 10001) for _ in range(n)]
    out = [rng.randrange(0, 50001) for _ in range(n)]
    chain = [[] for _ in range(count)]
    for t, i in enumerate(order):
        chain[i].append(t)
    pref = [[0] for _ in chain]
    for i, c in enumerate(chain):
        for x in c:
            pref[i].append(pref[i][-1] + out[x])
    dp = {(0,) * count: sum(price) + sum(out)}
    for t in range(n):
        layer = {}
        for state, cost in dp.items():
            so = sum(p[x] for p, x in zip(pref, state))
            for i, x in enumerate(state):
                if x == q:
                    continue
                j = chain[i][x]
                if not window[j][0] <= t + 1 <= window[j][1]:
                    continue
                nxt = state[:i] + (x + 1,) + state[i + 1:]
                val = cost + price[j] * so
                if nxt not in layer or val < layer[nxt]:
                    layer[nxt] = val
        dp = layer
    B = min(dp.values())
    path = work / f"cap-{count}-{q}-{seed}.in"
    with path.open("w") as f:
        print(n, 1, B, file=f)
        inv = sorted(range(n), key=ids.__getitem__)
        for j in inv:
            print(50, out[j], price[j], 1, file=f)
        f.write((" ".join(["0"] * n) + "\n") * (2 * n))
        print(n - count, file=f)
        for c in chain:
            for i, j in itertools.pairwise(c):
                print(ids[i] + 1, ids[j] + 1, file=f)
        for j in inv:
            print(*window[j], file=f)
    return path


def check(path):
    out = path.with_suffix("." + sys.argv[1] + ".out")
    with path.open("rb") as src, out.open("wb") as dst:
        subprocess.run([work / (sys.argv[1] + ".exe"), *sys.argv[2:]], stdin=src, stdout=dst, check=True,
                       creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0))
    res = subprocess.run([root / "score.exe", path, out], capture_output=True, text=True)
    print(path.stem, " ".join((res.stdout + res.stderr).splitlines()[:2]))


extra = "--extra" in sys.argv
if extra:
    sys.argv.remove("--extra")
cases = [(6, 3), (15, 3), (40, 3), (80, 3), (26, 4)]
if extra:
    cases += [(25, 5)]
for q, count in cases:
    for seed in (13, 2291):
        check(create(q, count, seed))
