"""Exact finite products and characteristic-polynomial checks for MISSING.md."""
from fractions import Fraction as F
from functools import lru_cache
from math import comb
from two import chains


def split(lengths):
    unit = max(lengths)-1
    counts = [0]*(2*unit+1)
    for t in lengths:
        for p in range(1-t, t, 2):
            counts[p+unit] += 1
    return tuple(counts)


def convolve(x, y):
    z = [0]*(len(x)+len(y)-1)
    for i, a in enumerate(x):
        for j, b in enumerate(y):
            z[i+j] += a*b
    return tuple(z)


A, B, C, P, M = [
    split(lengths) for lengths in ((3, 2, 2, 1), (3, 3, 1, 1), (2, 2, 2, 1),
                                 (5,)+(4,)*7+(3,)+(2,)*13+(1,)*2,
                                 (5,)*3+(3,)*13+(1,)*10)]
assert list(map(sum, (A, B, C, P, M))) == [8, 8, 7, 64, 64]


@lru_cache(None)
def expand(parts):
    if not any(parts):
        return (1,)
    p = next(i for i in range(5) if parts[i] > 0)
    return convolve((A, B, C, P, M)[p], expand(parts[:p]+(parts[p]-1,)+parts[p+1:]))


def ranges():
    total = 0
    for n in range(4, 28):
        best = 0
        count = 0
        for missing in range(1, n+1):
            for pos in range(n+1-missing):
                for neg in range(n+1-missing-pos):
                    reg = n-pos-neg-missing
                    k = abs(pos-neg)
                    values = expand((k%2, reg, missing, k//2, min(pos, neg)))
                    mid = len(values)//2
                    assert values == values[::-1]
                    assert sum(values) == 7**missing*8**(n-missing)
                    estimate = values[mid]+values[mid+1]
                    if estimate > best:
                        best = estimate
                        hit = pos, neg, reg, missing
                    count += 1
        target = (1 << n)*comb(2*n, n)
        assert best < target
        total += count
        print(n, "types", count, "maximum bound", best, "at", hit, "matching", target)
    print("total types", total)


def chebyshev(coeff, x):
    p = len(coeff)//2
    out = [F(1), x]
    for j in range(2, p+1):
        out.append(2*x*out[-1]-out[-2])
    return (coeff[p]+sum(2*coeff[p+j]*out[j] for j in range(1, p+1)))/sum(coeff)


def character():
    # Degree at most four. Five exact substitutions identify each polynomial.
    for i in range(-2, 3):
        x = F(i, 2)
        q = (1+4*x*x)/5
        assert chebyshev(A, x) == x*(x+1)/2
        assert chebyshev(B, x) == x*x
        assert chebyshev(M, x) == (x*x+3*x**4)/4
        assert chebyshev(P, x) == (1-x-4*x*x+28*x**3+8*x**4)/32
        assert 800*(q*q-chebyshev(P, x)) == (1-x)*(7+32*x+388*x*x-312*x**3)
        assert 800*(q*q-chebyshev(P, -x)) == 7-25*x+356*x*x+700*x**3+312*x**4
    mu = [F(comb(2*n, n), 4**n) for n in range(85)]
    a = [F(1), F(3, 5)]
    for n in range(1, 83):
        a.append((F(6, 5)*(2*n+1)*a[n]-F(2, 5)*n*a[n-1])/(2*n+2))
    for n in range(1, 84):
        direct = sum(F(1, 5**j)*mu[j]*mu[n-j] for j in range(n+1))
        moment = sum(comb(n, j)*F(4**j, 5**n)*mu[j] for j in range(n+1))
        assert direct == moment == a[n]
        I = (15*a[n]+a[n-1])/16
        ratio = F(7, 8)*I/mu[n+1]
        if n >= 3:
            assert ratio < prev
        if n in (26, 27):
            print("g", n+1, "envelope ratio", ratio, float(ratio))
        assert (ratio < 1) == (n >= 27)
        prev = ratio


if __name__ == "__main__":
    chains()
    ranges()
    character()
