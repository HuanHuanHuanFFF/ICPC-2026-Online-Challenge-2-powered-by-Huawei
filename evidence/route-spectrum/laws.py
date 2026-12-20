"""Closed formulae to be checked. Off-diagonal norms use one orientation per pair."""
from fractions import Fraction as F
from math import comb


def cost_weight(n, o, p):
    d = [[o[i] * p[j] - p[i] * o[j] for j in range(n)] for i in range(n)]
    r = list(map(sum, d))
    g = F(sum(x*x for x in r), n)
    c = sum(d[i][j]**2 for i in range(n) for j in range(i)) - g
    return (n+1)*g / ((n+1)*g+c)


def min_weight(n):
    return (n+1) / (n+1+(n-1)*F(9999, 9999+n)**2)


def local(n, insert):
    if insert:
        return 1-F(n+2, n*n), 1-F(2*n+2, n*n)
    return 1-F(2, n-1), 1-F(4, n-1)


def edge_correlations(n, same, opposite, forward, reverse):
    """Return endpoint-even/odd and zero-sum symmetric/skew autocorrelations."""
    es = ((same+opposite)*n-2)/(n-2)
    ea = same-opposite
    rs = ((forward+reverse-F(2*(n-1), n)-2*es/n)/(n-3) if n > 3 else None)
    ra = (forward-reverse-2*ea/n)/(n-1-F(2, n))
    return es, ea, rs, ra


def insert_once(n):
    return edge_correlations(n, F(n*n-2*n+2, n*n), F(1, n*n),
                             F((n-1)*(n*n-3*n+4), n*n), F(2*(n-1), n*n))


def endpoint_spectrum(n):
    scale = F(1)
    for r in range(1, n):
        scale *= F(n-r, n+r)
        weight = F(2*(2*r+1), n-2+2*(r % 2))*scale
        yield r, 1-F(n+r*(r+1), n*n), weight


def chord(n, odd):
    g, c = local(n, True)
    total = F()
    for r, lam, weight in endpoint_spectrum(n):
        if lam <= c:
            break
        if r % 2 == odd:
            total += weight*(lam-c)/(g-c)
    return total


def telescoped_chord(n, odd):
    r = 1 if odd else 2
    z = F(1)
    while r*(r+1) < n+2:
        r += 2
    for j in range(1, r):
        z *= F(n-1-j, n-1+j)
    u = z*(F((n-1)*r*(r-1), n-2)-3)
    if odd:
        return (3+u)/n
    return (F(n-4, n)+u)/(n-2)


def block(n, k):
    m = n-k
    g = F(6*m, (n-1)*(k+1)*(k+2))
    c = g*F(n*k-2, n-2)
    f = m+F(k-1, k)
    b = F((k-1)**2*(k-2), k*(n-1)*(n-2))
    edges = edge_correlations(n, F(1, k), F(k-1, k*(n-1)), f, b)
    return g, c, edges


def block_price(n, k, x, y):
    """Probability that original x precedes y immediately after reordering (0-based)."""
    forced = {x, y-1} - {-1, n-1}
    rest = n-1-len(forced)
    cuts = k-1-len(forced)
    joins = 0
    if cuts >= 0:
        joins = comb(rest, cuts)
        if x > y:
            joins -= comb(rest-x+y, cuts)
    return F(joins, k*comb(n-1, k-1)) + (F(n-k, n-1) if y == x+1 else 0)


def one_edge(n, k):
    m = n-k
    return F(6*m, n*(n+1)*k), F(6*m*(n-2), n*(n*(n-1)-2*k))


def gram(n, k, h, grad):
    z = [F(n*comb(n-i, k), comb(n, k)) if i <= n else F() for i in range(2*h+1)]
    data = []
    for i in range(1, h+1):
        row = []
        for j in range(1, h+1):
            a = 2*(z[max(i, j)]-z[i+j])/n
            row.append(a if grad else (z[i] if i == j else F())-a)
        row.append(z[i]*(F(2*i, n) if grad else 1-F(2*i, n)))
        data.append(row)
    return data


def projection(n, k, h, grad):
    """Exact projection by elimination in the two small Gram systems."""
    a = gram(n, k, h, grad)
    captured = F()
    for i in range(h):
        if not a[i][i]:
            assert not a[i][-1]
            continue
        captured += a[i][-1]**2 / a[i][i]
        for j in range(i+1, h):
            q = a[j][i]/a[i][i]
            for l in range(i+1, h+1):
                a[j][l] -= q*a[i][l]
    return captured / (F(n*n-1, 3) if grad else F((n-1)*(n-2), 6))


def tail_bounds(n, k, h):
    assert 2 <= k < n
    t = F(comb(n-h, k+1), comb(n, k+1))
    tg = t*F(n+1-h, n+1)
    g = (tg*F((k-1)*(k+2), (k+1)**2), tg)
    b = F(n*k-2, n*(k+2))
    c = (max(F(), 1-F(8, k))*t/b, min(F(1), t/b))
    return g, c
