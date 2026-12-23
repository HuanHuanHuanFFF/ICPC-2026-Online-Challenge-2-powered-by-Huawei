"""Full local and prescribed-path verification of the one-step disclosure panels."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
import argparse
import gzip
import json
from pathlib import Path
import sys

HOME = Path(__file__).resolve().parent
ROOT = HOME/"rings"
sys.path.insert(0, str(HOME.parent))
from audit import exp_minus, milli, show

K = 250
COUNT = 83
LIMIT = 23999
FULL = (1 << K)-1
EPS = F(499, 10**9)+F(1, 500000)


def route(j):
    # Complete the first triple at j, then go right and then left.
    ring_order = list(range(j, COUNT))+list(reversed(range(j)))
    return [3*i+t for i in ring_order for t in (1, 2, 3)]+[0]


def diff(mask, t):
    # p=0, q=1, r=2, l=3. Units are milli-qualities.
    ones = mask.bit_count()
    if not ones:
        return 0
    if ones == 1:
        return {1: 0, 2: -74000, 4: -20000, 8: -20000}[mask]
    if ones == 2:
        return {3: t-1, 6: -24000-t, 12: -24000+t, 9: -24000-t,
                5: -20000, 10: -94000}[mask]
    if ones == 3:
        return {7: 49999, 11: -24001, 13: -28000, 14: -28000}[mask]
    return 41999


def coefficient(mask):
    return int(mask in (3, 12))-int(mask in (6, 9))


def state(z, i):
    x = z >> (3*i) & 15
    return (x >> 1) | ((x & 1) << 3)


def verify_intervals():
    # Local table signature at the two extremes and 0. All entries are affine.
    for m in range(16):
        for v in (-LIMIT, LIMIT):
            assert diff(m, v)-diff(m, 0) == coefficient(m)*v
        if m.bit_count() in (0, 1, 3, 4):
            assert coefficient(m) == 0
        if m.bit_count() == 2:
            assert diff(m, 0) <= -1
            if m != 3:
                assert max(diff(m, v) for v in (-LIMIT, LIMIT)) <= -1
    # Check every possible seed and every step against the least favorable
    # *independent* local value. No enumeration of global inputs is used.
    min_ratio = None
    for start in range(COUNT):
        path = route(start)
        assert sorted(path) == list(range(K))
        z = 0
        for j, who in enumerate(path, 1):
            z |= 1 << who
            if j <= 2:
                assert who == 3*start+j
                assert state(z, start) == (1 if j == 1 else 3)
                continue
            charge = 0
            for i in range(COUNT):
                local = state(z, i)
                charge += diff(local, 0)-LIMIT*abs(coefficient(local))
            t = sum(z >> i & 1 for i in range(0, K, 3))
            assert charge >= 2000*t > 0
            if min_ratio is None or charge < min_ratio*t:
                min_ratio = F(charge, t)
    assert F(2, 50400) > EPS
    return str(min_ratio)


def formula(mask, theta):
    return 22211000+sum(diff(state(mask, i), x) for i, x in enumerate(theta))


class Read:
    def __init__(self, path):
        raw = gzip.decompress(path.read_bytes())
        self.digest = sha256(raw).hexdigest()
        tok = iter(raw.split())
        n, l0, self.budget = [int(next(tok)) for _ in range(3)]
        assert (n, l0, self.budget) == (500, 100, 10**9)
        self.jobs = [tuple(int(next(tok)) for _ in range(4)) for _ in range(n)]
        assert all(q == pin == pout == 1 and o in (1, 2) for q, o, pin, pout in self.jobs)
        self.G, self.R = ([[milli(next(tok), high) for _ in range(n)]
                            for _ in range(n)] for high in (100000, 1000))
        assert all(self.G[i][i] == self.R[i][i] == 0 for i in range(n))
        assert int(next(tok)) == 0
        self.windows = [(int(next(tok))-1, int(next(tok))-1) for _ in range(n)]
        assert next(tok, None) is None
        self.pairs = sorted(set(self.windows))
        self.lab = [self.pairs.index(w) for w in self.windows]
        assert len(self.pairs) == K
        self.gaps = []
        for i, (a, b) in enumerate(self.pairs):
            assert 0 <= a < b < n and self.lab[a] == self.lab[b] == i
            assert sum(a <= u <= v <= b for u, v in self.windows) == b-a+1
            assert self.jobs[a][1] == 1 and self.jobs[b][1] == 1+int(i % 3 == 0)
            self.gaps.append((b-a)*int(i % 3 == 0))
        self.base = n*100+sum(o*(n-i) for i, (_, o, _, _) in enumerate(self.jobs))
        assert self.base+sum(self.gaps) <= self.budget
        contacts = {}
        for i, a in enumerate(self.lab[:-1]):
            edge = a, self.lab[i+1]
            assert edge not in contacts
            contacts[edge] = i
        def read_arc(a, b, l, r):
            j = contacts[a, b]
            u = sum(self.windows[j])-j if l else j
            v = sum(self.windows[j+1])-j-1 if r else j+1
            return self.G[u][v], self.R[u][v]
        self.theta = []
        for t in range(COUNT):
            cycle = [3*t+j for j in (1, 2, 3, 0)]
            current = read_arc(cycle[0], cycle[1], 1, 1)[0]-75999
            assert -LIMIT <= current <= LIMIT
            self.theta.append(current)
            for local in range(16):
                b = [local >> j & 1 for j in range(4)]
                readings = [read_arc(cycle[j], cycle[(j+1)%4], b[j], b[(j+1)%4]) for j in range(4)]
                assert sum(z[0] for z in readings) == 167000+diff(local, current)
                assert sum(z[1] for z in readings) == 400+b[3]
        for label in range(K):
            if label % 3 != 0 or label == K-1:
                for x in (0, 1):
                    assert read_arc(label, label, x, x) == (50000, 100+int(label == K-1)*x)
        assert len(contacts) == 499 == 4*COUNT+167

    def real(self, mask):
        perm = [sum(self.windows[j])-j if mask >> a & 1 else j for j, a in enumerate(self.lab)]
        assert sorted(perm) == list(range(500))
        C = G = R = 0
        ctx = 100
        for j, v in enumerate(perm):
            assert self.windows[v][0] <= j <= self.windows[v][1]
            _, o, pin, pout = self.jobs[v]
            C += pin*ctx+pout*o
            ctx += o
            if j:
                G += self.G[perm[j-1]][v]
                R += self.R[perm[j-1]][v]
        assert C == self.base+sum(c for i, c in enumerate(self.gaps) if mask >> i & 1) <= self.budget
        assert G == formula(mask, self.theta)
        assert R == 49900+sum(mask >> i & 1 for i in range(0, K, 3))
        return C, G, R

    def points(self, led):
        cost, gain, risk = led
        lo, hi = exp_minus(F(cost, self.budget)+F(risk, 500000))
        m = F(100*(500000+gain), 50400000)
        return m*lo, m*hi


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    args = p.parse_args()
    assert __debug__
    margin = verify_intervals()
    r, m = 83, 24000
    # 2*pi*e < 121/7. Pigeonhole after the entropy-volume inequality.
    assert m**(2*r)*84**67 > (121*(r*(m*m-1)+1))**67
    assert m**(2*r)*84**68 <= (121*(r*(m*m-1)+1))**68
    report = {"extra_queries_lower": 68, "extra_queries_upper": r,
              "least_gain_per_active_connector_milli": margin, "seed_steps": r*K, "panels": []}
    rows = [["panel", "step", "label_1based", "cost", "G_milli", "R_milli", "points17"]]
    common = None
    for name in ("zero", "left", "middle", "right", "max"):
        panel = Read(ROOT/f"{name}.in.gz")
        root, full = panel.points(panel.real(0)), panel.points(panel.real(FULL))
        assert full[0] > root[1]
        reads = [panel.real(m) for m in [0, FULL]+[1 << i for i in range(K)]+
                 [FULL ^ 1 << i for i in range(K)]]
        if common is None:
            common = reads
        assert reads == common
        # Two private switches suffice to reveal the parameter of each ring.
        assert [panel.real(6 << (3*i))[1]-panel.real(0)[1]+1 for i in range(COUNT)] == panel.theta
        seed = max(range(COUNT), key=lambda i: panel.theta[i])
        assert (name == "zero") == (panel.theta[seed] == 0)
        seq = [0]
        for i in route(seed):
            seq.append(seq[-1] | (1 << i))
        assert seq[-1] == FULL
        low = root
        for j, mask in enumerate(seq):
            cost, gu, ru = led = panel.real(mask)
            grade = panel.points(led)
            if j < 2:
                assert grade == root
            elif j == 2 and panel.theta[seed] == 1:
                assert grade == root
            elif j == 2 and panel.theta[seed] == 0:
                assert grade[1] < root[0]
            else:
                assert grade[0] > root[1]
            low = min(low, grade)
            rows.append([name, j, (mask ^ seq[j-1]).bit_length() if j else 0,
                         cost, gu, ru, show(grade)])
        report["panels"].append(dict(name=name, sha256=panel.digest, seed_1based=seed+1,
            radius_one=len(reads), C0=panel.base, C1=panel.base+sum(panel.gaps), old=show(root),
            new=show(full), low=show(low), no_valley=(low == root)))
    for name, data in (("summary.json", (json.dumps(report, indent=2)+"\n").encode()),
                       ("steps.tsv.gz", "".join("\t".join(map(str, r))+"\n" for r in rows).encode())):
        f = ROOT/name
        if args.create and not f.exists():
            with f.open("xb") as out:
                out.write(gzip.compress(data, mtime=0) if name.endswith(".gz") else data)
        actual = f.read_bytes()
        assert (gzip.decompress(actual) if name.endswith(".gz") else actual) == data
        print(name, sha256(data).hexdigest())
    print(report)


if __name__ == "__main__":
    main()
