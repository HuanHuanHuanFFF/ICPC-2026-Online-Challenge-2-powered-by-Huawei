"""Fixed old circular order. Split compressed one- and two-cycles by source."""

from collections import Counter, defaultdict
from fractions import Fraction as F
from itertools import combinations, product
from json import dumps, loads
from pathlib import Path

from null import expected, kind


HERE = Path(__file__).resolve().parent
TYPES = ['one_tri', 'one_unit', 'one_other', 'two_tri', 'two_unit', 'two_other', 'two_cross']


def decompose(row):
    sizes = tuple(row['lengths'])
    p = row['p']
    where = [(j, i) for j, m in enumerate(sizes) for i in range(m)]
    assert sorted(p) == list(range(len(where)))
    axis = [m if m % 2 else m//2 for m in sizes]
    inside, cross = defaultdict(list), defaultdict(Counter)
    for x, y in enumerate(p):
        i, u = where[x]
        j, v = where[y]
        if i == j:
            d = (v-u) % sizes[i]
            assert 1 <= d < sizes[i]-1
            inside[i, d].append((u, v))
        else:
            cross[i, j][u, v] += 1

    # Counts at the prescribed axis, under free axes, and with 0 pinned.
    given, free, pinned = Counter(), Counter(), Counter()

    def account(key, req):
        if any(sizes[j] % 2 == 0 and h % 2 == 0 for j, h in req):
            return
        prod_free, prod_pinned = 1, 1
        for j, h in req:
            prod_free *= axis[j]
            if row['anchored'] and j == 0:
                prod_pinned *= h == 1
            else:
                prod_pinned *= axis[j]
        given[key] += int(all(h == 1 for j, h in req))
        free[key] += F(1, prod_free)
        if prod_pinned:
            pinned[key] += F(1, prod_pinned)

    for (i, d), edges in inside.items():
        m = sizes[i]
        label = kind(m, d)
        for u, v in edges:
            account('one_'+label, ((i, (u+v) % m),))
        for (u, v), (w, z) in combinations(edges, 2):
            assert (u+z) % m == (w+v) % m
            account('two_'+label, ((i, (u+z) % m),))
    for i, j in combinations(range(len(sizes)), 2):
        for (u, v), (w, z) in product(cross[i, j], cross[j, i]):
            account('two_cross', ((i, (u+z) % sizes[i]), (j, (w+v) % sizes[j])))

    assert sum(given[k] for k in TYPES[:3]) == row['actual'].count(1)
    assert sum(given[k] for k in TYPES[3:]) == row['actual'].count(2)
    return [Counter(expected(tuple(sorted(sizes)))), free, pinned, given]


def totals(rows):
    merged = [Counter() for _ in range(4)]
    for x in rows:
        for target, source in zip(merged, x):
            target.update(source)
    labels = ('conditioned', 'free_axes', 'pinned', 'given')
    result = {'pairs': len(rows)}
    for k in TYPES + ['one', 'two', 'short']:
        keys = [t for t in TYPES if k == 'short' or t == k or t.startswith(k + '_')]
        v = [sum(x[t] for t in keys) for x in merged]
        result[k] = {label: float(s) for label, s in zip(labels, v)}
        result[k].update(flow=float(v[1]-v[0]), sentinel=float(v[2]-v[1]),
                         label=float(v[3]-v[2]), excess=float(v[3]-v[0]))
    return result


def run():
    orders = loads((HERE/'orders.json').read_bytes())['pairs']
    old = loads((HERE.parent/'parent-circles/moments.json').read_bytes())['pairs']
    panels, cases = defaultdict(list), defaultdict(list)
    profiles = []
    for j, row in enumerate(orders):
        result = decompose(row)
        arm = 'REC' if row['panel'] == 'REC' else row['member']
        if arm == 'REC':
            assert (row['case'], row['stage']) == (str(old[j]['graph']), old[j]['transition'])
            for pos, key in ((0, 'conditioned'), (2, 'axis')):
                for name in ('one', 'two'):
                    assert sum(result[pos][t] for t in TYPES if t.startswith(name)) == F(old[j][key+'_'+name])
        panels[arm].append(result)
        cases[arm+'_'+row['case']].append(result)
        profiles.append([[str(x[t]) for t in TYPES] for x in result])
    return dict(summary={k: totals(v) for k, v in panels.items()},
                by_case={k: totals(v) for k, v in cases.items()},
                columns=TYPES, order=['conditioned', 'free_axes', 'pinned', 'given'], profiles=profiles)


if __name__ == '__main__':
    print(dumps(run(), separators=(',', ':')))
