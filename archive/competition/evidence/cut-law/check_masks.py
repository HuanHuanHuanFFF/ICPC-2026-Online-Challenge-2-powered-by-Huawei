"""Finite checks and transfer counts for a fixed ring. No input parser or solver."""
import hashlib
import itertools
import json

from native import direct_mask, fee, seats, words


def pair(n, a, d):
    return a | (d << n)


def split(n, bits):
    return bits & ((1 << n) - 1), bits >> n


def neighbors(n, a):
    return ((a << 1) | (a >> (n - 1)) | (a >> 1) | (a << (n - 1))) & ((1 << n) - 1)


def isolated(n, a):
    return not (a & neighbors(n, a))


def has_adjacent(n, a):
    return not isolated(n, a)


def first(a):
    return (a & -a).bit_length() - 1


def raw_limits(n):
    def test(predicate):
        return sum(1 << i for i, pos in enumerate(seats(n)) if predicate(pos))
    windows = []
    for j in range(n):
        windows.append({(l - 1, n - r): test(lambda pos: l <= pos[j] <= r)
                        for l in range(1, n + 1) for r in range(l, n + 1)})
    edges = {(u, v): test(lambda pos: pos[u] < pos[v])
             for u in range(n) for v in range(n) if u != v}
    return windows, edges


def apply_tasks(base, windows, allow=lambda a, b: True):
    # Exactly one allowed interval per task, including the unconstrained case.
    states = set(base)
    for table in windows:
        tables = [g for (a, b), g in table.items() if allow(a, b)]
        states = {x & g for x in states for g in tables}
    return states


def apply_edges(base, edges):
    # Any nonempty survivor witnesses that the added constraints are acyclic.
    states = set(base)
    for mask in edges.values():
        states |= {x & mask for x in states}
    return states


def plus_one(base, edges):
    return base | {x & mask for mask in edges.values() for x in base}


def irreducibles(n, masks):
    top = (1 << (2 * n)) - 1
    out = set()
    for m in set(masks) - {top}:
        common = top
        for g in masks:
            if m != g and (m & g) == m:
                common &= g
        if common != m:
            out.add(m)
    return out


def paired_generators(n):
    top = (1 << (2 * n)) - 1
    out = set()
    for j in range(n):
        left = right = 0
        for t in range(1, (n - 1) // 2 + 1):
            left |= 1 << ((j - t + 1) % n)
            right |= 1 << ((j + t) % n)
            out.add(top ^ pair(n, left, right))
            out.add(top ^ pair(n, right, left))
    return out


def separable(n, a, d):
    if a & d:
        return False
    colors = [(a >> k) & 1 for k in range(n) if ((a | d) >> k) & 1]
    return sum(x != y for x, y in zip(colors, colors[1:] + colors[:1])) == 2


def minimum_edge_count(n, m, in_windows):
    if in_windows:
        return 0
    a, d = split(n, m)
    if a and d:
        return 1 if separable(n, a, d) else None
    gaps = ((1 << n) - 1) ^ (a | d)
    if gaps.bit_count() < 2:
        return None
    return 2 if isolated(n, gaps) else 1


def budget_admits(n, a, d):
    all_cuts = (1 << n) - 1
    both, neither = a & d, all_cuts ^ (a | d)
    if both and neither:
        return False
    f, r = a & ~d, d & ~a
    if bool(f) != bool(r):
        return has_adjacent(n, both | neither)
    return bool(a | d) or n >= 4


def fee_fixture(n, plus_only, minus_only, positive_slack):
    # Native integer existence certificate for the requested budget symbols.
    p = [1] * n
    f, r = plus_only.bit_count(), minus_only.bit_count()
    delta = 0
    if not (f or r):
        assert positive_slack
        return [(0, 1, 1)] * n, n
    if f and r:
        level = [-r if plus_only >> i & 1 else f if minus_only >> i & 1 else 0
                 for i in range(n)]
        base = n
        if not positive_slack:
            delta = -2
    else:
        neutral = ((1 << n) - 1) ^ (plus_only | minus_only)
        j = next(k for k in range(n)
                 if (neutral >> k) & (neutral >> ((k + 1) % n)) & 1)
        p[j] = n
        level = [((minus_only >> i) & 1) - ((plus_only >> i) & 1)
                 for i in range(n)]
        base = 1
        delta = sum(p) if positive_slack else -sum(p)
    jobs = [(base * p[i] + level[i] - level[(i + 1) % n], p[i], 1)
            for i in range(n)]
    total = sum(o for o, _, _ in jobs)
    k = 2 * (sum(p) + total) + total * sum(p) - sum(o * price for o, price, _ in jobs)
    assert all(0 <= o <= 2 * n and 1 <= price <= n for o, price, _ in jobs)
    return jobs, (k + delta) // 2


def raw_budget_sweep(n):
    # Exhaustive native small costs. No use of levels or fee sign rules here.
    found = set()
    tested = 0
    for heavy in range(-1, n):
        p = [n if i == heavy else 1 for i in range(n)]
        for output in itertools.product(range(n + 1), repeat=n):
            jobs = [(o, x, 1) for o, x in zip(output, p)]
            tested += 1
            masks = {}
            for b, word in enumerate(words(n)):
                c = fee(word, jobs)
                masks[c] = masks.get(c, 0) | (1 << b)
            current = 0
            for value in sorted(masks):
                current |= masks[value]
                found.add(current)
    return tested, found


def budget_classes(n):
    expected = {m for m in range(1, 1 << (2 * n)) if budget_admits(n, *split(n, m))}
    full = [(1, n)] * n
    for m in expected:
        a, d = split(n, m)
        jobs, b = fee_fixture(n, a & ~d, d & ~a, (a | d) == (1 << n) - 1)
        assert direct_mask(jobs, b, full) == m
    tested = None
    if n <= 5:
        tested, direct = raw_budget_sweep(n)
        assert direct == expected, (n, direct - expected, expected - direct)
    if n >= 4:
        jobs = [(int(i in (1, 3)), 1, 1) for i in range(n)]
        other = tuple(i for i in range(n) if i not in (1, 3)) + (1, 3)
        assert sorted(other) == list(range(n)) and other not in words(n)
        b = fee(other, jobs)
        assert direct_mask(jobs, b, full) == 0
    return tested, expected


def narrow_obstacle(n, a, d):
    v = ((1 << n) - 1) ^ d
    return not (a & v) and isolated(n, v) and isolated(n, a | neighbors(n, v))


def joint_admits(n, a, d, dag):
    assert a | d
    all_cuts = (1 << n) - 1
    if dag and not (a and d):
        return (a | d) != all_cuts
    both = a & d
    for i in range(n):
        if not ((a | d) >> i) & 1:
            if (both >> ((i - 1) % n)) & (both >> ((i + 1) % n)) & 1:
                return False
    return not (narrow_obstacle(n, a, d) or narrow_obstacle(n, d, a))


def split_recipe(n, a, d, dag_needed):
    all_cuts = (1 << n) - 1
    u, v = all_cuts ^ a, all_cuts ^ d
    windows = [(1, n)] * n
    edges = []
    if dag_needed:
        assert bool(a) != bool(d)
        c = first(u if a else v)
        edge = ((c - 1) % n, c)
        edges.append(edge if a else edge[::-1])
        for i in range(n):
            if ((u if a else v) >> i) & 1 and i != c:
                windows[i if a else (i - 1) % n] = (2, n)
        plus_only = (1 << c) if a else 0
        minus_only = 0 if a else (1 << c)
    else:
        for i in range(n):
            j = (i + 1) % n
            l = 2 if (u >> i) & (v >> j) & 1 else 1
            r = n - 1 if (u >> j) & (v >> i) & 1 else n
            windows[i] = (l, r)
        x = u & ~neighbors(n, v)
        y = v & ~neighbors(n, u)
        assert not (x & y)
        plus_only, minus_only = y, x
        if x and not y and v & ~x:
            plus_only = 1 << first(v & ~x)
        if y and not x and u & ~y:
            minus_only = 1 << first(u & ~y)
    return windows, edges, plus_only, minus_only


def remake(n, a, d, dag_needed):
    windows, edges, plus_only, minus_only = split_recipe(n, a, d, dag_needed)
    jobs, b = fee_fixture(n, plus_only, minus_only, True)
    assert direct_mask(jobs, b, windows, edges) == pair(n, a, d)
    assert 2 * b >= fee(words(n)[0], jobs) + fee(words(n)[n], jobs)
    return [jobs, b, windows, edges]


def verify_size(n):
    windows, edges = raw_limits(n)
    top = (1 << (2 * n)) - 1
    w = apply_tasks({top}, windows)
    dag = apply_edges({top}, edges)
    if n <= 2:
        assert len(w - {0}) == (1 if n == 1 else 3)
        assert apply_edges(w, edges) - {0} == w - {0}
        return dict(n=n, windows=len(w - {0}), distinct_words=len(set(words(n))))
    h = (n - 1) // 2
    short = apply_tasks({top}, windows, lambda a, b: (min(a, b) == 0 and max(a, b) <= h)
                        or a == b == 1)
    assert short == w
    singles = apply_tasks({top}, windows, lambda a, b: max(a, b) <= 1)
    assert (w == singles) == (n <= 4)
    slack = max(h, 2)
    wider = apply_tasks({top}, windows, lambda a, b: a + b < slack)
    assert w - wider - {0}
    masks = {x for t in windows for x in t.values()}
    atoms = irreducibles(n, masks)
    assert atoms == paired_generators(n) and len(atoms) == 2 * n * h
    added = {g for (u, v), g in edges.items() if not (n <= 3 * ((v - u) % n) <= 2 * n)}
    assert irreducibles(n, masks | set(edges.values())) == atoms | added
    assert set(edges.values()) - w == added
    for m in dag - {0, top}:
        a, d = split(n, m)
        if a and d:
            assert separable(n, a, d)
            for x in [a, d]:
                assert sum(1 for j in range(n)
                           if ((x >> j) ^ (x >> ((j + 1) % n))) & 1) == 2
    one = plus_one(w, edges)
    two = plus_one(one, edges)
    wd = apply_edges(w, edges)
    assert wd == two
    for m in range(1, top + 1):
        needed = 0 if m in w else 1 if m in one else 2 if m in wd else None
        assert minimum_edge_count(n, m, m in w) == needed, (n, m, needed)
    tested, budgets = budget_classes(n)
    no_dag = apply_tasks(budgets, windows) - {0}
    complete = apply_edges(no_dag, edges) - {0}
    assert complete == plus_one(no_dag, edges) - {0}
    digest = hashlib.sha256()
    for m in range(1, top + 1):
        a, d = split(n, m)
        assert joint_admits(n, a, d, False) == (m in no_dag), (n, m, 'windows')
        assert joint_admits(n, a, d, True) == (m in complete), (n, m, 'combined')
        if m in complete:
            record = [m, remake(n, a, d, m not in no_dag)]
            digest.update((json.dumps(record, separators=(',', ':')) + '\n').encode())
    return dict(n=n, windows=len(w - {0}), singleton_windows=len(singles - {0}),
                width_floor=n - slack, larger_width_misses=len(w - wider - {0}),
                pure_dag=len(dag - {0}), added_dag_atoms=len(added), window_atoms=len(atoms),
                exactly_one_edge=len(one - w - {0}), exactly_two_edges=len(wd - one - {0}),
                budget=len(budgets), raw_cost_jobs=tested, with_windows=len(no_dag),
                with_all=len(complete), masks=top, reconstructed_sha256=digest.hexdigest())


def traces(matrix, limit):
    # Trace(T^k), sparse transition lists with multiplicity.
    dim = len(matrix)
    rows = [[int(i == j) for j in range(dim)] for i in range(dim)]
    values = [dim]
    for _ in range(limit):
        rows = [[sum(r[k] for k in ids) for ids in matrix] for r in rows]
        values.append(sum(rows[i][i] for i in range(dim)))
    return values


def exceptions(alphabet, limit):
    # b = both, d = minus only, z = neither. Test one four-letter block.
    states = list(itertools.product(alphabet, repeat=3))
    rows = [[] for _ in states]
    for i, (a, b, c) in enumerate(states):
        for d in alphabet:
            if b == c == 'z' or b + c + d == 'bzb':
                continue
            if (b == 'b' or 'z' in (a, c)) and (c == 'b' or 'z' in (b, d)):
                continue
            rows[i].append(states.index((b, c, d)))
    return traces(rows, limit)


def counts(limit):
    broad = traces([[0, 0, 0, 1], [0, 0, 1, 2], [0, 0, 0]], limit)
    exc = exceptions('bdz', limit)
    empty = exceptions('dz', limit)
    # Smaller six- and four-state tables, independent of the four-letter tests.
    assert traces([[4, 2], [5, 2], [0, 3], [5, 0, 3], [1], [0, 1]], limit)[1:] == exc[1:]
    assert traces([[3, 1], [2], [3, 2], [0]], limit)[1:] == empty[1:]
    out = {}
    for n in [3, 4, 5, 6, 7, 8, 10, 25, 50, 100, 200, 500]:
        nonempty = broad[n] - 2 * (exc[n] - empty[n]) - 3
        out[n] = dict(no_bzb=broad[n], exception_one_side=exc[n], empty_side=empty[n],
                      with_windows=broad[n] - 2 * exc[n] - 1, with_all=nonempty,
                      possible=4**n - 1, fraction=nonempty / (4**n - 1))
    return out


if __name__ == '__main__':
    assert __debug__, 'Run without -O'
    finite = [verify_size(n) for n in range(1, 8)]
    tables = counts(500)
    for row in finite[2:]:
        for key in ['with_all', 'with_windows']:
            assert row[key] == tables[row['n']][key], row
    print(json.dumps(dict(finite=finite, counts=tables), indent=2))
