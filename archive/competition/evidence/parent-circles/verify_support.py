"""Raw indegree filtering and weak-component counts. No interlacement in the checker."""
from collections import Counter, defaultdict
from itertools import permutations, product
from fractions import Fraction
import json
import sys

from archive import ROOT, records


def raw(p, q):
    return (dict(zip((0,) + p, p + (0,))), dict(zip((0,) + q, q + (0,))))


def union_labels(values):
    root = list(range(len(values)))
    def find(x):
        while root[x] != x:
            root[x] = root[root[x]]
            x = root[x]
        return x
    for x, y in values:
        root[find(x)] = find(y)
    return [find(x) for x in range(len(root))]


def slots(p, q):
    a, b = raw(p, q)
    # Equal indegree constraints at each head couple its two possible entering tails.
    left, right = {y: x for x, y in a.items()}, {y: x for x, y in b.items()}
    labels = union_labels([(left[v], right[v]) for v in left])
    clusters = defaultdict(list)
    for x, label in enumerate(labels):
        if a[x] != b[x]:
            clusters[label].append(x)
    return a, b, list(clusters.values())


def witness_counts(p, q, independent_rows):
    a, b, parts = slots(p, q)
    live = [v for v in a if a[v] != b[v]]
    units = [[x] for x in live] if independent_rows else parts
    masks = {}
    for choices in product((False, True), repeat=len(units)):
        alt = set(x for selected, unit in zip(choices, units) if selected for x in unit)
        row = [(x, (b if x in alt else a)[x]) for x in a]
        if len({y for x, y in row}) != len(a):
            continue
        assert all(all(x in alt for x in unit) or not any(x in alt for x in unit) for unit in parts)
        mask = sum(1 << i for i, unit in enumerate(parts) if unit[0] in alt)
        assert mask not in masks
        masks[mask] = len(set(union_labels(row)))
    assert len(masks) == 1 << len(parts)
    return tuple(sorted(map(len, parts))), [masks[i] for i in range(len(masks))]


def bounds(shape):
    k = len(shape)
    if k == 0:
        return 1, 1
    h = (sum(shape)-k)//2
    return 1 << max(1, k-h), 1 << (k - any(m%2 == 0 for m in shape))


def stats(ring):
    routes = {i for i, count in enumerate(ring) if count == 1}
    both = {i for i in routes if len(ring)-1-i in routes}
    return routes, both


def partition_unions(family):
    return all((x | y) in family for x in family for y in family)


def small():
    from circles import profile, axes, toggle, succ, cycles
    freq = defaultdict(Counter)
    counterexamples, rows = {}, []
    for n in range(1, 8):
        p = tuple(range(1, n+1))
        tests = masks = runs = 0
        for q in permutations(p):
            shape, ring = witness_counts(p, q, True)
            parts, _, _, _, known, _ = profile(p, q)
            assert ring == known
            routes, both = stats(ring)
            t, d = len(routes), len(both)
            lo, hi = bounds(shape)
            ok = {x for x in range(len(ring)) if sum(len(c)-1 for i, c in enumerate(parts)
                                                        if x >> i & 1) % 2 == 0}
            assert lo <= d <= t <= hi and routes <= ok
            if t == lo:
                assert routes == both and partition_unions(routes)
            freq[shape][t, d] += 1
            tests += 1
            masks += len(ring)
            runs += 1 << sum(shape)
            evidence = {"n": n, "p": p, "q": q, "groups": parts,
                        "mask_rings_in_binary_order": ring}
            if len(parts) >= 2 and all(m%2 for m in shape) and t == 2:
                counterexamples.setdefault("odd_groups_only_two_routes", evidence)
            if ring != ring[::-1]:
                counterexamples.setdefault("unequal_complement_ring_count", evidence)
            if d != t:
                counterexamples.setdefault("complement_not_route", evidence)
            if d == lo and d != t:
                counterexamples.setdefault("lower_simultaneous_not_total", evidence)
            if d == lo and not partition_unions(both):
                counterexamples.setdefault("lower_simultaneous_not_partition", evidence)
            if "middle_can_change" not in counterexamples:
                choices = [sorted({(1+2*i) % m for i in range(m)}) for m in map(len, parts)]
                mids = []
                for axis in product(*choices):
                    a, b = axes(parts, axis)
                    m = toggle(succ(p), b)
                    assert toggle(m, a) == succ(q)
                    count = len(list(cycles(m)))
                    mids.append([axis, count, m])
                    if count == 1 and any(y not in (succ(p)[x], succ(q)[x]) for x, y in enumerate(m)):
                        counterexamples.setdefault("single_middle_outside_support", evidence | {"axis": axis, "middle_successor": m})
                if min(v[1] for v in mids) == 1 < max(v[1] for v in mids):
                    counterexamples["middle_can_change"] = evidence | {"middle_variants": mids}
        rows.append({"tasks": n, "endpoints": tests, "raw_row_patterns": runs, "masks": masks})
    table = []
    for shape, dist in sorted(freq.items()):
        lo, hi = bounds(shape)
        assert (lo, lo) in dist and (hi, hi) in dist
        table.append({"lengths": shape, "low": lo, "high": hi,
                      "total_joint_frequency": sorted([t, d, n] for (t, d), n in dist.items())})
    return {"sizes": rows, "patterns": table, "witnesses": counterexamples}


def history(path):
    from circles import profile
    saved = json.loads((ROOT/"history.json").read_text(encoding="utf-8"))["transitions"]
    axis = json.loads((ROOT/"axes.json").read_text(encoding="utf-8"))["pairs"]
    moments = json.loads((ROOT/"moments.json").read_text(encoding="utf-8"))["pairs"]
    checked, masks, exact = 0, 0, 0
    for (g, t, p, q), r, u, m in zip(records(path), saved, axis, moments, strict=True):
        for row in (r, u, m):
            assert (row["graph"], row["transition"]) == (g, t)
        shape, ring = witness_counts(p, q, False)
        assert shape == tuple(r["lengths"]) and ring == profile(p, q)[4]
        routes, both = stats(ring)
        assert len(routes) == r["proper_single"]+2 and len(both) == r["both_single"]+2
        a, b = raw(p, q)
        old = {v: x for x, v in a.items()}
        shifted = {x: old[b[x]] for x in b if a[x] != b[x]}
        def representative(j):
            c = [j]
            while shifted[c[-1]] != j:
                c.append(shifted[c[-1]])
            return min(c)
        center = {x: representative(x) for x in shifted}
        reversed_tail = {}
        choices = []
        for x in sorted(set(center.values())):
            v, w = x, shifted[x]
            c = []
            while v not in reversed_tail:
                reversed_tail[v] = w
                c.append(v)
                v = shifted[v]
                w = next(tail for tail, nxt in shifted.items() if nxt == w)
            choices.append([c[:]] if 0 in c else [c[i:] + c[:i] for i in range(len(c) if len(c)%2 else len(c)//2)])
        active = [x for x in (0,) + p if x in shifted]
        next_active = dict(zip(active, active[1:] + active[:1]))
        def short(row):
            mid = {x: next_active[y] for x, y in row.items()}
            one = sum(x == y for x, y in mid.items())
            two = sum(x < y and mid[y] == x for x, y in mid.items())
            return one, two
        assert short(reversed_tail) == (m["one"], m["two"])
        middle = [(x, a[reversed_tail.get(x, x)]) for x in a]
        assert len(set(union_labels(middle))) == r["middle"]
        if u["sentinel_fixed"]["space"] <= 4096:
            count = one = two = 0
            hist = Counter()
            for setting in product(*choices):
                mids = {x: c[(1-i) % len(c)] for c in setting for i, x in enumerate(c)}
                o, z = short(mids)
                one += o
                two += z
                count += 1
                ranks = {x: i for i, x in enumerate(active)}
                loops = union_labels([(i, ranks[next_active[mids[x]]]) for i, x in enumerate(active)])
                hist[len(set(loops))] += 1
            assert dict(hist) == {int(k): v for k,v in u["sentinel_fixed"]["hist"].items()}
            assert Fraction(one, count) == Fraction(m["axis_one"])
            assert Fraction(two, count) == Fraction(m["axis_two"])
            exact += 1
        checked += 1
        masks += len(ring)
    return {"pairs": checked, "all_masks": masks, "sentinel_axis_exhausted": exact}


if __name__ == "__main__":
    results = small()
    if len(sys.argv) > 1:
        results["historical_checks"] = history(sys.argv[1])
    print(json.dumps(results, indent=2))
