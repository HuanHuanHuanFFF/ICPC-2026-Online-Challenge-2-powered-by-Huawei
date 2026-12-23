"""All finite arithmetic for distance.md, with two evaluations of each certificate."""

from fractions import Fraction as F
from math import comb


def volume(n, r):
    value = term = 1
    for j in range(1, r + 1):
        term = term * (n + 1 - j) // j
        value += term
    return value


def diagonal(d, b, k):
    p, q = 1, d
    for _ in range(1, k):
        p, q = q, 2 * d * q - b**2 * p
    return q


def certificate(t, h, k):
    assert h >= 4 and t >= 3 * h + 2
    m = 4 * t - 4 - h
    b, d = 2 * h - 8, m - h + 4
    assert 1 <= k <= m
    R = volume(m, k)
    W = volume(t, h - 4)
    Q = diagonal(d, b, k)
    e = b ** (2 * k)
    return (1 << t) * (Q * Q - R * e) > 2 * W * R * (Q * Q - e)


def independent(t, h, k):
    # Evaluate Re[(d + sqrt(d^2 - b^2))^k] in the quadratic algebra,
    # and use direct sums of binomial coefficients.
    m = 4 * t - 4 - h
    b = 2 * (h - 4)
    d = 4 * t - 2 * h
    W = sum(comb(t, i) for i in range(h - 3))
    R = sum(comb(m, i) for i in range(k + 1))
    Q = sum(comb(k, 2 * j) * d ** (k - 2 * j) * (d * d - b * b) ** j
            for j in range(k // 2 + 1))
    assert Q == diagonal(d, b, k)
    assert R == volume(m, k) and W == volume(t, h - 4)
    # The lower bound for N violates the trace inequality even at equality.
    assert Q**2 * (2**t - 2 * W * R) > R * (2**t - 2 * W) * b ** (2 * k)


def large():
    s, v, r, g = F(87, 10000), F("1.65"), F("1.05125"), F("17.94")
    u = s / (1 - s)
    assert (F(5, 4) ** 5) * 4 < v**5
    assert (1 + u)**10000 < r**10000 * u**87
    assert 1 / u < 114
    assert (g - 9)**2 < 80 and 1 / u < g**2
    assert (r * F("1.0002"))**10000 < g**174
    assert 4 / F("1.0002")**9496 < F("0.61")
    assert (v / 2)**5 * r**19 < F("0.998")**5
    assert F("0.998")**2500 < F("0.01")
    print("tail inequalities verified with exact rational powers")


def main():
    large()
    for t in range(2, 2500):
        h = t // 5
        m = 4 * t - 4 - h
        assert t >= 3 * h + 2 and m >= 2 * t
        if h >= 4:
            k = (87 * m + 9999) // 10000
            assert certificate(t, h, k)
            independent(t, h, k)
    print("floor(t/5) checked 2..2499 including 2480 trace certificates")
    print("t m h k   (k=0 means h<4)")
    for t in range(2, 71):
        best, deg = 0, 0
        for h in range((t - 2) // 3 + 1):
            if h < 4:
                best = h
                continue
            for k in range(1, 7):
                if certificate(t, h, k):
                    best, deg = h, k
                    independent(t, h, k)
                    break
        assert best >= t // 5
        print(t, 4 * t - 4 - best, best, deg)


if __name__ == "__main__":
    main()
