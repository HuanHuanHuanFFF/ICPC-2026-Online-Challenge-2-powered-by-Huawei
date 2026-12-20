"""Build and check the four independent central gates and five-pair exception."""
import argparse
import gzip
from hashlib import sha256
from itertools import product
from pathlib import Path

HERE = Path(__file__).resolve().parent
DATA = HERE/"star"
SAT = (0, 2, 3, 4)


def fixed(n):
    return str(n//1000) if n % 1000 == 0 else f"{n//1000}.{n%1000:03d}"


def native(five, amounts):
    labels = [0, 1, 1, 2, 2, 3, 3, 0, 4, 4] if five else (
        [0, 0, 1, 2, 2, 3, 3, 1, 4, 4]+[i for i in range(5, 250) for _ in range(2)])
    n = len(labels)
    win = [[i for i, u in enumerate(labels) if u == v] for v in labels]
    outputs = [1]*n
    for j, i in enumerate(labels):
        if j == win[j][1]:
            outputs[j] += [1, 5, 7, 5, 4][i] if five else (
                100 if i == 1 else 124 if i in SAT else 1)
    B = n*100+sum(v*(n-j) for j, v in enumerate(outputs))+(14 if five else 624)
    lines = [f"{n} 100 {B}"]
    lines.extend(f"1 {v} 1 1" for v in outputs)
    G = [[0]*n for _ in range(n)]
    R = [[0]*n for _ in range(n)]
    cells = []
    for p, (u, v) in enumerate(zip(labels, labels[1:])):
        for x, y in product((0, 1), repeat=2):
            if u == v and x != y:
                continue
            a = sum(win[p])-p if x else p
            b = sum(win[p+1])-p-1 if y else p+1
            gain, risk = 70000, 100
            if five and u != v:
                if x == y == 1:
                    cells.append((a, b))
                    gain = amounts[len(cells)-1]
            if not five:
                if 1 in (u, v):
                    h, z = (x, y) if u == 1 else (y, x)
                    gain = ((0, 100000), (20000, amounts[SAT.index(u if v == 1 else v)]))[h][z]
                    risk = ((220, 180), (200, 200))[h][z]
                    if h == z == 1:
                        cells.append((a, b))
                elif u == v and u >= 5 and x == 1:
                    gain, risk = 70001, 101
            G[a][b], R[a][b] = gain, risk
    assert len(cells) == len(amounts)
    for matrix in (G, R):
        lines.extend(" ".join(map(fixed, row)) for row in matrix)
    lines.append("0")
    lines.extend(f"{a+1} {b+1}" for a, b in win)
    return ("\n".join(lines)+"\n").encode("ascii")


def variants():
    yield "five-off", True, [0]*5
    yield "five-on", True, [100000]*5
    yield "zero", False, [0]*4
    yield "full", False, [100000]*4
    for pattern in product((0, 1), repeat=4):
        yield "tick-"+"".join(map(str, pattern)), False, [11388+i for i in pattern]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    if args.create:
        DATA.mkdir(exist_ok=True)
    for name, five, s in variants():
        blob = native(five, s)
        file = DATA/f"{name}.in.gz"
        if args.create and not file.exists():
            with file.open("xb") as output:
                output.write(gzip.compress(blob, mtime=0))
        assert gzip.decompress(file.read_bytes()) == blob
        print(name, sha256(blob).hexdigest())


if __name__ == "__main__":
    main()
