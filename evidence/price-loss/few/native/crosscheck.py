"""Independent audit from the two compressed artifacts, standard library only.

No generator, witness JSON, pair list or project module is read.
"""
from collections import Counter
from fractions import Fraction
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import gzip
import json

ROOT = Path(__file__).resolve().parent
PRIMARY = [f"{i:02d}" for i in range(1, 71)] + ["three", "large"]
MORE = ["clip"] + [f"A{i}" for i in range(1, 5)] + [f"B{i}" for i in range(1, 7)]
FOUR = {"clip", "A1", "A2", "A3", "A4", "B2", "B3"}
SHORT = {"20", "21", "22", "23", "24", "large"}
EXCEPTION = {"B4", "B5", "B6"}


def parse_tick(x):
    a, _, b = x.partition(b".")
    assert a.isdigit() and (not b or b.isdigit()) and len(b) <= 3
    return int(a)*1000 + int(b.ljust(3, b"0"))


def input_rows(packet, words):
    lines = iter(packet)
    n, start, budget = map(int, next(lines).split())
    assert n == 500 and start == 1 and 0 < budget <= 10**15
    Q = 0
    price = [0]
    out = [0]
    for _ in range(n):
        q, o, p, c = next(lines).split()
        assert 0 <= parse_tick(q) <= 100000 and int(c) == 1
        assert 0 <= int(o) <= 50000 and 0 < int(p) <= 10000
        Q += parse_tick(q)
        price.append(int(p))
        out.append(int(o))
    edges = []
    bills = []
    for w in words:
        assert sorted(w) == list(range(1, 501))
        fee = sum(price) + sum(out)
        # Literal ordered-pair sum, skipping zero multiplicands only.
        for i, job in enumerate(w):
            if out[job]:
                fee += sum(out[job]*price[y] for y in w[i+1:])
        assert fee <= budget
        bills.append(fee)
        edges.append(dict(zip(w, w[1:])))
    mats = []
    for cap in (100000, 1000):
        sums = [0]*len(words)
        for j in range(1, 501):
            raw = next(lines).split()
            assert len(raw) == 500 and parse_tick(raw[j-1]) == 0
            for code in set(raw):
                assert 0 <= parse_tick(code) <= cap
            for k, succ in enumerate(edges):
                if j in succ:
                    sums[k] += parse_tick(raw[succ[j]-1])
        mats.append(sums)
    assert next(lines).strip() == b"0"
    assert [x.strip() for x in lines] == [b"1 500"]*500
    return Q, budget, list(zip(bills, *mats))


def true_interval(quality, fee, budget, risk):
    x = Fraction(fee, budget) + Fraction(risk, 500000)
    assert 0 <= x <= 2
    term = total = Fraction(1)
    for n in range(1, 41):
        term *= -x/n
        total += term
    return (100*quality*(total-term*x/41), 100*quality*total)


def reference_upper():
    mid = true_interval(Fraction(24224741, 55994284), 1171086248851, 3408073460267, 171466)
    high = true_interval(Fraction(1), 1, 1, 499000)
    return mid[1]-high[0]


def region(Q, budget, rows):
    n = Q+49900000
    fm, gm, rm = rows[1]
    result = []
    loss = []
    mid = true_interval(Fraction(Q+gm, n), fm, budget, rm)[0]
    for f, g, r in rows[:1]+rows[2:]:
        background = true_interval(Fraction(Q+g, n), f, budget, r)[1]
        loss.append(mid-background)
        # Integer coefficients of a*lambda+b*mu <= c.
        result.append(((fm-f)*500000*n, (rm-r)*budget*n, (gm-g)*500000*budget))
    return result, min(loss)


def compatible(*areas):
    # Eliminate mu first. Keep lambda bounds as integer numerator/denominator pairs.
    direct = [(-1, 0)]
    lower = [(0, -1, 0)]
    upper = []
    for constraints in areas:
        for a, b, c in constraints:
            if b < 0:
                lower.append((a,b,c))
            elif b > 0:
                upper.append((a,b,c))
            else:
                direct.append((a,c))
    for x,y,z in upper:
        for u,v,w in lower:
            direct.append((u*y-x*v, w*y-z*v))
    lo = (0, 1)
    hi = None
    for a,c in direct:
        if a == 0 and c < 0:
            return False
        if a > 0 and (hi is None or c*hi[1] < a*hi[0]):
            hi = (c,a)
        if a < 0 and c*lo[1] < a*lo[0]:
            lo = (-c,-a)
    return hi is None or lo[0]*hi[1] <= hi[0]*lo[1]


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    areas = {}
    excess = []
    hashes = set()
    goal = reference_upper()
    with gzip.open(ROOT/"native.gz", "rb") as source, gzip.open(ROOT/"words.gz", "rb") as routes:
        for tag in PRIMARY+MORE:
            packet = [source.readline() for _ in range(2002)]
            words = [list(map(int, routes.readline().split())) for _ in range(3+(tag in FOUR))]
            hashes.add(sha256(b"".join(packet)).hexdigest())
            area, gap = region(*input_rows(packet, words))
            assert compatible(area)
            assert gap-goal > Fraction(394, 10**15)
            areas[tag] = area
            excess.append((gap-goal, tag))
        assert not source.read(1) and not routes.read(1)
    assert len(hashes) == len(areas) == 83
    mixed = [name for name in areas if name not in SHORT]
    sizes = Counter(1+len(areas[k]) for k in mixed)
    assert sizes == {3:70, 4:7}
    counts = []
    for tags in (PRIMARY, mixed):
        checked = 0
        for i,j in combinations(tags, 2):
            yes = compatible(areas[i], areas[j])
            assert yes == ({i,j} <= EXCEPTION)
            checked += not yes
        counts.append(checked)
    assert counts == [2556,2923]
    assert not compatible(*(areas[k] for k in sorted(EXCEPTION)))
    gap, label = min(excess)
    return {"inputs":len(areas), "words":sum(len(v)+1 for v in areas.values()),
            "empty_pairs":counts, "empty_triple":sorted(EXCEPTION), "closest":label,
            "minimum_excess_times_10_30_floor":gap.numerator*10**30//gap.denominator}


if __name__=="__main__":
    print(json.dumps(main(), indent=2))
