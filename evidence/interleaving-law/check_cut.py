"""Finite tests of the lower and upper estimates used after a hard cutoff."""

from collections import Counter
from fractions import Fraction as F
from json import dumps
from math import comb, prod

from check_geometry import columns, complement
from check_words import area, switches, words
from laws import unexplained


def lower(paths, width):
    by_composition = Counter()
    for w in paths:
        blocks = tuple(w[i:i+width] for i in range(0, len(w), width))
        by_composition[tuple((s.count('A'), s.count('B')) for s in blocks)] += 1
    bound, partial = F(0), 0
    for counts, valid in by_composition.items():
        sizes = [comb(a + b, a) for a, b in counts]
        whole = prod(sizes)
        dimension = (1 + sum(x - 1 for x in sizes) +
                     sum((x - 1) * (y - 1) for x, y in zip(sizes, sizes[1:])))
        assert valid <= whole and dimension <= whole
        surviving = max(0, whole - (whole - valid) * dimension)
        local = sum(unexplained(a, b) for a, b in counts)
        bound += surviving * local
        partial += int(valid < whole and surviving > 0 and local > 0)
    return bound / len(paths), partial


def upper(paths):
    """The upper test works for arbitrary p_i. Use exact observed proportions."""
    n = len(paths[0])
    p = [F(col.count('A'), len(paths)) for col in zip(*paths)]
    z = []
    for word in paths:
        eta = [(s == 'A') - q for s, q in zip(word, p)]
        z.append(-2 * sum(a * b for a, b in zip(eta, eta[1:])))
    return sum(v * v for v in z) / len(z) - (sum(z) / len(z)) ** 2


def tests():
    rows = []
    for a, b in ((2, 2), (3, 3), (4, 4), (4, 5), (5, 5), (6, 6)):
        all_words = [(w, area(w)) for w in words(a, b)]
        for k in range(a * b // 2 + 1):
            paths = [w for w, i in all_words if i <= k]
            _, _, cols = columns(paths, a, b)
            t = [switches(w) for w in paths]
            var = F(sum(x * x for x in t), len(t)) - F(sum(t), len(t)) ** 2
            _, (truth,) = complement(cols, [t])
            low, partial = lower(paths, 4)
            high = upper(paths)
            assert low <= truth <= min(var, high)
            rows.append(dict(a=a, b=b, k=k, count=len(t), var=str(var), residual=str(truth),
                             upper=str(high), lower=str(low), partial=partial))
    assert any(x['partial'] for x in rows)
    return rows


if __name__ == '__main__':
    print(dumps(tests(), indent=2))
