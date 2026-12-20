"""Verify synthetic witnesses and the joint A/b envelopes. No search over contest inputs."""

from collections import defaultdict
from itertools import permutations, product
from math import isqrt
from pathlib import Path
import json

ROOT = Path(__file__).resolve().parent
P = 10_000
L = 50_000


def prediction(n, area):
    assert 0 <= area <= n*n//4
    if area == 0:
        return 0, "identity", 0
    q = (n+2)//3
    if area >= q*(n-q):
        return P*(n*n//3) - (n//3)*((n+1)//3), "full", q
    k = (n - isqrt(n*n-4*area)+1)//2
    j = k-1
    assert j*(n-j) < area <= k*(n-k)
    return max(
        (P*j*(n-j) + (P-1)*j*(n-2*j), "plateau", j),
        (P*area + (P-1)*j*(n-k-j), "unequal", k),
        (P*area + (P-1)*(area-k*k), "equal", k),
    )


def witness(n, area):
    expected, kind, k = prediction(n, area)
    if kind == "identity":
        return list(range(n)), list(range(n)), [0]*n
    a = {"full": n//3, "plateau": k, "equal": k, "unequal": k-1}[kind]
    b = n-a-k
    col = [0]*a + [1]*b + [2]*k
    X = list(range(a))
    Y = list(range(a, a+b))
    Z = list(range(a+b, n))
    old, new = Z + Y + X, X + Y + Z
    shift = area - k*(n-k)
    if kind in ("equal", "unequal"):
        r = -shift
        assert 0 <= r <= b
        old = Z[:-1] + Y[:r] + Z[-1:] + Y[r:] + X
        if kind == "equal":
            new = X[:-1] + Y[:r] + X[-1:] + Y[r:] + Z
    elif kind == "plateau":
        assert 0 <= shift < b
        new = X + Y[1:shift+1] + Y[:1] + Y[shift+1:] + Z
    elif shift:
        d = k-a
        s = 1
        while s*(b-d-s) < shift:
            s += 1
            assert s <= b
        r = shift - (s-1)*(b-d-s)
        assert 1 <= r <= b-d-s
        U, V = Y[:s], Y[s:]
        new = X + V[:r+d] + U[:1] + V[r+d:] + U[1:] + Z
    return old, new, col


def metrics(old, new):
    prev = dict(zip(old, range(len(old))))
    area = sum(max(0, prev[x] - j) for j, x in enumerate(new))
    breaks = sum(prev[x]+1 != prev[y] for x, y in zip(new, new[1:]))
    return area, breaks


def invoice(order, col):
    # Full windows and no precedence constraints, L0=q=Q=1, S=R=0, B=10**15.
    assert 1 <= len(order) <= 500 and sorted(order) == list(range(len(order)))
    charged = 0
    tokens = 1
    for rank, i in enumerate(order, 1):
        assert 1 <= rank <= len(order)
        o = (L, L, 0)[col[i]]
        p = (1, P, P)[col[i]]
        charged += p*tokens + o
        tokens += o
    assert charged <= 10**15
    return charged


def labels(n, area):
    old, new, col = witness(n, area)
    cost = [invoice(old, col), invoice(new, col)]
    value, kind, k = prediction(n, area)
    computed, breaks = metrics(old, new)
    assert area == computed and breaks <= 5 and cost[1]-cost[0] == L*value, (n, area, kind)
    return dict(n=n, A=area, b=breaks, branch=kind, k=k, R=value,
                old=[x+1 for x in old], new=[x+1 for x in new],
                colors="".join("XYZ"[j] for j in col), costs=cost)


def fixed_pair(new, price_rows):
    # For each corner p, compute the coefficient of each O via two literal
    # suffix sums. No three-color or inversion-graph result is used.
    best = 0
    for p, old_suffix in price_rows:
        total, suff = 0, 0
        for i in reversed(new):
            total += max(suff - old_suffix[i], 0)
            suff += p[i]
        best = max(total, best)
    return best


def small(n):
    by_area = defaultdict(dict)
    price_rows = [(row, [sum(row[i+1:]) for i in range(n)])
                  for row in product((1, P), repeat=n)]
    count = 0
    for word in permutations(range(n)):
        area, b = metrics(range(n), word)
        value = fixed_pair(word, price_rows)
        by_area[area][b] = max(value, by_area[area].get(b, 0))
        count += 1
    assert set(by_area) == set(range(n*n//4+1))
    tight = []
    last = 0
    for area, classes in sorted(by_area.items()):
        best = max(classes.values())
        assert last <= best == prediction(n, area)[0]
        last = best
        minb = min(b for b, x in classes.items() if x == best)
        assert minb <= 5
        if minb == 5:
            tight.append(area)
    for k in range(2, (n-1)//3+1):
        assert k*(n-k)-1 in tight
    return dict(n=n, pairs=count, corners=count*len(price_rows), needs_five=tight,
                maximum_by_A_then_b=by_area)


def main():
    smalls = [small(n) for n in range(1, 8)]
    trials = defaultdict(int)
    worst = 0
    for n in range(1, 501):
        if n <= 36:
            cases = range(n*n//4+1)
        else:
            q = (n+2)//3
            probes = {1, 2, n//6, n//4, q-1, q, n//2}
            cases = {0, 1, n*n//4-1, n*n//4, (37*n+111) % (n*n//4+1)}
            for k in probes:
                cases.update(k*(n-k)+d for d in (-1, 0, 1) if 0 <= k*(n-k)+d <= n*n//4)
        for area in cases:
            row = labels(n, area)
            trials[row["branch"]] += 1
            worst = max(worst, row["b"])
    result = dict(complete=smalls, witnesses=trials, largest_breaks=worst,
                  examples=[labels(*case) for case in [(7, 9), (7, 11), (8, 14), (18, 79)]])
    (ROOT / "envelope.json").write_bytes((json.dumps(result, indent=2, sort_keys=True)+"\n").encode())
    print("full pairs", sum(x["pairs"] for x in smalls), "corner p",
          sum(x["corners"] for x in smalls), "witnesses", dict(trials))
    print("minimum five breaks", [(x["n"], x["needs_five"]) for x in smalls if x["needs_five"]])


if __name__ == "__main__":
    assert __debug__
    main()
