"""Independent endpoint counts and summaries. All ratios for short loops are exact."""
from collections import Counter
from functools import lru_cache
from fractions import Fraction as F
from math import factorial, sqrt, log
import json

from pairs import ROOT, PANELS, sha


@lru_cache(maxsize=1024)
def coefficients(shape):
    # prod(1 - (-z)^m)/(1+z) for the restricted endpoint shape.
    m = shape[-1]
    if len(shape) == 1:
        return [(-1)**j for j in range(m)]
    v = coefficients(shape[:-1])
    result = v + [0]*m
    sign = 1 if m % 2 else -1
    for i, a in enumerate(v):
        result[i+m] += sign*a
    return result


@lru_cache(maxsize=300)
def weights(n):
    return [factorial(i)*factorial(n-1-i) for i in range(n)]


@lru_cache(maxsize=4096)
def accepted(shape):
    # Number of single circular orders p for which p sigma is also one circle.
    assert shape
    n = sum(shape)
    total = sum(a*b for a, b in zip(coefficients(shape), weights(n)) if a)
    q, r = divmod(total, n)
    assert q >= 0 and not r
    return q


def counts(raw, shapes, moments_only=False):
    stream = iter(raw.splitlines())
    result = {}
    for i, s in enumerate(shapes):
        serial, num = map(int, next(stream).split())
        assert i == serial
        total = accepted(s)
        sums = [0, 0, 0]
        for _ in range(num):
            a, b, c, *shape = map(int, next(stream).split())
            assert sum(shape) == sum(s) - (1 if a else 2)
            count = accepted(tuple(shape))
            sums[0] += count*a
            sums[1] += count*b
            sums[2] += 2*count*c
        if moments_only:
            result[s] = dict(e_one=str(F(sums[0], total)), e_two=str(F(sums[1], total)))
            continue
        trials, k, one, two, ff, rings, sq, tail, single = map(int, next(stream).split())
        exact = sum(s) <= 8
        if exact:
            assert k == total and trials == factorial(sum(s)-1)
            assert [one, two, ff] == sums
        else:
            assert k == 1024
        result[s] = dict(type=s, denominator=str(total), e_one=str(F(sums[0], total)),
                         e_two=str(F(sums[1], total)), e_ff=str(F(sums[2], total)),
                         trials=trials, samples=k, exact=exact, seed=2026122008+i if not exact else None,
                         sum_one=one, sum_two=two, sum_ff=ff, sum_rings=rings, sum_squares=sq,
                         tail=tail, single=single)
    assert next(stream, None) is None
    return result


def old_check(old, values):
    root = ROOT/"evidence/parent-circles"
    previous = json.loads((root/"moments.json").read_bytes())["pairs"]
    conditional = json.loads((root/"conditional.json").read_bytes())["shapes"]
    hits = 0
    for x, y in zip(old, previous, strict=True):
        assert (int(x["case"]), x["stage"]) == (y["graph"], y["transition"])
        for key in ("one", "two", "rings", "axis_one", "axis_two"):
            assert x[key] == y[key], (x, y, key)
        a = values[x["shape"]]
        assert (a["e_one"], a["e_two"], a["e_ff"]) == (
            y["conditioned_one"], y["conditioned_two"], y["conditioned_falling_second_one"])
        hits += 1
    for x in conditional:
        a = values[tuple(x["shape"])]
        assert F(int(a["denominator"]), factorial(sum(x["shape"])-1)) == F(x["endpoint_p"])
    return dict(compared_rows=hits, compared_endpoint_types=len(conditional),
                moments_sha256=sha((root/"moments.json").read_bytes()),
                conditional_sha256=sha((root/"conditional.json").read_bytes()))


def summarize(rows, values):
    freq = Counter(x["shape"] for x in rows)
    def total(k):
        return sum(c*F(values[s][k]) for s, c in freq.items())
    def empirical(k):
        return sum(c*F(values[s][k], values[s]["samples"]) for s, c in freq.items())
    def se(v, field):
        if v["exact"]:
            return 0.
        k = v["samples"]
        m = v[field] / k
        variance = v["sum_squares"]/k - m*m if field == "sum_rings" else m*(1-m)
        return variance/(k-1)
    def sd(field):
        return sqrt(sum(c*c*se(values[s], field) for s, c in freq.items()))
    e_one, e_two = total("e_one"), total("e_two")
    rings = sum(x["rings"] for x in rows)
    e_rings = empirical("sum_rings")
    one, two = (sum(x[k] for x in rows) for k in ("one", "two"))
    axis = sum(F(x["axis_one"])+F(x["axis_two"]) for x in rows)
    adjusted = sum(F(x["adjusted_one"]) + F(x["adjusted_two"]) for x in rows)
    expected_blocks = sum(F(x["expected_blocks"]) for x in rows)
    short_excess = one + two - e_one - e_two
    excess = rings - e_rings
    width = sum(c*c*(sum((m-1)//2 for m in s))**2 / values[s]["samples"]
                for s, c in freq.items() if not values[s]["exact"])
    radius = sqrt(log(200)*width/2)
    active = sum(sum(x["shape"]) for x in rows)
    return dict(pairs=len(rows), distinct_pairs=len({(r["source"], r["target"]) for r in rows}),
                active=active, shapes=len(freq), one=one, two=two,
                expected_one=float(e_one), expected_two=float(e_two), excess_short=float(short_excess),
                excess_per_100_active=100*float(short_excess)/active,
                blocks=sum(x["blocks"] for x in rows), expected_blocks=float(expected_blocks),
                conditional_short_given_blocks=float(adjusted), residual_short=float(one+two-adjusted),
                blocks_fraction=float((adjusted-e_one-e_two)/short_excess) if short_excess else None,
                axis_short=float(axis), excess_short_axis=float(axis-e_one-e_two),
                axis_minus_actual=float(axis-(one+two)), rings=rings, expected_rings=float(e_rings),
                se_rings=sd("sum_rings"), excess_rings=float(excess),
                mc_99_hoeffding_halfwidth=radius,
                short_fraction=float(short_excess/excess) if excess>0 else None,
                tail=sum(x["rings"]>=8 for x in rows), expected_tail=float(empirical("tail")),
                se_tail=sd("tail"), single=sum(x["rings"]==1 for x in rows),
                expected_single=float(empirical("single")), se_single=sd("single"))


def compare(new, values):
    def both(rows):
        sub = {m: summarize([x for x in rows if x["member"] == m], values) for m in ("H", "P")}
        assert sub["H"]["pairs"] == sub["P"]["pairs"]
        sub["H_minus_P_short_excess"] = sub["H"]["excess_short"] - sub["P"]["excess_short"]
        return sub
    g = sorted(set(x["case"] for x in new))
    def ident(x):
        return x["panel"], x["case"], x["arm"], x["stage"]
    h_sources = {ident(x): x["source"] for x in new if x["member"]=="H"}
    diff = {ident(x) for x in new if x["member"]=="P" and x["source"]!=h_sources[ident(x)]}
    h_shapes = {ident(x): x["shape"] for x in new if x["member"]=="H"}
    eq = {ident(x) for x in new if x["member"]=="P" and x["shape"] == h_shapes[ident(x)]}
    return dict(all=both(new), distinct_origins=both([x for x in new if ident(x) in diff]),
                same_shape=len(eq), same_shape_distinct_origin=len(eq & diff),
                by_case={i: both([x for x in new if x["case"]==i]) for i in g},
                by_panel={i: both([x for x in new if x["panel"]==i]) for i in PANELS},
                by_arm={i: both([x for x in new if x["arm"]==i]) for i in ("discard", "active")},
                by_set={i: both([x for x in new if x["case"].endswith(i)]) for i in ("01", "02")})
