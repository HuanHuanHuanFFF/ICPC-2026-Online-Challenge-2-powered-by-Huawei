"""The fixed short and medium four-group examples. No input parameters."""
from fractions import Fraction as F
from itertools import product
from hashlib import sha256
from math import ceil
from pathlib import Path
import gzip
import json
import sys


ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parent/"next"))
from four import SPEC, exact_integer, token


def parameters(d, b):
    assert 3 <= d <= 8 and 2 <= b < 2*d and b != d
    if d == 3:
        return alt_case(d, b, d, 34, "1.5 .1 .022 -.1 .08 .0125 .0013", 1+b+d+34)
    beta, eta, delta, c, p, rho, kappa, m = map(F, SPEC[d].split())
    m = int(m)
    scale, budget = 4000, 20_000_000_000
    if b > d:
        scale, budget = 3000, 16_000_000_000
        new = F(int(1000*d*eta/b), 1000)
        rho, kappa = rho*(new/eta)**2, kappa*(new/eta)**2
        m, eta = ceil(m*eta/new), new
    first_k = 1+b+d+m
    if d == 7 and b >= 11:
        beta, eta, delta, c, p, rho, kappa = map(F, "1.332 .030 .005 -.342 -.234 .00105 .000075".split())
        m, scale, budget = 228, 2500, 14_000_000_000
    if d == 8 and b in (9, 10):
        beta, eta, delta, c, p, rho, kappa = map(F, "1.284 .032 .005 -.438 -.36 .00119 .00008".split())
        m = 231
    if d == 8 and b > 10:
        i, specs = {
            11: (11, "1.6 .048 .03 -.1366 -.1089 .004896 .0003"),
            12: (12, "1.68 .051 .01 -.09655 -.0864 .003519 .0003"),
            13: (12, "1.76 .054 .005 -.0376 -.0134 .003402 .00019"),
            14: (13, "1.88 .059 .005 .052105 .12283 .004012 .00021"),
            15: (13, "1.88 .059 .005 .052105 .12283 .004012 .00021"),
        }[b]
        return alt_case(d,b,i,249-b-i,specs,first_k)
    weights = [b*beta-delta, beta, F(1), eta]
    bias = [p*b-delta**2-kappa, p, c, rho]
    gains = [exact_integer(2*scale*g) for g in weights]
    q = scale*1000-gains[0]-gains[2]*d
    rates = [round(budget*(g/F(500)-j/F(500000))) for g, j in zip(weights, bias)]
    # This synthetic table has a near-tie at (1,3,3,21); the first unadjusted
    # rate is recorded in README.md. Increase A's fee by one unit before encoding.
    if (d, b) == (7, 8):
        rates[0] += 1
    return (1, b, d, m), first_k, q, gains, rates, budget


def alt_case(d, b, i, m, specs, first_k):
    beta, eta, delta, c, p, rho, kappa = map(F, specs.split())
    budget = 18_000_000_000
    weights = [b*beta-delta, beta, F(1), eta]
    bias = [p*b-delta**2-kappa, p, c, rho]
    gains = [exact_integer(3000*g) for g in weights]
    q = 3_000_000-gains[0]-i*gains[2]
    rates = [round(budget*(g/F(1000)-j/F(2_000_000))) for g, j in zip(weights, bias)]
    # Keep the Y/V comparison on the intended fee grid after rounding B.
    if d == 8:
        if b == 13:
            rates[3] += 1
        if b in (14, 15):
            rates[1] += 1
        rates[0] = b*rates[1] + round(-18_000_000*delta+9000*(delta**2+kappa))
    return (1, b, i, m), first_k, q, gains, rates, budget


def raw_data(sizes, q, gains, rates, budget):
    k = sum(sizes)
    assert 0 < min(gains) and max(gains) <= 100000
    unit = budget//500000
    assert unit*500000 == budget
    risk = [min(1000, x//unit) for x in rates]
    fees = [r-t*unit for r, t in zip(rates, risk)]
    step = 3 if 3*k-1 <= 500 else 2
    n = step*(k-1)+2
    assert n <= 500 and 0 < q <= 100000*n
    heads = []
    for g, count in enumerate(sizes):
        heads.extend([g]*count)
    jobs = [(0, 1)]*n
    wins = [(j+1, j+1) for j in range(n)]
    matrix = [dict(), dict()]
    ref = list(range(n))
    for i, g in enumerate(heads):
        j = step*i
        old = g in (1, 2)
        first, second = (j+1, j) if old else (j, j+1)
        if old:
            ref[j], ref[j+1] = ref[j+1], ref[j]
        price = (10000, 1000, 1, 1)[g]
        large = (fees[g]+price-1)//price
        small = large*price-fees[g]
        assert 0 <= small <= 50000 and 0 <= large <= 50000
        jobs[first], jobs[second] = (small, price), (large, 1)
        wins[j] = wins[j+1] = (j+1, j+2)
        matrix[0][second] = (first, token(gains[g]))
        matrix[1][second] = (first, token(risk[g]))
    length = 1
    initial = 0
    for idx in ref:
        out, price = jobs[idx]
        initial += length*price+out
        length += out
    maximum = initial+sum(c*f for c, f in zip(sizes, fees))
    assert 0 < initial <= maximum <= budget
    lines = [f"{n} 1 {budget}"]
    for j, (out, p) in enumerate(jobs):
        lines.append(f"{token(max(0,min(100000,q-j*100000)))} {out} {p} 1")
    blank = " ".join(["0"]*n)
    for table in matrix:
        for j in range(n):
            if j not in table:
                lines.append(blank)
                continue
            i, val = table[j]
            lines.append("0 "*i + val + " 0"*(n-i-1))
    lines.append("0")
    lines.extend(f"{lo} {hi}" for lo, hi in wins)
    data = ("\n".join(lines)+"\n").encode("ascii")
    note = dict(tasks=n, spacing=step, milli_gain=gains, milli_risk=risk, fee=fees, base=initial,
                q_milli=q, budget=budget, max_fee=maximum, input_sha256=sha256(data).hexdigest())
    return data, note


def pieces(d, b):
    sizes, first, q, gains, rates, budget = parameters(d, b)
    i, m = sizes[2:]
    k = sum(sizes)
    out = dict(d=d, b=b, i=i, m=m, k=k, first_k=first)
    if k > 250:
        return dict(out, excluded="requires more than 250 pair windows")
    raw, note = raw_data(sizes, q, gains, rates, budget)
    denominator = 1
    factors = []
    for j in range(22, 0, -1):
        denominator *= j*budget
        factors.append(denominator)
    denominator *= q+100000*(note["tasks"]-1)
    def interval(a, x, y, z):
        p = note["base"]+a*rates[0]+x*rates[1]+y*rates[2]+z*rates[3]
        assert 0 < p < budget
        num = 100*(q+a*gains[0]+x*gains[1]+y*gains[2]+z*gains[3])
        acc = 1
        for factor in factors:
            acc = factor-p*acc
        return num*(acc-p**22), num*acc

    lo, hi = interval(0, b, i, 0)
    gap = denominator*100
    table = {}
    for a, x, y in product(range(2), range(b+1), range(i+1)):
        accepted = []
        for z in range(m+1):
            lower, upper = interval(a, x, y, z)
            if lower == lo and upper == hi:
                diff = (a, x-b, y-i, z)
                assert all(sum(v*s for v, s in zip(diff, coeff)) == 0 for coeff in (rates, gains))
                accepted.append(z)
            elif lower > hi:
                accepted.append(z)
            else:
                assert upper < lo
                gap = min(gap, lo-upper)
        if accepted:
            assert accepted[-1]-accepted[0]+1 == len(accepted)
            table[a, x, y] = (accepted[0], accepted[-1])
    assert gap*10**10 > denominator, (d, b, gap/denominator)
    assert table[0, b, i] == (0, 0)
    assert table[1, 0, i][0] == 1
    assert table[1, 1, i-2][0] == 0 and table[1, 0, 0][1] == m
    for (a, x, y), (l, h) in table.items():
        if a == 0 and (x, y) != (b, i):
            assert b-x+i-y+l >= b+2, (d, b, x, y, l)
            if b < i:
                assert l >= b+2
            if i > d:
                assert b-x < d, (d, b, x, y, l)
        if a == 1:
            assert x+y <= i
            if x+y == i:
                assert x == 0
                assert l >= 1
            if x == 0:
                assert l >= 1
    checked = 0
    for a, x, y in product(range(2), range(min(b,d)+1), range(d+1)):
        z = d-a-x-y
        if z < 0:
            continue
        for u, v, w, t in product(*(range(num+1) for num in (a, x, y, z))):
            assert any(u <= aa <= 1+u-a and v <= xx <= b+v-x and w <= yy <= i+w-y
                       and l <= m+t-z and h >= t
                       for (aa, xx, yy), (l, h) in table.items()), (d, b, a, x, y, z, u, v, w, t)
            checked += 1
    path = [table[1, 0, z] for z in range(i)]+[table[1, 1, i-2]]
    largest = max(max(p-q, r-s, 0)+(1 if j < i-1 else 2)
                  for j, ((p, s), (r, q)) in enumerate(zip(path, path[1:])))
    assert largest <= b+1
    # Width k-max(b,d)-1. Each observation of one lower width hides
    # max(b,d)+2 positions, and at least one of W, U and V then fits Y.
    for a, x, y in product(range(2), range(b+1), range(i+1)):
        z = max(b,d)+2-a-x-y
        if 0 <= z <= m:
            assert z > 0 or (x >= 1 and y >= 2) or (a == 1 and x == b)
    if b > d:
        # Check all distance-r supports and the one-position extension obstruction.
        shell = set()
        for (a, x, y), (l, h) in table.items():
            z = b+2-a-(b-x)-(i-y)
            if l <= z <= h:
                shell.add((a, b-x, i-y, z))
        for a, x, y in product(range(2), range(b+1), range(i+1)):
            z = b+1-a-x-y
            if 0 <= z <= m:
                point = (a, x, y, z)
                assert any(point[:j]+(v+1,)+point[j+1:] not in shell
                           for j, (v, n) in enumerate(zip(point, sizes)) if v < n)
    name = f"d{d}-b{b}.in.gz"
    file = ROOT/name
    if sys.argv[1:] == ["--emit"]:
        file.write_bytes(gzip.compress(raw, compresslevel=9, mtime=0))
    assert raw == gzip.decompress(file.read_bytes())
    return dict(out, **note, source=name, r=b+2, w=k-max(b,d)-1, rows=2*(b+1)*(i+1)*(m+1),
                route=path, route_max=largest, bad_gap_floor_1e12=gap*10**12//denominator,
                good=sum(hi-lo+1 for lo, hi in table.values()), modes=checked)


if __name__ == "__main__":
    print(json.dumps([pieces(d, b) for d in range(3, 9) for b in range(2, 2*d) if b != d], indent=2))
