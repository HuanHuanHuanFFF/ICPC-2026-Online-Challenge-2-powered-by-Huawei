"""Exact weak-order certificates on prescribed positive cut masks."""
import hashlib
import json
from decimal import Decimal
from itertools import accumulate

from native import read, validate_tables, words
from check_masks import joint_admits, pair, split, split_recipe


def directed(n, left, right):
    table = {((i - 1) % n, i): left[i] for i in range(n)}
    table.update({(i, (i - 1) % n): right[i] for i in range(n)})
    assert len(table) == 2 * n
    return table


def equal_exponent(n, f, r, compact):
    positive, negative = f.bit_count(), r.bit_count()
    if bool(f) == bool(r):
        level = [-negative if f >> i & 1 else positive if r >> i & 1 else 0
                 for i in range(n)]
        if compact:
            scale = 4 if n <= 125 else 1
            base = n
            q = 1 if scale == 4 else 400000 // n - n // 2
        else:
            scale, base, q = 1, 500, 900 - (n - 1) // 2
        b = n * (500000 // scale)
        start = b // n - base * q - base * (n - 1) // 2
        jobs = [(base + level[i] - level[(i + 1) % n], 1, q) for i in range(n)]
        risk = directed(n, [500 + scale * x for x in level],
                        [500 - scale * x for x in level])
    else:
        b, k, total = 500000, positive + negative, 2 * n - 1
        level = [((r >> i) & 1) - ((f >> i) & 1) for i in range(n)]
        heavy = next(i for i in range(n) if not level[i] and not level[(i + 1) % n])
        p = [n if i == heavy else 1 for i in range(n)]
        output = [p[i] + level[i] - level[(i + 1) % n] for i in range(n)]
        target = b - k - (n - 1) * (3 * n - 2) // 2
        residue = target % total
        jump = (residue + (residue % 2) * total) // 2
        start = (target - 2 * jump) // total - 1
        special = output.index(2)
        jobs = [(output[i], p[i], 1 + jump * (i == special)) for i in range(n)]
        rp = [total if not x else 0 if x < 0 else 2 for x in level]
        rm = [total if not x else 0 if x > 0 else 2 for x in level]
        risk = directed(n, rp, rm)
    if compact:
        assert all(o <= 2 * n and p <= n for o, p, _ in jobs)
    return jobs, b, start, risk


def rewards(n, rank):
    # Gap increments. Erase repeated partial sums in the finite residue list.
    m = n - 1
    spacing = (50000 - n) // (2 * n - 1)
    assert spacing >= 49 and spacing * n >= 24000
    gaps = [spacing] * max(rank)
    delta = [0] * (len(gaps) + 1)
    for i, j in enumerate(rank):
        delta[j] += 1 if i < n else -1
    kept = []
    path = [0]
    at = {0: 0}
    c = 0
    for j in range(len(gaps)):
        c -= delta[j]
        for _ in range((-spacing) % m):
            nxt = (path[-1] + c) % m
            if nxt not in at:
                at[nxt] = len(path)
                path.append(nxt)
                kept.append(j)
            else:
                while len(kept) > at[nxt]:
                    del at[path.pop()]
                    kept.pop()
    assert len(kept) < m
    for j in kept:
        gaps[j] += 1
    labels = [0] + list(accumulate(gaps))
    assert labels[-1] <= 49998
    residue = (-sum(labels[x] for x in rank[:n])) % m
    values = [50000 * m + residue + labels[x] for x in rank]

    def omit(group):
        total = sum(group)
        assert total % m == 0
        return [total // m - y for y in group]

    gain = directed(n, omit(values[:n]), omit(values[n:]))
    assert 0 < min(gain.values()) <= max(gain.values()) < 100000
    return gain, values


def all_weak_orders(size):
    if size == 0:
        yield ()
        return
    for prev in all_weak_orders(size - 1):
        groups = 1 + max(prev, default=-1)
        for i in range(groups):
            yield prev + (i,)
        for i in range(groups + 1):
            yield tuple(x + (x >= i) for x in prev) + (i,)


def rank_labels(n, mask, desired):
    source = iter(desired)
    return [next(source) if mask >> i & 1 else 0 for i in range(2 * n)]


def verify(n, mask, desired, digest, compact=True):
    a, d = split(n, mask)
    assert joint_admits(n, a, d, True)
    windows, edges, f, r = split_recipe(n, a, d, not joint_admits(n, a, d, False))
    jobs, b, initial, risk = equal_exponent(n, f, r, compact)
    rank = rank_labels(n, mask, desired)
    gain, values = rewards(n, rank)
    rows = []
    seen = {}
    exponents = set()
    purchasable = pair(n, (1 << n) - 1 - r, (1 << n) - 1 - f)
    quality = [0] * n
    validate_tables(jobs, b, windows, edges, initial, quality, gain, risk)
    for i, word in enumerate(words(n)):
        row = read(word, jobs, b, windows, edges, initial, quality, gain, risk)
        assert row['valid'] == bool(mask >> i & 1)
        assert (row['cost'] <= b) == bool(purchasable >> i & 1)
        assert row['gain'] == values[i]
        if row['cost'] <= b:
            exponents.add(500000 * row['cost'] + b * row['risk'])
        score = row['score']
        display = format(score, '.10f')
        rows.append((row['cost'], row['gain'], row['risk'], row['valid'], display))
        if row['valid']:
            assert score > 0
            if rank[i] in seen:
                other = seen[rank[i]]
                assert abs(score - other) < Decimal('1e-75')
                assert display == format(other, '.10f')
            seen[rank[i]] = score
        else:
            assert score == 0
    assert len(exponents) == 1
    ordered = [seen[key] for key in sorted(seen)]
    gaps = [y - x for x, y in zip(ordered, ordered[1:])]
    assert all(g > Decimal('0.00001') for g in gaps)
    assert all(g * n * (n - 1) > 3 for g in gaps)
    if rank == list(range(0, 2 * n, 2)) + list(range(1, 2 * n, 2)):
        assert len(ordered) == 2 * n
        assert min(gaps) * n * (n - 1) <= 301
        geometric = [(ordered[j] * ordered[j + 1]).sqrt() for j in range(0, 2 * n, 2)]
        assert all(y - x + Decimal('1e-23') >= 2 * min(gaps)
                   for x, y in zip(geometric, geometric[1:]))
    assert len(set(format(s, '.10f') for s in ordered)) == len(ordered)
    data = [n, mask, rank, jobs, b, initial, windows, edges,
            list(gain.values()), list(risk.values()), rows]
    digest.update((json.dumps(data, separators=(',', ':')) + '\n').encode())
    return min(gaps, default=None)


def small(n):
    count = masks = 0
    digest = hashlib.sha256()
    worst = Decimal(100)
    for m in range(1, 1 << (2 * n)):
        if not joint_admits(n, *split(n, m), True):
            continue
        masks += 1
        size = m.bit_count()
        if n == 3:
            trials = all_weak_orders(size)
        else:
            # One fixed order per mask. Vary the number of tied ranks.
            classes = 1 + (m % size)
            trials = [tuple((j + m // 7) % classes for j in range(size))]
        for desired in trials:
            gap = verify(n, m, desired, digest)
            if gap is not None:
                worst = min(worst, gap)
            count += 1
    return dict(n=n, masks=masks, trials=count, min_strict_gap=str(worst),
                sha256=digest.hexdigest())


def extremes():
    digest = hashlib.sha256()
    report = []
    for n in [3, 125, 126, 499, 500]:
        top = (1 << n) - 1
        tests = [('all', top, top), ('paired', top, top), ('opposite-single', top ^ 1, 1),
                 ('many-one-way', top, 3), ('few-one-way', top, top ^ 1)]
        if n == 499:
            tests.append(('alternating', top, sum(1 << i for i in range(0, n, 2))))
        if n == 500:
            tests.extend([('one-edge', top ^ 1, 0), ('all-reversed', 3, top),
                          ('one-survivor', 1, 0)])
        for name, a, d in tests:
            mask = pair(n, a, d)
            size = mask.bit_count()
            if name == 'all':
                ranks = list(range(size))
            elif name == 'paired':
                ranks = list(range(0, size, 2)) + list(range(1, size, 2))
            elif name == 'all-reversed':
                ranks = [0] * size
            else:
                ranks = [j % 7 for j in range(size)]
            gap = verify(n, mask, ranks, digest)
            # Independently test the first mixed-case formula from the prediction.
            if name == 'opposite-single':
                verify(n, mask, ranks, digest, compact=False)
            report.append(dict(n=n, name=name, valid=size, ranks=len(set(ranks)),
                               min_strict_gap=None if gap is None else str(gap)))
    return dict(cases=report, sha256=digest.hexdigest())


if __name__ == '__main__':
    assert __debug__, 'Run without -O'
    for k, size in enumerate([1, 1, 3, 13, 75, 541, 4683]):
        groups = list(all_weak_orders(k))
        assert len(set(groups)) == len(groups) == size
    print(json.dumps(dict(small=[small(n) for n in range(3, 8)], large=extremes()), indent=2))
