"""Read every physical direction. Check the prescribed activation and the floor certificate."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from pathlib import Path
import argparse
import gzip
import json
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from audit import exp_minus, milli, show

H = 249
FULL = (1 << 250)-1


def left(i):
    return 2*i-2


def right(i):
    return 2*i


def private(i):
    return 2*i-1


def witness(i, kind):
    assert 1 <= i <= 124 and kind in ("floor", "D", "U", "V")
    a, b, p = left(i), right(i), private(i)
    if kind == "floor":
        assert i == 1
        seq = [2*j for j in range(1, 125, 2)]
        first = [a, p]
    else:
        seq = [2*j for j in range(4, 125, 2)] if i == 1 else ([0] if i == 3 else [])
        first = {"D": [a, b, p], "U": [b, p, a], "V": [a, p, b]}[kind]
    gate = len(seq)+len(first)-1
    seq.extend(first)
    for count, j in enumerate([*range(i+1, 125), *range(i-1, 0, -1)], 2):
        new = right(j) if j > i else left(j)
        if new not in seq:
            seq.append(new)
        seq.append(private(j))
        if count == 3:
            seq.append(H)
    assert sorted(seq) == list(range(250))
    return seq, gate


def check_schedule(gaps, t, m):
    """For every fixed trigger, verify every step for all in-range perturbations."""
    worst = None
    smallest = 10**9
    hist = [0]*4
    total = 0
    for i, kind in product(range(1, 125), ("D", "U", "V")):
        plan, gate = witness(i, kind)
        v = p = h = cost = 0
        for j, label in enumerate(plan, 1):
            cost += gaps[label]
            assert cost <= 0
            if label == H:
                h = 1
            elif label % 2:
                p |= 1 << (label//2)
            else:
                v |= 1 << (label//2)
            d = v & (v >> 1)
            if j < gate:
                assert not d and not p and not h
            elif j == gate:
                assert not h
                if kind == "D":
                    assert d == 1 << (i-1) and not p
                else:
                    assert not d and p == 1 << (i-1)
                    assert v >> (i-1) & 3 == (2 if kind == "U" else 1)
            else:
                assert d & p == p
                full = p.bit_count()
                loose = (d ^ p).bit_count()+int(bool(h and v & 1))
                assert loose <= min(full, 3)
                hist[loose] += 1
                lower = (m-3-t)*full-(t+1)*loose
                assert lower > 0
                if lower < smallest:
                    worst, smallest = (i, kind, j, full, loose), lower
            total += 1
        assert not cost
    assert total == 93000
    return dict(trigger_paths=372, total_steps=total, least_extra_milli=smallest,
                example=worst, loose_hist=hist)


class Raw:
    def __init__(self, src):
        self.name = src.name.removesuffix(".in.gz")
        self.family = self.name.split("-")[0]
        blob = gzip.decompress(src.read_bytes())
        self.digest = sha256(blob).hexdigest()
        assert blob.isascii()
        data = iter(blob.split())

        def read(low, high):
            word = next(data)
            assert word.isdigit() and low <= int(word) <= high
            return int(word)
        n, l0, self.B = read(1, 500), read(1, 200000), read(1, 10**15)
        assert n == 500 and l0 == 200000
        self.jobs = [(milli(next(data), 100000), read(0, 50000), read(1, 10000), read(1, 10000))
                     for _ in range(n)]
        assert all(q == 1000 and o > 0 and r == 10000 for q, o, p, r in self.jobs)
        self.G, self.R = ([[milli(next(data), high) for _ in range(n)] for _ in range(n)]
                          for high in (100000, 1000))
        assert all(self.G[i][i] == self.R[i][i] == 0 for i in range(n))
        assert read(0, 5000) == 0
        self.win = [(read(1, 500)-1, read(1, 500)-1) for _ in range(n)]
        assert next(data, None) is None
        pairs = sorted(set(self.win))
        self.id = [pairs.index(w) for w in self.win]
        assert len(pairs) == 250
        self.gaps = []
        for k, (a, b) in enumerate(pairs):
            assert 0 <= a < b < n and self.id[a] == self.id[b] == k
            assert sum(a <= u <= v <= b for u, v in self.win) == b-a+1
            _, o, pin, _ = self.jobs[a]
            _, z, rin, _ = self.jobs[b]
            if k != H:
                assert pin == rin == 1
                self.gaps.append((b-a)*(z-o))
            else:
                assert (a, b, o, z, pin, rin) == (498, 499, 39997, 40001, 9999, 10000)
                self.gaps.append(pin*z-rin*o)
        assert self.gaps[0:249:2] == [4*i-497 for i in range(125)] and self.gaps[-1] == -1
        assert self.gaps[1:249:2] == [
            1113 if self.family == "first" else 1100, 488, 484 if self.family == "first" else 497,
            *range(480, 0, -4), 1]
        assert sum(self.gaps) == 0 and sum(max(c, 0) for c in self.gaps) == 31126
        assert self.B == (757512876862 if self.family == "first" else 757512876940)
        self.cells = {}
        distinct = set()
        for j, (a, b) in enumerate(zip(self.id, self.id[1:])):
            for x, y in product((0, 1), repeat=2):
                if a == b and x != y:
                    continue
                u = sum(self.win[j])-j if x else j
                v = sum(self.win[j+1])-j-1 if y else j+1
                assert (u, v) not in distinct and (a, b, x, y) not in self.cells
                self.cells[a, b, x, y] = (self.G[u][v], self.R[u][v])
                distinct.add((u, v))
        assert len(distinct) == 1744
        self.decode()

    def decode(self):
        c = self.cells
        self.T = t = c[0, H, 0, 0][0]-1
        self.M = m = 2*(c[0, 1, 0, 0][0]-t)
        assert (t, m) == ((33331, 66668) if self.family == "wide" else (19998, 80000))
        self.d = [c[0, H, 1, 1][0]-t]
        self.u, self.w = [0], [0]
        for x, y in product((0, 1), repeat=2):
            assert c[0, H, x, y] == (t+1+x*y*(self.d[0]-1), 100)
        for i in range(1, 125):
            a, p, b = left(i), private(i), right(i)
            d = c[b, a, 1, 1][0]-t
            u = c[a, p, 0, 1][0]-t
            w = c[p, b, 1, 0][0]-t
            self.d.append(d)
            self.u.append(u)
            self.w.append(w)
            for x, y, z in product((0, 1), repeat=3):
                entries = (c[a, p, x, y], c[p, p, y, y], c[p, b, y, z], c[b, a, z, x])
                extra = (d-1)*x*z
                if y:
                    extra += (m-1)*(x+z)-m+(1-x)*u+(1-z)*w
                assert sum(val for val, _ in entries) == m+3*t+1+extra
                assert sum(val for _, val in entries) == 400+y*(1-x-z)
        assert all(c[a, a, x, x] == (0, 100) for a in (248, H) for x in (0, 1))
        assert sum(self.d) == 0
        assert max(abs(v) for v in self.d+self.u+self.w) <= t
        self.G0 = 124*(m+3*t+1)+t+1
        assert (500000+self.G0)*31126 < self.B
        # Two partitions of the connector path, each with a disjoint set of internal edges.
        fees = [-self.gaps[-1]]+[-self.gaps[j] for j in range(0, 249, 2)]
        assert sum(max(fees[i:i+2]) for i in range(0, 126, 2)) == 15935
        assert fees[0]+sum(max(fees[i:i+2]) for i in range(1, 126, 2)) == 15688

    def score(self, triple):
        cost, gain, risk = triple
        assert 0 < cost <= self.B
        lo, hi = exp_minus((F(cost, self.B)+F(risk, 500000))/2)
        s = F(100*(500000+gain), 50400000)
        assert s*(hi*hi-lo*lo) < F(1, 10**24)
        return s*lo*lo, s*hi*hi

    def real(self, mask):
        seq = [sum(w)-j if mask >> k & 1 else j for j, (k, w) in enumerate(zip(self.id, self.win))]
        assert sorted(seq) == list(range(500))
        fee = gain = risk = 0
        running = 200000
        for j, v in enumerate(seq):
            assert self.win[v][0] <= j <= self.win[v][1]
            _, length, pin, pout = self.jobs[v]
            fee += running*pin+length*pout
            running += length
            if j:
                gain += self.G[seq[j-1]][v]
                risk += self.R[seq[j-1]][v]
        assert fee == self.B+sum(c for i, c in enumerate(self.gaps) if mask >> i & 1)
        predicted_g, predicted_r = self.G0+(self.d[0]-1)*(mask >> H & mask & 1), 49900
        for i in range(1, 125):
            shape = (mask >> (2*i-2)) & 7
            predicted_g += (0, 0, -self.M+self.u[i]+self.w[i], -1+self.w[i],
                            0, self.d[i]-1, -1+self.u[i], self.M-3+self.d[i])[shape]
            predicted_r += (0, 0, 1, 0, 0, 0, 0, -1)[shape]
        assert (gain, risk) == (predicted_g, predicted_r)
        return fee, gain, risk

    def panel(self, rows):
        common = [self.real(0), self.real(FULL)]
        assert common[0] == (self.B, self.G0, 49900)
        assert common[1] == (self.B, self.G0+124*(self.M-3)-1, 49776)
        for i, c in enumerate(self.gaps):
            old, new = self.real(1 << i), self.real(FULL ^ 1 << i)
            assert (old[0] <= self.B) == (c < 0)
            assert (new[0] <= self.B) == (c > 0)
            common.append(old if c < 0 else new)
        own = (self.d[1:], self.u[1:], self.w[1:])
        eligible = [(j, k) for k, l in zip(("D", "U", "V"), own) for j, z in enumerate(l, 1) if z > 0]
        j, k = eligible[0] if eligible else (1, "floor")
        old, new = self.score(common[0]), self.score(common[1])
        assert new[0] > old[1]
        loss = self.score((self.B-15935, self.G0-1, 49900))
        assert loss[1] < old[0]
        if not eligible:
            assert not any(self.d) and all(v <= 0 for v in self.u+self.w)
        route, gate = witness(j, k)
        mask = 0
        for step, i in enumerate([-1]+route):
            if step:
                mask ^= 1 << i
            led = self.real(mask)
            value = self.score(led)
            if step == gate and k == "floor":
                assert value == loss
            elif step:
                assert value[0] > old[1]
            rows.append([self.name, step, i+1, *led, show(value), show(value, 10)])
        assert mask == FULL
        row = dict(name=self.name, raw_sha256=self.digest, budget=self.B, t=self.T, m=self.M,
                   old=show(old), new=show(new), old_gain_milli=self.G0,
                   trigger=k, triangle=j, trigger_step=gate, floor=show(old if eligible else loss),
                   drop="0" if eligible else show((old[0]-loss[1], old[1]-loss[0])))
        return common, row


def freeze(name, data, create):
    p = HERE/name
    if create and not p.exists():
        with p.open("xb") as f:
            f.write(gzip.compress(data, mtime=0) if p.suffix == ".gz" else data)
    got = p.read_bytes()
    assert (gzip.decompress(got) if p.suffix == ".gz" else got) == data
    print(name, sha256(data).hexdigest())


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    args = p.parse_args()
    assert __debug__
    report = dict(physical_entries=1744, common_per_series=252, activation={}, panels=[])
    table = [["name", "step", "label1", "C", "G_milli", "R_milli", "score17", "score10"]]
    familiar = {}
    for file in sorted((HERE/"inputs").glob("*.in.gz")):
        chart = Raw(file)
        family = chart.family
        if family not in report["activation"]:
            report["activation"][family] = check_schedule(chart.gaps, chart.T, chart.M)
        common, row = chart.panel(table)
        if family not in familiar:
            familiar[family] = common
        assert familiar[family] == common and len(common) == 252
        report["panels"].append(row)
        print(chart.name, row["trigger"], row["triangle"], row["old"], row["new"], row["floor"])
    assert len(report["panels"]) == 13
    report["actual_path_states"] = len(table)-1
    freeze("summary.json", (json.dumps(report, indent=2)+"\n").encode(), args.create)
    freeze("steps.tsv.gz", "".join("\t".join(map(str, row))+"\n" for row in table).encode(), args.create)


if __name__ == "__main__":
    main()
