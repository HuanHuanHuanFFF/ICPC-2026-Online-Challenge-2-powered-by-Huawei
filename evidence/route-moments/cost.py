"""Check cost tilt, with independent prefix billing and two-point conditionals."""
from collections import defaultdict
from decimal import Decimal, localcontext
from itertools import combinations, permutations
from math import cosh, exp, fsum, log, sqrt, tanh
from random import Random


def invoice(out, p, path):
    cost, tokens = 0, 1
    for i in path:
        cost += p[i]*tokens + out[i]
        tokens += out[i]
    assert 0 < cost <= 10**15
    return cost


def check(n, mode):
    rng = Random(166172+n)
    p = [rng.randint(1, 20) for _ in range(n)]
    out = [rng.randint(0, 15)*p[i] for i in range(n)]
    if mode == "duplicates":
        for i in range(n):
            out[i] = (i//2)*p[i]
    if mode == "extreme":
        p[0], out[1] = 10000, 50000
    ids = range(n)
    D = [[out[i]*p[j]-out[j]*p[i] for j in ids] for i in ids]
    s = list(map(sum, D))
    rho = [sum(map(abs, row)) for row in D]
    R = [[0 if i == j else rng.randrange(1001) for j in ids] for i in ids]
    bills = {path: invoice(out, p, path) for path in permutations(ids)}
    size = len(bills)
    lo, hi = min(bills.values()), max(bills.values())
    assert 2*(hi-lo) == sum(rho)
    avg2, B = hi+lo, hi
    sigma2 = sum((2*c-avg2)**2 for c in bills.values())
    sigma = sqrt(sigma2/(4*size))
    weighted = {path: exp(-c/B) for path, c in bills.items()}
    mass = fsum(weighted.values())
    factors = {path: exp(-.002*sum(R[a][b] for a, b in zip(path, path[1:]))/1000)
               for path in bills}
    total_rest, worst = 0, 0
    for i, j in combinations(ids, 2):
        k = D[i][j]**2+s[i]*s[j]+sum(a*b for a, b in zip(D[i], D[j]))
        delta = (rho[i]+rho[j]-abs(D[i][j]))/2
        by_rest = defaultdict(lambda: [0, 0])
        pair_square, direction, backward = 0, 0, 0
        for path, c in bills.items():
            rest = tuple(a for a in path if a not in (i, j))
            by_rest[rest][0] += c
            a, b = path.index(i), path.index(j)
            if abs(a-b) == 1:
                by_rest[rest][1] += c
                pair_square += (2*c-avg2)**2
                if a < b:
                    direction += weighted[path]
                    rev = path[:a]+(j, i)+path[b+1:]
                    risk = lambda w: sum(R[x][y] for x, y in zip(w, w[1:]))
                    difference = risk(path)-risk(rev)
                    assert abs(difference) <= 3000 and c-bills[rev] == D[i][j]
                    odds = weighted[path]*factors[path]/(weighted[rev]*factors[rev])
                    assert abs(log(odds)+D[i][j]/B+.002*difference/1000) < 2e-14
                else:
                    backward += weighted[path]
        total_rest += len(by_rest)
        assert all(2*s0 == n*s1 for s0, s1 in by_rest.values())
        assert 3*(n*pair_square-2*sigma2) == 4*size*k
        ratio = n*(direction+backward)/(2*mass)
        assert abs(log(ratio)) <= delta**2/(2*B*B)+1e-12
        assert abs(n*direction/mass-ratio*(1-tanh(D[i][j]/(2*B)))) < 1e-12
        if D[i][j] == 0:
            assert ratio >= 1-1e-12
        if (max(D[i]) <= 0 <= min(D[j])) or (max(D[j]) <= 0 <= min(D[i])):
            assert ratio <= 1+1e-12
        bound = cosh((hi-lo)/(2*B))*(delta**2*(sigma+2*delta)**2/4
                                      +abs(k)*sigma**2/24)/B**4
        residual = abs(ratio-1-k/(12*B**2))
        assert residual <= bound+1e-12
        worst = max(worst, residual)
    print(f"{n=} {mode=} words={size} rest tests={total_rest} "
          f"largest error of quadratic term={worst:.9g}")


def binary_law(m, B, alpha, lam):
    """A=(O,p)=(0,1), B=(1,1). Each of the two letters occurs m times.
    Store mass, weighted counts of AB and BA. Append the rightmost letter.
    """
    q = (-Decimal(1)/B).exp()
    p, r = (-lam).exp(), (-alpha*lam).exp()
    one = (Decimal(1), Decimal(0), Decimal(0))
    # Preceding row and current row are the only retained states.
    a, b = {}, {j: one for j in range(1, m+1)}
    w = {j: q**j for j in range(1, m+1)}
    zero = (Decimal(0),)*3
    for i in range(1, m+1):
        up, down = {0: one}, {}
        for j in range(1, m+1):
            aa, bb = a.get(j, zero), b[j]
            up[j] = tuple((aa[t]+r*(bb[t]+int(t == 2)*bb[0]))*w[j] for t in range(3))
            aa, bb = up[j-1], down.get(j-1, zero)
            down[j] = tuple((bb[t]+p*(aa[t]+int(t == 1)*aa[0])) for t in range(3))
        a, b = up, down
    mass, AB, BA = [x+y for x, y in zip(a[m], b[m])]
    return mass, AB/mass, BA/mass


def full_range(m):
    ids = list(range(2*m))
    out, p = [0]*m+[1]*m, [1]*(2*m)
    lower, upper = invoice(out,p,ids), invoice(out,p,ids[::-1])
    assert lower == 3*m+m*(m-1)//2 and upper == lower+m*m
    return lower, upper


def balanced(m):
    with localcontext() as ctx:
        ctx.prec = 38
        d = Decimal
        baseline, bound = full_range(m)
        B, lam = d(bound), d(".002")
        q = (-1/B).exp()
        z0, ab, ba = binary_law(m, B, d(0), d(0))
        exact = (1-q**m)/((1+q**m)*(1-q))
        assert abs(exact-ab) < d("1e-25") and abs(q*ab-ba) < d("1e-25")
        print(f"balanced m={m} B={B} E_q AB={ab:.16f} E_q BA={ba:.16f}")
        for alpha in map(d, ("0.700", "0.800", "0.900")):
            first = m*(1-alpha)/(4*B)
            second = -m*(m*m-1)*(1+alpha)/(24*B*B)
            exact_shift = ab+alpha*ba-d(m)*(1+alpha)/2
            zz, _, _ = binary_law(m, B, alpha, lam)
            z1, _, _ = binary_law(m, d("Infinity"), alpha, lam)
            from math import comb
            count = d(comb(2*m, m))
            scale = d(100)*(2*m)/(4*m-1)*(-d(baseline)/B).exp()/count
            delta = scale*(zz-z0*z1/count)
            print(f"  alpha={alpha} risk shift={exact_shift:.12g} "
                  f"linear={first:.12g} quadratic={second:.12g} "
                  f"point interaction={delta:.12g}")
            if m == 3:
                # Charged from all 720 labeled routes, not the binary recurrence.
                out, p = [0]*m+[1]*m, [1]*(2*m)
                x, y = [], []
                for path in permutations(range(2*m)):
                    cost = invoice(out,p,path)
                    assert 0 < cost <= B
                    risk = sum(0 if out[i] == out[j] else 1 if out[i]==0 else alpha
                               for i,j in zip(path,path[1:]))
                    x.append((-d(cost)/B).exp())
                    y.append((-lam*risk).exp())
                direct = d(100)*(2*m)/(4*m-1)*(sum(a*b for a,b in zip(x,y))/len(x)
                                              -sum(x)*sum(y)/len(x)**2)
                assert abs(direct-delta) < d("1e-28")
            if m == 250:
                assert (alpha < d(".85")) == (exact_shift > 0)
                if alpha != d(".800"):
                    assert (exact_shift > 0) == (delta < 0)


if __name__ == "__main__":
    for mode in ("directed", "duplicates", "extreme"):
        for n in (2, 3, 5, 6, 7):
            check(n, mode)
    balanced(3)
    balanced(250)
