"""Preserve both endpoints; vary the distinguished vertex in each relative cycle."""
import json
import sys
from collections import Counter
from itertools import product
from math import prod
from random import Random

from archive import records
from circles import axes, groups, interlacement, succ

LIMIT = 4096
SEED = 202612200810


def components(word, pairs):
    pos = {x: i for i, x in enumerate((0,) + word)}
    adj = interlacement([(pos[x], pos[y]) for x, y in pairs])
    left = (1 << len(adj))-1
    sizes = []
    while left:
        pending = left & -left
        size = 0
        while pending:
            bit = pending & -pending
            left ^= bit
            pending ^= bit
            pending |= left & adj[bit.bit_length()-1]
            size += 1
        sizes.append(size)
    return sizes


def distribution(word, parts, lock, seed):
    pos = {x: i for i, x in enumerate(v for c in parts for v in c)}
    order = [pos[x] for x in (0,) + word if x in pos]
    p = [None] * len(order)
    for x, y in zip(order, order[1:] + order[:1]):
        p[x] = y
    choices = []
    for c in parts:
        m = len(c)
        shifts = [1] if lock and 0 in c else sorted({(1+2*i) % m for i in range(m)})
        choices.append([tuple(p[pos[c[(h-i) % m]]] for i in range(m)) for h in shifts])
    total = prod(map(len, choices))
    rng = Random(seed)
    draws = (product(*choices) if total <= LIMIT else
             (tuple(rng.choice(g) for g in choices) for _ in range(LIMIT)))
    hist = Counter()
    for row in draws:
        mid = [x for chunk in row for x in chunk]
        seen = [False] * len(mid)
        rings = 0
        for x in range(len(mid)):
            if seen[x]:
                continue
            rings += 1
            while not seen[x]:
                seen[x] = True
                x = mid[x]
        hist[rings] += 1
    assert sum(hist.values()) == min(total, LIMIT)
    return {"space": total, "hist": dict(sorted(hist.items()))}


def aggregate(data, key):
    hist, exact, varied = Counter(), 0, 0
    for row in data:
        h = row[key]["hist"]
        exact += row[key]["space"] <= LIMIT
        varied += len(h) > 1
        t = sum(h.values())
        hist.update({k: n / t for k, n in h.items()})
    return {"exact_pairs": exact, "pairs_with_variation_seen": varied,
            "single": hist[1], "eight_plus": sum(v for k, v in hist.items() if k >= 8),
            "mean": sum(k*v for k, v in hist.items())/len(data),
            "expected_hist": dict(sorted(hist.items()))}


def analyze(path):
    data = []
    for i, (g, t, word, other) in enumerate(records(path)):
        p, q = succ(word), succ(other)
        parts = groups(p, q)
        a, b = axes(parts)
        ca, cb = components(other, a), components(word, b)
        seed = SEED + i
        free = distribution(word, parts, False, seed)
        anchored = free if p[0] == q[0] else distribution(word, parts, True, seed)
        lower = 1 + max(sum(v%2 for v in ca), sum(v%2 for v in cb))
        data.append({"graph": g, "transition": t, "sentinel_moved": p[0] != q[0],
                     "components_first": sorted(cb), "components_second": sorted(ca),
                     "lower": lower, "all_labels": free, "sentinel_fixed": anchored})
    from archive import ROOT
    old = json.loads((ROOT/"history.json").read_text(encoding="utf-8"))["transitions"]
    for z, r in zip(data, old, strict=True):
        assert (z["graph"], z["transition"]) == (r["graph"], r["transition"])
        z["middle"] = r["middle"]
        assert z["lower"] <= z["middle"]
        for key in ("all_labels", "sentinel_fixed"):
            if z[key]["space"] <= LIMIT:
                assert r["middle"] in z[key]["hist"]
    return {"summary": {"pairs": len(data),
                        "sentinel_moved": sum(z["sentinel_moved"] for z in data),
                        "all_labels": aggregate(data, "all_labels"),
                        "sentinel_fixed": aggregate(data, "sentinel_fixed"),
                        "old_middle": sum(z["middle"] for z in data)/len(data),
                        "old_eight_plus": sum(z["middle"] >= 8 for z in data),
                        "odd_component_bound_tight": sum(z["lower"] == z["middle"] for z in data),
                        "odd_component_bound_eight_plus": sum(z["lower"] >= 8 for z in data),
                        "odd_component_bound_mean": sum(z["lower"] for z in data)/len(data)},
            "seed": SEED, "limit": LIMIT, "pairs": data}


if __name__ == "__main__":
    print(json.dumps(analyze(sys.argv[1]), indent=2))
