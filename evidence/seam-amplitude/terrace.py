"""Raw-score and directed-transition checks for the fixed ternary witnesses."""
from collections import Counter
from itertools import product
from pathlib import Path
import argparse
import gzip
import hashlib
import json

from audit import MAX_B, difference, milli, points, show

HOME = Path(__file__).resolve().parent
OUT = HOME/"tree"


def addresses(h):
    nodes = sorted(p for level in range(h+1) for p in product(range(3), repeat=level))
    # Open and close each interval at the keys just before and after its children.
    labels = [i for _, i in sorted((p+(mark,), i)
              for i, p in enumerate(nodes) for mark in (-1, 3))]
    return nodes, labels


def native(h, biased):
    _, labels = addresses(h)
    n = len(labels)
    spots = [[i for i, y in enumerate(labels) if y == x] for x in labels]
    assert all(len(row) == 2 for row in spots)
    flipped = [a+b-i for i, (a, b) in enumerate(spots)]
    g = [["0"]*n for _ in range(n)]
    r = [["1" if i != j else "0" for j in range(n)] for i in range(n)]
    for word in (list(range(n)), flipped):
        for a, b in zip(word, word[1:]):
            assert g[a][b] == "0"
            g[a][b], r[a][b] = "100", "0"
    if biased:
        assert h >= 1
        for a, b in [(0, 1), (n-2, n-1)]:
            g[a][b], r[a][b] = "0.001", "1"
    rows = [f"{n} 1 {MAX_B}"] + ["0 0 1 1"]*n
    rows.extend(" ".join(row) for row in g+r)
    rows.extend(["0"] + [f"{a+1} {b+1}" for a, b in spots])
    return ("\n".join(rows)+"\n").encode("ascii")


class Physical:
    def __init__(self, h, blob):
        self.h = h
        src = iter(blob.split())
        self.n, self.ctx, self.budget = (int(next(src)) for _ in range(3))
        n = self.n
        self.jobs = [tuple(int(next(src)) for _ in range(4)) for _ in range(n)]
        assert self.ctx == 1 and self.budget == MAX_B and 1 <= n <= 500
        assert self.jobs == [(0, 0, 1, 1)]*n
        self.g, self.r = ([[milli(next(src), lim) for _ in range(n)]
                          for _ in range(n)] for lim in (100000, 1000))
        assert all(self.g[t][t] == self.r[t][t] == 0 for t in range(n))
        assert int(next(src)) == 0
        self.win = [(int(next(src))-1, int(next(src))-1) for _ in range(n)]
        assert next(src, None) is None
        self.windows = sorted(set(self.win))
        self.k = len(self.windows)
        assert self.k*2 == n
        self.full = 2**self.k-1
        nodes, _ = addresses(h)
        assert len(nodes) == self.k
        self.nodes = nodes
        self.labels = [self.windows.index(pair) for pair in self.win]
        self.children = {i: tuple(nodes.index(p+(u,)) for u in range(3))
                         for i, p in enumerate(nodes) if len(p) < h}
        assert len(set(zip(self.labels, self.labels[1:]))) == n-1
        for i, (l, u) in enumerate(self.windows):
            assert 0 <= l < u < n and self.win[l] == self.win[u] == (l, u)
            assert sum(l <= a <= b <= u for a, b in self.win) == u+1-l
            if i in self.children:
                a, b, c = [self.windows[j] for j in self.children[i]]
                assert l+1 == a[0] and a[1]+1 == b[0] and b[1]+1 == c[0] and c[1]+1 == u
            else:
                assert u == l+1
        # Each physically usable edge table is checked at every realizable entry.
        self.biased = self.g[0][1] == 1
        for j in range(n-1):
            for x, y in product(range(2), repeat=2):
                if self.labels[j] == self.labels[j+1] and x != y:
                    continue
                a = sum(self.win[j])-j if x else j
                b = sum(self.win[j+1])-j-1 if y else j+1
                weak = self.biased and j in (0, n-2) and x == y == 0
                assert self.g[a][b] == (1 if weak else 100000*int(x == y))
                assert self.r[a][b] == 1000*int(weak or x != y)

    def score(self, m, supplied=None):
        bits = [(m >> i) & 1 for i in self.labels]
        word = [sum(self.win[j])-j if bit else j for j, bit in enumerate(bits)]
        if supplied is not None:
            assert list(supplied) == word
        n = self.n
        assert sorted(word) == list(range(n))
        ctx, cost, g, r = self.ctx, 0, 0, 0
        arcs = set()
        for j, t in enumerate(word):
            assert self.win[t][0] <= j <= self.win[t][1]
            _, out, pin, pout = self.jobs[t]
            cost += pin*ctx+pout*out
            ctx += out
            if j:
                a = word[j-1]
                g += self.g[a][t]
                r += self.r[a][t]
                arcs.add((a, t))
        assert cost == n <= self.budget and len(arcs) == n-1
        changes = sum(x != y for x, y in zip(bits, bits[1:]))
        extra = int(self.biased)*(int(not bits[0] and not bits[1])
                                + int(not bits[-2] and not bits[-1]))
        assert changes % 2 == 0
        assert g == (n-1-changes)*100000-99999*extra
        assert r == (changes+extra)*1000
        return (cost, g, r), changes, extra, arcs

    def legal(self):
        # Place tasks into all open slots of their actual windows. Does not
        # assume that a task must land on one of the two ends of its window.
        jobs = sorted(range(self.n), key=lambda x: self.win[x][1]-self.win[x][0])
        word = [None]*self.n

        def assign(i):
            if i == self.n:
                yield tuple(word)
                return
            t = jobs[i]
            l, u = self.win[t]
            for pos in range(l, u+1):
                if word[pos] is None:
                    word[pos] = t
                    yield from assign(i+1)
                    word[pos] = None
        yield from assign(0)

    def vote(self, m):
        v = [(m >> i) & 1 for i in range(self.k)]
        for i in reversed(self.children):
            v[i] = int(sum(v[j] for j in self.children[i]) >= 2)
        return v[0]

    def route(self, b):
        mask = 0
        yield mask
        for i, node in enumerate(self.nodes):
            if len(node) > b:
                continue
            if len(node) == b:
                mask |= sum(1 << j for j, p in enumerate(self.nodes) if p[:b] == node)
            else:
                mask |= 1 << i
            yield mask
        assert mask == self.full


def size(d):
    return sum(3**i for i in range(d+1))


def longest(data):
    res = current = 0
    for low in data:
        current = current+1 if low else 0
        res = max(res, current)
    return res


def profile(g, b, rows):
    h, n = g.h, g.n
    dist, lost, values = [], [], []
    prev, arcs = 0, set()
    for i, m in enumerate(g.route(b)):
        raw, seams, extra, current = g.score(m)
        score = points(n, g.budget, raw)
        dist.append((prev ^ m).bit_count())
        lost.append(len(arcs-current))
        values.append(score)
        assert prev & m == prev
        if i:
            assert extra == 0
        if g.biased:
            rows.append([h, b, i, hex(m), g.vote(m), dist[-1], lost[-1],
                         seams, extra, *raw, show(score)])
        prev, arcs = m, current
    radius = size(h-b)
    assert max(dist) == radius
    assert max(lost) == max(2*radius+1 if b else 2*radius-1, 4 if h >= 2 else 0)
    if g.biased:
        thresholds = [values[0]] + [points(n, g.budget, (n, (n-1-2*j)*100000, 2000*j))
                                     for j in range(1, h+1)]
        assert values[-1][0] > values[0][1] and values[0][0] > thresholds[1][1]
        assert all(val[1] < values[0][0] for val in values[1:-1])
        assert any(val == thresholds[b] for val in values)
        assert all(val == thresholds[b] or val[0] > thresholds[b][1] for val in values)
        lengths = []
        for j, target in enumerate(thresholds[:b]):
            assert all(v == target or v[0] > target[1] or v[1] < target[0] for v in values)
            lengths.append(longest(v[1] < target[0] for v in values))
            assert lengths[-1] == size(b-j)-1
            assert lengths[-1] >= (size(h-j)-1)//radius
            if b == h or j+1 == b:
                assert lengths[-1] == (size(h-j)-1)//radius
        return {"h": h, "b": b, "max_pairs": max(dist), "max_lost_arcs": max(lost),
                "old": show(values[0]), "new": show(values[-1]),
                "gain": show(difference(values[-1], values[0])),
                "floor": show(thresholds[b]), "loss": show(difference(values[0], thresholds[b])),
                "longest_below": lengths}


def exhaustive(g, b, admitted):
    h = g.h
    cap = 2*b
    live = [m for m, (t, w, _, _) in admitted.items()
            if t+w <= cap or m == 0]
    zeros, ones = ([m for m in live if g.vote(m) == v] for v in (0, 1))
    rad = size(h-b)
    arc_cap = max(2*rad+1 if b else 2*rad-1, 4 if h >= 2 else 0)
    hits = 0
    critical_arcs = None

    def arc_loss(a, c):
        u = admitted[a][2]
        v = admitted[c][2]
        loss = len(u-v)
        changed = admitted[a][3] ^ admitted[c][3]
        assert loss == ((changed | (changed >> 1)) & ((1 << (g.n-1))-1)).bit_count()
        return loss

    def reachable(ms, start):
        reached = {start}
        for m in sorted(ms, key=lambda u: (u ^ start).bit_count()):
            if m == start:
                continue
            if any(((v ^ start) & (m ^ start)) == (v ^ start) and
                   (v ^ m).bit_count() <= rad and arc_loss(v, m) <= arc_cap for v in reached):
                reached.add(m)
        return reached

    before, after = reachable(zeros, 0), reachable(ones, g.full)
    for a in zeros:
        for c in ones:
            loss = arc_loss(a, c)
            critical_arcs = loss if critical_arcs is None else min(loss, critical_arcs)
            assert (a ^ c).bit_count() >= rad
            if (a ^ c).bit_count() == rad:
                assert a in before and c in after and (a & c) == a
                assert loss <= arc_cap
                hits += 1
    assert hits == (1 if not b else (4 if g.biased else 8)*28**(b-1))
    assert critical_arcs == (2*rad+1 if b else 2*rad-1)
    return {"b": b, "admitted": len(live), "opposed_pairs": len(zeros)*len(ones),
            "critical_monotone": hits, "lowest_crossing_lost_arcs": critical_arcs,
            "lowest_path_max_lost_arcs": arc_cap}


def physical_enumeration(g):
    documented = {}
    for word in g.legal():
        m = sum(1 << i for i, (a, _) in enumerate(g.windows) if word[a] != a)
        assert m not in documented
        _, t, w, arcs = g.score(m, word)
        changed = sum(1 << j for j, u in enumerate(word) if j != u)
        documented[m] = (t, w, arcs, changed)
    assert len(documented) == 2**g.k
    return [exhaustive(g, b, documented) for b in range(g.h+1)]


def local_count():
    # Direct enumeration of the active child's position, the outer 4-cycle and
    # side colors. Values in the side menus give (root, vote, defect, count).
    out = {}
    rim = lambda row: sum(a != b for a, b in zip(row, row[1:]+row[:1]))
    for case, active in (("bottom", (0, 1)), ("same0", (0, 0)), ("same1", (1, 1))):
        menu = [(0, 0, 0), (1, 1, 0)]
        if case != "bottom":
            for pattern in product((0, 1), repeat=4):
                val = int(sum(pattern[1:]) >= 2)
                if rim(pattern) == 2 and val != pattern[0]:
                    menu.append((pattern[0], val, 2))
        counts = Counter()
        for x, pos, left, right in product((0, 1), range(1, 4), menu, menu):
            if left[1] == right[1]:
                continue
            cost = left[2]+right[2]
            rows = []
            for root in active:
                row = [x, left[0], right[0]]
                row.insert(pos, root)
                rows.append(row)
            if all(rim(row)+cost == 2 for row in rows):
                assert x == 1 or any(not row[1] or not row[3] for row in rows)
                counts[x, cost] += 1
        out[case] = [counts[0, 0], counts[1, 0], counts[0, 2], counts[1, 2]]
    assert out == {"bottom": [4, 4, 0, 0], "same0": [6, 4, 18, 0],
                   "same1": [4, 6, 0, 18]}
    return out


def frozen(file, data, create):
    if create and not file.exists():
        with file.open("xb") as stream:
            stream.write(gzip.compress(data, mtime=0) if file.suffix == ".gz" else data)
    saved = file.read_bytes()
    assert (gzip.decompress(saved) if file.suffix == ".gz" else saved) == data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    if args.create:
        OUT.mkdir(exist_ok=True)
    reference = json.loads((HOME.parent/"interpolation"/"ternary.json").read_text("utf8"))
    by_h = {item["h"]: item["sha256"] for item in reference}
    report = {"spine_counts": local_count(), "graphs": [], "routes": []}
    rows = [["h", "b", "step", "preorder_mask", "vote", "changed_pairs", "lost_arcs",
             "bad", "penalized_old", "cost", "gain_milli", "risk_milli", "points17"]]
    for h in range(5):
        for biased in range(1+int(h > 0)):
            blob = native(h, biased)
            signature = hashlib.sha256(blob).hexdigest()
            if not biased:
                assert signature == by_h[h]
            else:
                frozen(OUT/f"unequal-{h}.in.gz", blob, args.create)
            g = Physical(h, blob)
            rec = {"h": h, "n": g.n, "biased": bool(biased), "native_sha256": signature}
            if h <= 2:
                rec["raw_orders"] = 2**g.k
                rec["cross_checks"] = physical_enumeration(g)
            report["graphs"].append(rec)
            for b in range(h+1):
                result = profile(g, b, rows)
                if biased:
                    report["routes"].append(result)
    summary = (json.dumps(report, indent=2)+"\n").encode("ascii")
    raw = "".join("\t".join(map(str, row))+"\n" for row in rows).encode("ascii")
    frozen(OUT/"summary.json", summary, args.create)
    frozen(OUT/"steps.tsv", raw, args.create)
    print("summary sha256", hashlib.sha256(summary).hexdigest())
    print("steps", len(rows)-1, "sha256", hashlib.sha256(raw).hexdigest())
    print(report["routes"][-1])


if __name__ == "__main__":
    main()
