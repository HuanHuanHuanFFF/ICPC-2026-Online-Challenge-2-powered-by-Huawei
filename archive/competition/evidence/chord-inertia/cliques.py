"""Tests with assigned complete pair weights and no supplied endpoint order."""
import json
from collections import Counter
from itertools import combinations, permutations, product
from math import prod
from random import Random

from exact import det_inverse, inertia, zero


def products(j, a, b, c, d):
    return j[a][b] * j[c][d], j[a][c] * j[b][d], j[a][d] * j[b][c]


def possible_orders(j):
    """Direct test: try every circle and construct two coordinates from anchors."""
    n = len(j)
    for tail in permutations(range(1, n)):
        if tail[0] > tail[-1]:
            continue
        order = (0,) + tail
        a, b = order[:2]
        # Coordinates d_a=(1,0), d_b=(0,J_ab), others scaled only in x by J_ab.
        x = [j[a][b], 0] + [-j[b][k] for k in order[2:]]
        y = [0, j[a][b]] + [j[a][k] for k in order[2:]]
        if all(x[r] * y[s] - x[s] * y[r] == j[a][b] * j[order[r]][order[s]]
               for r, s in combinations(range(2, n), 2)):
            yield order


def is_cycle(inv):
    if inv is None:
        return False
    around = [[h for h, x in enumerate(row) if x and i != h] for i, row in enumerate(inv)]
    if any(len(r) != 2 for r in around):
        return False
    seen, node, prev = set(), 0, -1
    while node not in seen:
        seen.add(node)
        prev, node = node, next(k for k in around[node] if k != prev)
    return len(seen) == len(inv)


def inverse_formula(j, inv, order):
    n = len(order)
    for h, i in enumerate(order):
        l, r = order[h - 1], order[(h + 1) % n]
        assert 2 * j[i][l] * inv[i][l] == 1
        assert 2 * j[i][l] * j[i][r] * inv[i][i] == -j[l][r]
        assert all(not inv[i][k] for k in range(n) if k not in (l, r, i))


def check_unknown(j, counts):
    n = len(j)
    orders = list(possible_orders(j))
    four = True
    for quad in combinations(range(n), 4):
        x, y, z = products(j, *quad)
        if x + y != z and x + z != y and y + z != x:
            four = False
            break
    _, inv = det_inverse(j)
    assert is_cycle(inv) == four == bool(orders), (j, orders, inv)
    assert len(orders) <= 1
    if orders:
        inverse_formula(j, inv, orders[0])
    counts[f"tested_{n}"] += 1
    counts[f"passing_{n}"] += bool(orders)


def check_sparse(j, counts):
    n = len(j)
    direct = False
    for tail in permutations(range(1, n)):
        if tail[0] > tail[-1]:
            continue
        order = (0,) + tail
        for group in combinations(order, 4):
            x, y, z = products(j, *group)
            if x + z != y:
                break
        else:
            direct = True
            break
    directions = set()
    reps = []
    for i, row in enumerate(j):
        first = next((x for x in row if x), 0)
        if first:
            key = tuple(x * first for x in row)  # the alphabet here is {-1,0,1}
            if key not in directions:
                reps.append(i)
                directions.add(key)
    reduced = [[j[r][c] for c in reps] for r in reps]
    if len(reps) < 3:
        accepted = len(reps) in (0, 2)
    else:
        _, inv = det_inverse(reduced)
        accepted = is_cycle(inv)
        if accepted:
            neighbor = next(i for i in range(1, len(reps)) if inv[0][i])
            accepted = 2 * inv[0][neighbor] * reduced[0][neighbor] == 1
    assert direct == accepted, (j, reps, direct)
    counts["sparse_inputs"] += 1
    counts["sparse_accepted"] += direct
    counts["sparse_accepted_reduced"] += direct and len(reps) < n


def check_known(counts):
    for m in range(2, 8):
        for t in product([-1, 0, 1], repeat=m):
            u = [i + 1 if i % 2 == 0 else -i - 1 for i in range(m)]
            j = [[u[i] * u[h] * (t[max(i, h)] - t[min(i, h)]) for h in range(m)]
                 for i in range(m)]
            step = [t[(i + 1) % m] - t[i] for i in range(m)]
            expected = (sum(d < 0 for d in step), sum(d > 0 for d in step), step.count(0))
            assert inertia(j) == expected
            val = (-1) ** (m - 1) * 2 ** (m - 2) * j[0][-1] * prod(
                j[i][i + 1] for i in range(m - 1))
            det, inv = det_inverse(j)
            assert det == val
            counts["ordered_slope_arrays"] += 1
            if m >= 3 and inv:
                inverse_formula(j, inv, tuple(range(m)))
                counts["nonsingular_ordered_3plus"] += 1
                counts["nonsingular_with_zero_entries"] += len(set(t)) < m


def main():
    counts = Counter()
    check_known(counts)
    for n, alphabet in [(3, [-2, -1, 1, 2]), (4, [-2, -1, 1, 2]),
                        (5, [-1, 1]), (5, [1, 2])]:
        edges = list(combinations(range(n), 2))
        for vals in product(alphabet, repeat=len(edges)):
            j = zero(n)
            for (i, k), w in zip(edges, vals):
                j[i][k] = j[k][i] = w
            check_unknown(j, counts)
    for n, alphabet in [(4, [-1, 0, 1]), (5, [0, 1])]:
        edges = list(combinations(range(n), 2))
        for vals in product(alphabet, repeat=len(edges)):
            j = zero(n)
            for (i, k), w in zip(edges, vals):
                j[i][k] = j[k][i] = w
            check_sparse(j, counts)
    rng = Random(2291)
    for n in (5, 6, 7):
        for _ in range(32):
            t = rng.sample(range(-30, 31), n)
            u = [rng.choice([-2, -1, 1, 2]) for _ in t]
            order = rng.sample(range(n), n)
            j = zero(n)
            for i, k in combinations(order, 2):
                j[i][k] = j[k][i] = u[i] * u[k] * (t[k] - t[i])
            check_unknown(j, counts)
            j[0][1] *= -1
            j[1][0] *= -1
            check_unknown(j, counts)
    c4 = [[0, 1, 0, 2], [1, 0, 1, 0], [0, 1, 0, 1], [2, 0, 1, 0]]
    _, inv = det_inverse(c4)
    assert is_cycle(inv) and products(c4, 0, 1, 2, 3) == (1, 0, 2)
    assert 2 * inv[0][1] * c4[0][1] != 1
    small_nonzero = [[int(i != k) for i in range(4)] for k in range(4)]
    assert not list(possible_orders(small_nonzero))
    bound = 2 * 50000 * 9999 - 1
    integer_example = [[0, bound, 1], [bound, 0, 1], [1, 1, 0]]
    assert list(possible_orders(integer_example))
    print(json.dumps(dict(counts=counts, zero_entry_counterexample=c4,
                          no_realization=small_nonzero, single_task_obstruction=integer_example),
                     indent=2, sort_keys=True))


if __name__ == "__main__":
    main()
