"""Exact nonuniform-cut statistics. No optimization or simulation of a solver."""
import json
import sys
from fractions import Fraction as F
from itertools import combinations, permutations
from math import comb, factorial, lcm
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from laws import projection


def base_mass(n, q, fixed):
    if fixed:
        assert ((n-1)*q).denominator == 1 and 0 < q < 1
        yield int((n-1)*q), F(1)
    else:
        for m in range(n):
            yield m, comb(n-1, m)*q**m*(1-q)**(n-1-m)


def density(q, d, m):
    return (q+m*d)/(q*(m+1)), (1-d)/(1-q), (q-d)/(q+m*d)


def base_var(n, k):
    return F((n+1)*(n-k), 2*(k+1)*(k+2))


def unlimited(n, q, d, fixed):
    """Full conditional variance, covariance with an unconditional reshuffle, last mass."""
    v = cov = last = F()
    for m, p in base_mass(n, q, fixed):
        k = m+1
        a, b, r = density(q, d, m)
        e = F(n-k, k)
        e2 = e + F(2*(n-k)*(n-k-1), k*(k+1))
        shifted = (1-r)**2*e2+2*r*(1-r)*(n-1)*e+r*r*(n-1)**2
        mixed = (1-r)*e2+r*(n-1)*e
        v += p*(b*base_var(n, k)+F(k, 4*n)*(a*shifted-b*e2))
        cov += p*(b*base_var(n, k)+F(k, 4*n)*(a*mixed-b*e2))
        last += p*a/n
    return v, cov, last


def one_edge(n, q, d, fixed):
    """By symmetry the sufficient linear features are incident edges and cut count."""
    a = [[F() for _ in range(5)] for _ in range(5)]
    m = (n-1)*q
    for location, count in [('first', 1), ('inside', n-2), ('last', 1)]:
        if not count:
            continue
        right = 1-d if location != 'last' else F()
        for v in (0, 1):
            if location == 'first':
                left = F()
            elif fixed and location == 'inside':
                left = 1-(m-1+v)/(n-2)
            else:
                left = 1-q
            for u in (0, 1):
                probability = F(count, n)*(right if v else 1-right)*(left if u else 1-left)
                right_count = 2 if location == 'inside' else 1
                rest = n-1-right_count
                mean_m = m if fixed else right_count-u-v+rest*q
                var_m = 0 if fixed else rest*q*(1-q)
                target = {'first': F(n-1, 2), 'inside': F(), 'last': -F(n-1, 2)}[location]
                f = [1, u, v, mean_m, target]
                for i in range(5):
                    for j in range(5):
                        a[i][j] += probability*f[i]*f[j]
                a[3][3] += probability*var_m
    assert a[0][0] == 1 and a[0][-1] == 0
    value = F()
    for i in range(4):
        if not a[i][i]:
            assert not a[i][-1]
            continue
        value += a[i][-1]**2/a[i][i]
        for j in range(i+1, 5):
            coeff = a[j][i]/a[i][i]
            for l in range(i+1, 5):
                a[j][l] -= coeff*a[i][l]
    return value


def lower_error(n, q, d, fixed, h):
    value = F()
    for m, mass in base_mass(n, q, fixed):
        k = m+1
        if n-k <= 2 or h-1 >= n-2-k:
            continue
        prob = F((n-k)*(n-k-1), n*(n-1))
        explained = projection(n-2, k, h-1, True)*F((n-2)**2-1, 12)
        value += mass*prob*(base_var(n-2, k)-explained)
    return value*(1-d)/(1-q)


def forests(n, q, d, fixed):
    """Independent raw construction by nominal edge quality and a physical token pass."""
    weights = {}
    scores = {}
    cuts = [c for m in range(n) if not fixed or m == (n-1)*q
            for c in combinations(range(1, n), m)]
    for word in permutations(range(n)):
        assert sorted(word) == list(range(n))
        tokens, cost, gain = 1, 0, 0
        for i, x in enumerate(word):
            assert 1 <= i+1 <= n
            cost += tokens+int(x == 0)
            tokens += int(x == 0)
            if i+1 < n and x == 0:
                gain += 100
        j = word.index(0)+1
        assert cost == 2*n+1-j <= 2*n and gain == 100*(j < n)
        y = F(2*cost-(3*n+1), 2)
        total = F()
        for cut in cuts:
            m = len(cut)
            bound = (0, *cut, n)
            parts = tuple(sorted(word[u:v] for u, v in zip(bound, bound[1:])))
            if fixed:
                if j == n:
                    prob = F(1, comb(n-1, m))
                else:
                    prob = d/comb(n-2, m-1) if j in cut else (1-d)/comb(n-2, m)
            else:
                prob = F(1)
                for e in range(1, n):
                    cut_rate = d if word[e-1] == 0 else q
                    prob *= cut_rate if e in cut else 1-cut_rate
            total += prob
            weights[parts] = weights.get(parts, F())+prob/factorial(n)
            scores[parts] = scores.get(parts, F())+prob*y/factorial(n)
        assert total == 1
    assert sum(weights.values()) == 1 and sum(scores.values()) == 0
    return weights, scores


def all_columns(n, weights, scores):
    """Weighted least squares on the full directed design, no exchangeability reduction."""
    col = {ij: i for i, ij in enumerate(permutations(range(n), 2))}
    width = n*(n-1)
    end = 1+(n-1)*width
    gram = [[0]*(end+1) for _ in range(end+1)]
    scale = lcm(*(v.denominator for vec in [weights, scores] for v in vec.values()))
    for paths, probability in weights.items():
        obs = [0]
        for path in paths:
            for i, j in combinations(range(len(path)), 2):
                obs.append(1+(j-i-1)*width+col[path[i], path[j]])
        w = int(probability*scale)
        v = int(scores[paths]*scale)
        for i in obs:
            for j in obs:
                gram[i][j] += w
            gram[i][end] += v
    last = 1
    values = []
    for i in range(end):
        p = gram[i][i]
        if p:
            assert p > 0
            for j in range(i+1, end+1):
                for k in range(j, end+1):
                    t = p*gram[j][k]-gram[i][j]*gram[i][k]
                    gram[j][k], r = divmod(t, last)
                    assert not r
            last = p
        else:
            assert not any(gram[i][i:])
        if i and i % width == 0:
            values.append(-F(gram[end][end], scale*last))
    return values


def check(n, q, d, fixed):
    base, _ = forests(n, q, q, fixed)
    weights, scores = forests(n, q, d, fixed)
    full = cross = last = F()
    bound = [F()]*(n-1)
    r_star = (q-d)/(q*(1+(n-1)*d))
    for paths, mass in weights.items():
        path = next(x for x in paths if 0 in x)
        x = path.index(0)
        y = len(path)-1-x
        m = len(paths)-1
        a, b, r = density(q, d, m)
        assert mass == base[paths]*(a if y == 0 else b)
        mu = scores[paths]/mass
        assert mu == F(y-x, 2)-(y == 0)*(n-1-x)*r/2
        # A fresh uniform order of the observed blocks is not in general a posterior draw.
        rejoined = [tuple(i for part in order for i in part) for order in permutations(paths)]
        conditional = F(sum(n-1-2*row.index(0) for row in rejoined), 2*len(rejoined))
        last_prob = F(sum(row[-1] == 0 for row in rejoined), len(rejoined))
        assert conditional == F(y-x, 2) and last_prob == F(y == 0, m+1)
        full += mass*mu*mu
        cross += scores[paths]*conditional
        last += mass*last_prob
        for h in range(1, n):
            def g(t):
                return F(t) if t < h else h+(1-q)/q
            estimate = (g(y)-g(x)-(n-1)*r_star*(y == 0))/2
            bound[h-1] += mass*(estimate-mu)**2
    assert (full, cross, last) == unlimited(n, q, d, fixed)
    if d < q:
        assert full > cross and last < F(1, n)
    else:
        assert full == cross and last == F(1, n)
    linear = all_columns(n, weights, scores)
    assert linear[0] == one_edge(n, q, d, fixed)
    for h, value in enumerate(linear, 1):
        assert lower_error(n, q, d, fixed, h) <= full-value <= bound[h-1]
    return dict(n=n, fixed=fixed, q=str(q), d=str(d), forests=len(weights),
                full=str(full), cross=str(cross), last=str(last),
                all_h=list(map(str, linear)))


def interval(y):
    s = 10**10
    return [(y*s)//1/s, -((-y*s)//1)/s]


def large(n, q, d, fixed):
    full, cross, last = unlimited(n, q, d, fixed)
    first = one_edge(n, q, d, fixed)
    assert 0 <= first <= full <= F(n*n-1, 12)
    eta = n*(q-d)**2/(2*(1+n*d))
    return dict(n=n, fixed=fixed, q=str(q), d=str(d), eta=str(eta),
                full=interval(full), first=interval(first), ratio=interval(first/full),
                cross_over_full=interval(cross/full), last=interval(last))


if __name__ == "__main__":
    small = [check(n, F(1, 2), d, False) for n in range(2, 6)
             for d in (F(), F(1, 4), F(1, 2))]
    for n in range(3, 6):
        for m in range(1, n-1):
            q = F(m, n-1)
            small.extend(check(n, q, d, True) for d in (F(), q*q, q))
    rows = []
    for q, fixed in [(F(100, 499), True), (F(50, 499), True), (F(1, 5), False)]:
        for d in (q, q/2, q*q, F(1, 1000), F()):
            rows.append(large(500, q, d, fixed))
    matched = F(1, 5)-(F(1, 5)-F(1, 1000))/500
    rows.append(large(500, matched, matched, False))
    print(json.dumps(dict(small=small, large=rows), indent=2))
