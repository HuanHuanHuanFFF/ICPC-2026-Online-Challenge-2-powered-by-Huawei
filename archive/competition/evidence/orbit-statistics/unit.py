"""Read both compressed endpoint circles directly. No midpoint in skip counts."""

from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
from json import dumps, loads

from flows import HERE
from null import endpoint


@lru_cache(maxsize=512)
def unit_mean(shape):
    n = sum(shape)
    s = sum(2*m * endpoint(tuple(sorted(shape[:i]+shape[i+1:]+(1, m-2))))
            for i, m in enumerate(shape) if m > 3)
    return s / ((n-1)*endpoint(shape))


def direct(row):
    lengths = row['lengths']
    p = row['p']
    where, sigma = [], []
    for m in lengths:
        base = len(sigma)
        where += [(base, m)]*m
        sigma.extend(base+(x+1) % m for x in range(m))
    q = [p[y] for y in sigma]
    left = {x for x, y in enumerate(p) if p[y] == q[x] and where[x][1] > 3}
    right = {x for x, y in enumerate(q) if q[y] == p[x] and where[x][1] > 3}
    by_shift = Counter()
    for x, y in enumerate(p):
        base, m = where[x]
        if m > 3 and where[x] == where[y]:
            d = (y-x) % m
            if d in (1, m-2):
                by_shift[base, m, d] += 1
    assert by_shift.total() == len(left) + len(right)
    return len(left) + len(right)


def report():
    orders = loads((HERE/'orders.json').read_bytes())['pairs']
    data = loads((HERE/'flows.json').read_bytes())
    by = {}
    for r, rows in zip(orders, data['profiles'], strict=True):
        area = 'REC' if r['panel'] == 'REC' else r['member']
        n, s = len(r['p']), tuple(sorted(r['lengths']))
        case = 'n<=9' if n <= 9 else 'n<30' if n < 30 else 'n>=30'
        obs = direct(r)
        exp = unit_mean(s)
        for key in (area, area+'_'+case, area+'_'+r['case']):
            z = by.setdefault(key, Counter())
            z.update(pairs=1, tails=n, jumps=obs, jumps_expected=exp,
                     jumps_leading=F(2*sum(j for j in s if j>3), n))
            for name, row in zip(data['order'], rows):
                d = dict(zip(data['columns'], map(F, row)))
                z[name+'_short'] += sum(d.values())
                z[name+'_unit_one'] += d['one_unit']
                z[name+'_unit_two'] += d['two_unit']
                z[name+'_tri'] += d['one_tri'] + d['two_tri']
    return {k: {name: float(x) for name, x in z.items()} for k, z in by.items()}


if __name__ == '__main__':
    print(dumps(report(), indent=2))
