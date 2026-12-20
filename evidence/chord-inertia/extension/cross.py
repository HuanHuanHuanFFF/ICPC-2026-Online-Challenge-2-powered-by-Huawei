"""Independent checks on alternating threshold arrays and final count recurrences."""
import csv
import io
import json
from collections import defaultdict
from fractions import Fraction as F
from math import comb


def derivative_bound(cuts, h, offset):
    """Return an upper bound on w_k w_{k+1} p_k / g_k from one end."""
    k = cuts // 2
    lower = 0
    for step in range(1, k + 1):
        lower = max(lower, (offset + step - 1) ** 3 / 4)
        u, v = h[(step - 1) % 2], h[step % 2]
        rate = u * v / (lower + u / 2)
        if step == k:
            return rate
        if rate <= 1:
            return 0
        if 2 * lower * lower >= u * v * max(u, v):
            lower = v * (rate + 2 * u - 1) / (2 * (rate - 1))
        else:
            lower = 0 if not lower else 1 / (1 / lower - 1 / (u * v))
    raise AssertionError("empty grouped sequence")


def check_length(anchor, a, b, length):
    for scalar, offset in [(F(1), F(5, 4)), (F(125, 128), F(1)), (F(1, 2), F(0))]:
        h = [1 + 9999 * d * scalar / anchor for d in (a, b)]
        f = derivative_bound(length, h, offset)
        g = derivative_bound(length, h[::-1], offset)
        if length % 2 == 0:
            assert f + g <= 1
        else:
            assert max(f, g) <= 1


def recheck(csv_string, details, raw_upper):
    data = json.loads(details)
    rows_by_anchor = defaultdict(dict)
    for row in csv.DictReader(io.StringIO(csv_string)):
        rows_by_anchor[int(row["anchor"])][int(row["m"])] = row
    windows = [(int(row["first_m"]), int(row["r"])) for row in csv.DictReader(io.StringIO(raw_upper))]
    total, distinct, checked = 0, 0, 0
    for anchor, rows in rows_by_anchor.items():
        limit = max(rows)
        promised = defaultdict(lambda: defaultdict(int))
        seen = set()
        for a, b, length in data["alternating_lengths"][str(anchor)]:
            if (a, b) != (1, 1):
                check_length(anchor, a, b, length)
            else:
                assert length >= min(r + 1 for start, r in windows if start <= anchor)
            checked += 1
            # Generate chains by first step and first cut, without residues.
            triples = 0
            for first, second in sorted({(a, b), (b, a)}):
                for origin in range(second):
                    steps = (first, second)
                    cuts = [origin]
                    while cuts[-1] <= limit:
                        cuts.append(cuts[-1] + steps[(len(cuts) - 1) % 2])
                    for i in range(2, len(cuts) - 1):
                        key = tuple(cuts[i-2:i+1])
                        assert key not in seen
                        seen.add(key)
                        triples += 1
                        if (i - 1) % (length - 1) == 0:
                            promised[cuts[i]][a, b] += 1
            distinct += triples
        # Each window of disjoint interior triples forces a distinct angle.
        needed = defaultdict(int)
        spans = [0]
        words = [1]
        for n in range(1, limit + 1):
            for k, cnt in promised[n].items():
                needed[k] += cnt
            grouped = defaultdict(int)
            for (a, b), cnt in needed.items():
                grouped[a + b] = max(grouped[a + b], cnt if a == b else (cnt + 1) // 2)
            spans.append(sum(grouped.values()))
            # Layer by layer, directly charge each possible last bypass.
            uniform = 1 + spans[n] + sum((words[j] - words[j - 1]) * spans[n - j]
                                         for j in range(1, n))
            mixed = None
            if n >= 3:
                mixed = (n - 1) * min(words[i] * words[j] * words[n - i - j]
                                      for i in range(1, n - 1) for j in range(1, n - i))
            isolated_cut = max((words[i] * words[n - i] for i in range(1, n)), default=1)
            words.append(max(isolated_cut, min(uniform, mixed or uniform)))
            if n in rows:
                expected = rows[n]
                assert int(expected["spans"]) == spans[n]
                assert int(expected["corners"]) == n + 1 + min(n - 2, sum(needed.values()))
                assert int(expected["prefix_words"]) == uniform
                assert int(expected["mixed_words"]) == mixed
                assert int(expected["words"]) == words[-1]
                total += 1
    ball = sum(comb(250, k) - 4 * comb(249, k - 1) for k in range(1, 63)) + 1
    assert ball == data["quarter_layers"]
    return dict(rows=total, limits=checked, triple_positions=distinct, quarter_layers=ball)
