"""Independent physical read-back for all star and five-label controls."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from math import comb, factorial
import argparse
import gzip
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from audit import exp_minus, milli, show

HUB, S = 1, (0, 2, 3, 4)
COST = 530095
CAP = 530719
A = (1 << HUB) | sum(1 << i for i in range(5, 129))
B = A ^ (2**250-1)
HIDDEN = [1 << HUB | 1 << i for i in S]
EXPECTED = [(1, 8), (8, 5), (6, 3), (3, 10)]


def grade(led):
    cost, g, r = led
    assert cost <= CAP
    lo, hi = exp_minus((F(cost, CAP)+F(r, 500000))/2)
    u = F(100*(500000+g), 50400000)
    return u*lo*lo, u*hi*hi


def expected(h, z, t, extra=0):
    assert not h or z < 2
    tip = 100000*z if not h else 80000 if not z else 60000+extra
    r = 800 if h else 880-40*z
    return COST+500*h+124*z+t, 34650000+tip+t, 49500+r+t


class Panel:
    def __init__(self, path):
        blob = gzip.decompress(path.read_bytes())
        self.hash = sha256(blob).hexdigest()
        tok = iter(blob.split())
        self.n, initial, self.cap = (int(next(tok)) for _ in range(3))
        n = self.n
        assert n in (10, 500) and initial == 100 and 1 <= self.cap <= 10**15
        self.jobs = [tuple(int(next(tok)) for _ in range(4)) for _ in range(n)]
        assert all(q == p == r == 1 and 1 <= o <= 50000 for q, o, p, r in self.jobs)
        self.G, self.R = ([[milli(next(tok), max_v) for _ in range(n)]
                            for _ in range(n)] for max_v in (100000, 1000))
        assert all(self.G[i][i] == self.R[i][i] == 0 for i in range(n))
        assert int(next(tok)) == 0
        self.win = [(int(next(tok))-1, int(next(tok))-1) for _ in range(n)]
        assert next(tok, None) is None
        self.pairs = sorted(set(self.win))
        self.ids = [self.pairs.index(w) for w in self.win]
        assert len(self.pairs)*2 == n
        for i, (a, b) in enumerate(self.pairs):
            assert 0 <= a < b < n and self.ids[a] == self.ids[b] == i
            assert sum(a <= l <= u <= b for l, u in self.win) == b+1-a
        self.base = n*100+sum(o*(n-i) for i, (_, o, _, _) in enumerate(self.jobs))
        self.delta = [(b-a)*(self.jobs[b][1]-self.jobs[a][1]) for a, b in self.pairs]
        if n == 10:
            assert self.delta == [7, 5, 7, 5, 4] and self.cap == self.base+14
            return
        assert self.base == COST and self.cap == CAP
        assert self.delta == [124, 500, 124, 124, 124]+[1]*245
        assert self.ids == [0, 0, 1, 2, 2, 3, 3, 1, 4, 4]+[i for i in range(5, 250) for _ in range(2)]
        self.scores = [self.G[i-1][j-1] for i, j in EXPECTED]
        self.edges = 0
        for j, (l, r) in enumerate(zip(self.ids, self.ids[1:])):
            for a, b in product((0, 1), repeat=2):
                if l == r and a != b:
                    continue
                p, q = sum(self.win[j])-j if a else j, sum(self.win[j+1])-j-1 if b else j+1
                g, v = self.G[p][q], self.R[p][q]
                if HUB in (l, r):
                    site = (l, r)[l == HUB]
                    h, z = (a, b) if l == HUB else (b, a)
                    if h == z == 1:
                        assert EXPECTED[S.index(site)] == (p+1, q+1) and v == 200
                    else:
                        assert (g, v) == {(0, 0): (0, 220), (0, 1): (100000, 180),
                                          (1, 0): (20000, 200)}[h, z]
                else:
                    offset = int(l == r and l >= 5 and a)
                    assert (g, v) == (70000+offset, 100+offset)
                self.edges += 1

    def raw(self, mask):
        z = [mask >> i & 1 for i in self.ids]
        seq = [sum(self.win[i])-i if x else i for i, x in enumerate(z)]
        assert sorted(seq) == list(range(self.n))
        c = g = r = 0
        k = 100
        for j, t in enumerate(seq):
            assert self.win[t][0] <= j <= self.win[t][1]
            _, o, p, q = self.jobs[t]
            c += p*k+o*q
            k += o
            if j:
                g += self.G[seq[j-1]][t]
                r += self.R[seq[j-1]][t]
        assert c == self.base+sum(d for i, d in enumerate(self.delta) if mask >> i & 1)
        if self.n == 500 and c <= CAP:
            h = (mask >> HUB) & 1
            satellites = [j for j in S if mask >> j & 1]
            t = (mask >> 5).bit_count()
            special = self.scores[S.index(satellites[0])] if h and satellites else 0
            assert (c, g, r) == expected(h, len(satellites), t, special)
        return c, g, r


def audit_five():
    x, y = (Panel(HERE/"star"/name) for name in ("five-off.in.gz", "five-on.in.gz"))
    changed = []
    for mask in range(32):
        before, after = x.raw(mask), y.raw(mask)
        assert before[0] == after[0] and before[2] == after[2]
        if before[0] <= x.cap and before != after:
            assert mask.bit_count() == 2 and after[1]-before[1] == 100000
            assert (mask ^ 5).bit_count() >= 2 and (mask ^ 26).bit_count() >= 2
            assert sum(x.raw(mask ^ 1 << i)[0] <= x.cap for i in range(5)) == 2
            changed.append(mask)
    assert set(changed) == {3, 6, 12, 9, 17}
    return {"low": x.hash, "high": y.hash, "hidden": changed, "endpoints": [5, 26]}


def compare(a, b):
    assert a.cap == b.cap and a.win == b.win and a.jobs == b.jobs and a.R == b.R
    altered = [(i+1, j+1) for i in range(500) for j in range(500) if a.G[i][j] != b.G[i][j]]
    truth = [e for j, e in enumerate(EXPECTED) if a.scores[j] != b.scores[j]]
    assert sorted(altered) == sorted(truth)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    five = audit_five()
    chart = Panel(HERE/"star"/"zero.in.gz")
    assert (A ^ B).bit_count() == 250
    old, full = grade(chart.raw(A)), grade(chart.raw(B))
    low = grade(expected(1, 1, 0, 0))
    assert full[0] > old[1] and old[0] > low[1]
    legal = 0
    classes = 0
    for h, z, t in product((0, 1), range(5), range(246)):
        if 500*h+124*z+t > 624:
            continue
        mask = h << HUB | sum(1 << i for i in S[:z]) | ((1 << t)-1) << 5
        actual = chart.raw(mask)
        assert actual == expected(h, z, t)
        legal += comb(4, z)*comb(245, t)
        classes += 1
        if h == z == 1:
            assert t == 0
        elif h:
            assert t <= 124
            assert t == 124 or grade(actual)[0] > old[1]
        elif not z:
            assert grade(actual)[1] < low[0]
        else:
            assert grade(actual)[0] > old[1]
    assert legal == (15*2**245 + sum(comb(245, t) for t in range(129))
                     +sum(comb(245, t) for t in range(125))+4)
    # Verify each designated vertex is the only legal use of the contact.
    for m in HIDDEN:
        assert (A ^ m).bit_count() == (B ^ m).bit_count() == 125
        assert chart.raw(m)[0] == CAP and chart.raw(m)[1] == 34710000
        assert all(v > 0 for v in chart.delta)
    lo, hi = exp_minus(F(124, 500000))
    threshold = tuple(F(35230124, 1000)*u-35210 for u in (lo, hi))
    assert F(11388, 1000) < threshold[0] <= threshold[1] < F(11389, 1000)
    report = {"five": five, "legal": str(legal), "classes": classes, "edge_entries": chart.edges,
              "old": show(old), "new": show(full), "break_even": show(threshold),
              "four_low": show(low), "disclosed_best_without_gates": show(grade(chart.raw(0))),
              "panels": []}
    table = [["panel", "step", "flip_1based", "mask", "cost", "G_milli", "R_milli", "points17"]]
    for f in sorted((HERE/"star").glob("*.in.gz")):
        name = f.name.removesuffix(".in.gz")
        if name.startswith("five"):
            continue
        g = Panel(f)
        compare(chart, g)
        gates = [grade(g.raw(mask)) for mask in HIDDEN]
        ok = [i for i, val in enumerate(gates) if val[0] > old[1]]
        assert all(val[0] > old[1] or val[1] < old[0] for val in gates)
        if name.startswith("tick-"):
            assert g.scores == [11388+int(z) for z in name[5:]]
            assert ok == [j for j, z in enumerate(name[5:]) if z == "1"]
        chosen = ok[0] if ok else g.scores.index(max(g.scores))
        path = [*range(5, 129), S[chosen], HUB, *(j for j in S if j != S[chosen]), *range(129, 250)]
        assert sorted(path) == list(range(250))
        mask, seen = A, []
        for j, flip in enumerate([-1]+path):
            if j:
                mask ^= 1 << flip
            book = g.raw(mask)
            assert book[0] <= CAP
            val = grade(book)
            if j == 125:
                assert mask == HIDDEN[chosen]
            else:
                assert not j or val[0] > old[1]
            seen.append(val)
            table.append([name, j, flip+1, hex(mask), *book, show(val)])
        assert mask == B and min(seen) == min(old, max(gates))
        report["panels"].append(dict(name=name, sha256=g.hash, values=g.scores,
            raw_gates=[show(v) for v in gates], certified_floor=show(min(seen)),
            no_valley_paths=str(len(ok)*factorial(124)**2)))
    assert len(report["panels"]) == 18
    raw = "".join("\t".join(map(str, r))+"\n" for r in table).encode()
    summary = (json.dumps(report, indent=2)+"\n").encode()
    for name, blob in [("steps.tsv.gz", raw), ("summary.json", summary)]:
        path = HERE/"star"/name
        if args.create and not path.exists():
            with path.open("xb") as stream:
                stream.write(gzip.compress(blob, mtime=0) if path.suffix == ".gz" else blob)
        saved = path.read_bytes()
        assert (gzip.decompress(saved) if path.suffix == ".gz" else saved) == blob
        print(name, sha256(blob).hexdigest())
    print({k: v for k, v in report.items() if k != "panels"})


if __name__ == "__main__":
    main()
