"""Emit the finite checks as reproducible JSON with exact integer raw totals."""

from fractions import Fraction as F
from json import dumps
from math import comb, sqrt

from laws import block_weights, exact_layers, fixed_cost, points_sum, unexplained


def table(a, b, m, capacities, score=True):
    layers = exact_layers(a, b, m)
    weights = block_weights(a, b, m) if score else None
    base = fixed_cost(a, b, m)
    total = sum(layers[0])
    assert total == comb(a + b, a) ** m
    expected = F(sum(layers[1]) + sum(layers[2]), total)
    assert expected == 2 * a * b * F(m * (a + b) + m - 1, (a + b) ** 2)
    rows = []
    for k in capacities:
        valid, inside, seam = (sum(q[:k + 1]) for q in layers)
        t = F(inside + seam, valid)
        row = dict(k=k, B=base + k, valid=valid, p=float(F(valid, total)),
                   internal_sum=inside, seam_sum=seam, conditional_T=float(t),
                   shift=float(t - expected))
        if score:
            s = points_sum(a, b, m, k, weights)
            row.update(conditional_points=s / valid, unconditional_points=s / total)
        rows.append(row)
    return dict(a=a, b=b, m=m, total=total, unconditional_T=float(expected), rows=rows)


def data():
    windows = []
    for r in (1, 2, 3, 4):
        m = 240 // r
        sd = sqrt(r * r * (2 * r + 1) / 12)
        exponent = 7 / 8 if r == 2 else 3 / 4
        capacities = [m * r * r // 2 - round(c * sd * m ** exponent) for c in (0, .5, 1, 1.5)]
        windows.append(table(r, r, m, capacities))
    free = table(240, 240, 1, [28800 - round(c * 480 ** 1.75) for c in (0, .05, .1, .2)], False)
    n, a, b = 500, 250, 250
    var = F(2 * a * b * (2 * a * b - n), n ** 2 * (n - 1))
    residue = unexplained(a, b)
    return dict(small=table(2, 2, 2, list(range(9))), windows=windows, free=free,
                projection_500=dict(total_variance=float(var), residual_variance=float(residue),
                                    explained_fraction=float(1 - residue / var)))


if __name__ == '__main__':
    print(dumps(data(), indent=2, allow_nan=False))
