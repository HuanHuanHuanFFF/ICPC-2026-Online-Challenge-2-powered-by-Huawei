"""Exact finite certificates for the 498-job triangle observations."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from pathlib import Path
import argparse
import gzip
import json
import sys

HERE = Path(__file__).resolve().parent
OUT = HERE/"triangles"
sys.path.insert(0, str(HERE.parent))
from audit import exp_minus, milli, show

K = 249
N = 498
TRI = 124
FULL = 2**K-1
BOUND = 24999
G0 = 17202124
BUDGET = 20000000000


def activation(j):
    # Labels in the native order are v0,p1,v1,p2,...,p124,v124.
    result = [2*j-1, 2*j-2]
    for i in range(j+1, TRI+1):
        result.extend((2*i-1, 2*i-2))
    result.append(2*TRI)
    for i in reversed(range(1, j)):
        result.extend((2*i-2, 2*i-1))
    return result


def gain(mask, x):
    total = G0-51000*sum(mask >> i & 1 for i in range(0, K, 2))
    for j in range(1, TRI+1):
        a, b, c = (mask >> i & 1 for i in (2*j-2, 2*j-1, 2*j))
        total += (50999+x[j-1]+x[j])*a*b
        total += (-50000-x[j-1]-x[j])*b*c
        total += (102000+x[j-1]-x[j])*a*c
    return total


def check_local():
    coeffs = set()
    for a, p, b, q, c in product((0, 1), repeat=5):
        v = a*p-p*b-a*b+b*q-q*c+b*c
        coeffs.add(v)
        if a+p+b+q+c in (0, 1, 4, 5):
            assert v == 0
    assert coeffs == {-1, 0, 1}
    for a, b, c in product((-BOUND, 0, BOUND), repeat=3):
        ab, bc, ca = 50999+a+b, -50000-a-b, 102000+a-b
        assert bc < 0 and ab > 0 and ab+bc == 999
        assert 102000+a-b-51000 >= 1002
        assert -51000+bc+ca+(50999+b+c) >= 2001
        if b == 0:
            assert -51000+bc+ca == 1000
        assert 0 <= 50000+a+b <= 100000
        # At the first triangle the left coefficient is fixed to x0=0.
        assert 0 <= 74000+b <= 100000
        assert 0 <= 50000-a-b <= 100000 and 0 <= 50000+a-b <= 100000
    # Integer inequalities behind the entropy bound and the sign tests.
    m = BOUND+1
    assert m**246*40**98 > (57*(123*(m*m-1)+1))**98
    assert F(22, 7)*F(2719, 1000)/6 < F(57, 40)
    assert F(497, BUDGET) < F(1, 498000+G0)
    assert F(497, BUDGET) < F(1, 498000+G0+49997)
    assert F(51, 498+F(G0, 1000)) > F(7, 5000)+F(1, BUDGET)
    assert F(26, 498+F(G0, 1000)-25) > F(7, 5000)+F(1, BUDGET)
    for j in range(1, TRI+1):
        plan = activation(j)
        assert sorted(plan) == list(range(K))
        z = 0
        for t, i in enumerate(plan):
            if t == 0:
                assert i == 2*j-1
            elif t == 1:
                assert i == 2*j-2 and z == 1 << (i+1)
            elif i % 2 == 1:
                assert (z >> (i-1) & 5) in (0, 5)
            elif i == K-1:
                assert z >> (i-2) & 3 == 3
            elif (i // 2) >= j:
                assert z >> (i-2) & 3 == 3
                assert z >> (i+1) & 3 == 1
            else:
                assert z >> (i+1) & 3 == 2
                assert i == 0 or z >> (i-2) & 3 == 0
            z |= 1 << i
        assert z == FULL


class Read:
    def __init__(self, path):
        blob = gzip.decompress(path.read_bytes())
        self.signature = sha256(blob).hexdigest()
        tok = iter(blob.split())
        assert tuple(int(next(tok)) for _ in range(3)) == (N, 100, BUDGET)
        self.jobs = [tuple(int(next(tok)) for _ in range(4)) for _ in range(N)]
        assert all(q == p == r == 1 and o in (1, 2) for q, o, p, r in self.jobs)
        self.G, self.R = ([[milli(next(tok), high) for _ in range(N)] for _ in range(N)]
                          for high in (100000, 1000))
        assert all(self.G[i][i] == self.R[i][i] == 0 for i in range(N))
        assert int(next(tok)) == 0
        self.win = [(int(next(tok))-1, int(next(tok))-1) for _ in range(N)]
        assert next(tok, None) is None
        positions = sorted(set(self.win))
        self.node = [positions.index(w) for w in self.win]
        assert len(positions) == K
        for i, (a, b) in enumerate(positions):
            assert 0 <= a < b < N and self.node[a] == self.node[b] == i
            assert sum(a <= l <= u <= b for l, u in self.win) == b-a+1
            assert self.jobs[b][1] == 1 and self.jobs[a][1] == 1+int(i % 2 == 0)
            assert b-a == (497-2*i if i % 2 == 0 else 1)
        self.base = 100*N+sum((N-i)*v[1] for i, v in enumerate(self.jobs))
        assert self.base < BUDGET
        cells = {}
        for i, (a, b) in enumerate(zip(self.node, self.node[1:])):
            assert (a, b) not in cells
            cells[a, b] = i

        def contact(a, b, left, right):
            j = cells[a, b]
            x = sum(self.win[j])-j if left else j
            y = sum(self.win[j+1])-j-1 if right else j+1
            return self.G[x][y], self.R[x][y]

        self.x = [0]
        first = self.real(0, hypothesis=False)
        assert first == (self.base, G0, 50450)
        for j in range(1, TRI+1):
            l, p, r = 2*j-2, 2*j-1, 2*j
            # Read the interaction on (l,p) from its literal four values.
            t = sum(contact(l, p, u, v)[0]*(1 if u == v else -1)
                    for u, v in product((0, 1), repeat=2))
            self.x.append(t-50999-self.x[-1])
            assert abs(self.x[-1]) <= BOUND
            for a, b, c in product((0, 1), repeat=3):
                actual = [contact(l, p, a, b), contact(p, r, b, c), contact(r, l, c, a)]
                assert sum(v for _, v in actual) == 300
                d = self.x[j-1]+self.x[j]
                e = self.x[j-1]-self.x[j]
                target = 98001-(51000 if j == 1 else 75000)*a+24000*c
                target += (50999+d)*a*b+(-50000-d)*b*c+(102000+e)*c*a
                assert sum(v for v, _ in actual) == target
            assert all(contact(p, p, a, a) == (40000, 100) for a in (0, 1))
        assert self.x[-1] == 0
        assert contact(K-1, K-1, 0, 0) == (90000, 850)
        assert contact(K-1, K-1, 1, 1) == (15000, 150)

    def real(self, mask, hypothesis=True):
        word = [sum(self.win[j])-j if mask >> v & 1 else j for j, v in enumerate(self.node)]
        assert sorted(word) == list(range(N))
        C = G = R = 0
        ctx = 100
        for j, v in enumerate(word):
            assert self.win[v][0] <= j <= self.win[v][1]
            _, o, p, q = self.jobs[v]
            C += ctx*p+o*q
            ctx += o
            if j:
                G += self.G[word[j-1]][v]
                R += self.R[word[j-1]][v]
        assert C == self.base-sum(497-2*i for i in range(0, K, 2) if mask >> i & 1)
        assert C <= BUDGET and R == 50450-700*(mask >> (K-1) & 1)
        if hypothesis:
            assert G == gain(mask, self.x)
        return C, G, R


def points(ledger):
    c, g, r = ledger
    lo, hi = exp_minus(F(c, BUDGET)+F(r, 500000))
    unit = F(100*(498000+g), 50198000)
    return unit*lo, unit*hi


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    check_local()
    report = dict(rings=TRI, unknowns=TRI-1, local_coefficients=[-1, 0, 1],
                  unrestricted_lower=99, pair_query_exact=123, certified_steps=TRI*K,
                  observed_per_panel=2+2*K, panels=[])
    common = None
    rows = [["panel", "step", "physical_label_one_based", "C", "G_milli", "R_milli", "points17"]]
    for name in ("zero", "negative", "positive", "one", "last", "alternating"):
        graph = Read(OUT/f"{name}.in.gz")
        reads = [graph.real(m) for m in [0, FULL]+[1 << i for i in range(K)]+
                 [FULL ^ 1 << i for i in range(K)]]
        if common is None:
            common = reads
        assert reads == common
        # The 123 pair readings determine all tick values, recursively.
        observed = [0]
        for i in range(1, TRI):
            value = graph.real(3 << (2*i-2))[1]-G0+1
            observed.append(value-observed[-1])
        assert observed == graph.x[:-1]
        z = [graph.x[i]+graph.x[i+1] for i in range(TRI)]
        j = 1+z.index(max(z))
        root, full = points(reads[0]), points(reads[1])
        current, previous = 0, root
        lowest = root
        for t, bit in enumerate([-1]+activation(j)):
            if t:
                current |= 1 << bit
            led = graph.real(current)
            grade = points(led)
            if t != 2:
                assert previous == grade or grade[0] > previous[1]
            elif max(z) < 1:
                assert grade[1] < root[0]
            else:
                assert grade[0] > previous[1]
            lowest = min(lowest, grade)
            previous = grade
            rows.append([name, t, bit+1, *led, show(grade)])
        assert previous == full and full[0] > root[1]
        assert (lowest == root) == (max(z) > 0)
        report["panels"].append(dict(name=name, raw_sha256=graph.signature, seed=j,
                                      best_z=max(z), C0=reads[0][0], C1=reads[1][0],
                                      old=show(root), new=show(full), given_path_min=show(lowest),
                                      no_valley=(lowest == root)))
    for name, data in (("summary.json", (json.dumps(report, indent=2)+"\n").encode()),
                       ("steps.tsv.gz", "".join("\t".join(map(str, r))+"\n" for r in rows).encode())):
        file = OUT/name
        if args.create and not file.exists():
            with file.open("xb") as out:
                out.write(gzip.compress(data, mtime=0) if name.endswith(".gz") else data)
        actual = file.read_bytes()
        assert (gzip.decompress(actual) if file.suffix == ".gz" else actual) == data
        print(name, sha256(data).hexdigest())
    print(report)


if __name__ == "__main__":
    main()
