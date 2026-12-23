"""Exact rational tests of the conditional orthogonal decomposition."""

from collections import Counter, defaultdict
from fractions import Fraction as F
from itertools import product
from random import Random

from check_words import words, switches, area
from laws import unexplained


def complement(cols, targets):
    """Schur complement of the column Gram matrix, skipping dependent columns."""
    all_cols = cols + targets
    gram = [[F(sum(x * y for x, y in zip(col, other))) for col in all_cols]
            for other in all_cols]
    rank = 0
    length = len(gram)
    for i in range(len(cols)):
        if gram[i][i] == 0:
            continue
        rank += 1
        for j in range(i + 1, length):
            if gram[i][j] == 0:
                continue
            c = gram[i][j] / gram[i][i]
            for k in range(j, length):
                gram[j][k] -= c * gram[i][k]
    return rank, [gram[j][k] / len(cols[0]) for j in range(len(cols), length)
                  for k in range(j, length)]


def tasks(word, a):
    order, x, y = [], 0, a
    for s in word:
        if s == 'A':
            order.append(x)
            x += 1
        else:
            order.append(y)
            y += 1
    return order


def scored(order, params, mats):
    cost, length = 0, 7
    for u in order:
        output, p, q = params[u]
        cost += p * length + output * q
        length += output
    return [cost] + [sum(h[x][y] for x, y in zip(order, order[1:])) for h in mats]


def algebra(x, a, b, params, mats):
    cost = sum((7 * p + o * q) for o, p, q in params)
    cost += sum(params[i][0] * params[j][1]
                for i in range(a + b) for j in range(i + 1, a + b))
    values = [sum(h[i][i + 1] for i in range(a + b - 1) if i != a - 1) for h in mats]
    for i, j in product(range(a), range(b)):
        ab = x.get((i, j - 1), 1) * x.get((i + 1, j), 1) - x[i, j]
        ba = x[i, j] - 1 + (1 - x.get((i - 1, j), 0)) * (1 - x.get((i, j + 1), 0))
        cost += x[i, j] * (params[a + j][0] * params[i][1] - params[i][0] * params[a + j][1])
        for z, h in enumerate(mats):
            values[z] += ab * (h[i][a + j] - (h[i][i + 1] if i < a - 1 else 0))
            values[z] += ba * (h[a + j][i] - (h[a + j][a + j + 1] if j < b - 1 else 0))
    return [cost] + values


def projection(paths, a, b, mats, require_product=True):
    state = defaultdict(Counter)
    for w in paths:
        i = 0
        for t in range(1, a + b):
            i += w[t - 1] == 'A'
            state[i, t - i][w[t - 1], w[t]] += 1
    result = [F(0)] * ((len(mats) + 1) * (len(mats) + 2) // 2)
    for (i, j), c in state.items():
        mass = c.total()
        x, y = c['A', 'A'] + c['A', 'B'], c['A', 'A'] + c['B', 'A']
        if require_product:
            assert x * y == mass * c['A', 'A']
        if x in (0, mass) or y in (0, mass):
            continue
        weight = F(x * y * (mass - x) * (mass - y), len(paths) * mass ** 3)
        d = [0] + [h[i-1][i] + h[a+j-1][a+j] - h[i-1][a+j] - h[a+j-1][i] for h in mats]
        entries = [d[z] * d[t] for z in range(len(d)) for t in range(z, len(d))]
        result = [v + weight * w for v, w in zip(result, entries)]
    return result


def columns(paths, a, b):
    x = defaultdict(list)
    for w in paths:
        order = tasks(w, a)
        pos = {u: t for t, u in enumerate(order)}
        for i, j in product(range(a), range(b)):
            x[i, j].append(int(pos[a + j] < pos[i]))
    fixed = [1] * len(paths)
    free = {k: v for k, v in x.items() if min(v) < max(v)}
    return x, free, [fixed] + list(free.values())


def case(rng, trial):
    n = rng.randrange(3, 10)
    a = rng.randrange(1, n)
    b = n - a
    all_words = list(words(a, b))
    anchor = rng.choice(all_words)
    anchor_order = tasks(anchor, a)
    windows = [(1, n)] * n
    arcs = [(i, i + 1) for i in range(n - 1) if i != a - 1]
    if trial % 5:
        prefix = rng.randrange(1 + n // 2) if trial % 3 == 0 else 0
        for t, u in enumerate(anchor_order, 1):
            if t <= prefix:
                windows[u] = (t, t)
            elif rng.random() < 0.45:
                windows[u] = (rng.randint(1, t), rng.randint(t, n))
            for v in anchor_order[t:]:
                if (u < a) != (v < a) and rng.random() < 0.075:
                    arcs.append((u, v))
    params = [(rng.randrange(50), rng.randint(1, 30), rng.randint(1, 30)) for _ in range(n)]
    mats = [[[0 if i == j else rng.randint(0, bound) for j in range(n)] for i in range(n)]
            for bound in (100000, 1000)]
    mats.append([[int((i < a) != (j < a)) for j in range(n)] for i in range(n)])
    paths, rows = [], []
    for w in all_words:
        order = tasks(w, a)
        assert sorted(order) == list(range(n))
        pos = {task: t for t, task in enumerate(order, 1)}
        if any(pos[u] >= pos[v] for u, v in arcs):
            continue
        if any(not (windows[u][0] <= pos[u] <= windows[u][1]) for u in order):
            continue
        paths.append(w)
        rows.append(scored(order, params, mats))
    assert anchor in paths
    x, free, cols = columns(paths, a, b)
    for idx, actual in enumerate(rows):
        assert actual == algebra({k: v[idx] for k, v in x.items()}, a, b, params, mats)
    targets = list(zip(*rows))
    rank, residual = complement(cols, targets)
    assert rank == len(free) + 1 and residual == projection(paths, a, b, mats)
    if len(all_words) == len(paths):
        assert residual[-1] == unexplained(a, b)
    extra = []
    for i, j in free:
        if (i + 1, j + 1) not in free:
            continue
        cubes = defaultdict(dict)
        for idx in range(len(paths)):
            outside = tuple(v[idx] for k, v in free.items() if k not in ((i, j), (i+1, j+1)))
            cubes[outside][x[i, j][idx], x[i+1, j+1][idx]] = rows[idx]
        full = [box for box in cubes.values() if len(box) == 4]
        assert full
        mixed = [0] + [h[i][a+j+1] + h[a+j][i+1] - h[i][i+1] - h[a+j][a+j+1] for h in mats]
        for box in full:
            assert mixed == [s - v - w + t for s, v, w, t in
                             zip(box[0, 0], box[1, 0], box[0, 1], box[1, 1])]
        extra.append([u * v for u, v in zip(free[i, j], free[i + 1, j + 1])])
    full_rank, residue = complement(cols + extra, targets)
    assert full_rank == rank + len(extra) and not any(residue)
    return Counter(families=1, words=len(paths), free=len(free), mixed=len(extra),
                   constrained=int(len(paths) != len(all_words)), nontrivial=int(len(paths) > 1))


def hard_cut():
    paths = [w for w in words(2, 2) if area(w) <= 2]
    _, free, cols = columns(paths, 2, 2)
    assert (0, 0) in free and (1, 1) in free
    assert all(not (u and v) for u, v in zip(free[0, 0], free[1, 1]))
    _, residual = complement(cols, [[switches(w) for w in paths]])
    h = [[int((i < 2) != (j < 2)) for j in range(4)] for i in range(4)]
    false_answer = projection(paths, 2, 2, [h], False)[-1]
    assert residual == [0] and false_answer == F(4, 27)
    return dict(words=paths, truth=str(residual[0]), invalid_markov_formula=str(false_answer))


if __name__ == '__main__':
    seed = 20261220
    rng = Random(seed)
    print('geometry', seed, dict(sum((case(rng, i) for i in range(180)), Counter())))
    print('hard_cut', hard_cut())
