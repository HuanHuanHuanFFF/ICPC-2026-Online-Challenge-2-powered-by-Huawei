"""Exact finite incidence ranks, using only words in the fixed given-routes panel."""
from collections import defaultdict
from fractions import Fraction
from math import gcd, lcm


def dependencies(vectors, n):
    """Integer row operations and rational back substitution on the given columns."""
    pivots = {}
    for row in vectors:
        for i in range(n):
            if not row[i]:
                continue
            if i not in pivots:
                pivots[i] = row
                break
            p = pivots[i]
            row = [v * p[i] - row[i] * w for v, w in zip(row, p)]
            div = gcd(*row)
            if div:
                row = [x // div for x in row]
        if len(pivots) == n:
            return []
    null = []
    for j in range(n):
        if j in pivots:
            continue
        v = [Fraction(i == j) for i in range(n)]
        for i in sorted(pivots, reverse=True):
            p = pivots[i]
            v[i] = -sum((v[t] * p[t] for t in range(i+1, n)), Fraction(0)) / p[i]
        scale = lcm(*(x.denominator for x in v))
        null.append([int(x * scale) for x in v])
    if any(sum(i*j for i,j in zip(row,v)) for row in vectors for v in null):
        raise ArithmeticError("invalid null vector")
    return null


def incidence(masks, n, costs=None):
    full = (1 << n) - 1
    # Given the total weight, an event and its complement impose the same condition.
    patterns = sorted({min(m, m ^ full) for m in masks} - {0})
    rows = [[1] * n] + [[(m >> i) & 1 for i in range(n)] for m in patterns]
    if costs is not None:
        rows.append(costs)
    return dependencies(rows, n)


def window_rank(words, width):
    n = len(words)
    if not width:
        return 1
    masks = set()
    for j in range(len(words[0]) - width + 1):
        seen = defaultdict(int)
        for i, word in enumerate(words):
            seen[word[j:j+width]] |= 1 << i
        masks.update(seen.values())
    return n - len(incidence(masks, n))


def measure(case):
    labels = {}
    for label, word in case.routes.items():
        labels.setdefault(word, label)
    words = list(labels)
    n = len(words)
    edges = defaultdict(int)
    costs = []
    for i, word in enumerate(words):
        result = case.graph.judge(word)
        if not result.legal:
            raise ValueError("invalid word")
        costs.append(result.C)
        for edge in zip(word, word[1:]):
            edges[edge] |= 1 << i
    first = [mask for mask in edges.values() if mask & 1]
    all_edges = incidence(edges.values(), n)
    with_cost = incidence(edges.values(), n, costs)
    width_one = window_rank(words, 1)
    lo, hi = (0, 1) if width_one == n else (1, case.graph.n)
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if window_rank(words, mid) == n:
            hi = mid
        else:
            lo = mid
    prev, now = window_rank(words, hi - 1), window_rank(words, hi)
    if not prev < now == n:
        raise ArithmeticError("minimal width test")
    def sparse(basis):
        return [{label: val for label, val in zip(labels.values(), v) if val} for v in basis]
    return dict(case=case.name, pool=n, distinct_arcs=len(edges),
                first_rank=n-len(incidence(first, n)), arc_rank=n-len(all_edges),
                arc_fee_rank=n-len(with_cost), arc_dependencies=sparse(all_edges),
                arc_fee_dependencies=sparse(with_cost), slot_rank=width_one,
                min_width=hi, rank_at_previous_width=prev, rank_at_width=now)
