"""Exact rational certificates on grouped consecutive transpositions."""
import csv
import io
import json
from fractions import Fraction as F
from math import comb, factorial
from window import radius


def alternating(h1, h2, xi):
    """Forbidden chain length for both possible alternating start parities."""
    # In a positive run, q_i = R_i - w_i/2. None means the next derivative
    # on that side has already been proved strictly negative.
    q = [xi ** 3 / 4] * 2
    h = h1 * h2
    hi = [h1, h2]
    for i in range(1, 251):
        z = [h / (v + c / 2) if v is not None else 0 for v, c in zip(q, hi)]
        if sum(z) <= 1:
            return 2 * i
        if max(z) <= 1:
            return 2 * i + 1
        for k in (0, 1):
            if z[k] <= 1:
                q[k] = None
                continue
            a, b = hi[k], hi[1 - k]
            v = q[k]
            cubic = (i + xi) ** 3 / 4
            if 2 * v * v >= h * max(a, b):
                next_q = b / 2 + (v + a / 2) / (1 - (v + a / 2) / h)
            else:
                next_q = v / (1 - v / h)
            q[k] = max(cubic, next_q)
        hi.reverse()
    raise AssertionError("outside the stated finite range")


def lengths(m):
    # m is a lower bound on the number of original pairs. No grouping
    # changes the fact that EACH first-segment choice pays at least m.
    caps = [(F(9999, m), F(5, 4)), (F(9999 * 125, 128 * m), F(1)),
            (F(9999, 2 * m), F(0))]
    assert F(5, 4) ** 3 == 2 * F(125, 128)
    out = {(a, b): max(alternating(1 + a * d, 1 + b * d, xi) for d, xi in caps)
           for b in range(1, 11) for a in range(1, b + 1)}
    out[1, 1] = min(out[1, 1], radius(m) + 1)
    return out


def mandatory(n, limits):
    totals, intervals = {}, {}
    for (a, b), length in limits.items():
        span = a + b
        # Distinct alternating paths on cuts 0..n. If a=b, the two
        # orientations yield the same arithmetic progression.
        total = 0
        for r in range(a if a == b else span):
            count1 = 1 + (n - r) // span
            count2 = 1 + (n - (r + a) % span) // span
            total += max(0, (count1 + count2 - 2) // (length - 1))
        if total:
            totals[a, b] = total
            need = total if a == b else (total + 1) // 2
            intervals[span] = max(intervals.get(span, 0), need)
    return totals, intervals


def universal(limit, limits):
    # R[j] counts a lower bound on shortest words in j active coordinates.
    # F[j] is the guaranteed number of distinct prefix-bypassing intervals
    # conditional on all prefixes being within budget.
    r, f, cheapest_pair = [1], [0], [None, None]
    rows = []
    for n in range(1, limit + 1):
        angles, spans = mandatory(n, limits)
        f.append(sum(spans.values()))
        assert f[n] >= f[n - 1]
        uniform = 1 + sum(r[i] * (f[n - i] - f[n - i - 1]) for i in range(n))
        cut = max((r[i] * r[n - i] for i in range(1, n)), default=1)
        if n >= 2:
            cheapest_pair.append(min(r[i] * r[n - i] for i in range(1, n)))
        if n >= 3:
            mixed = (n - 1) * min(r[i] * cheapest_pair[n - i] for i in range(1, n - 1))
            bound = max(cut, min(uniform, mixed))
        else:
            mixed, bound = None, max(cut, uniform)
        assert bound >= r[-1]
        r.append(bound)
        extra = min(sum(angles.values()), max(n - 2, 0))
        rows.append([n, n + 1 + extra, r[n], sum(angles.values()), f[n], uniform, mixed, cut])
    return rows


def certificates():
    # Each row uses the largest listed anchor <= m. The resulting claims
    # are conservative. No monotonicity of the bound in the anchor is needed.
    anchors = [60, 70, 80, 90, 100, 125, 150, 175, 200, 225, 250, 251]
    out, tables = [], {}
    for anchor, following in zip(anchors, anchors[1:]):
        limits = lengths(anchor)
        tables[anchor] = [[a, b, v] for (a, b), v in limits.items()]
        rows = universal(following - 1, limits)
        out.extend([[anchor] + row for row in rows[anchor - 1:]])
    assert len(out) == 191 and [row[1] for row in out] == list(range(60, 251))
    assert out[0][2:4] == [62, 2]
    assert out[-1][2] >= 382 and out[-1][3] >= 5597
    buffer = io.StringIO()
    writer = csv.writer(buffer, lineterminator="\n")
    writer.writerow(["anchor", "m", "corners", "words", "prefix_extra", "spans",
                     "prefix_words", "mixed_words", "one_cut"])
    writer.writerows(out)
    t, e = mandatory(250, limits)
    layer = sum((comb(250, k) * (250 - 4 * k) + 249) // 250 for k in range(63))
    details = dict(quarter_layers=layer, half_orders=factorial(124) ** 2,
                   alternating_lengths=tables, m250_spans=e,
                   m250_triples=[[a, b, v] for (a, b), v in t.items()])
    return buffer.getvalue(), json.dumps(details, sort_keys=True, indent=2) + "\n"


if __name__ == "__main__":
    print(certificates()[0], end="")
