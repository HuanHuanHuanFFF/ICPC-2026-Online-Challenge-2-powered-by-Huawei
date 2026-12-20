"""Original local-letter readback of the three-special polynomial and finite certificates."""
from collections import Counter
from fractions import Fraction as F
from itertools import product
import gzip
import json
from math import comb, factorial, prod
from pathlib import Path
from two import local, verify, binom


def algebra(mixed, r, small):
    cells = local((1, 1, -1 if mixed else 1, 0))
    _, weight, level, _ = cells
    center = 4 if mixed else 3
    baseline = sum(q*binom(r, center-level[w]) for w, q in weight.items())
    excess = baseline - 16*binom(r+4, 0)
    B, D, E = (binom(r, i) for i in range(3))
    if mixed:
        widths = [binom(r, j) for j in range(6)]
        if small:
            assert r == 3 and min(8*B+53*D+18*E, 24*B+36*D+18*E) > excess
            return widths + widths[:3]
        gamma = 8*B+52*D+18*E
        assert gamma < 8*B+53*D+18*E and gamma < 24*B+36*D+18*E
        amount = F(101*excess, 100*gamma)
        scale = F(100*(78*r*r+110*r+16)*prod(r+i for i in range(1, 6)), B)
        marks = (B, D, E)
    else:
        widths = [binom(r, j) for j in range(7)]
        gamma = 58*B+26*D
        assert 60*B+24*D > gamma
        amount = F(71*excess, 70*gamma)
        scale = 70*gamma if small else F(70*(84*r+58)*prod(r+i for i in range(1, 7)), B)
        marks = (B, D)
    assert 0 < amount <= 1
    return [scale*w for w in widths]+[scale*amount*q for q in marks]


def panels(mixed):
    small = (3,) if mixed else (1, 2, 3, 4)
    for r in small:
        yield algebra(mixed, r, True)
    start = 4 if mixed else 5
    samples = [algebra(mixed, start+i, False) for i in range(8)]
    # The degree is at most seven. Interpolate at eight consecutive integers.
    coefficients = [[F(0) for _ in range(9)] for _ in range(8)]
    basis = [1]
    for k in range(8):
        for j, factor in enumerate(basis):
            for i in range(9):
                coefficients[j][i] += samples[0][i]*F(factor, factorial(k))
        samples = [[b-a for a, b in zip(x, y)] for x, y in zip(samples, samples[1:])]
        basis = [a-k*b for a, b in zip([0]+basis, basis+[0])]
    split = 6 if mixed else 7
    for row in coefficients:
        assert all(v.denominator == 1 and v >= 0 for v in row)
        assert row[0] >= row[split]
        yield list(map(int, row))
    for n in (19, 36, 79, 205):
        assert algebra(mixed, n, False) == [
            sum((n-start)**j * v[i] for j, v in enumerate(coefficients)) for i in range(9)]
    print("mixed", mixed, "constant normalization", int(coefficients[0][0]),
          "horizontal mass", int(coefficients[0][split]))


def terms(word, signs, excluded):
    result = Counter()
    for j, (char, sign) in enumerate(zip(word, signs)):
        if j == excluded:
            continue
        if char in "HE":
            result["v", j] -= sign
        if char == "E":
            result["u", j] += sign
        if char == "L":
            result["s", j] += sign
        if char in "MQ":
            result["d", j] += 1
        if char == "Q":
            result["e", j] += 1
    return result


def check_edge(low, high, signs, pivot, plus, minus):
    x, y = low[pivot], high[pivot]
    if signs[pivot] == -1:
        x, y = y, x
    assert x+y in ("HE", "EL", "PM", "MQ")
    difference = terms(high, signs, pivot)
    difference.subtract(terms(low, signs, pivot))
    difference[plus] -= 1
    difference.update(minus)
    assert all(v == 0 for v in difference.values())


def comparisons(signs, witness, level, center, values):
    mixed = signs[2] < 0
    low = ["H" if sign == 1 else "E" for sign in signs[:3]]
    high = ["E" if sign == 1 else "H" for sign in signs[:3]]
    for i in range(3):
        other = [j for j in range(3) if j != i]
        two = [("u", j) for j in other]
        for h in (0, 1):
            bottom, top = "PMQ"[h:h+2]
            inc = ("d" if h == 0 else "e", 3)
            first, last = ("D", "L") if signs[i] == 1 else ("L", "D")
            x, y = high.copy()+[bottom], low.copy()+[top]
            x[i], y[i] = first, last
            check_edge(x, y, signs, 3, ("s", i), two)
            a = "".join(x)
            yield a, "".join(y), 18*values[abs(level[a]-center)]
            if h == int(mixed):
                for j in other:
                    k = sum(other)-j
                    u, v = x.copy(), y.copy()
                    u[j], v[j] = low[j], high[j]
                    u[3], v[3] = top, bottom
                    check_edge(u, v, signs, j, ("s", i), [("u", k), inc])
                    amount = (9 if witness < 0 else 6) if mixed else (14 if witness < 0 else 9)
                    a = "".join(u)
                    yield a, "".join(v), amount*values[abs(level[a]-center)]
                if not mixed or i == 2:
                    u, v = x.copy(), y.copy()
                    u[i], v[i] = ("E", "L") if signs[i] == 1 else ("L", "E")
                    check_edge(u, v, signs, i, inc, two)
                    amount = 18 if witness < 0 else 6 if mixed else 9
                    a = "".join(u)
                    yield a, "".join(v), amount*values[abs(level[a]-center)]
            x[i], y[i] = low[i], high[i]
            amount = 0
            if witness == i and (h or mixed and i < 2):
                check_edge(x, y, signs, 3, ("u", i), two)
                amount = 54 if h else 6
            if mixed and i < 2 and h:
                check_edge(x, y, signs, i, inc, two)
                if witness != i:
                    amount = 18 if witness < 0 else 6
            if amount:
                a = "".join(x)
                yield a, "".join(y), amount*values[abs(level[a]-center)]


def extra(n, mask, signs, levels, mass):
    # Columns C, X, Y. Keep the local rank shift visible in the literal three/five rows.
    blocks = [
        (("EHMP", "HEQM"), ("ELQM", "HDMQ"), ("DHPM", "LEMP")),
        (("EHPM", "HEMQ"), ("ELMQ", "HDQM"), ("DHMP", "LEPM")),
        (("EHPP", "HEMM"), ("ELMM", "HDPQ"), ("DHMM", "LEQP")),
        (("EHMM", "HEQQ"), ("ELQP", "HDMM"), ("DHPQ", "LEMM")),
    ]
    for i, options in enumerate(blocks):
        first, second = (3, 2) if i == 1 else (2, 3)
        step = {first: ("e" if i in (0, 1, 3) else "d", first),
                second: ("e" if i == 3 else "d", second)}
        for t, (u, v) in enumerate(options):
            if bool(mask >> i & 1) != (t == 0):
                continue
            if t == 0:
                check_edge(u, v, signs, first, step[second], [("u", 0), ("u", 1)])
                check_edge(u, v, signs, second, step[first], [("u", 0), ("u", 1)])
            else:
                pivot, dec = (second, first) if t == 1 else (first, second)
                check_edge(u, v, signs, pivot, ("s", int(t == 1)), [("u", int(t != 1)), step[dec]])
            expected = ((96, 96, 12, 24) if n == 5 else (288, 288, 72, 72))[i]*(3 if t == 0 else 1)
            actual = 0
            for letter in "HEDL":
                a, b = u+letter, v+letter
                scale = mass[abs(5-levels[a])]
                if scale == 0:
                    continue
                if n == 5 and i >= 2:
                    if i == 3 and t == 1:
                        alt_a, alt_b = a[:2]+a[3]+a[2]+a[4], b[:2]+b[3]+b[2]+b[4]
                        check_edge(alt_a, alt_b, signs, 2, ("s", 1), [("u", 0), ("e", 3)])
                        yield alt_a, alt_b, 12
                        actual += 12
                        weight = 12
                    else:
                        weight = (12 if i == 2 else 24)*(3 if t == 0 else 1)
                else:
                    weight = (3 if letter in "HE" else 1)*(24 if i < 2 else 12)*(3 if t == 0 else 1)
                    if n == 6 and i >= 2 and letter == "H" and levels[a] == 5:
                        weight //= 3
                actual += weight*scale
                yield a, b, weight*scale
            assert actual == expected


def main():
    rows = json.loads(gzip.decompress(Path(__file__).with_name("three.json.gz").read_bytes()))
    it = iter(rows)
    size = 0
    for mixed in (False, True):
        center = 4 if mixed else 3
        d = 6 if mixed else 7
        signs = (1, 1, -1 if mixed else 1, 0)
        cells = local(signs)
        for values, witness, side in product(panels(mixed), range(-1, 3), (-1, 1)):
            marked = comparisons(signs, witness, cells[2], center, values[d:])
            size += verify(it, cells, center, side, values[:d], marked)
    signs = (1, -1, 0, 0, 1)
    cells = local(signs)
    for n, mask, side in product((5, 6), range(16), (-1, 1)):
        values = [binom(n-5, i) for i in range(7)]
        marked = extra(n, mask, signs, cells[2], values)
        size += verify(it, cells, 5, side, values, marked)
    assert next(it, None) is None
    print("tables", len(rows), "integer shipments", size)
    for m, h in enumerate((6, 3, 2, 0, 0, 0, 0)):
        assert 14*3*m+18*h >= 96
        assert 3*m+2*h >= 9 and 3*m+h >= 6
    print("mixed g=5,6 excess vs deduction per exterior face", (224, 228), (672, 720))


if __name__ == "__main__":
    main()
