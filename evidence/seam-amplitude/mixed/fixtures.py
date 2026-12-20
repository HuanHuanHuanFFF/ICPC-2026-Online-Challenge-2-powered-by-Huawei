"""Frozen two-bit-contact panels. No external data or solver."""
import argparse
import gzip
from hashlib import sha256
from pathlib import Path
import sys

HOME = Path(__file__).resolve().parent
DATA = HOME/"inputs"
CASES = [
    ("ring-origin", "ring", 0, 800),
    ("ring-first", "ring", 25000, 800),
    ("ring-minus", "ring", -13000, 800),
    ("ring-plus", "ring", 13000, 800),
    ("small-low", "small", 0, 800),
    ("small-high", "small", 100000, 800),
    ("late-low", "late", 0, 800),
    ("late-high", "late", 100000, 800),
    ("base-low", "base", 0, 800),
    ("base-high", "base", 100000, 800),
    ("coarse-low", "coarse", 0, 700),
    ("coarse-high", "coarse", 100000, 700),
    ("tight-low", "tight", 0, 700),
    ("tight-high", "tight", 100000, 700),
    ("center-low", "center", 0, 700),
    ("center-lower-tick", "center", 96663, 700),
    ("center-upper-tick", "center", 96664, 700),
    ("center-high", "center", 100000, 700),
    ("center-risk", "center", 0, 1000),
]


def fixed(x):
    assert 0 <= x <= 100000
    return str(x//1000) if x % 1000 == 0 else f"{x//1000}.{x%1000:03d}"


def native(mode, s, r):
    n = 8 if mode in ("ring", "small") else 500
    M = (n-8)//2
    center = mode in ("base", "coarse", "tight", "center")
    changed = mode in ("coarse", "tight", "center")
    if mode == "ring":
        out = [2, 2, 16, 58, 2, 2, 16, 6]
        slack = 35
    else:
        d = 7 if n == 8 else 252
        out = [2, 2+2*d, 2, 2, 2+2*d, 2+3*d+(0 if center else M), 2, 2+3*d//7]
        out += ([3, 2]*123+[2, 3]*123) if center else [2, 3]*M
        slack = d-(123 if center else 0)
    budget = 100*n+sum((n-i)*o for i, o in enumerate(out))+slack
    rows = [f"{n} 100 {budget}"]
    rows.extend(f"{i+1 if i < 8 else 1} {out[i]} 1 1" for i in range(n))
    gain = [[0]*n for _ in range(n)]
    risk = [[0]*n for _ in range(n)]
    pairs = [(0, 7), (1, 2), (3, 4), (5, 6)]+[(j, j+1) for j in range(8, n, 2)]
    windows = sorted((v, a, b) for a, b in pairs for v in (a, b))
    flip = [a+b-v for v, a, b in windows]
    for j, (a, b) in enumerate(pairs[1:4]):
        gain[a][b] = 76000+2000*j
        gain[b][a] = 82000+2000*j
        risk[a][b], risk[b][a] = (400, 500, 600)[j], (370, 420, 300)[j]
    for j, (a, b) in enumerate(pairs[4:]):
        better = 1 if center and j < 123 else -1
        gain[a][b] = (51000, 79000, 95000)[j%3] if changed else 75000
        risk[a][b] = (20, 100, 180)[j%3] if changed else 100
        gain[b][a] = gain[a][b]+better
        risk[b][a] = risk[a][b]-better
    for pos in range(0, 7, 2):
        j = pos//2
        for left, a in enumerate((pos, flip[pos])):
            for right, b in enumerate((pos+1, flip[pos+1])):
                if left == right:
                    g = 90000
                    e = 150 if left else 250
                    if j == 0 and left and mode in ("tight", "center"):
                        g, e = (95000 if mode == "tight" else 100000), 100
                elif mode == "ring":
                    loss = (5000, 30000, 55000, 30000)[j]+s*(-1)**j
                    g, e = 90000-loss, 800
                elif not changed:
                    g = ((78000, 10000), (10000, 70000), (77000, 10000), (s, 10000))[j][left]
                    e = 800
                else:
                    g = ((89000, 1000), (1000, 86000), (80000, 1000), (s, 1000))[j][left]
                    e = ((500, 1000), (1000, 300), (500, 1000), (r, 1000))[j][left]
                    if j == 2 and not left and mode == "coarse":
                        g, e = 89000, 350
                gain[a][b], risk[a][b] = g, e
    for j in range(7, n-1, 2):
        for x, a in enumerate((j, flip[j])):
            for y, b in enumerate((j+1, flip[j+1])):
                bad = changed and j > 7 and (x, y) == (0, 1)
                gain[a][b], risk[a][b] = (5000, 980) if bad else (75000, 100)
    for mat in (gain, risk):
        for row in mat:
            rows.append(" ".join(map(fixed, row)))
    rows.append("0")
    rows.extend(f"{a+1} {b+1}" for _, a, b in windows)
    return ("\n".join(rows)+"\n").encode("ascii")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--native", choices=[a[0] for a in CASES])
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    if args.create:
        DATA.mkdir(exist_ok=True)
    for name, *params in CASES:
        if args.native and name != args.native:
            continue
        blob = native(*params)
        if args.native:
            sys.stdout.buffer.write(blob)
            return
        file = DATA/f"{name}.in.gz"
        if args.create and not file.exists():
            with file.open("xb") as output:
                output.write(gzip.compress(blob, mtime=0))
        assert gzip.decompress(file.read_bytes()) == blob
        print(name, sha256(blob).hexdigest())


if __name__ == "__main__":
    main()
