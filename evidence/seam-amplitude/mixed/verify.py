"""Read-back certificates on the given legal-answer families.

All directions in strings are in left-to-right label order, first bit at left.
This checker neither imports the input writer nor searches for a route.
"""
import argparse
from fractions import Fraction as F
import gzip
from hashlib import sha256
import json
from math import comb
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from audit import difference, exp_minus, milli, show

LEGAL = {0, 2, 3, 6, 8, 9, 10, 11, 12, 14, 15}
RING = set(range(16))-{3, 9, 11}


def text(mask, size=4):
    return "".join(str(mask >> i & 1) for i in range(size))


def strict(a, b):
    return a[0] > b[1]


def stronger(values):
    return max(values, key=lambda p: p[0])


def weaker(values):
    return min(values, key=lambda p: p[0])


def certify(order):
    # Sort only the displayed evidence. All comparisons have non-overlapping
    # rational enclosures, unless the two numerical enclosures agree exactly.
    distinct = sorted(set(order))
    assert all(strict(b, a) for a, b in zip(distinct, distinct[1:]))


class Readback:
    def __init__(self, name, data):
        self.name = name
        self.digest = sha256(data).hexdigest()
        self.mode = name.split("-")[0]
        self.ring = self.mode == "ring"
        self.centered = self.mode in {"base", "coarse", "tight", "center"}
        tokens = iter(data.split())
        assert data.isascii()

        def val(lower, upper):
            t = next(tokens)
            assert t.isdigit() and lower <= int(t) <= upper
            return int(t)
        self.n, self.initial, self.B = val(1, 500), val(1, 200000), val(1, 10**15)
        n = self.n
        self.jobs = [(milli(next(tokens), 100000), val(0, 50000),
                      val(1, 10000), val(1, 10000)) for _ in range(n)]
        assert all(q > 0 and o > 0 and p == r == 1 for q, o, p, r in self.jobs)
        self.g, self.r = ([[milli(next(tokens), limit) for _ in range(n)]
                           for _ in range(n)] for limit in (100000, 1000))
        assert all(self.g[j][j] == self.r[j][j] == 0 for j in range(n))
        assert val(0, 5000) == 0
        self.win = [(val(1, n)-1, val(1, n)-1) for _ in range(n)]
        assert next(tokens, None) is None
        self.pairs = sorted(set(self.win))
        self.names = [self.pairs.index(win) for win in self.win]
        self.k = len(self.pairs)
        assert 2*self.k == n and self.names[:8] == [0, 1, 1, 2, 2, 3, 3, 0]
        assert self.names[8:] == [i for i in range(4, self.k) for _ in range(2)]
        for i, (a, b) in enumerate(self.pairs):
            assert a < b and self.names[a] == self.names[b] == i
            assert sum(a <= u <= v <= b for u, v in self.win) == b-a+1
        self.Q = sum(q for q, *_ in self.jobs)
        self.U = self.Q+100000*(n-1)
        self.full = (1 << self.k)-1
        self.base = n*self.initial+sum(o for _, o, _, _ in self.jobs)
        self.base += sum(self.jobs[i][1] for j in range(n) for i in range(j))
        self.d = [(self.jobs[b][1]-self.jobs[a][1])*(b-a) for a, b in self.pairs]
        assert sum(self.d) == 0
        if self.ring:
            assert (self.d, self.base, self.B) == ([28, 14, -56, 14], 1268, 1303)
        else:
            factor = 7 if n == 8 else 252
            assert self.d[:3] == [3*factor, -2*factor, 2*factor]
            assert all(abs(v) == 1 for v in self.d[4:])
        self.early = [i for i in range(4, self.k) if self.d[i] < 0]
        self.late = [i for i in range(4, self.k) if self.d[i] > 0]
        self.anchor = sum(1 << i for i in self.early)
        if self.centered:
            assert self.early == list(range(4, 127)) and self.late == list(range(127, 250))
            assert self.base == 1290083 and self.B == 1290212
        self.directions = {}
        self.examined = 0
        self.check_tables()

    def check_tables(self):
        # The two state bits determine every possible physical edge entry.
        for pos, (x, y) in enumerate(zip(self.names, self.names[1:])):
            def cell(i, j):
                a = sum(self.win[pos])-pos if i else pos
                b = sum(self.win[pos+1])-pos-1 if j else pos+1
                return a, b
            for i in (0, 1):
                for j in (0, 1):
                    if x == y and i != j:
                        continue
                    a, b = cell(i, j)
                    assert a != b
                    self.examined += 1
                    assert (a, b) not in self.directions
                    self.directions[a, b] = (x, y, i, j)
                    if max(x, y) < 4:
                        continue
                    u, v = cell((self.anchor >> x) & 1 if x >= 4 else i,
                                (self.anchor >> y) & 1 if y >= 4 else j)
                    # At fixed core, the preferred tail dominates separately
                    # in every physical gain and every physical risk entry.
                    assert self.g[u][v] >= self.g[a][b]
                    assert self.r[u][v] <= self.r[a][b]
                    if x == y == self.names[pos] and i != (self.anchor >> x & 1):
                        assert self.g[u][v] == self.g[a][b]+1 and self.r[u][v]+1 == self.r[a][b]
        assert self.directions[6, 0] == (3, 0, 0, 1)

    def ledger(self, mask):
        n = self.n
        seq = [sum(self.win[t])-t if mask >> x & 1 else t for t, x in enumerate(self.names)]
        assert sorted(seq) == list(range(n))
        cost = gain = risk = 0
        length = self.initial
        for i, job in enumerate(seq):
            l, r = self.win[job]
            assert l <= i <= r
            _, out, pin, pout = self.jobs[job]
            cost += length*pin+out*pout
            length += out
            if i:
                gain += self.g[seq[i-1]][job]
                risk += self.r[seq[i-1]][job]
        assert cost == self.base+sum(d for i, d in enumerate(self.d) if mask >> i & 1)
        return cost, gain, risk

    def points(self, led):
        cost, gain, risk = led
        assert cost <= self.B
        unit = F(100*(self.Q+gain), self.U)
        lo, hi = exp_minus((F(cost, self.B)+F(risk, 500000))/2)
        assert unit*(hi*hi-lo*lo) < F(1, 10**24)
        return unit*lo*lo, unit*hi*hi

    def fiber(self, i):
        base = self.ledger(self.anchor | i)[0]
        m = self.k-4
        return sum(comb(m, d) for d in range(m+1) if base+d <= self.B)

    def route(self, chain, arm, rows):
        assert chain[0] == 0 and chain[-1] == 15 and len(chain) == 5
        states = [0]
        for i in self.early:
            states.append(states[-1] | (1 << i))
        states.extend(self.anchor | i for i in chain[1:])
        for i in self.late:
            states.append(states[-1] | (1 << i))
        assert len(states) == self.k+1 and states[-1] == self.full
        vals = []
        for j, mask in enumerate(states):
            assert mask.bit_count() == j
            delta = mask ^ states[j-1] if j else 0
            assert not j or delta.bit_count() == 1
            triple = self.ledger(mask)
            value = self.points(triple)
            if 0 < j <= len(self.early):
                assert strict(value, vals[-1])
            if j > len(self.early)+4:
                assert strict(vals[-1], value)
            vals.append(value)
            rows.append([self.name, arm, j, text(mask & 15), delta.bit_length(), *triple,
                         show(value), show(value, 10)])
        certify(vals)
        return weaker(vals)

    def audit(self, raw, steps):
        mask_domain = RING if self.ring else LEGAL
        represented = {}
        led = {}
        for mask in range(16):
            triple = self.ledger(mask | self.anchor)
            number = self.fiber(mask)
            target = 0 if mask not in mask_domain else 1 if mask == 3 and not self.ring else 2**(self.k-4)
            assert number == target
            if target:
                led[mask] = triple
                represented[mask] = self.points(triple)
            raw.append([self.name, text(mask), number, *triple,
                        show(represented[mask]) if target else "over-budget"])
        observed = sum(self.fiber(i) for i in range(16))
        old = self.points(self.ledger(0))
        new = self.points(self.ledger(self.full))
        assert strict(new, old)
        certify([*represented.values(), old, new])
        if not self.ring:
            reachable = [i for i in represented if i & 1 and not i & 8]
            assert reachable == [3] and self.fiber(3) == 1
        # A first visit to core weight 2 crosses one of these pairs
        # from a core singleton. Tail flips cannot improve this cap.
        gates = {}
        for i in represented:
            if i.bit_count() != 2:
                continue
            predecessors = [represented[j] for j in represented if j.bit_count() == 1 and j & i]
            gates[i] = weaker([represented[i], stronger(predecessors), old, new])
        upper = stronger(gates.values())
        if self.ring:
            assert led[6][1]+led[12][1] == led[4][1]+led[14][1] == 1092000
            assert led[6][0] == led[12][0] == 1226
            safe = self.points((1226, 546000, 7000))
            assert strict(safe, represented[2])
            lhs, rhs = [0, 2, 6, 14, 15], [0, 4, 12, 14, 15]
            assert upper == stronger([represented[4], weaker([represented[2], represented[6]])])
            if self.name in {"ring-minus", "ring-plus"}:
                assert all(strict(old, represented[i]) for i in represented if i not in (0, 15))
        else:
            lhs = [0, 2, 3, 11, 15]
            if self.mode == "small":
                rhs = [0, 2, 6, 14, 15]
            elif self.mode in {"late", "base"}:
                rhs = [0, 8, 9, 11, 15]
            else:
                rhs = [0, 2, 10, 11, 15]
        direct = self.route(lhs, "A", steps)
        alternate = self.route(rhs, "B", steps)
        assert stronger([direct, alternate]) == upper
        result = dict(case=self.name, raw_sha256=self.digest, n=self.n, budget=self.B,
                      Q_milli=self.Q, syntactic_corners=str(2**self.k), legal=str(observed),
                      physical_entries=self.examined, old=show(old), new=show(new),
                      A=show(direct), B=show(alternate), floor=show(upper),
                      gate_caps={text(i): show(val) for i, val in gates.items()},
                      drop=show(difference(old, upper)) if upper != old else "0")
        if not self.ring:
            hidden = represented[3]
            result.update(hidden=show(hidden), hidden10=show(hidden, 10),
                          hidden_weight=self.anchor.bit_count()+2)
            if self.mode in {"tight", "center"}:
                assert stronger(gates[i] for i in gates if i != 3) == alternate
                assert direct == weaker([old, hidden])
                assert upper == stronger([alternate, weaker([old, hidden])])
                assert self.anchor.bit_count()+2 == self.k//2 == 125
            if self.mode == "tight":
                assert strict(old, hidden) and strict(hidden, alternate)
            if self.mode == "center" and self.name != "center-risk":
                assert strict(hidden, alternate)
                assert upper == (old if self.g[6][0] >= 96664 else hidden)
            if self.name == "center-risk":
                assert strict(alternate, hidden)
            if self.name == "center-low":
                l0 = self.ledger(0)
                lw = self.ledger(self.anchor | 3)
                assert l0 == (1290083, 37494000, 51700)
                assert lw == (1290212, 37416123, 51897)
                # The threshold requires exp(+u), obtained by inversion.
                lo, hi = exp_minus(F(lw[0]-l0[0], self.B)+F(lw[2]-l0[2], 500000))
                threshold = tuple((F(self.Q+l0[1], 1000)/z - F(self.Q+lw[1], 1000))
                                  for z in (hi, lo))
                assert F(96663, 1000) < threshold[0] <= threshold[1] < F(96664, 1000)
                result["break_even"] = show(threshold)
        return result, represented, led


def compare(root, other, left, right):
    assert root.B == other.B and root.initial == other.initial and root.jobs == other.jobs
    assert root.win == other.win
    gap = [(i, j) for i in range(root.n) for j in range(root.n)
           if root.g[i][j] != other.g[i][j] or root.r[i][j] != other.r[i][j]]
    if not root.ring:
        assert gap == [(6, 0)]
    assert set(left) == set(right)
    different = {i for i in left if left[i] != right[i]}
    assert different == ({6, 12} if root.ring else {3})
    return {"a": root.name, "b": other.name, "different_directed_cells": len(gap),
            "different_legal_orders": str(sum(root.fiber(i) for i in different))}


def frozen(name, data, create):
    file = HERE/name
    if create and not file.exists():
        with file.open("xb") as stream:
            stream.write(gzip.compress(data, mtime=0) if file.suffix == ".gz" else data)
    actual = file.read_bytes()
    assert (gzip.decompress(actual) if file.suffix == ".gz" else actual) == data
    print(name, sha256(data).hexdigest())


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    raw = [["case", "core", "legal_count", "best_tail_fee", "gain_milli", "risk_milli", "points"]]
    steps = [["case", "route", "step", "core", "flipped_label_1based", "fee",
              "gain_milli", "risk_milli", "points17", "points10"]]
    report = {"panels": [], "comparisons": []}
    previous = None
    for name in sorted((HERE/"inputs").glob("*.in.gz")):
        graph = Readback(name.name.removesuffix(".in.gz"), gzip.decompress(name.read_bytes()))
        result, vals, led = graph.audit(raw, steps)
        if previous and previous.mode == graph.mode:
            report["comparisons"].append(compare(previous, graph, prev_ledger, led))
        if not previous or previous.mode != graph.mode:
            previous, prev_ledger = graph, led
        report["panels"].append(result)
        print(graph.name, result["old"], result["new"], result["floor"], result["drop"])
    assert len(report["panels"]) == 19
    report["path_states_read"] = len(steps)-1
    frozen("summary.json", (json.dumps(report, indent=2)+"\n").encode(), args.create)
    for name, table in [("projection.tsv", raw), ("steps.tsv.gz", steps)]:
        frozen(name, "".join("\t".join(map(str, row))+"\n" for row in table).encode(), args.create)


if __name__ == "__main__":
    main()
