"""The triangular chain in the exact native input grammar."""
from hashlib import sha256
from pathlib import Path
import argparse
import gzip

HOME = Path(__file__).resolve().parent
DATA = HOME/"triangles"
RINGS = 124
LIMIT = 24999


def token(x):
    assert 0 <= x <= 100000
    return str(x//1000) if x % 1000 == 0 else f"{x//1000}.{x%1000:03d}"


def native(values):
    assert len(values) == RINGS-1 and max(map(abs, values)) <= LIMIT
    x = [0]+values+[0]
    tags = []
    for j in range(RINGS):
        tags.extend([2*j, 2*j+1, 2*j+1])
    tags.append(2*RINGS)
    tags.extend(2*i for i in reversed(range(RINGS+1)))
    n = len(tags)
    assert n == 498
    loc = [[i for i, x in enumerate(tags) if x == y] for y in tags]
    out = [f"{n} 100 20000000000"]
    for i, v in enumerate(tags):
        size = 1+int(v % 2 == 0 and i == loc[i][0])
        out.append(f"1 {size} 1 1")
    G = [["0"]*n for _ in range(n)]
    R = [["0"]*n for _ in range(n)]
    touched = set()
    for pos, (a, b) in enumerate(zip(tags, tags[1:])):
        for l in (0, 1):
            for r in (0, 1):
                if a == b and l != r:
                    continue
                u = sum(loc[pos])-pos if l else pos
                v = sum(loc[pos+1])-pos-1 if r else pos+1
                assert (u, v) not in touched and u != v
                touched.add((u, v))
                risk = 100
                if a == b:
                    if a == 2*RINGS:
                        g, risk = (90000, 850) if not l else (15000, 150)
                    else:
                        g = 40000
                elif a % 2 == 0 and b == a+1:
                    i = a//2+1
                    gain = 74000 if i == 1 else 50000
                    only_l = 47001 if i == 1 else 23001
                    g = ((46001, 22001), (only_l, gain+x[i-1]+x[i]))[l][r]
                elif a % 2 == 1:
                    i = (a+1)//2
                    assert b == a+1
                    g = ((0, 76000), (24000, 50000-x[i-1]-x[i]))[l][r]
                else:
                    assert b == a-2
                    i = a//2
                    g = ((52000, 0), (0, 50000+x[i-1]-x[i]))[l][r]
                G[u][v], R[u][v] = token(g), token(risk)
    for matrix in G, R:
        out.extend(" ".join(row) for row in matrix)
    out.append("0")
    out.extend(f"{a+1} {b+1}" for a, b in loc)
    return ("\n".join(out)+"\n").encode("ascii")


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    args = p.parse_args()
    if args.create:
        DATA.mkdir(exist_ok=True)
    for name, vals in [
        ("zero", [0]*123), ("negative", [-LIMIT]*123), ("positive", [LIMIT]*123),
        ("one", [0]*61+[1]+[0]*61), ("last", [-1, 1]*60+[-1, 1, 0]),
        ("alternating", [-LIMIT, LIMIT]*61+[-LIMIT]),
    ]:
        data = native(vals)
        dst = DATA/f"{name}.in.gz"
        if args.create and not dst.exists():
            with dst.open("xb") as stream:
                stream.write(gzip.compress(data, mtime=0))
        assert gzip.decompress(dst.read_bytes()) == data
        print(name, sha256(data).hexdigest())


if __name__ == "__main__":
    main()
