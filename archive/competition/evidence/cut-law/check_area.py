"""Direct arc, profile and score checks on fixed, synthetic cyclic words."""
from decimal import Decimal, localcontext
from fractions import Fraction
from hashlib import sha256
from itertools import product
import json
import random

from native import fee, read, validate_tables, words


def inspect(jobs, initial, arcs=True):
    n = len(jobs)
    total_p = sum(p for _, p, _ in jobs)
    total_o = sum(o for o, _, _ in jobs)
    base = total_p * initial + sum(o * q for o, _, q in jobs)
    k = 2 * base + total_p * total_o - sum(o * p for o, p, _ in jobs)
    cuts = words(n)
    costs = [fee(w, jobs, initial) for w in cuts]
    assert all(costs[i] + costs[n + i] == k for i in range(n))
    c = costs[:n]
    signed = [2 * x - k for x in c]
    assert min(signed) <= 0 <= max(signed)
    assert max(signed) <= -min(signed) * (1 + 10000 * max(0, n - 2))
    assert -min(signed) <= max(signed) * (1 + 10000 * max(0, n - 2))
    for field in [0, 1]:
        assert sum(jobs[i][field] * (signed[i] + signed[(i + 1) % n])
                   for i in range(n)) == 0
    assert max(c) - min(c) <= (n * n // 4) * 50000 * 10000
    for i in range(n):
        o, p, _ = jobs[i]
        assert c[(i + 1) % n] - c[i] == total_o * p - total_p * o
        if not arcs:
            continue
        mass_p = mass_o = above = 0
        w = cuts[i]
        for l in range(1, n + 1):
            j = w[l - 1]
            t = (j + 1) % n
            o, p, _ = jobs[j]
            mass_o += o
            mass_p += p
            above += p * (c[j] + c[t])
            assert c[t] - c[i] == total_o * mass_p - total_p * mass_o
            reverse = w[:l][::-1] + w[l:]
            assert sorted(reverse) == list(range(n))
            delta = fee(reverse, jobs, initial) - c[i]
            assert total_p * delta == above - mass_p * (c[i] + c[t])
    return costs, k


def small_domain():
    rows = []
    for n in range(1, 6):
        digest = sha256()
        equal_weight_fails = flat = total = 0
        for jobs in product(tuple(product(range(3), [1, 2], [1])), repeat=n):
            c, k = inspect(jobs, 1)
            total += 1
            equal_weight_fails += 2 * sum(c[:n]) != n * k
            flat += max(c) == min(c)
            digest.update((json.dumps([jobs, c, k], separators=(',', ':')) + '\n').encode())
        assert bool(equal_weight_fails) == (n >= 3)
        rows.append(dict(n=n, jobs=total, arcs=total * n * n, all_equal=flat,
                         unweighted_fails=equal_weight_fails, sha256=digest.hexdigest()))
    return rows


def endpoint_checks():
    n = 500
    p = [1] + [10000] * (n - 2) + [1]
    asym = [(x + (j == 0) - (j == n - 1), x, 1) for j, x in enumerate(p)]
    c, k = inspect(asym, 1, False)
    assert max(c) < 10**15
    s = [2 * x - k for x in c[:n]]
    assert max(s) == 2 * (1 + 10000 * (n - 2)) and min(s) == -2
    span = [(0, 10000, 1)] * (n // 2) + [(50000, 1, 1)] * (n // 2)
    z, _ = inspect(span, 1, False)
    assert max(z) < 10**15
    difference = max(z[:n]) - min(z[:n])
    assert difference == 50000 * 10000 * (n * n // 4)
    c3, k3 = inspect([(2, 1, 1), (2, 2, 1), (0, 1, 1)], 1)
    return dict(n=n, asymmetry=max(s) // -min(s), span=difference,
                n3_nonuniform=dict(c=c3, k=k3))


def readings(inputs):
    validate_tables(*inputs)
    jobs, b, _, _, initial, quality, gain, risk = inputs
    n = len(jobs)
    observed = [read(w, *inputs) for w in words(n)]
    assert any(row['valid'] for row in observed)
    costs, k = inspect(jobs, initial)
    assert costs == [row['cost'] for row in observed]
    for orientation in [0, 1]:
        es = [((i - 1) % n, i) if orientation == 0 else (i, (i - 1) % n)
              for i in range(n)]
        for key, table in [('gain', gain), ('risk', risk)]:
            cut_values = [table.get(e, 0) for e in es]
            closed = sum(cut_values)
            for i, value in enumerate(cut_values):
                assert observed[i + n * orientation][key] == closed - value
    q = sum(quality)
    u = q + 100000 * (n - 1)
    paired = 0
    for i in range(n):
        left, right = observed[i], observed[i + n]
        if left['valid'] and right['valid']:
            paired += 1
            with localcontext() as ctx:
                ctx.prec = 76
                alpha = Decimal((q + left['gain']) * (q + right['gain'])) / (u * u) if u else 1
                factor = (-Decimal(k) / b - Decimal(left['risk'] + right['risk']) / 500000).exp()
                assert abs(left['score'] * right['score'] - 10000 * alpha * factor) < Decimal('1e-68')
    return observed, paired


def sample_panel():
    rng = random.Random(229120)
    paired = valid = total = 0
    digest = sha256()
    for n in range(1, 12):
        for sample in range(8):
            jobs = [(rng.randint(0, 50000), rng.randint(1, 10000), rng.randint(1, 10000))
                    for _ in range(n)]
            initial = rng.randint(1, 200000)
            quality = [rng.randint(0, 100000) if sample else 0 for _ in range(n)]
            gain = {(i, j): rng.randint(0, 100000) for i in range(n)
                    for j in range(n) if i != j and sample}
            risk = {(i, j): rng.randint(0, 1000) for i in range(n)
                    for j in range(n) if i != j}
            if sample < 5:
                windows, edges, b = [(1, n)] * n, [], 10**15
            else:
                windows = [(rng.randint(1, i), rng.randint(i, n)) for i in range(1, n + 1)]
                edges = [(i, j) for i in range(n) for j in range(i + 1, n)
                         if rng.randrange(3) == 0]
                b = fee(range(n), jobs, initial)
            rows, num = readings((jobs, b, windows, edges, initial, quality, gain, risk))
            paired += num
            valid += sum(row['valid'] for row in rows)
            total += len(rows)
            digest.update((json.dumps(rows, default=str, separators=(',', ':')) + '\n').encode())
    return dict(seed=229120, instances=88, readings=total, valid=valid,
                paired_legal=paired, sha256=digest.hexdigest())


def unsupported():
    jobs = [(0, 1, 1), (6, 1, 1), (9, 1, 1)]
    gain, risk = {}, {}
    for i, (s, r) in enumerate(zip([6499, 5501, 4499], [1, 299, 601])):
        for edge in [((i - 1) % 3, i), (i, (i - 1) % 3)]:
            gain[edge], risk[edge] = s, r
    rows, _ = readings((jobs, 42, [(1, 3)] * 3, [], 1, [1000] * 3, gain, risk))
    assert all(row['valid'] for row in rows)
    a, m, z = rows[0], rows[4], rows[5]
    assert m['cost'] * 2 == a['cost'] + z['cost']
    assert m['gain'] * 2 < a['gain'] + z['gain']
    assert m['risk'] * 2 > a['risk'] + z['risk']
    assert all(m['score'] > row['score'] for i, row in enumerate(rows) if i != 4)
    low = Fraction(13998, 13000)
    high = Fraction(15000, 13998)
    assert 2 * (low - 1) / (low + 1) > Fraction(3, 42) - Fraction(298, 500000)
    assert (high - 1 / high) / 2 < Fraction(3, 42) - Fraction(302, 500000)
    return dict(words=words(3), rows=rows, win_over_cheapest=m['score'] - a['score'],
                win_over_best_linear_choice=m['score'] - max(a['score'], z['score']))


def identical_profiles():
    examples = [[(0, 1, 1), (1, 2, 1), (2, 1, 1), (3, 2, 1)],
                [(1, 2, 1), (0, 1, 1), (3, 2, 1), (2, 1, 1)]]
    rows, changed = [], []
    for jobs in examples:
        inputs = (jobs, 31, [(1, 4)] * 4, [], 1, [1000] * 4, {}, {})
        before, _ = readings(inputs)
        after = read((1, 0, 2, 3), *inputs)
        assert all(row['valid'] for row in before) and after['valid']
        rows.append(before)
        changed.append(after)
    assert rows[0] == rows[1]
    assert [row['cost'] - rows[0][0]['cost'] for row in changed] == [1, -1]
    return dict(common=rows[0], after=changed)


if __name__ == '__main__':
    assert __debug__, 'Run without -O'
    print(json.dumps(dict(small=small_domain(), endpoints=endpoint_checks(), panel=sample_panel(),
                          unsupported=unsupported(), collision=identical_profiles()),
                     default=str, indent=2))
