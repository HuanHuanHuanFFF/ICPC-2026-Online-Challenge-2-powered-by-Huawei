"""Deterministic checks of the mixed differences, two graphs and inertia."""
import hashlib
import json
from collections import Counter
from fractions import Fraction
from itertools import combinations, permutations
from random import Random

from exact import inertia, rank, zero

SEED = 22912026


def diagrams(m, prefix=(), opened=(), nxt=0):
    """All matchings in order of opening, with no symmetry reduction by rotation."""
    if len(prefix) == 2 * m:
        yield prefix
    if nxt < m:
        yield from diagrams(m, prefix + (nxt,), opened + (nxt,), nxt + 1)
    for i in opened:
        yield from diagrams(m, prefix + (i,), tuple(j for j in opened if j != i), nxt)


def pairs(word):
    return [(word.index(i), len(word) - 1 - word[::-1].index(i))
            for i in range(len(word) // 2)]


def crossing(edges):
    return [[int(a < c < b < d) - int(c < a < d < b) for c, d in edges]
            for a, b in edges]


def wedge(u, v):
    return u[0] * v[1] - u[1] * v[0]


def coupling(a, directions):
    return [[s * wedge(directions[i], directions[j]) for j, s in enumerate(row)]
            for i, row in enumerate(a)]


def raw_fee(tasks, order, initial):
    # Direct application of the statement one task at a time.
    cost = 0
    tokens = initial
    for i in order:
        length, pin, pout = tasks[i]
        cost += tokens * pin + length * pout
        tokens += length
    return cost


def make_case(word, directions, rng):
    tasks, blocks, slots = [], [], []

    def add(size, length, price):
        block = []
        for remaining in range(size - 1, -1, -1):
            li = rng.randrange(length + 1) if remaining else length
            pi = rng.randint(1, price - remaining) if remaining else price
            block.append(len(tasks))
            tasks.append((li, pi, rng.randint(1, 31)))
            length -= li
            price -= pi
        blocks.append(block)

    add(1, 7, 3)
    base = {}
    for i in word:
        if rng.randrange(3) == 0:
            add(rng.randint(1, 3), rng.randrange(21), rng.randint(5, 22))
        slots.append(len(blocks))
        if i not in base:
            base[i] = (rng.randint(21, 73), rng.randint(13, 65))
            x, y = base[i]
        else:
            x, y = (s + t for s, t in zip(base[i], directions[i]))
        add(rng.randint(1, 3), x, y)
    add(1, 11, 4)
    swaps = [(slots[a], slots[b]) for a, b in pairs(word)]
    return dict(tasks=tasks, blocks=blocks, swaps=swaps, initial=rng.randint(1, 300))


def check_case(case, a, directions, counts):
    tasks = case["tasks"]
    blocks = case["blocks"]
    swaps = case["swaps"]
    n, m = len(tasks), len(swaps)
    assert 1 <= n <= 500
    assert all(0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= q <= 10000
               for o, p, q in tasks)
    assert 1 <= case["initial"] <= 200000
    # Full windows for interior tasks, singleton windows for both sentinels.
    windows = [(0, 0)] + [(1, n - 2)] * (n - 2) + [(n - 1, n - 1)]
    dag = [(0, i) for i in range(1, n)] + [(i, n - 1) for i in range(1, n - 1)]
    permutations_valid = []
    for mask in range(1 << m):
        route = list(blocks)
        for i, (l, r) in enumerate(swaps):
            if mask >> i & 1:
                route[l], route[r] = route[r], route[l]
        order = [x for block in route for x in block]
        assert sorted(order) == list(range(n))
        pos = [None] * n
        for k, x in enumerate(order):
            pos[x] = k
        assert all(l <= pos[x] <= r for x, (l, r) in enumerate(windows))
        assert all(pos[u] < pos[v] for u, v in dag)
        fee = raw_fee(tasks, order, case["initial"])
        assert fee <= 10 ** 15
        permutations_valid.append(fee)
    fees = permutations_valid
    # A second, tight budget chosen to leave both parents legal.
    budget = max(fees[0], fees[-1])
    counts["orders_valid_large_budget"] += len(fees)
    counts["orders_over_parent_budget"] += sum(f > budget for f in fees)
    counts["cases_with_unequal_block_lengths"] += any(
        len(blocks[l]) != len(blocks[r]) for l, r in swaps)
    agg = [tuple(sum(tasks[x][h] for x in b) for h in range(2)) for b in blocks]
    diffs = [(agg[r][0] - agg[l][0], agg[r][1] - agg[l][1]) for l, r in swaps]
    assert diffs == directions
    lin = [wedge(d, tuple(sum(agg[k][h] for k in range(l, r)) for h in range(2)))
           for d, (l, r) in zip(diffs, swaps)]
    j = coupling(a, diffs)
    for mask, fee in enumerate(fees):
        on = [i for i in range(m) if mask >> i & 1]
        predicted = fees[0] + sum(lin[i] for i in on) + sum(
            j[u][v] for u, v in combinations(on, 2))
        assert fee == predicted, (case, mask, fee, predicted)
        other = fees[-1 - mask]
        cut = sum(j[u][v] for u in on for v in range(m) if v not in on)
        assert fee + other == fees[0] + fees[-1] - cut
        delta2 = sum((1 if i in on else -1) * (2 * lin[i] + sum(j[i])) for i in range(m))
        assert 2 * (fee - other) == delta2
        bound = 2 * (fees[0] + fees[-1] - cut) + abs(delta2)
        assert (bound <= 4 * budget) == (fee <= budget and other <= budget)
    return j, fees


def boundary_graph(word):
    edges = pairs(word)
    n = len(word)
    follow = [None] * n
    for l, r in edges:
        follow[l] = (r + 1) % n
        follow[r] = (l + 1) % n
    comp = [None] * n
    cnt = 0
    for i in range(n):
        if comp[i] is None:
            while comp[i] is None:
                comp[i] = cnt
                i = follow[i]
            cnt += 1
    return cnt, [(comp[l], comp[r]) for l, r in edges]


def components(n, edges):
    color = list(range(n))
    for u, v in edges:
        old = color[v]
        color = [color[u] if c == old else c for c in color]
    names = sorted(set(color))
    return [names.index(c) for c in color], len(names)


def check_saturation(word, a, counts, first):
    m = len(a)
    r = rank(a)
    v, h = boundary_graph(word)
    assert r == m + 1 - v
    edges = pairs(word)
    for mask in range(1 << m):
        yes = True
        for b in [0, 1]:
            subset = [i for i in range(m) if mask >> i & 1 == b]
            _, c = components(v, [h[i] for i in subset])
            yes &= (len(subset) == v - c)
            cols = [[row[i] for i in range(m) if i not in subset] for row in a]
            assert rank(cols) == m - len(subset) + 1 - c
        # Compute J *from fees*, independently of the crossing and graph tests.
        tasks = [(4, 6, 3) for _ in word]
        for i, (_, right) in enumerate(edges):
            tasks[right] = (5, 6, 3) if mask >> i & 1 else (4, 7, 3)

        def fee(indices):
            order = list(range(2 * m))
            for i in indices:
                l, k = edges[i]
                order[l], order[k] = order[k], order[l]
            return raw_fee(tasks, order, 17)

        base = fee([])
        one = [fee([i]) for i in range(m)]
        j = zero(m)
        for i, k in combinations(range(m), 2):
            j[i][k] = j[k][i] = fee([i, k]) + base - one[i] - one[k]
        counts["color_assignments"] += 1
        counts["color_cost_evaluations"] += 1 + m + m * (m - 1) // 2
        sig = inertia(j)
        assert (sig[:2] == (r, r)) == yes, (word, mask, h, sig)
        if yes:
            counts["saturating_colorings"] += 1
        if yes and r and "saturation" not in first:
            first["saturation"] = dict(word=word, mask=mask, h=h, a=a, j=j, inertia=sig)


def check_flow(word, ds, j, counts):
    keep = [i for i, d in enumerate(ds) if d != (0, 0)]
    omitted = len(ds) - len(keep)
    sig = inertia(j)
    if not keep:
        assert sig == (0, 0, omitted)
        counts["zero_only"] += 1
        return
    m = len(keep)
    k = next(k for k in range(m + 1) if all(ds[i][0] + k * ds[i][1] for i in keep))
    u = [ds[i][0] + k * ds[i][1] for i in keep]
    t = [Fraction(ds[i][1], u[h]) for h, i in enumerate(keep)]
    w = [keep.index(i) for i in word if i in keep]
    arcs = list(zip(w, w[1:] + w[:1]))
    weights = [t[i] - t[h] for i, h in arcs]
    # A row of F is the outgoing flow on that arc for every original basis vector.
    f = [0] * m
    seen = set()
    gram = zero(m)
    for (i, _), weight in zip(arcs, weights):
        f[i] += -u[i] if i in seen else u[i]
        seen.add(i)
        for h, x in enumerate(f):
            if x:
                for l, y in enumerate(f):
                    if y:
                        gram[h][l] += weight * x * y
    assert not any(f)
    assert gram == [[j[i][h] for h in keep] for i in keep]
    zeros = [edge for edge, wt in zip(arcs, weights) if not wt]
    comp, c = components(m, zeros)
    b0 = len(zeros) - m + c
    lap = zero(c)
    for (i, h), wt in zip(arcs, weights):
        if wt:
            l, r = comp[i], comp[h]
            lap[l][l] += 1 / wt
            lap[r][r] += 1 / wt
            lap[l][r] -= 1 / wt
            lap[r][l] -= 1 / wt
    p, n, z = inertia(lap)
    pred = (sum(x > 0 for x in weights) + n - c + 1,
            sum(x < 0 for x in weights) + p - c + 1,
            z + b0 - 2 + omitted)
    assert sig == pred, (word, ds, j, lap, sig, pred)
    counts["flow_checks"] += 1
    counts["contracted"] += bool(zeros)
    counts["parallel_and_nonparallel"] += bool(zeros) and c > 1


def check_tours(counts, first):
    signatures = {}
    for m in range(1, 5):
        for canon in diagrams(m):
            for p in permutations(range(m)):
                w = tuple(p[i] for i in canon)
                arcs = tuple(sorted(zip(w, w[1:] + w[:1])))
                a = crossing(pairs(w))
                j = coupling(a, [(1, i + 1) for i in range(m)])
                r, sig = rank(a), inertia(j)
                if arcs in signatures:
                    w0, r0, sig0 = signatures[arcs]
                    assert sig == sig0
                    counts["same_graph_comparisons"] += 1
                    if r != r0 and "different_crossing_ranks" not in first:
                        first["different_crossing_ranks"] = dict(
                            words=[w0, w], ranks=[r0, r], inertia=sig, arcs=arcs)
                else:
                    signatures[arcs] = (w, r, sig)
    counts["different_directed_graphs"] = len(signatures)


def main():
    rng = Random(SEED)
    counts, first = Counter(), {}
    hashed = hashlib.sha256()
    palette = [(0, 0), (1, 1), (2, 2), (0, 2), (2, -3), (-3, 1), (1, 0), (-2, 0)]
    for m in range(1, 6):
        for word in diagrams(m):
            a = crossing(pairs(word))
            counts[f"matchings_{m}"] += 1
            check_saturation(word, a, counts, first)
            previous = None
            for directions in [[(1, i) for i in range(m)],
                               [rng.choice(palette) for _ in range(m)],
                               [(rng.randint(-6, 6), rng.randint(-6, 6)) for _ in range(m)]]:
                case = make_case(word, directions, rng)
                hashed.update(json.dumps(case, separators=(",", ":")).encode() + b"\n")
                j, fees = check_case(case, a, directions, counts)
                sig = inertia(j)
                assert max(sig[:2]) <= rank(a)
                check_flow(word, directions, j, counts)
                if previous and sig != previous[0] and "same_support" not in first:
                    if all(bool(j[i][h]) == bool(a[i][h]) for i, h in combinations(range(m), 2)):
                        first["same_support"] = dict(word=word, old=previous, new=(sig, directions, j))
                if previous is None:
                    previous = sig, directions, j
                if m == 2 and max(fees[0], fees[-1]) < max(fees) and j[0][1] < 0:
                    first.setdefault("budget", dict(case=case, word=word, j=j, fees=fees))
                counts["mixed_cases"] += 1
    check_tours(counts, first)
    counts["random_budget_witness_found"] = int("budget" in first)
    # Hand-constructed after the random sample failed to cover all witnesses.
    case = dict(tasks=[(1, 1, 1), (3, 1, 1), (0, 4, 1), (2, 1, 1), (5, 3, 1),
                       (6, 3, 1), (1, 1, 1)], blocks=[[i] for i in range(7)],
                swaps=[(1, 4), (3, 5)], initial=1)
    j, fees = check_case(case, [[0, 1], [-1, 0]], [(2, 2), (4, 2)], Counter())
    assert fees == [fees[0], fees[0] + 2, fees[0] + 2, fees[0]]
    first.setdefault("budget", dict(case=case, j=j, fees=fees))
    check_flow((0, 1, 0, 1), [(0, 0), (0, 0)], zero(2), counts)
    twin = [(0, 1, 2, 1, 0, 2), (0, 2, 1, 2, 0, 1)]
    digraphs = [sorted(zip(w, w[1:] + w[:1])) for w in twin]
    assert digraphs[0] == digraphs[1]
    before = [coupling(crossing(pairs(w)), [(1, 0), (0, 1), (0, 0)]) for w in twin]
    assert [inertia(row) for row in before] == [(0, 0, 3), (1, 1, 1)]
    first["delete_zero_first"] = dict(words=twin, j=before)
    assert all(k in first for k in ["budget", "saturation", "different_crossing_ranks", "same_support"])
    result = dict(seed=SEED, inputs_sha256=hashed.hexdigest(), counts=counts, witnesses=first)
    print(json.dumps(result, ensure_ascii=False, indent=2, sort_keys=True))


if __name__ == "__main__":
    main()
