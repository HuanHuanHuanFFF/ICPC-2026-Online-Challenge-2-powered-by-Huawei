"""Finite checks of the one-proportion vector cut. No path claim."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import argparse
import json

HOME = Path(__file__).resolve().parent


class Node:
    def __init__(self, lo, hi, labels, comb, depth=0):
        self.lo, self.hi, self.depth = lo, hi, depth
        self.labels = labels
        self.children = []
        if hi-lo > 1:
            j = lo+1 if comb else (lo+hi)//2
            self.children = [Node(a, b, labels, comb, depth+1) for a, b in ((lo, j), (j, hi))]
        self.u = tuple(sum(x[t] for x in labels[lo:hi]) for t in (0, 1))

    def all(self):
        yield self
        for v in self.children:
            yield from v.all()

    def fee(self, chosen):
        if not self.children:
            return {int(self.lo in chosen)}, 0
        (a, p), (b, q) = [c.fee(chosen) for c in self.children]
        return (a & b, p+q) if a & b else (a | b, p+q+1)


def trim(t, cell, visited, report):
    key = cell(t.u)
    assert key not in visited
    chosen = max((p for p in t.all() if cell(p.u) == key), key=lambda v: v.depth)
    report["jump"] = max(report["jump"], chosen.depth-t.depth)
    report["levels"] = max(report["levels"], len(visited)+1)
    children = [trim(c, cell, visited | {key}, report) for c in chosen.children]
    if chosen != t:
        ids = set(range(t.lo, t.hi)) - set(range(chosen.lo, chosen.hi))
        children.append((ids, tuple(x-y for x, y in zip(t.u, chosen.u)), []))
    if not chosen.children and t != chosen:
        children.append(({chosen.lo}, chosen.u, []))
    return set(range(t.lo, t.hi)), t.u, children


def relation(vectors):
    (a, b), (c, d), (e, f) = vectors
    r = [c*f-d*e, e*b-f*a, a*d-b*c]
    if not any(r):
        u = (a, c, e) if a or c or e else (b, d, f)
        if u[0] or u[1]:
            r = [u[1], -u[0], 0]
        else:
            r = [1, 0, 0]
    assert any(r)
    assert all(sum(row[j]*x for row, x in zip(vectors, r)) == 0 for j in (0, 1))
    return r


def split(root, tree, cells, target):
    fixed = set()
    live = [(tree, target)]
    count = 0
    while any(node[2] for node, _ in live):
        count += 1
        assert count <= cells and len(live) <= 2
        live = [(c, v) for node, v in live for c in (node[2] or [node])]
        while len(live) > 2:
            entries = live[:3]
            r = relation([node[1] for node, _ in entries])
            delta = min(((1-v)/z if z > 0 else -v/z) for (_, v), z in zip(entries, r) if z)
            live = live[3:]
            for (node, old), z in zip(entries, r):
                val = old+delta*z
                assert 0 <= val <= 1
                if val == 1:
                    fixed.update(node[0])
                if 0 < val < 1:
                    live.append((node, val))
        for axis in (0, 1):
            s = sum(root.labels[i][axis] for i in fixed)
            s += sum(node[1][axis]*v for node, v in live)
            assert s == root.u[axis]*target
    for node, v in live:
        if v >= F(1, 2):
            fixed.update(node[0])
    cuts = root.fee(fixed)[1]
    assert cuts <= 6*cells
    error = [abs(sum(root.labels[i][axis] for i in fixed)-target*root.u[axis]) for axis in (0, 1)]
    return cuts, error


def run_case(name, labels, comb, widths):
    root = Node(0, len(labels), labels, comb)
    bounds = [max(1, *(max(abs(node.u[j]), abs(root.u[j]-node.u[j])) for node in root.all()))
              for j in (0, 1)]
    widths = [min(widths[j], max(1, 2*bounds[j]//max(1, max(abs(v[j]) for v in labels))))
              for j in (0, 1)]
    tolerances = [F(2*bounds[j], widths[j]) for j in (0, 1)]
    cells = widths[0]*widths[1]
    def cell(z):
        return tuple(min(widths[j]-1, (z[j]+bounds[j])//tolerances[j]) for j in (0, 1))
    report = {"name": name, "comb": comb, "leaf_count": len(labels), "bounds": bounds,
              "bins": widths, "levels": 0, "jump": 0, "cuts": 0}
    tree = trim(root, cell, set(), report)
    assert report["levels"] <= cells
    hi = [F(0), F(0)]
    for j in range(1, 24):
        cuts, error = split(root, tree, cells, F(j, 24))
        assert all(e <= t for e, t in zip(error, tolerances))
        report["cuts"] = max(report["cuts"], cuts)
        hi = [max(h, e/t) for h, e, t in zip(hi, error, tolerances)]
    report["max_error_fraction"] = list(map(str, hi))
    return report


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    values = {
        "thin": [(1, (1 if i % 3 else -2)*997) for i in range(250)],
        "offset": [(1 if i % 7 < 4 else -1, (1 if i % 9 < 5 else -1)*103) for i in range(250)],
        "oscillation": [(1000 if i % 2 else -1000, i % 3-1) for i in range(249)],
        "plateau": [(3, 1)]*25+[(1, -3), (-1, 3)]*100+[(2, 5)]*25,
        "two_rays": [(1, 5)]*125+[(5, -1)]*125,
        "collinear": [(1, 1)]*116+[(-1, -1)]*132,
        "flat": [(0, 0)]*250,
    }
    cases = [run_case(name, labels, comb, bins) for name, labels in values.items()
             for comb in (True, False) for bins in ((4, 4), (9, 11), (19, 17))]
    data = (json.dumps(cases, indent=2)+"\n").encode()
    target = HOME/"vector.json"
    if args.create and not target.exists():
        with target.open("xb") as stream:
            stream.write(data)
    assert target.read_bytes() == data
    print("profiles", len(cases), "cuts", 23*len(cases), "sha256", sha256(data).hexdigest())
    print("maximum skipped levels", max(r["jump"] for r in cases))


if __name__ == "__main__":
    main()
