"""Generate the given paid-window charts. All quality and risk entries use thousandths."""
from hashlib import sha256
from itertools import product
from pathlib import Path
import argparse
import gzip

HERE = Path(__file__).resolve().parent
DATA = HERE/"inputs"


def token(z):
    assert 0 <= z <= 100000
    return str(z//1000) if z % 1000 == 0 else f"{z//1000}.{z%1000:03d}"


def native(series, d, u, w):
    T, M = (33331, 66668) if series == "wide" else (19998, 80000)
    assert not sum(d) and len(d) == len(u) == len(w) == 125
    assert all(abs(v) <= T for v in d+u+w)
    b = [0, 1113]+[496-4*i for i in range(2, 124)]+[1]
    if series != "first":
        b[1] -= 13
        b[3] += 13
    labels = [v for i in range(124) for v in (2*i, 2*i+1, 2*i+1)]
    labels += [248]+list(range(248, -1, -2))+[249, 249]
    assert len(labels) == 500
    loc = [[j for j, y in enumerate(labels) if y == x] for x in range(250)]
    assert all(len(p) == 2 for p in loc)
    jobs = []
    for j, v in enumerate(labels):
        first = j == loc[v][0]
        if v == 249:
            o, p = (39997, 9999) if first else (40001, 10000)
        elif v % 2:
            o, p = 50000-(b[(v+1)//2] if first else 0), 1
        else:
            o, p = 50000-int(not first), 1
        jobs.append((1, o, p, 10000))
    C = 0
    length = 200000
    for _, o, p, q in jobs:
        C += length*p+o*q
        length += o
    lines = [f"500 200000 {C}"]
    lines += [" ".join(map(str, job)) for job in jobs]
    G = [[0]*500 for _ in range(500)]
    R = [[0]*500 for _ in range(500)]
    used = set()
    for j, (a, b) in enumerate(zip(labels, labels[1:])):
        for x, y in product((0, 1), repeat=2):
            if a == b and x != y:
                continue
            r = sum(loc[a])-j if x else j
            s = sum(loc[b])-j-1 if y else j+1
            assert r != s and (r, s) not in used
            used.add((r, s))
            if a == b:
                g, risk = 0, 100+int(a % 2 and a != 249 and x)
            elif b == 249:
                assert a == 0
                g, risk = T+1+(d[0]-1)*x*y, 100
            elif a % 2 == 0 and b % 2 == 0:
                assert a == b+2
                g, risk = T+1+(d[a//2]-1)*x*y, 100
            else:
                i = (min(a, b)//2+1)
                assert b == a+1
                private, connector = (x, y) if a % 2 else (y, x)
                z = w[i] if a % 2 else u[i]
                g = T+M//2 if not private else T+(M-1 if connector else z)
                risk = 100-private*connector
            G[r][s] = g
            R[r][s] = risk
    assert len(used) == 1744
    for matrix in G, R:
        lines += [" ".join(map(token, entries)) for entries in matrix]
    lines.append("0")
    lines += [f"{loc[v][0]+1} {loc[v][1]+1}" for v in labels]
    return ("\n".join(lines)+"\n").encode("ascii")


def variants():
    z = [0]*125
    for family in ("first", "base", "wide"):
        yield family+"-zero", (family, z, z, z)
        yield family+"-first", (family, z, [0, 1]+z[2:], z)
    T = 33331
    for i in (1, 3, 124):
        d = z.copy()
        d[0], d[i] = -1, 1
        yield f"wide-d{i}", ("wide", d, z, z)
    yield "wide-u3", ("wide", z, [0, 0, 0, 1]+z[4:], z)
    yield "wide-w124", ("wide", z, z, z[:124]+[1])
    yield "wide-negative", ("wide", z, [0]+[-T]*124, [0]+[-T]*124)
    yield "wide-extreme", ("wide", [0]+[T, -T]*62, [0]+[-T, T]*62, [0]+[T]*124)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    args = p.parse_args()
    if args.create:
        DATA.mkdir(exist_ok=True)
    for name, params in variants():
        blob = native(*params)
        file = DATA/f"{name}.in.gz"
        if args.create and not file.exists():
            with file.open("xb") as out:
                out.write(gzip.compress(blob, mtime=0))
        assert gzip.decompress(file.read_bytes()) == blob
        print(name, sha256(blob).hexdigest())


if __name__ == "__main__":
    main()
