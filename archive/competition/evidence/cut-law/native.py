"""Direct CF2291A readings on supplied words. No cut recurrences or mask rules."""

from decimal import Decimal, localcontext
from functools import cache


@cache
def words(n):
    base = tuple(range(n))
    rotations = tuple(base[k:] + base[:k] for k in range(n))
    return rotations + tuple(tuple(reversed(w)) for w in rotations)


@cache
def seats(n):
    return tuple(tuple(w.index(j) + 1 for j in range(n)) for w in words(n))


def fee(word, jobs, initial=1):
    # Job triples are (O, input p, output q), indexed from zero.
    total = 0
    tokens = initial
    for j in word:
        output, p, q = jobs[j]
        total += p * tokens + q * output
        tokens += output
    return total


def validate(jobs, budget, windows, edges, initial=1):
    n = len(jobs)
    assert 1 <= n <= 500 and 1 <= budget <= 10**15 and 1 <= initial <= 200000
    assert all(0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= q <= 10000
               for o, p, q in jobs)
    assert len(windows) == n and all(1 <= l <= r <= n for l, r in windows)
    assert len(edges) == len(set(edges)) <= 5000
    assert all(0 <= u < n and 0 <= v < n and u != v for u, v in edges)
    # A nonempty output mask independently witnesses acyclicity and feasibility.


def direct_mask(jobs, budget, windows, edges=(), initial=1):
    validate(jobs, budget, windows, edges, initial)
    n = len(jobs)
    mask = 0
    for bit, (w, pos) in enumerate(zip(words(n), seats(n))):
        if all(pos[u] < pos[v] for u, v in edges) and all(
                l <= pos[j] <= r for j, (l, r) in enumerate(windows)):
            if fee(w, jobs, initial) <= budget:
                mask |= 1 << bit
    return mask


@cache
def exp_negative(a, b):
    with localcontext() as ctx:
        ctx.prec = 80
        return (-Decimal(a) / b).exp()


def validate_tables(jobs, budget, windows, edges, initial, quality, gain, risk):
    validate(jobs, budget, windows, edges, initial)
    n = len(jobs)
    assert len(quality) == n
    assert all(0 <= q <= 100000 for q in quality)
    assert all(i != j and 0 <= i < n and 0 <= j < n and 0 <= s <= 100000
               for (i, j), s in gain.items())
    assert all(i != j and 0 <= i < n and 0 <= j < n and 0 <= r <= 1000
               for (i, j), r in risk.items())


def read(word, jobs, budget, windows, edges, initial, quality, gain, risk):
    """Read one word after validate_tables, at 80-digit precision."""
    n = len(jobs)
    assert sorted(word) == list(range(n))
    pos = [0] * n
    for k, j in enumerate(word, 1):
        pos[j] = k
    precedence = all(pos[u] < pos[v] for u, v in edges)
    window = all(l <= pos[j] <= r for j, (l, r) in enumerate(windows))
    cost = fee(word, jobs, initial)
    valid = precedence and window and cost <= budget
    g = sum(gain.get(pair, 0) for pair in zip(word, word[1:]))
    e = sum(risk.get(pair, 0) for pair in zip(word, word[1:]))
    q = sum(quality)
    u = q + 100000 * (n - 1)
    with localcontext() as ctx:
        ctx.prec = 80
        factor = Decimal(q + g) / u if u else Decimal(1)
        raw = 100 * factor * exp_negative(cost, budget) * exp_negative(e, 500000)
    return dict(cost=cost, gain=g, risk=e, precedence=precedence, window=window,
                valid=valid, score=raw if valid else Decimal(0))
