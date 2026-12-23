"""Nested physical slots. Exact token charges and 10-decimal score comparisons."""
from decimal import Decimal as D, localcontext
from itertools import product
import json


def token(v):
    return f"{v // 1000}.{v % 1000:03d}"


def instance(special):
    g = len(special)
    n = 1 + 6 * g
    unit = 1000 if g <= 2 else 999
    base = 500000 - 3 * g * unit
    win = [(0, 0)] * n
    gain = [[0] * n for _ in range(n)]
    risk = [[0] * n for _ in range(n)]
    touched = set()
    for t, apex in enumerate(special):
        a = 1 + 6 * t
        pair = [(a, a + 5), (a + 1, a + 2), (a + 3, a + 4)]
        for u, v in pair:
            win[u] = win[v] = (u, v)
        before = [0] if not t else [a - 6, a - 1]
        seen = {}
        for s in range(8):
            first = [p[s >> j & 1] for j, p in enumerate(pair)]
            last = [p[1 - (s >> j & 1)] for j, p in enumerate(pair)]
            l, r, z = [(s ^ apex ^ 7) >> j & 1 for j in range(3)]
            edges = [(first[0], first[1], l == r), (first[1], last[1], r),
                     (last[1], first[2], r == z), (first[2], last[2], z),
                     (last[2], last[0], z == l)]
            edges += [(old, first[0], l) for old in before]
            for i, j, yes in edges:
                value = int(yes) ^ int(g == 2 and t == 1)
                assert seen.setdefault((i, j), value) == value
        for (i, j), value in seen.items():
            assert (i, j) not in touched and i != j
            touched.add((i, j))
            gain[i][j] = value * unit
            risk[i][j] = value * 1000
    q = [min(100000, max(0, base - 100000 * i)) for i in range(n)]
    rows = [f"{n} 1 {n}"] + [f"{token(v)} 0 1 1" for v in q]
    for matrix in (gain, risk):
        rows.extend(" ".join(map(token, row)) for row in matrix)
    rows.append("0")
    rows.extend(f"{i+1} {j+1}" for i, j in win)
    return "\n".join(rows) + "\n"


def check(special, cache):
    data = iter(instance(special).split())
    n, init, budget = (int(next(data)) for _ in range(3))
    g = len(special)
    agents = [(D(next(data)), int(next(data)), int(next(data)), int(next(data))) for _ in range(n)]
    assert all(0 <= q <= 100 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= r <= 10000
               for q, o, p, r in agents)
    base = sum(q for q, _, _, _ in agents)
    u = base + 100 * (n - 1)
    gain, risk = [[[int(D(next(data)) * 1000) for _ in range(n)] for _ in range(n)]
                  for _ in range(2)]
    for matrix, bound in [(gain, 100000), (risk, 1000)]:
        assert all(0 <= value <= bound for row in matrix for value in row)
        assert all(not matrix[i][i] for i in range(n))
    assert int(next(data)) == 0
    win = [(int(next(data)), int(next(data))) for _ in range(n)]
    assert next(data, None) is None
    pairs = [(i, j) for i in range(n) for j in range(i + 1, n) if win[i] == win[j]]
    assert len(pairs) == 3 * g
    exact, rounded, quality, total_risk = [], [], [], []
    predicted = set()
    for mask in range(1 << (3 * g)):
        order = list(range(n))
        for r, (i, j) in enumerate(pairs):
            if mask >> r & 1:
                order[i], order[j] = order[j], order[i]
        assert sorted(order) == list(range(n))
        price, input_size, value, error = 0, init, 0, 0
        for place, v in enumerate(order):
            lower, upper = win[v]
            assert lower <= place + 1 <= upper
            _, length, pin, pout = agents[v]
            price += input_size * pin + length * pout
            input_size += length
            if place:
                value += gain[order[place - 1]][v]
                error += risk[order[place - 1]][v]
        assert price == budget
        key = g, value, error
        if key not in cache:
            with localcontext() as ctx:
                ctx.prec = 80
                score = 100 * (base + D(value) / 1000) / u * (-D(price) / budget - D(error) / 500000).exp()
                cache[key] = score, score.quantize(D("0.0000000001"))
        point, recorded = cache[key]
        exact.append(point)
        rounded.append(recorded)
        quality.append(value)
        total_risk.append(error)
        ranks = [((mask >> (3 * k) & 7) ^ a).bit_count() for k, a in enumerate(special)]
        classes = ["L" if r == 0 else "H" if r == 2 else "M" for r in ranks]
        if g == 1:
            peak = classes == ["M"]
        elif g == 2:
            peak = classes[0] == classes[1]
        elif g == 3:
            peak = (classes.count("H"), classes.count("L")) in ((1, 0), (2, 1))
        else:
            # The extra M in LHHM can flip to H. The original 1200 forecast
            # fails here. The actual additional four-group family is LHHH.
            peak = (classes.count("H"), classes.count("L")) in ((1, 0), (3, 1))
        if peak:
            predicted.add(mask)
    if all(a == 7 for a in special):
        for i in range(3 * g):
            for j in range(i):
                active = i // 3 == j // 3
                for obs in (quality, total_risk):
                    assert bool(obs[0] - obs[1 << i] - obs[1 << j] + obs[(1 << i) + (1 << j)]) == active
    for scores in (exact, rounded):
        peaks = {m for m, s in enumerate(scores)
                 if all(s > scores[m ^ (1 << j)] for j in range(3 * g))}
        assert peaks == predicted, (g, special, len(peaks), len(predicted))
    least = min(rounded[m] - rounded[m ^ (1 << i)] for m in peaks for i in range(3 * g))
    return frozenset(peaks), least


def run():
    results, cache = {}, {}
    for g in range(1, 5):
        shapes = set()
        least = D(100)
        for values in product(range(8), repeat=g) if g <= 3 else [(7, 7, 7, 7)]:
            peaks, gap = check(values, cache)
            shapes.add(peaks)
            assert len(peaks) == [0, 4, 26, 171, 876][g]
            least = min(least, gap)
        assert len(shapes) == [0, 2, 64, 512, 1][g]
        results[g] = dict(shapes=len(shapes), peaks=len(peaks), minimum_recorded_gap=str(least))
        if g == 4:
            results[g]["rejected_forecast"] = 1200
    return json.dumps(results, indent=2) + "\n"


if __name__ == "__main__":
    print(run(), end="")
