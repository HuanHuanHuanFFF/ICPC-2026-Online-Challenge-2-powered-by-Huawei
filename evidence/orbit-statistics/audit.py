"""Recount labelled circular orders and audit the published grouped simulation."""

from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
from itertools import permutations
from json import loads, dumps
from math import factorial, prod, sqrt, log

from flows import HERE, TYPES
from null import endpoint, expected
from unit import unit_mean


def partitions(n, minimum):
    if n == 0:
        yield ()
    for j in range(minimum, n+1):
        for rest in partitions(n-j, j):
            yield (j,) + rest


def framework(shape):
    sigma, a, b, info = [], [], [], []
    for m in shape:
        base = len(a)
        for i in range(m):
            a.append(base + (-i) % m)
            b.append(base + (1-i) % m)
            sigma.append(base + (i+1) % m)
            info.append((base, m))
    return sigma, a, b, info


def cycles(p):
    seen = set()
    for x in range(len(p)):
        if x not in seen:
            y, r = x, 0
            while y not in seen:
                seen.add(y)
                y = p[y]
                r += 1
            assert x == y
            yield r


@lru_cache(maxsize=None)
def accepted(shape):
    v = factorial(sum(shape)-1)*endpoint(shape)
    assert v.denominator == 1
    return int(v)


def force(a, b, labels, template):
    """Count endpoints for an injection of a prescribed small permutation."""
    n = len(a)
    fixed = {x: labels[t] for x, t in zip(labels, template)}
    complement = [x for x in range(n) if x not in fixed]
    ix = {x: i for i, x in enumerate(complement)}
    compressed = []
    for involution in (a, b):
        seen = set()
        q = []
        for v in complement:
            x = involution[v]
            while x in fixed:
                seen.add(x)
                x = involution[fixed[x]]
            q.append(ix[x])
        if len(seen) != len(fixed):
            return 0
        compressed.append(q)
    aa, bb = compressed
    inv = {y: x for x, y in enumerate(bb)}
    return accepted(tuple(sorted(cycles([inv[x] for x in aa]))))


def enumerate_shape(shape):
    sigma, a, b, info = framework(shape)
    n = sum(shape)
    hist, rings, parts, jumps = Counter(), Counter(), Counter(), Counter()
    orders = permutations(range(1, n))
    for perm in orders:
        p = [None]*n
        for x, y in zip((0,) + perm, perm + (0,)):
            p[x] = y
        q = [p[x] for x in sigma]
        x, num = q[0], 1
        while x != 0:
            x = q[x]
            num += 1
        if num < n:
            continue
        m = [q[x] for x in a]
        assert m == [p[x] for x in b]
        lengths = tuple(sorted(cycles(m)))
        hist[lengths] += 1
        rings[len(lengths)] += 1
        jumps[sum(int(p[p[x]] == q[x]) + int(q[q[x]] == p[x])
                  for x in range(n) if info[x][1] > 3)] += 1
        for x, y in enumerate(m):
            if x > y or m[y] != x:
                continue
            if info[x] != info[y]:
                parts['two_cross'] += 1
                continue
            l = info[x][1]
            if l == 3:
                label = 'tri'
            else:
                # Classify by one endpoint skipping one compressed slot in the other.
                origin = b[x]
                old_forward = p[p[origin]] == q[origin]
                inv_origin = info[x][0] + (origin-info[x][0]-1) % l
                new_backward = q[q[inv_origin]] == p[inv_origin]
                label = 'unit' if old_forward or new_backward else 'other'
            parts[('one_' if y == x else 'two_') + label] += 1
    count = hist.total()
    assert count == accepted(shape)
    assert sum(x * f for x, f in jumps.items()) == count * unit_mean(shape)
    theory = expected(shape)
    assert all(parts[t] == count * theory.get(t, 0) for t in TYPES)
    assert F(2, n+2) <= endpoint(shape) <= F(2, n)
    results = []
    for d in range(1, min(n, 5)):
        for pattern in partitions(d, 1):
            template = framework(pattern)[0]
            marks = Counter(pattern)
            numerator = sum(force(a, b, labels, template) for labels in permutations(range(n), d))
            actual = 0
            for signature, mult in hist.items():
                w = Counter(signature)
                actual += mult * prod(j*(w[j]-s) for j, t in marks.items() for s in range(t))
            assert numerator == actual
            alpha, beta = (F(sum(x == y for x, y in enumerate(t)), n) for t in (a, b))
            model = prod(1-alpha**j-beta**j for j in pattern)
            true = F(numerator, count)
            if n >= 3*d+3:
                delta = F(d*(d-1), 2*n)
                lo = F(n*n, (n-d)*(n-d+2)) * max(0, model-delta-F(d*(d-1), n-1))
                hi = F(n*(n+2), (n-d)*(n-3*d)) * min(1, model+delta)
                assert lo <= true <= hi
            results.append((pattern, str(true), str(model)))
    return dict(shape=shape, accepted=count, histogram=dict(sorted(rings.items())),
                jumps=dict(sorted(jumps.items())), short=dict(parts), moments=results)


def simulation(small):
    sample = loads((HERE.parent/'parent-circles/conditional.json').read_bytes())
    freq = Counter(tuple(sorted(row['lengths'])) for row in loads((HERE/'orders.json').read_bytes())['pairs'][:145])
    assert len(freq) == len(sample['shapes'])
    se2, width, singles, rings, sr2, sw, pooled, trials, errors = 0, 0, 0, 0, 0, 0, 0, 0, []
    exact_mass = 0
    for x in sample['shapes']:
        shape = tuple(x['shape'])
        r, c = x['accepted'], x['counts_from_one']
        p, w, n = endpoint(shape), freq.pop(shape), sum(shape)
        assert w == x['multiplicity'] and p == F(x['endpoint_p']) and sum(c) == r
        assert F(2, n+2) <= p <= F(2, n)
        b = sum(m//2 for m in shape)
        lo = 1 + b % 2
        assert len(c) == 1+sum((m-1)//2 for m in shape)
        assert all((j-lo)%2 == 0 or value == 0 for j, value in enumerate(c, 1))
        z = c[0]/r
        mean = sum(j*v for j,v in enumerate(c, 1))/r
        singles += w*z
        rings += w*mean
        if n <= 9:
            assert x['exact'] and small[shape]['histogram'] == {j:v for j,v in enumerate(c,1) if v}
            assert r == accepted(shape) and x['trials'] == factorial(n-1)
            exact_mass += w
        else:
            assert not x['exact'] and r == 8192
            var = sum((j-mean)**2*v for j,v in enumerate(c,1))/r
            se2 += w*w*var/(r-1)
            width += w*w*(len(c)-lo)**2/r
            sr2 += w*w*z*(1-z)/(r-1)
            sw += w*w/r if lo == 1 else 0
            trials += x['trials']
            errors.append((float(x['trials']*p-r)/sqrt(r*float(1-p)), shape))
            pooled += r
    assert not freq and abs(singles-sample['summary']['expected_middle_single']) < 1e-9
    assert abs(sqrt(sr2)-sample['summary']['simulation_standard_error_estimated']) < 1e-10
    assert abs(sqrt(log(200)*sw/2)-sample['summary']['simulation_hoeffding_99_halfwidth']) < 1e-10
    return dict(exact_pairs=exact_mass, exact_shapes=len(sample['shapes'])-len(errors),
                sampled_shapes=len(errors), sampled_trials=trials, sampled_accepted=pooled,
                expected_rings=rings, se_rings=sqrt(se2), halfwidth_99_rings=sqrt(log(200)*width/2),
                expected_single=singles, se_single=sqrt(sr2), halfwidth_99_single=sqrt(log(200)*sw/2),
                min_trials_z=min(errors), max_trials_z=max(errors))


def run():
    small = {s: enumerate_shape(s) for n in range(3, 10) for s in partitions(n, 2) if (n-len(s))%2 == 0}
    return dict(simulation=simulation(small), small_shapes=len(small),
                small_trials=sum(factorial(sum(s)-1) for s in small),
                accepted=sum(x['accepted'] for x in small.values()),
                checked_moments=sum(len(x['moments']) for x in small.values()), small=list(small.values()))


if __name__ == '__main__':
    print(dumps(run(), indent=2))
