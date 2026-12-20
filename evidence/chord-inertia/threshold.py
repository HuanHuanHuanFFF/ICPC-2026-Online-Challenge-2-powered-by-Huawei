"""Independent integer certificates for the 59/60 boundary."""
import json
from collections import Counter
from fractions import Fraction as F
from itertools import combinations


def bounds():
    certificates = []
    for minimum_w, maximum_w, offset in [(60, 61, F(5, 4)), (62, 64, F(1)), (65, None, F(0))]:
        h = 1 + F(9999, minimum_w)
        if maximum_w:
            assert offset ** 3 <= 2 * F(60, maximum_w)
        else:
            assert offset == 0
        lower = (18 + offset) ** 3 / 4
        assert 2 * lower ** 2 >= h ** 3
        start = str(lower)
        for _ in range(11):
            assert lower + h / 2 < h ** 2
            lower = h / 2 + (lower + h / 2) / (1 - (lower + h / 2) / h ** 2)
        assert lower > 2 * h ** 2
        certificates.append(dict(price_low=minimum_w, price_high=maximum_w, H=str(h),
                                 xi=str(offset), q19=start, q30=str(lower),
                                 floor_thousandths=1000 * lower // (h * h)))
    return certificates


def short_intervals():
    result = []
    for lo, hi, xi, start, end in [(250, 255, F(5, 4), 9, 14),
                                   (256, 279, F(1), 9, 14),
                                   (280, None, F(0), 10, 15)]:
        h = 1 + F(9999, lo)
        assert xi == 0 or xi ** 3 <= 2 * F(250, hi)
        q = (start - 1 + xi) ** 3 / 4
        assert 2 * q * q >= h ** 3
        for _ in range(start, end):
            assert q + h / 2 < h ** 2
            q = h / 2 + (q + h / 2) / (1 - (q + h / 2) / h ** 2)
        if end == 14:
            assert q + h / 2 > h ** 2
        else:
            assert q > 2 * h ** 2
        result.append(dict(lo=lo, hi=hi, xi=str(xi), start=start, end=end,
                           H=str(h), q=str(q)))
    return result


def make(m):
    delta = [min(9999, max(1, round(m * (F((10 * min(i, m + 1 - i) + 3) ** 2, 200) - 1))))
             for i in range(1, m + 1)]
    s = [0, 3 * m]
    for i in range(1, m // 2):
        numerator = (m + delta[i - 1] + delta[i]) * s[i] - (m + delta[i]) * s[i - 1] - 1
        s.append(numerator // (m + delta[i - 1]))
    s += s[::-1] if m % 2 else s[-2::-1]
    a = [(4 * m, 1)] + [(0, 1)] * (m - 1)
    b = [(o + 4 * d + s[i] - s[i + 1], 1 + d) for i, ((o, _), d) in enumerate(zip(a, delta))]
    return a, b, delta, s


def inspect(m, counts):
    left, right, delta, s = make(m)
    assert len(s) == m + 1
    assert 2 * m <= 500
    assert all(0 <= o <= 50000 and 1 <= p <= 10000 for o, p in left + right)

    def raw(mask):
        # Each task index is used once. Original count, output price and
        # capability are 1, full windows, no precedence edges, zero S and R.
        tasks = left + right
        order = list(range(2 * m))
        for i in range(m):
            if mask >> i & 1:
                order[i], order[m + i] = order[m + i], order[i]
        assert sorted(order) == list(range(2 * m))
        tokens, fee = 1, 0
        for i in order:
            o, p = tasks[i]
            fee += tokens * p + o
            tokens += o
        counts["direct_costs"] += 1
        return fee

    prefix = [(1 << i) - 1 for i in range(m + 1)]
    budget = raw(0)
    assert 1 <= budget <= 10 ** 15
    slack = [budget - raw(x) for x in prefix]
    assert slack == [m * v for v in s]
    assert min(slack) == 0 and slack[-1] == 0
    gaps = [raw(prefix[i - 1] | (1 << i)) - budget for i in range(1, m)]
    assert (min(gaps) > 0) == (m <= 59), (m, gaps)
    if m <= 14:
        assert [x for x in range(1 << m) if raw(x) <= budget] == prefix
        counts["exhaustive_orders"] += 1 << m
    if m <= 59:
        # Direct checks of all cross terms and all intervals used in the proof.
        ds = [(b[0] - a[0], b[1] - a[1]) for a, b in zip(left, right)]
        for u, v in combinations(ds, 2):
            assert u[0] * v[1] < u[1] * v[0]
            counts["strict_negative_mixed_terms"] += 1
        csum = [0]
        for v in delta:
            csum.append(csum[-1] + v)
        for i, j, k in combinations(range(m + 1), 3):
            psi = ((m + csum[k] - csum[j]) * (s[j] - s[i])
                   - (m + csum[j] - csum[i]) * (s[k] - s[j]) - m * s[j])
            assert psi > 0, (m, i, j, k)
            if i + 1 == j == k - 1:
                assert psi == gaps[j - 1]
            counts["positive_triples"] += 1
    record = dict(m=m, budget=budget, min_gap=min(gaps), k=1 + gaps.index(min(gaps)))
    if m >= 59:
        record.update(left=left, right=right, slack=slack, neighboring_gaps=gaps)
    return record


def main():
    counts = Counter()
    rows = [inspect(m, counts) for m in range(2, 61)]
    print(json.dumps(dict(upper=bounds(), counts=counts, constructed=rows,
                          short_intervals=short_intervals()),
                     sort_keys=True, indent=2))


if __name__ == "__main__":
    main()
