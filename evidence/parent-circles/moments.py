"""Exact conditional moments on the active tails only, after common arcs contract."""
from collections import Counter
from fractions import Fraction as F
from functools import cache
from math import factorial
import json
import sys

from archive import ROOT, records
from circles import groups, single, succ


def independent(shape):
    # OGF of independent subsets of the interiors of the alternating paths.
    totals = [1]
    for m in shape:
        a, b = [1], [1]
        for _ in range(m-2):
            a, b = b, [x+y for x, y in zip(b + [0], [0] + a)]
        work = [0] * (len(totals) + len(b) - 1)
        for i, x in enumerate(totals):
            for j, y in enumerate(b):
                work[i+j] += x*y
        totals = work
    return totals


def fixed_moments(shape):
    n, d = sum(shape), sum(shape)-len(shape)
    p = single(shape)
    counts = independent(shape)
    moments = [F(1)]
    value, divisor = p, p
    for r, size in enumerate(counts, 1):
        value = 2*(d + 3 - 2*r)*value - 2*factorial(r-1)*size
        divisor *= n-r
        if r == len(counts):
            assert value == 0
            break
        assert value >= 0
        moments.append(value / divisor)
    return moments


@cache
def two_cycles(shape):
    # Prescribed two-cycle (x y) deletes x,y and splices their neighbors of like color.
    # Keep path multiplicities before evaluating the exact endpoint probability.
    n = sum(shape)
    if n <= 2:
        return F(0)
    residual = Counter()
    for t, m in enumerate(shape):
        others = shape[:t] + shape[t+1:]
        for gap in range(2, m):
            if gap % 2 == 0:
                lengths = (m-2,)
            else:
                lengths = (m-1-gap, (gap-1)//2, (gap-1)//2)
            if min(lengths) > 0:
                residual[tuple(sorted(others + lengths))] += m-gap
        for v in range(t+1, len(shape)):
            length = shape[v]
            others = shape[:t] + shape[t+1:v] + shape[v+1:]
            for j in range(1, m+length-2):
                count = min(j+1, m, length, m+length-1-j)
                if m % 2 == length % 2 == 0:
                    count *= 2 if j%2 == 0 else 0
                residual[tuple(sorted(others + (j, m+length-2-j)))] += count
    p = sum((v*single(k) for k, v in residual.items() if v), F(0))
    return p / ((n-1)*(n-2)*single(shape))


def actual(word, other):
    parts = groups(succ(word), succ(other))
    if not parts:
        raise ValueError("distinct endpoints required")
    where = {x: (i, j) for i, c in enumerate(parts) for j, x in enumerate(c)}
    v = [x for x in (0,) + word if x in where]
    prev = dict(zip(v, v[-1:] + v[:-1]))
    sizes = [1 if 0 in c else len(c)//(2 if len(c)%2 == 0 else 1) for c in parts]

    def requirement(x, y):
        i, u = where[x]
        j, w = where[prev[y]]
        if i != j:
            return None
        m = len(parts[i])
        h = (u+w) % m
        if (0 in parts[i] and h != 1) or (m%2 == 0 and h%2 == 0):
            return None
        return i, h

    old1, old2 = 0, 0
    e1, e2 = F(0), F(0)
    for i, x in enumerate(v):
        f = requirement(x, x)
        if f is not None:
            old1 += f[1] == 1
            e1 += F(1, sizes[f[0]])
        for y in v[:i]:
            u, w = requirement(x, y), requirement(y, x)
            if u is None or w is None or (u[0] == w[0] and u[1] != w[1]):
                continue
            old2 += u[1] == w[1] == 1
            e2 += F(1, sizes[u[0]] * (1 if u[0] == w[0] else sizes[w[0]]))
    return old1, old2, e1, e2


def analyze(path):
    old = json.loads((ROOT / "history.json").read_text(encoding="utf-8"))["transitions"]
    model = json.loads((ROOT / "conditional.json").read_text(encoding="utf-8"))["summary"]
    data = []
    for (g, t, p, q), r in zip(records(path), old, strict=True):
        assert (g, t) == (r["graph"], r["transition"])
        shape = tuple(r["lengths"])
        moments = fixed_moments(shape) + [F(0), F(0)]
        first, second = moments[1], two_cycles(shape)
        old1, old2, axis1, axis2 = actual(p, q)
        data.append({"graph": g, "transition": t, "rings": r["middle"],
                     "one": old1, "two": old2, "axis_one": str(axis1), "axis_two": str(axis2),
                     "conditioned_one": str(first), "conditioned_two": str(second),
                     "conditioned_falling_second_one": str(moments[2])})
    totals = {k: float(sum(F(r[k]) for r in data)) for k in data[0]
              if k not in ("graph", "transition")}
    tail = [r for r in data if r["rings"] >= 8]
    for k in ("one", "two", "rings"):
        totals["tail_"+k] = sum(r[k] for r in tail)
    totals["expected_rings"] = sum(int(k)*v for k, v in model["expected_rings_hist"].items())
    totals["excess"] = totals["rings"] - totals["expected_rings"]
    totals["short_excess"] = totals["one"]+totals["two"]-totals["conditioned_one"]-totals["conditioned_two"]
    totals["short_fraction"] = totals["short_excess"]/totals["excess"]
    totals["graphs"] = [{"graph": g, **{k: float(sum(F(r[k]) for r in data if r["graph"] == g))
                          for k in ("one", "two", "conditioned_one", "conditioned_two")}}
                        for g in range(10)]
    return {"summary": totals, "pairs": data}


if __name__ == "__main__":
    print(json.dumps(analyze(sys.argv[1]), indent=2))
