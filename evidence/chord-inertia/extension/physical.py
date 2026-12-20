"""Small original task instances, independent expansion, exact sign and cut checks."""
from collections import Counter
from itertools import combinations, permutations, product
from math import comb, factorial
from random import Random
import json

from window import charge

SEED = 3596021


def indices(mask):
    while mask:
        bit = mask & -mask
        yield bit.bit_length() - 1
        mask -= bit


def submasks(mask):
    part = mask
    while True:
        yield part
        if not part:
            break
        part = (part - 1) & mask


def path_count(valid, start, change):
    if not valid[start]:
        return 0
    ways = {0: 1}
    for part in sorted(submasks(change)):
        if part and valid[start ^ part]:
            ways[part] = sum(ways[part ^ (1 << i)] for i in indices(part))
        elif part:
            ways[part] = 0
    return ways[change]


def totals(block):
    return tuple(sum(v[k] for v in block) for k in (0, 1))


def expansion(left, right, gaps, middle, rng, counts):
    """Build actual task IDs. Endpoints determine the allowed set of precedence arcs."""
    m = len(left)
    tasks, slots, tag, dest = [], [], [], []
    where = {}

    def add(block, owner):
        where[owner] = len(slots)
        ids = []
        for pair in block:
            ids.append(len(tasks))
            tasks.append(pair)
            tag.append(owner)
            dest.append(len(slots))
        slots.append(ids)

    for side, row in enumerate((left, right)):
        for i, job in enumerate(row):
            add(job, (i, side))
            if i + 1 < m:
                add(gaps[i], (None, len(slots)))
        if not side:
            add(middle, (None, len(slots)))
    n = len(tasks)
    cuts = [(where[i, 0], where[i, 1]) for i in range(m)]
    positions = []
    costs = []
    for state in range(1 << m):
        route = slots[:]
        for k in indices(state):
            a, b = cuts[k]
            route[a], route[b] = route[b], route[a]
        order = [v for group in route for v in group]
        assert sorted(order) == list(range(n))
        pos = [None] * n
        total, tokens = 0, 1
        for place, v in enumerate(order):
            pos[v] = place
            o, p = tasks[v]
            total += tokens * p + o
            tokens += o
        positions.append(pos)
        costs.append(total)
        counts["expanded_orders"] += 1
    relations = set()
    dag = []
    for u, v in combinations(range(n), 2):
        if positions[-1][u] > positions[-1][v]:
            continue
        i, side = tag[u]
        j, other = tag[v]
        pair = None
        if i is not None and j is not None and i != j:
            assert side == other and i < j
            pair = (j, i) if side == 0 else (i, j)
        for mask, pos in enumerate(positions):
            ok = pair is None or (mask >> pair[0] & 1) >= (mask >> pair[1] & 1)
            assert ok == (pos[u] < pos[v])
        if rng.randrange(18) == 0:
            dag.append((u, v))
            if pair is not None:
                relations.add(pair)
        counts["common_task_pairs"] += 1
    dag_ok = [all(pos[u] < pos[v] for u, v in dag) for pos in positions]
    for u, (i, side) in enumerate(tag):
        lo = min(positions[0][u], positions[-1][u])
        hi = max(positions[0][u], positions[-1][u])
        counts["endpoint_window_failures"] += any(not lo <= pos[u] <= hi for pos in positions)
        for state in range(1 if i is None else 2):
            mask = 0 if not state else 1 << i
            slot = dest[u] if not state else where[i, 1 - side]
            base = positions[mask][u]
            delta = [len(slots[b]) - len(slots[a]) for a, b in cuts if a < slot < b]
            values = [pos[u] for x, pos in enumerate(positions) if i is None or x >> i & 1 == state]
            assert base + sum(min(0, d) for d in delta) == min(values)
            assert base + sum(max(0, d) for d in delta) == max(values)
            counts["conditional_positions"] += 1
    if all(len(x) == len(y) for x, y in zip(left, right)):
        assert all(pos[u] in (positions[0][u], positions[-1][u])
                   for pos in positions for u in range(n))
    return costs, relations, dag_ok


def coeffs(z, part):
    total = sum(z)
    h = max(total, 0)
    t = -sum(z[i] for i in indices(part))
    a, b = [], []
    e, q = -total, 0
    for i, value in enumerate(z):
        if part >> i & 1:
            a.append(2 * t - e + h)
            b.append(e + h)
            q += value
        else:
            a.append(h - 2 * q)
            b.append(h + 2 * (t + q))
            e += 2 * value
    return a + b + [2 * (t + h)]


def alternate(z, p, part):
    # Changed prices, projection differences 2*z. This check is in the
    # unrestricted-positive-price domain, outside contest bounds in general.
    m = len(z)
    slope = 1 + abs(sum(z)) + 2 * max(map(abs, z))
    lift = [-sum(z)] + [0] * (m - 1)
    a = [(slope * p[i] + lift[i], p[i]) for i in range(m)]
    b = [(slope * p[m + i] + lift[i] + 2 * z[i], p[m + i]) for i in range(m)]
    assert all(o >= 0 and price > 0 for o, price in a + b)
    return max(charge(a, b, 0), charge(a, b, (1 << m) - 1)) - charge(a, b, part)


def eligible(z, done, i):
    h = max(0, sum(z))
    lo = -sum(z)
    t_before = t_after = 0
    for k in range(len(z)):
        if k < i and z[k] > 0:
            lo += 2 * z[k]
        if k < i and z[k] <= 0:
            t_before -= z[k]
        if k > i and done >> k & 1:
            t_after -= z[k]
    # Direct band test at the prospective new element. Both bands become
    # weaker (one end remains fixed) after any further negative flip.
    pending_before = t_before + sum(z[k] for k in indices(done) if k < i)
    level = lo - 2 * pending_before
    selected = t_before - pending_before + t_after - z[i]
    return -h <= level <= 2 * selected + h


def group_checks(z, delta, group, start, universal, costs_ok, dag_ok, relations, M, counts):
    # start=all interchanges the two parents. z is already in local orientation.
    assert all(x <= 0 if group >> i & 1 else x >= 0 for i, x in enumerate(z))
    members = list(indices(group))
    guards = {i: 0 for i in members}
    for x, y in relations:
        if x in guards and y in guards:
            guards[y] |= (1 << x)
    blocked = False
    for done in submasks(group):
        rest = group ^ done
        can = [i for i in indices(rest) if eligible(z, done, i)]
        assert not rest or can
        if universal[start ^ done]:
            assert all(universal[start ^ done ^ (1 << i)] == (i in can) for i in indices(rest))
        if rest and not any(guards[i] & rest == 0 for i in can):
            blocked = True
        counts["group_remainders"] += 1
    for i, j in combinations(range(len(members) + 1), 2):
        inside = sum(1 << k for k in members[i:j])
        for outside in submasks(group ^ inside):
            x = start ^ outside
            if not (universal[x] and universal[x ^ inside]):
                continue
            for cut in range(i + 1, j):
                pre = sum(1 << k for k in members[i:cut])
                assert universal[x ^ pre] or universal[x ^ inside ^ pre]
                counts["sign_tree_splits"] += 1
    assert path_count(universal, start, group) > 0
    d = sum(abs(delta[i]) for i in members)
    w = sum(abs(z[i]) for i in members)
    if d <= M:
        assert path_count(costs_ok, start, group) >= factorial(max(0, len(members) - 1))
        if len(members) <= 6:
            for tail in permutations(members[1:]):
                cycle = members[:1] + list(tail)
                found = False
                for k in range(len(members)):
                    gain = 0
                    x = start
                    ok, legal = True, True
                    for i in cycle[k:] + cycle[:k]:
                        gain += d * abs(z[i]) - w * abs(delta[i])
                        ok &= gain >= 0
                        x ^= 1 << i
                        legal &= costs_ok[x]
                    assert not ok or legal
                    found |= ok
                assert found or not members
                counts["small_cyclic_classes"] += bool(members)
    permitted = [a and b for a, b in zip(universal, dag_ok)]
    return not blocked, bool(path_count(permitted, start, group))


def path_cases(cost, counts):
    m = len(cost).bit_length() - 1
    full = (1 << m) - 1
    pre = [(1 << i) - 1 for i in range(m + 1)]
    limit = max(cost[0], cost[full])
    ok = [x <= limit for x in cost]
    pos = [i for i in range(1, m) if ok[pre[i]]]
    neg = [i for i in range(1, m) if not ok[pre[i]]]
    ways = path_count(ok, 0, full)
    products = 0
    if pos and neg:
        for i in pos:
            for j in neg:
                born = pre[i] | (full ^ pre[j]) if i < j else pre[i] ^ pre[j]
                assert ok[born]
                counts["mixed_cut_pairs"] += 1
        assert sum(ok) >= m + 1 + len(pos) * len(neg)
        for splits, fixed, rev in [(pos, neg[0], 0), (neg, pos[0], full)]:
            for j in splits:
                # When rev=full, local positive and negative groups are exchanged.
                mid = pre[j] ^ rev
                other = (pre[j] | (full ^ pre[fixed])) if j < fixed else pre[j] ^ pre[fixed]
                other ^= rev
                route = [rev, mid, other, rev ^ full] if j < fixed else [rev, other, mid, rev ^ full]
                mul = 1
                for a, b in zip(route, route[1:]):
                    mul *= path_count(ok, a, a ^ b)
                assert mul
                products += mul
        assert ways >= products >= m - 1
        counts["mixed_families"] += 1
    else:
        if neg:
            cost = list(reversed(cost))
            ok = list(reversed(ok))
        assert all(ok[i] for i in pre)
        spans = set()
        for i, j, k in combinations(range(m + 1), 3):
            mask = pre[i] ^ pre[j] ^ pre[k]
            if ok[mask]:
                spans.add((i, k))
        assert ways >= 1 + sum(path_count(ok, 0, pre[i]) for i, _ in spans)
        counts["uniform_families"] += 1


def inspect(left, right, gaps, middle, rng, counts):
    costs, deps, dag_ok = expansion(left, right, gaps, middle, rng, counts)
    l, r = list(map(totals, left)), list(map(totals, right))
    m = len(l)
    full = (1 << m) - 1
    fixed = totals(middle + [item for block in gaps for item in block])
    p = [price for _, price in l + r] + [fixed[1]]
    P = sum(p) + fixed[1]
    O = sum(x for x, y in l + r) + 2 * fixed[0]
    z = [(b[0] - a[0]) * P - (b[1] - a[1]) * O for a, b in zip(l, r)]
    delta = [b[1] - a[1] for a, b in zip(l, r)]
    M = fixed[1] + sum(min(a[1], b[1]) for a, b in zip(l, r))
    N = P - M
    assert N - M == sum(map(abs, delta))
    budget = max(costs[0], costs[-1])
    assert 1 <= budget <= 10 ** 15
    ok = [c <= budget for c in costs]
    center = sum(1 << i for i in range(m) if z[i] < 0)
    universal = []
    for x in range(1 << m):
        c = coeffs(z, x)
        assert sum(a * b for a, b in zip(c, p)) == 2 * P * (budget - costs[x])
        assert c[-1] >= 0 or min(c[:-1]) < 0
        universal.append(min(c) >= 0)
        counts["price_coefficients"] += 1
        if not universal[-1] and m <= 5:
            altered = [1] * (2 * m)
            altered[c[:-1].index(min(c[:-1]))] += sum(map(abs, c))
            assert alternate(z, altered, x) < 0
            counts["negative_price_witnesses"] += 1
        if m <= 3:
            worst = min(alternate(z, q, x) for q in product((1, 3), repeat=2 * m))
            assert worst == sum(min(t, 3 * t) for t in c[:-1])
            counts["box_minima"] += 1
        error = sum(abs(z[i]) for i in indices(x ^ center))
        if 2 * N * error <= M * (sum(map(abs, z)) + abs(sum(z))):
            assert ok[x]
            counts["guaranteed_ball"] += 1
    for k in range(1 + (m * M) // (2 * N)):
        layer = sum(v for x, v in enumerate(ok) if (x ^ center).bit_count() == k)
        assert layer * m * M >= comb(m, k) * (m * M - 2 * N * k)
    assert universal[center]
    neg, neg_seen = group_checks(z, delta, center, 0, universal, ok, dag_ok, deps, M, counts)
    pos, pos_seen = group_checks([-v for v in z], delta, full ^ center, full, universal, ok,
                                 dag_ok, {(b, a) for a, b in deps}, M, counts)
    compatible = all((center >> i & 1) >= (center >> j & 1) for i, j in deps)
    assert (neg and pos and compatible) == (neg_seen and pos_seen)
    counts["through_center_with_dag"] += neg_seen and pos_seen
    counts["through_center_without_dag"] += 1
    if M >= 2 * max(map(abs, delta)):
        assert path_count(ok, 0, full) >= 2 ** (m // 4)
        counts["four_site_regime"] += 1
    path_cases(costs, counts)


def main():
    rng = Random(SEED)
    counts = Counter()
    for m in range(2, 8):
        for trial in range(12):
            def block(k):
                return [(rng.randint(0, 80), rng.randint(1, 100 if trial % 3 else 10000))
                        for _ in range(k)]
            left = [block(rng.randint(1, 3)) for _ in range(m)]
            right = [block(len(b) if trial % 2 else rng.randint(1, 3)) for b in left]
            gaps = [block(rng.randint(0, 1)) for _ in range(m - 1)]
            middle = block(rng.randint(0, 1))
            inspect(left, right, gaps, middle, rng, counts)
    near_a = [(33331, 1), (1, 1), (1, 1)]
    near_b = [(0, 1), (49999, 4), (16667, 1)]
    near = [charge(near_a, near_b, mask) for mask in range(8)]
    assert near[0] == near[-1] == near[5] - 3
    assert 4 * 16666 - 66662 == 2
    inspect([[v] for v in near_a], [[v] for v in near_b], [[], []], [], rng, counts)
    tied = []
    for m in range(2, 11):
        a = [(m - 1, 1)] + [(0, 1)] * (m - 1)
        b = [(0, 1)] + [(1, 1)] * (m - 1)
        cost = [charge(a, b, x) for x in range(1 << m)]
        ok = [v <= cost[0] for v in cost]
        words = path_count(ok, 0, (1 << m) - 1)
        assert sum(ok) == 2 ** (m - 1) + 1 and words == factorial(m - 1)
        tied.append([m, sum(ok), words])
    print(json.dumps(dict(seed=SEED, counts=counts, near=near, tied=tied), sort_keys=True, indent=2))


if __name__ == "__main__":
    main()
