"""Finite, exact certificates for all 191 maximal single-chain interval lengths."""
import csv
import io
import json
from fractions import Fraction as F
from itertools import combinations
from math import factorial

# First m for each successive maximum r=59,58,...,28. Final 251 is a sentinel.
START = (60, 62, 64, 66, 69, 71, 74, 77, 79, 82, 86, 89, 93, 97, 101, 105,
         110, 115, 120, 126, 132, 139, 146, 154, 162, 171, 181, 192, 204, 217,
         231, 247, 251)

# Half of the symmetric price increments for the tight 76-pair certificate.
D76 = (0, 108, 338, 616, 970, 1423, 1927, 2536, 3185, 3931, 4753, 5651,
       6625, 7675, 8774, 9978, 9999, 9997, 9996, 9996, 9997, 9998, 9997,
       9998, 9997, 9999, 9999)


def radius(m):
    return 59 - max(i for i, start in enumerate(START) if start <= m)


def bins(m):
    yield m, m, F(1267, 1000)
    for j in range(1, 8):
        yield m + j, m + j, None
    for j in (8, 16, 32, 64):
        yield m + j, m + 2 * j - 1, None
    yield m + 128, None, F(0)


def upper(m):
    r = radius(m)
    length = r + 1
    centre = length // 2
    result = []
    for lo, hi, offset in bins(m):
        h = 1 + F(9999, lo)
        if lo == m:
            # w_1 >= 1.  q_2 > 3/2 + sqrt(2) >= (1+offset)^3/4.
            assert ((1 + offset) ** 3 / 4 - F(3, 2)) ** 2 < 2
            first = 2
        elif hi is not None:
            # Floor cube root to 4 places using integers throughout.
            k, stop = 0, 13000
            while k + 1 < stop:
                mid = (k + stop) // 2
                if mid ** 3 * hi <= 2 * m * 10 ** 12:
                    k = mid
                else:
                    stop = mid
            assert k ** 3 * hi <= 2 * m * 10 ** 12 < (k + 1) ** 3 * hi
            offset = F(k, 10000)
            first = 1
        else:
            assert offset == 0
            first = 1
        q = (first - 1 + offset) ** 3 / 4
        branch = None
        for i in range(first, centre + 1):
            if q + h / 2 >= h ** 2 or i == centre:
                break
            if 2 * q * q >= h ** 3:
                if branch is None:
                    branch = i
                q = h / 2 + (q + h / 2) / (1 - (q + h / 2) / h ** 2)
            else:
                q = (i + offset) ** 3 / 4
        # If i<centre, the next derivative has already gone negative.
        # In odd length test the same claim at centre. In even length use
        # both sides of the central strict slope inequality.
        target = 1 if i < centre or length % 2 else 2
        scaled = (q + h / 2) / h ** 2
        assert scaled >= target, (m, r, lo, hi, i, float(scaled), target)
        result.append([m, r, lo, hi, str(offset), branch, i,
                       target, 1000000 * scaled // 1])
    return result


def construction(m, r):
    if m == 76 and r == 53:
        d = list(D76) + list(reversed(D76[:-1]))
        scale = 4 * m
    else:
        half = m in (85, 96, 246)
        shift = F(1, 4) if half else F(3, 10)
        minimum = 0 if half else 1
        d = [min(9999, max(minimum, round(m * ((min(i, r + 1 - i) + shift) ** 2 / 2 - 1))))
             for i in range(1, r + 1)]
        scale = 3 * m
    s = [0, scale]
    for i in range(1, r // 2):
        s.append(((m + d[i - 1] + d[i]) * s[i] - (m + d[i]) * s[i - 1] - 1)
                 // (m + d[i - 1]))
    s += s[::-1] if r % 2 else s[-2::-1]
    left = [(4 * m, 1)] + [(0, 1)] * (m - 1)
    right = [(o + 4 * v + s[i] - s[i + 1], 1 + v)
             for i, ((o, _), v) in enumerate(zip(left, d))] + left[r:]
    assert len(left) == len(right) == m and len(s) == r + 1
    assert all(0 <= o <= 50000 and 1 <= p <= 10000 for o, p in left + right)
    assert right[r:] == left[r:]
    return left, right, d, s


def charge(left, right, mask):
    # Each original task is used once. Initial length and output prices are 1.
    first, second = list(left), list(right)
    for i in range(len(left)):
        if mask >> i & 1:
            first[i], second[i] = second[i], first[i]
    cost, tokens = 0, 1
    for output, price in first + second:
        cost += tokens * price + output
        tokens += output
    return cost


def check_lower(m, r, central=False):
    left, right, d, s = construction(m, r)
    pre = [(1 << i) - 1 for i in range(r + 1)]
    budget = charge(left, right, 0)
    assert 1 <= budget <= 10 ** 15 and budget == charge(left, right, (1 << m) - 1)
    g = [budget - charge(left, right, mask) for mask in pre]
    assert g == [m * y for y in s] and min(g) == 0
    adjacent = [charge(left, right, pre[i - 1] | (1 << i)) - budget for i in range(1, r)]
    diffs = [(b[0] - a[0], b[1] - a[1]) for a, b in zip(left[:r], right[:r])]
    mixed = [u * y - v * x for (u, v), (x, y) in combinations(diffs, 2)]
    assert max(mixed) <= 0
    w = [0]
    for value in d:
        w.append(w[-1] + value)
    bad = []
    count = 0
    for i, j, k in combinations(range(r + 1), 3):
        psi = ((m + w[k] - w[j]) * (s[j] - s[i])
               - (m + w[j] - w[i]) * (s[k] - s[j]) - g[j])
        count += 1
        if central:
            mask = pre[i] | (pre[k] ^ pre[j])
            assert charge(left, right, mask) - budget == psi
        if i == j - 1 and k == j + 1:
            assert psi == adjacent[j - 1]
        if psi <= 0:
            bad.append([i, j, k, psi])
    if not central:
        assert not bad and min(adjacent) > 0, (m, r, bad[:1])
        return [m, r, budget, min(adjacent), max(mixed), count,
                max(o for o, p in right), max(p for o, p in right)]
    assert m == r and m in (60, 61)
    assert [tuple(t[:3]) for t in bad] == list(combinations(range(29, m - 28), 3))
    # At most one bad triple can occur, because two consecutive runs of
    # 0s followed by 1s would require at least 4 positions between endpoints.
    floor = min(min(g[i], g[k]) + gap for i, j, k, gap in bad)
    assert floor > 0
    for i, j, k, gap in bad:
        # Include a neighboring nonempty 01 group if available.
        if i >= 2:
            earlier = (pre[i - 2] | (1 << (i - 1))) | (pre[k] ^ pre[j])
            assert charge(left, right, earlier) > budget
        if k + 2 <= m:
            later = pre[i] | (pre[k] ^ pre[j]) | (1 << (k + 1))
            assert charge(left, right, later) > budget
    allowed = set(pre) | {pre[i] | (pre[k] ^ pre[j]) for i, j, k, _ in bad}
    ways = {0: 1}
    for mask in sorted(allowed - {0}):
        ways[mask] = sum(ways.get(mask ^ (1 << i), 0) for i in range(m) if mask >> i & 1)
    assert len(allowed) == m + 1 + len(bad)
    assert ways[pre[-1]] == factorial(m - 58)
    return dict(m=m, price_limit=budget, bad=bad, max_mixed=max(mixed),
                neighboring_margin=floor, triples=count, corners=len(allowed),
                shortest_words=ways[pre[-1]])


def csv_text(header, rows):
    stream = io.StringIO()
    writer = csv.writer(stream, lineterminator="\n")
    writer.writerow(header.split())
    writer.writerows(rows)
    return stream.getvalue()


def certificates():
    bounds = [row for start in START[:-1] for row in upper(start)]
    lower = [check_lower(m, radius(m)) for m in range(60, 251)]
    central = [check_lower(m, m, True) for m in (60, 61)]
    return {
        "upper.csv": csv_text("first_m r W_lo W_hi offset rational_from final_i target floor_ratio_1e6", bounds),
        "window.csv": csv_text("m r budget min_adjacent max_mixed triples max_right_output max_right_price", lower),
        "central.json": json.dumps(central, indent=2) + "\n",
    }


if __name__ == "__main__":
    print(certificates()["central.json"], end="")
