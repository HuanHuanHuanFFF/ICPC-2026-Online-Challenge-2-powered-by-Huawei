"""Independent slot-wise check for the 480-task repeated-window rows."""

from json import loads
from math import exp, fsum
from pathlib import Path


def append(here, previous, shift, old, new, seam, limit):
    cross = int(old is not None and old != new)
    gain = 0 if old is None else (80 if cross else 20)
    risk = 0 if old is None else (.8 if cross else .1)
    factor = exp(-risk / 500)
    for area, (n, inside, between, z, g) in previous.items():
        if area + shift > limit:
            continue
        row = here.setdefault(area + shift, [0, 0, 0, 0.0, 0.0])
        row[0] += n
        row[1] += inside + n * (cross and not seam)
        row[2] += between + n * (cross and seam)
        row[3] += factor * z
        row[4] += factor * (g + gain * z)


def check(item):
    a, b, m = (item[key] for key in ('a', 'b', 'm'))
    n = (a + b) * m
    limit = max(r['k'] for r in item['rows'])
    # Each slot extends counts for a fixed number of A and B so far.
    state = {(0, 0, None): {0: [1, 0, 0, 1.0, 0.0]}}
    base = 0
    for index in range(n):
        nxt = {}
        block, offset = divmod(index, a + b)
        # Direct billing of the reference word (A^a B^b)^m.
        base += 1 + block * b + max(0, offset - a) + int(offset >= a)
        for (i, j, last), series in state.items():
            if i < a * (block + 1):
                append(nxt.setdefault((i+1, j, 'A'), {}), series, j - block * b,
                       last, 'A', offset == 0, limit)
            if j < b * (block + 1):
                append(nxt.setdefault((i, j+1, 'B'), {}), series, 0,
                       last, 'B', offset == 0, limit)
        state = nxt
    worst = 0.0
    for row in item['rows']:
        k, budget = row['k'], row['B']
        assert budget == base + k
        values = [(s, vals) for series in state.values() for s, vals in series.items() if s <= k]
        for j, field in enumerate(('valid', 'internal_sum', 'seam_sum')):
            assert sum(vals[j] for _, vals in values) == row[field]
        total = fsum((40 * n * vals[3] + vals[4]) * exp(-(base + s) / budget)
                     for s, vals in values) * 100 / (40 * n + 100 * (n - 1))
        error = abs(total / row['valid'] - row['conditional_points'])
        assert error < 1e-10
        worst = max(worst, error)
    return worst


if __name__ == '__main__':
    data = loads(Path(__file__).with_name('finite.json').read_text(encoding='utf-8'))
    print('repeated_480', dict(rows=sum(len(x['rows']) for x in data['windows']),
                               max_conditional_points_error=max(map(check, data['windows']))))
