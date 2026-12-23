"""One 500-task, 250-switch instance. Raw permutation and exact comparison checks."""
from collections import Counter
from itertools import product
from math import comb
from pathlib import Path
from tempfile import TemporaryDirectory
from hashlib import sha256
import gzip
import json
import sys


ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[2]/"structural-discovery"/"scripts"))
from judge import Instance


# A, B, I, O, M. All gain and risk table entries below are in millipoints.
SIZES = (1, 9, 9, 230, 1)
BUDGET = 16_000_000_000
GAINS = (89966, 9998, 8000, 250, 8200)
RATES = (450027957, 50011995, 40025100, 1249948, 41025065)
PRICES = (10000, 1000, 1000, 1, 1000)
BASE = 3200000-GAINS[0]-9*GAINS[2]
V = (0, 9, 9, 0, 0)
X = (1, 0, 0, 230, 1)
Y = (1, 0, 9, 0, 0)
U = (1, 1, 7, 0, 0)
W = (1, 0, 9, 1, 0)
LIFT = (1, 0, 8, 0, 1)
GROUPS = [g for g in (0, 1, 2, 4, 3) for _ in range(SIZES[g])]


def number(value):
    return str(value//1000) if value % 1000 == 0 else f"{value//1000}.{value%1000:03d}"


def raw_input():
    lines = [f"500 1 {BUDGET}"]
    wins = []
    tab = [[["0"]*500 for _ in range(500)] for _ in range(2)]
    for j, g in enumerate(GROUPS):
        r = min(1000, RATES[g]//32000)
        fee = RATES[g]-r*32000
        price = PRICES[g]
        high = (fee+price-1)//price
        low = high*price-fee
        old = g in (1, 2)
        pair = [(low, price), (high, 1)]
        if old:
            pair.reverse()
        for i, (out, pi) in enumerate(pair):
            q = min(100000, max(0, BASE-100000*(2*j+i)))
            lines.append(f"{number(q)} {out} {pi} 1")
            wins.append(f"{2*j+1} {2*j+2}")
        a, b = (2*j, 2*j+1) if old else (2*j+1, 2*j)
        tab[0][a][b] = number(GAINS[g])
        tab[1][a][b] = number(r)
    for table in tab:
        lines.extend(" ".join(row) for row in table)
    return ("\n".join([*lines, "0", *wins])+"\n").encode("ascii")


DEN = 1
FACTORS = []
for j in range(22, 0, -1):
    DEN *= j*BUDGET
    FACTORS.append(DEN)
DEN *= BASE+49900000


def interval(point, base):
    p = base+sum(r*q for r, q in zip(RATES, point))
    assert 0 < p < BUDGET
    gain = 100*(BASE+sum(r*q for r, q in zip(GAINS, point)))
    t = 1
    for val in FACTORS:
        t = val-p*t
    return gain*(t-p**22), gain*t


def audit(instance):
    assert (instance.n, instance.L, instance.B, instance.Q) == (500, 1, BUDGET, BASE)
    assert not instance.edges
    assert all(0 <= q <= 100000 and 0 <= o <= 50000 and 1 <= p <= 10000 and v == 1
               for q, o, p, v in instance.items)
    assert all(w == (2*(i//2)+1, 2*(i//2)+2) for i, w in enumerate(instance.windows))
    for matrix, largest in ((instance.S, 100000), (instance.R, 1000)):
        for j, val in enumerate(matrix):
            a, b = divmod(j, 500)
            if val:
                assert a != b and a//2 == b//2 and 0 < val <= largest
    counter = Counter()

    def check(bits):
        words = list(range(1, 501))
        for j, (g, bit) in enumerate(zip(GROUPS, bits)):
            if bit != int(g in (1, 2)):
                words[2*j], words[2*j+1] = words[2*j+1], words[2*j]
        result = instance.judge(" ".join(map(str, words)).encode())
        assert result["valid"]
        counter["raw_permutations"] += 1
        return result["quality_milli"], result["cost"], result["risk_milli"]

    q, base, risk = check([0]*250)
    assert q == BASE and risk == 0
    fee = [None]*5
    for i, g in enumerate(GROUPS):
        words = [0]*250
        words[i] = 1
        q, actual, risk = check(words)
        assert q-BASE == GAINS[g] and actual-base+risk*32000 == RATES[g]
        assert actual >= base
        if fee[g] is None:
            fee[g] = actual-base
        assert fee[g] == actual-base

    def inspect(point):
        left = list(point)
        bits = []
        for g in GROUPS:
            bits.append(int(left[g] > 0))
            left[g] -= bits[-1]
        assert not any(left)
        q, actual, risk = check(bits)
        assert q-BASE == sum(w*t for w, t in zip(GAINS, point))
        assert actual == base+sum(w*t for w, t in zip(fee, point))
        assert actual-base+32000*risk == sum(w*t for w, t in zip(RATES, point))
        return actual

    max_fee = inspect(SIZES)
    assert max_fee <= BUDGET
    for pt in (X, Y, U, V, W, LIFT, (0, 1, 9, 230, 1)):
        inspect(pt)
    info = dict(base_fee=base, fee=fee, max_fee=max_fee)
    return base, inspect, info, counter


def verify():
    raw = raw_input()
    file = ROOT/"d9.in.gz"
    if sys.argv[1:] == ["--emit"]:
        file.write_bytes(gzip.compress(raw, compresslevel=9, mtime=0))
    assert gzip.decompress(file.read_bytes()) == raw
    with TemporaryDirectory(dir=ROOT) as tmp:
        src = Path(tmp)/"given.in"
        src.write_bytes(raw)
        instance = Instance(src)
    base, inspect, report, counter = audit(instance)
    lower, upper = interval(V, base)
    marks = {}
    accepted = set()
    tested = 0
    gap = 100*DEN
    shell = set()
    for point in product(*(range(n+1) for n in SIZES)):
        lo, hi = interval(point, base)
        dist = sum(abs(x-y) for x, y in zip(point, V))
        tested += 1
        if dist <= 11:
            inspect(point)
        if point in (X, Y, U, V, W, LIFT, (0, 1, 9, 230, 1), (0, 9, 8, 0, 1)):
            a, b = ((2*t*10**10+DEN)//(2*DEN) for t in (lo, hi))
            assert a == b
            marks[str(point)] = a
        if point == V or lo > upper:
            assert dist == 0 or dist >= 11
            accepted.add(point)
            if dist == 11:
                shell.add(tuple(abs(a-b) for a, b in zip(point, V)))
        else:
            assert hi < lower
            gap = min(gap, lower-hi)
    assert gap*10**10 > DEN
    assert all(pt in accepted for pt in (X, U, V, W, LIFT))
    assert Y not in accepted and (0, 9, 8, 0, 1) not in accepted
    assert all(not (x and y >= 1 and z >= 8) for x, y, z, e, u in accepted)
    rows = {}
    for x, y, z, e, u in accepted:
        left, right, size = rows.get((x, y, z, u), (230, 0, 0))
        rows[x, y, z, u] = min(left, e), max(right, e), size+1
    assert all(b-a+1 == n for a, b, n in rows.values())
    count = total = 0
    for a, b, i, m in product(range(2), range(10), range(10), range(2)):
        o = 9-a-b-i-m
        if o < 0:
            continue
        mask = (a, b, i, o, m)
        for p, q, r, s, t in product(*(range(1+j) for j in mask)):
            assert any(p <= x <= 1+p-a and q <= y <= 9+q-b and r <= z <= 9+r-i
                       and t <= u <= 1+t-m and lo <= 230+s-o and hi >= s
                       for (x, y, z, u), (lo, hi, _) in rows.items())
            count += 1
            labeled = 1
            for n, f, w in zip(SIZES, mask, (p, q, r, s, t)):
                labeled *= comb(n, f)*comb(f, w)
            total += labeled
    assert total == comb(250, 9)*(1 << 9)
    route = [(1, 0, 0, 1)]+[(1, 0, z, 0) for z in range(9)]+[(1, 1, 7, 0)]
    intervals = [rows[key][:2] for key in route]
    for ix, ((x, y, z, u), (lo, hi)) in enumerate(zip(route, intervals)):
        inspect((x, y, z, lo, u))
        inspect((x, y, z, hi, u))
        if ix:
            a, b = intervals[ix-1]
            assert max(a, lo) <= min(b, hi)
    assert intervals[0][1] == 230 and intervals[-1][0] == 0
    witnesses = Counter()
    for a, b, i, m in product(range(2), range(10), range(10), range(2)):
        o = 11-a-b-i-m
        if o >= 0:
            if o:
                name = "W"
            elif m and i:
                name = "LIFT"
            elif b and i >= 2:
                name = "U"
            else:
                assert a and b == 9
                name = "V"
            witnesses[name] += comb(9, b)*comb(9, i)*comb(230, o)
        o -= 1
        if o >= 0:
            support = (a, b, i, o, m)
            assert any(support[:j]+(v+1,)+support[j+1:] not in shell
                       for j, (v, n) in enumerate(zip(support, SIZES)) if v < n)
    assert sum(witnesses.values()) == comb(250, 11)
    return dict(raw_sha256=sha256(raw).hexdigest(), k=250, d=9, r=11, D=239, w=240,
                **report, **counter, tested_counts=tested, high_counts=len(accepted),
                gap_floor_1e12=gap*10**12//DEN, points_1e10=marks, nearest_supports=sorted(shell),
                modes=count, labeled_modes=str(total), hidden={a: str(t) for a, t in witnesses.items()},
                route_O=intervals)


if __name__ == "__main__":
    print(json.dumps(verify(), indent=2))
