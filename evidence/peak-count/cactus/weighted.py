"""Integer checks of the central-layer pairing and the endpoint-square bounds."""
from collections import Counter
from decimal import Decimal as D, localcontext
from itertools import product
from math import comb
import json


def choose(n, k):
    return 0 if k < 0 or k > n else comb(n, k)


def width(m, length):
    return max(sum(choose(m, r - j) for j in range(length)) for r in range(m + length))


def main():
    counts = Counter()
    for a in range(2, 251, 2):
        s = a // 2
        b, c = comb(a, s), comb(a, s-1)
        for d in range(0, a + 1, 2):
            lower = [comb(d, j) * choose(a-d, s-1-j) for j in range(d+1)]
            middle = [comb(d, j) * choose(a-d, s-j) for j in range(d+1)]
            middle[d//2] -= b-c
            assert sum(lower) == sum(middle) == c and min(middle) >= 0
            diff = 0
            for x, y in zip(lower, middle):
                diff += x-y
                assert 0 <= diff <= x
                counts["nonnegative_transports"] += 1
            counts["layer_pairs"] += 1
        if a >= 4:
            cap = max(width(a-2, 4), width(a-2, 2)+width(a-2, 1))
            assert (b - cap)*(a+2) >= b
            counts["path_square_bounds"] += 1
        if a >= 6:
            cap = max(width(a-1, 4), width(a-1, 2)+width(a-1, 1))
            assert b + c - cap >= b - c
            counts["cycle_square_bounds"] += 1
    # For a=4 the two trigger labels on each vertex need not be tied.
    # Only their xor enters the condition for an unpaired class.
    for pattern in product((0, 1), repeat=9):
        need = [pattern[(z+2) % 9] ^ pattern[(z+6) % 9] for z in range(9)]
        assert 0 in need
        counts["nine_cycle_label_sets"] += 1
    for a in (4, 6, 8):
        # Each input occurrence can require either of two values. Its
        # exclusive-or signature lets us normalize the first occurrence.
        for chi in product((0, 1), repeat=a//2):
            failures = 0
            endpoint = 0
            for bits in product((0, 1), repeat=a//2):
                d = [bits[0]]
                for j in range(1, len(bits)):
                    d.append((bits[j-1] ^ chi[j-1]) + bits[j])
                d.append(bits[-1] ^ chi[-1])
                failures += all(t == 1 for t in d)
                endpoint += d[0] == 0
            assert failures <= 1 and 2 * endpoint == 1 << (a//2)
            counts["paired_or_checks"] += 1
    with localcontext() as context:
        context.prec = 70
        t = D("0.002")
        z = D("0.001998")
        low = 1 + t + t*t/2 + t**3/6
        s = 3*t
        high = 1 + s + s*s/2 + s**3/6 + s**4/(24*(1-s))
        assert (1-z)*low > 1
        assert 1+z > (1-2*z)*high
        log_gap = D(".213")**2/(2*D("250.213")**2) - D(".187")**2/(2*D("249.813")**2)
        point_gap = log_gap*D(100*249)/50150*(-D(2)).exp()
        assert point_gap > D("0.0000000001")
    print(json.dumps(dict(counts=counts, point_gap_lower=str(point_gap), log_gap_lower=str(log_gap)),
                     sort_keys=True, indent=2))


if __name__ == "__main__":
    main()
