"""Exact ledger minima on the explicitly specified two-tree panels."""
from fractions import Fraction as F
from hashlib import sha256
from math import comb
from pathlib import Path
import argparse
import gzip
import json
import sys

HOME = Path(__file__).resolve().parent
sys.path.insert(0, str(HOME.parent))
from audit import exp_minus, show


def shape(h, begin, measured, trim):
    if h == 1 and begin >= trim:
        assert begin >= measured
        return 0
    if h == 0:
        return int(begin < measured)
    return (shape(h-1, begin, measured, trim),
            shape(h-1, begin+2**(h-1), measured, trim))


def make(h, m, removed):
    N = 2**h
    roots = [shape(h, 0, N, N), shape(h, 0, m, N-removed)]
    labels, info, locations = [], [], []
    def emit(t, side):
        idx = len(info)
        info.append(side if t == 1 else "-")
        locations.append([])
        labels.append(idx)
        if isinstance(t, tuple):
            for child in t:
                emit(child, side)
        labels.append(idx)
    emit(roots[0], "X")
    join = len(labels)-1
    emit(roots[1], "Y")
    n = len(labels)
    assert n == 2*(4*N-2-removed) <= 500
    for i, x in enumerate(labels):
        locations[x].append(i)
    O = [0]*n
    for tag, flag in enumerate(info):
        a, b = locations[tag]
        if flag == "X":
            O[b] = m
        if flag == "Y":
            O[a] = N
    budget = n+sum((n-i)*o for i, o in enumerate(O))
    G = [[0]*n for _ in range(n)]
    R = [[int(i != j) for j in range(n)] for i in range(n)]
    for i, (x, y) in enumerate(zip(labels, labels[1:])):
        for bit in (0, 1):
            a = sum(locations[x])-i if bit else i
            b = sum(locations[y])-i-1 if bit else i+1
            G[a][b] = 100*int(not (x == y and info[x] == "X" and bit == 0))
            R[a][b] = int(x == y and info[x] == "Y" and bit == 1)
        if i == join:
            for a in locations[x]:
                for b in locations[y]:
                    G[a][b], R[a][b] = 100, 0
    rows = [f"{n} 1 {budget}"]
    rows.extend(f"0 {o} 1 1" for o in O)
    rows.extend(" ".join(map(str, row)) for row in G+R)
    rows.append("0")
    for x in labels:
        a, b = locations[x]
        rows.append(f"{a+1} {b+1}")
    return ("\n".join(rows)+"\n").encode("ascii")


class Input:
    def __init__(self, data, N, m, removed):
        tok = iter(data.split())
        self.n, L0, self.B = (int(next(tok)) for _ in range(3))
        n = self.n
        assert 1 <= n <= 500 and L0 == 1 and 1 <= self.B <= 10**15
        self.O = []
        for _ in range(n):
            quality, out, pin, pout = [int(next(tok)) for _ in range(4)]
            assert not quality and 0 <= out <= 50000 and pin == pout == 1
            self.O.append(out)
        self.G, self.R = ([[int(next(tok)) for _ in range(n)] for _ in range(n)] for _ in range(2))
        assert all(self.G[j][j] == self.R[j][j] == 0 for j in range(n))
        assert all(z in (0, 100) for row in self.G for z in row)
        assert all(z in (0, 1) for row in self.R for z in row)
        assert int(next(tok)) == 0
        self.win = [(int(next(tok))-1, int(next(tok))-1) for _ in range(n)]
        assert next(tok, None) is None
        self.pairs = sorted(set(self.win))
        self.names = [self.pairs.index(w) for w in self.win]
        self.k = len(self.pairs)
        assert self.k == 4*N-2-removed == n//2
        for i, (a, b) in enumerate(self.pairs):
            assert 0 <= a < b < n and self.names[a] == self.names[b] == i
            assert sum(a <= x <= y <= b for x, y in self.win) == b-a+1
        self.measured = {"X": [], "Y": []}
        self.flags = {}
        def visit(start, side):
            a, b = self.win[start]
            assert a == start
            i = self.names[a]
            x, y = self.O[a], self.O[b]
            if a+1 == b:
                active = int(bool(x or y))
                assert (x, y) == ((0, active*m) if side == "X" else (active*N, 0))
                if active:
                    self.flags[i] = side
                self.measured[side].append(active)
                return active, b+1
            assert x == y == 0
            left, t = visit(a+1, side)
            right, u = visit(t, side)
            assert u == b
            return (left, right), b+1
        left, joint = visit(0, "X")
        right, end = visit(joint, "Y")
        self.trees = [left, right]
        self.joint = joint
        assert end == n and self.measured["X"] == [1]*N
        assert self.measured["Y"] == [1]*m+[0]*(N-removed//2-m)
        self.table_entries = 0
        for pos, (x, y) in enumerate(zip(self.names, self.names[1:])):
            for a in (0, 1):
                for b in (0, 1):
                    if x == y and a != b:
                        continue
                    i = sum(self.win[pos])-pos if a else pos
                    j = sum(self.win[pos+1])-pos-1 if b else pos+1
                    mixed = x != y and a != b and pos+1 != joint
                    q = int(x == y and self.flags.get(x) == "X" and not a)
                    r = int(x == y and self.flags.get(x) == "Y" and a)
                    assert self.G[i][j] == 100*(1-int(mixed)-q)
                    assert self.R[i][j] == int(mixed)+r
                    self.table_entries += 1
        self.N, self.m = N, m

    def direct(self, mask):
        z = [(mask >> v) & 1 for v in self.names]
        order = [sum(self.win[i])-i if bit else i for i, bit in enumerate(z)]
        assert sorted(order) == list(range(self.n))
        G = R = C = 0
        context = 1
        for pos, a in enumerate(order):
            assert self.win[a][0] <= pos <= self.win[a][1]
            C += context+self.O[a]
            context += self.O[a]
            if pos:
                G += self.G[order[pos-1]][a]
                R += self.R[order[pos-1]][a]
        x = sum((mask >> i) & 1 for i in self.flags if self.flags[i] == "X")
        y = sum((mask >> i) & 1 for i in self.flags if self.flags[i] == "Y")
        t = sum(a != b for p, (a, b) in enumerate(zip(z, z[1:]), 1) if p != self.joint)
        assert C == self.B + self.m*x-self.N*y and t % 2 == 0
        assert G == (self.n-1-self.N+x-t)*100 and R == y+t
        out = {"X_count": x, "Y_count": y, "bad_arcs": t, "flipped": mask.bit_count(),
               "mask_hex": hex(mask), "fee": C, "G": G, "R": R, "legal": C <= self.B}
        if C <= self.B:
            rate = F(C, self.B)+F(R, 500)
            lo, hi = exp_minus(rate/2)
            out["points"] = show(tuple(F(G, self.n-1)*v*v for v in (lo, hi)))
        return out


def panels(tree, start=0):
    if not isinstance(tree, tuple):
        return {(x, 0, x, tree*x): (1, x << start) for x in (0, 1)}, start+1
    left, mid = panels(tree[0], start+1)
    right, end = panels(tree[1], mid)
    by_cost = [[] for _ in range(5)]
    for (y, q, j, b), entry in right.items():
        by_cost[q].append((y, j, b, *entry))
    result = {}
    for (x, p, i, a), (lcount, lword) in left.items():
        for q in range(5-p):
            for y, j, b, rcount, rword in by_cost[q]:
                for z in (0, 1):
                    r = p+q+int(x != z or y != z)
                    if r > 4:
                        continue
                    key = z, r, i+j+z, a+b
                    number, retained = result.get(key, (0, lword | rword | z << start))
                    result[key] = number+lcount*rcount, retained
    return result, end


def aggregate(tree, start):
    table, stop = panels(tree, start)
    unrooted = [{} for _ in range(5)]
    for (_, t, j, count), (n, witness) in table.items():
        prev, mask = unrooted[t].get((j, count), (0, witness))
        unrooted[t][j, count] = n+prev, mask
    internal = (stop-start-1)//2
    for t, part in enumerate(unrooted):
        assert sum(n for n, _ in part.values()) == 2*comb(internal, t)*3**t
    return unrooted, stop


def verify(h, m, remove, create):
    N, k = 2**h, 4*2**h-2-remove
    chart = None
    rec = {"height": h, "N": N, "m": m, "trimmed_leaf_labels": remove, "pairs": k, "jobs": 2*k}
    if 2*k <= 500:
        name = HOME/f"ray-{2*k}.in.gz"
        raw = make(h, m, remove)
        if create and not name.exists():
            with name.open("xb") as out:
                out.write(gzip.compress(raw, mtime=0))
        blob = gzip.decompress(name.read_bytes())
        assert blob == raw
        chart = Input(blob, N, m, remove)
        trees = chart.trees
        assert trees == [shape(h, 0, N, N), shape(h, 0, m, N-remove)]
        rec.update(native_sha256=sha256(blob).hexdigest(), budget=chart.B,
                   checked_edge_entries=chart.table_entries, root=chart.direct(0),
                   full=chart.direct((1 << k)-1))
        for i in range(k):
            chart.direct(1 << i)
        # A full hard-legal route, irrespective of the score constraint.
        seq = sorted(range(k), key=lambda i: {"Y": -1, "X": 1}.get(chart.flags.get(i), 0))
        mask = 0
        for i in seq:
            mask |= 1 << i
            assert chart.direct(mask)["legal"]
    else:
        rec["abstract_only"] = True
        trees = [shape(h, 0, N, N), shape(h, 0, m, N-remove)]
    left, mid = aggregate(trees[0], 0)
    right, end = aggregate(trees[1], mid)
    assert end == k
    scans = []
    for p in range(5):
        for q in range(5-p):
            seen = allowed = 0
            best = [None, None]
            for (i, a), (u, a_mask) in left[p].items():
                for (j, b), (v, b_mask) in right[q].items():
                    seen += u*v
                    if a*m > b*N:
                        continue
                    allowed += u*v
                    z = max(N+m, min(2*(N+m), 3*(a+b)))
                    for t, d, idx in ((z, 3*(N+m), 0), (i+j, k, 1)):
                        if not d <= 3*t <= 2*d:
                            continue
                        loss = max(t*N-a*d, b*d-t*m)+2*d*(p+q)
                        old = best[idx]
                        if old is None or old[0] > loss:
                            best[idx] = [loss, d, t, u*v, a_mask | b_mask, a, b]
                        elif old[0] == loss:
                            old[3] += u*v
            for idx, entry in enumerate(best):
                if entry is None:
                    continue
                loss, den, t, multiplicity, mask, a, b = entry
                item = dict(mode=("free", "step")[idx], p=p, q=q, before_cap=seen,
                            legal_count=allowed, value=str(F(loss, den)), t=str(F(t, den)),
                            multiplicity=multiplicity, a=a, b=b)
                if chart:
                    word = chart.direct(mask)
                    assert word["legal"] and word["X_count"] == a and word["Y_count"] == b
                    assert word["bad_arcs"] == 2*(p+q)
                    if idx == 1:
                        assert word["flipped"] == t
                    item["one_word"] = word
                scans.append(item)
    for mode in ("free", "step"):
        best = min(F(row["value"]) for row in scans if row["mode"] == mode)
        assert best < 10
        rec[mode] = str(best)
        rec[mode+"_achievers"] = sum(row["multiplicity"] for row in scans
                                   if row["mode"] == mode and F(row["value"]) == best)
    rec["detail"] = scans
    return rec


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    args = p.parse_args()
    assert __debug__
    rows = [verify(*cfg, args.create) for cfg in [(6, 47, 0), (6, 47, 4), (5, 23, 0)]]
    for row in rows:
        print({k: v for k, v in row.items() if k not in ("detail", "root", "full")})
    data = (json.dumps(rows, indent=2)+"\n").encode()
    target = HOME/"ray.json"
    if args.create and not target.exists():
        with target.open("xb") as out:
            out.write(data)
    assert target.read_bytes() == data
    print(sha256(data).hexdigest())


if __name__ == "__main__":
    main()
