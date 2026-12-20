"""Finite control for the four-group visibility theorem. Standard Python only."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from math import comb
from pathlib import Path
import gzip
import json
import sys


ROOT = Path(__file__).resolve().parent
BUDGET = 20_000_000_000

# d: beta eta delta c p rho kappa m
SPEC = {
    4: "1.50 .120 .025 -.100 .080 .01800 .001800 37",
    5: "1.47 .095 .020 -.160 .025 .01100 .001000 61",
    6: "1.39 .066 .014 -.265 -.135 .00530 .000430 106",
    7: "1.326 .047 .010 -.390 -.300 .00270 .000220 150",
    8: "1.28 .035 .007 -.465 -.395 .00149 .000125 225",
}


def token(milli):
    return str(milli//1000) if milli % 1000 == 0 else f"{milli//1000}.{milli%1000:03d}"


def exact_integer(f):
    v = int(f)
    assert f == v
    return v


def grouped(d, m):
    return [0]+[1]*d+[2]*d+[3]*m


def make(d):
    beta, eta, delta, c, p, rho, kappa, limit = map(F, SPEC[d].split())
    m = exact_integer(limit)
    weights = [d*beta-delta, beta, F(1), eta]
    bias = [p*d-delta**2-kappa, p, c, rho]
    quality = [exact_integer(8000*w) for w in weights]
    q = 4_000_000-quality[0]-d*quality[2]
    rates = [round(BUDGET*(w/F(500)-b/F(500000))) for w, b in zip(weights, bias)]
    risk = [min(1000, r//40000) for r in rates]
    groups = grouped(d, m)
    k = len(groups)
    stride = 3 if 3*k-1 <= 500 else 2
    n = stride*(k-1)+2
    initials = [1 if g in (1, 2) else 0 for g in groups]
    lines = [f"{n} 1 {BUDGET}"]
    jobs = [[0, 1] for _ in range(n)]
    win = [(j+1, j+1) for j in range(n)]
    tab = [[["0"]*n for _ in range(n)] for _ in range(2)]
    for i, (g, high) in enumerate(zip(groups, initials)):
        fee = rates[g]-40000*risk[g]
        price = (10000, 1000, 1, 1)[g]
        larger = (fee+price-1)//price
        smaller = larger*price-fee
        j = stride*i
        a, b = (j+1, j) if high else (j, j+1)
        jobs[a] = [smaller, price]
        jobs[b] = [larger, 1]
        win[j] = win[j+1] = (j+1, j+2)
        tab[0][b][a] = token(quality[g])
        tab[1][b][a] = token(risk[g])
    for j, (out, pin) in enumerate(jobs):
        lines.append(f"{token(min(100000,max(0,q-j*100000)))} {out} {pin} 1")
    for table in tab:
        lines.extend(" ".join(row) for row in table)
    lines.append("0")
    lines.extend(f"{a} {b}" for a, b in win)
    return ("\n".join(lines)+"\n").encode("ascii")


def read(raw, d):
    it = iter(raw.decode("ascii").split())
    n, init, budget = [int(next(it)) for _ in range(3)]
    assert 2 <= n <= 500 and init == 1 and budget == BUDGET
    jobs = []
    for _ in range(n):
        q = exact_integer(1000*F(next(it)))
        out, pin, pout = [int(next(it)) for _ in range(3)]
        assert 0 <= q <= 100000 and 0 <= out <= 50000 and 1 <= pin <= 10000 and 1 <= pout <= 10000
        jobs.append((q, out, pin, pout))
    tables = []
    for upper in (100000, 1000):
        values = {}
        for i in range(n):
            for j in range(n):
                tok = next(it)
                if tok != "0":
                    val = exact_integer(1000*F(tok))
                    assert i != j and 0 < val <= upper
                    values[i, j] = val
        tables.append(values)
    assert int(next(it)) == 0
    win = [tuple(int(next(it)) for _ in range(2)) for _ in range(n)]
    assert next(it, None) is None
    starts = [i for i, pair in enumerate(win) if pair == (i+1, i+2)]
    assert all(win[i] == win[i+1] for i in starts)
    assert all(i in starts or i-1 in starts or w == (i+1, i+1) for i, w in enumerate(win))
    assert min(b-a for a, b in zip(starts, starts[1:])) >= 2
    k = len(starts)
    m = k-1-2*d
    assert m == int(SPEC[d].split()[-1])
    groups = grouped(d, m)
    for tab in tables:
        assert all(abs(i-j) == 1 and min(i, j) in starts for i, j in tab)
    q = sum(job[0] for job in jobs)

    def readings(bits):
        seq = list(range(n))
        for j, g, bit in zip(starts, groups, bits):
            if bit != int(g in (1, 2)):
                seq[j], seq[j+1] = seq[j+1], seq[j]
        assert sorted(seq) == list(range(n))
        fee, length = 0, init
        for pos, task in enumerate(seq, 1):
            assert win[task][0] <= pos <= win[task][1]
            _, out, pin, pout = jobs[task]
            fee += length*pin+out*pout
            length += out
        assert 0 <= fee <= budget
        gain, risk = [sum(t.get(pair, 0) for pair in zip(seq, seq[1:])) for t in tables]
        return gain, fee, risk

    base = readings([0]*k)
    inc = [None]*4
    for j, g in enumerate(groups):
        bits = [int(i == j) for i in range(k)]
        pts = readings(bits)
        step = tuple(x-y for x, y in zip(pts, base))
        if inc[g] is None:
            inc[g] = step
        assert inc[g] == step and min(step) >= 0
    assert readings([1]*k)[1] == base[1]+sum(inc[g][1] for g in groups) <= budget

    def value(p):
        return tuple(b+sum(n*inc[g][j] for g, n in enumerate(p)) for j, b in enumerate(base))

    for p in ((1, 0, 0, m), (0, d, d, 0), (1, 0, d, 0), (1, 1, d-2, 0), (1, 0, d, 1)):
        left = list(p)
        bits = []
        for g in groups:
            bit = int(left[g] > 0)
            bits.append(bit)
            left[g] -= bit
        assert readings(bits) == value(p)
    return n, q, m, base, inc, value


# For t=p/B >= 0, the 23rd and 24th partial sums of exp(-t) bracket it.
FACTORS = []
den = 1
for j in range(24, 0, -1):
    den *= j*BUDGET
    FACTORS.append(den)


def numerator(q, reading):
    gain, fee, risk = reading
    p = fee+40000*risk
    assert 0 < p < BUDGET
    acc = 1
    for add in FACTORS:
        acc = add-p*acc
    factor = 100*(q+gain)
    return factor*(acc-p**24), factor*acc


def widths(d, m, good, abstract=False, n_b=None):
    n_b = n_b or d
    k = 1+n_b+d+m
    x, v = (1, 0, 0, m), (0, n_b, d, 0)
    y, w, u = (1, 0, d, 0), (1, 0, d, 1), (1, 1, d-2, 0)
    assert x in good and v in good and w in good and u in good and y not in good
    assert min(a+n_b+d-b-i+e for a, b, i, e in good if (a, b, i, e) != v) == n_b+2
    # A surviving short step from V would require all completions to distance r.
    shell = set()
    for a, b, i, e in good:
        if a == 0 and e <= n_b:
            assert (a, b, i, e) == v
        if a == 1:
            assert b+i <= d
        if a+n_b+d-b-i+e == n_b+2:
            shell.add((a, n_b-b, d-i, e))
            if abstract:
                assert (a, b, i, e) == w or (a == 1 and b+i == d-1 and b > 0 and e == 0)
    # It suffices to rule out supports of size r-1 because each smaller one lies inside one.
    for j, b, i in product(range(2), range(n_b+1), range(d+1)):
        e = n_b+1-j-b-i
        if 0 <= e <= m:
            point = (j, b, i, e)
            assert any(point[:g]+(p+1,)+point[g+1:] not in shell
                       for g, (p, n) in enumerate(zip(point, (1, n_b, d, m))) if p < n)
    assert not any(a and b >= d for a, b, i, e in good)
    # Independent joint extension check. Each (A,B,I) has an interval of possible O.
    intervals = {}
    for a, b, i, e in good:
        lo, hi, count = intervals.get((a, b, i), (m, 0, 0))
        intervals[a, b, i] = min(e, lo), max(e, hi), count+1
    assert all(hi-lo+1 == count for lo, hi, count in intervals.values())
    count_modes = 0
    for f in (0, 1):
        for g, h in product(range(d+1), repeat=2):
            l = d-f-g-h
            if l < 0:
                continue
            for a, b, i, e in product(*(range(1+j) for j in (f, g, h, l))):
                assert any(a <= aa <= a+1-f and b <= bb <= b+n_b-g and i <= ii <= i+d-h
                           and lo <= e+m-l and e <= hi
                           for (aa, bb, ii), (lo, hi, count) in intervals.items())
                count_modes += 1
    # Every hidden r-set admits at least one of V,U,W on the visible coordinates of Y.
    hidden = 0
    for a, b, i in product(range(2), range(n_b+1), range(d+1)):
        l = n_b+2-a-b-i
        if 0 <= l <= m:
            assert l >= 1 or (b >= 1 and i >= 2) or (a == 1 and b == n_b)
            hidden += comb(n_b, b)*comb(d, i)*comb(m, l)
    assert hidden == comb(k, n_b+2)
    # Consecutive rows on a good path from X to U overlap in O count.
    steps = [(1, 0, i) for i in range(d)]+[(1, 1, d-2)]
    used = [intervals[abc][:2] for abc in steps]
    assert all(max(a, c) <= min(b, z) for (a, b), (c, z) in zip(used, used[1:]))
    return dict(k=k, d=d, b=n_b, r=n_b+2, width=k-n_b-1, tested_counts=2*(d+1)*(n_b+1)*(m+1),
                high_counts=len(good), d_modes=count_modes, hidden_subsets=str(hidden), shell=sorted(shell),
                route_intervals=used)


def abstract(d, b):
    m = 8*b*d*d
    scale = 8*b*d
    good = set()
    for x, y, z in product(range(2), range(b+1), range(d+1)):
        const = (x-1)*(b*(scale+8*b)-b)+(y+z-d)*scale+8*b*y
        price = 2*scale**2*(d-1)*(d+(1-x)*b-y-z)//d+(1-x)*2*b*b-x
        for e in range(m+1):
            if price+4*e-2*(const+e)**2 >= 0:
                good.add((x, y, z, e))
    return widths(d, m, good, True, b)


def verify(d):
    path = ROOT/f"d{d}.in.gz"
    raw = make(d)
    if sys.argv[1:] == ["--emit"]:
        path.write_bytes(gzip.compress(raw, compresslevel=9, mtime=0))
    assert gzip.decompress(path.read_bytes()) == raw
    n, q, m, base, inc, value = read(raw, d)
    divisor = FACTORS[-1]*(q+100000*(n-1))
    initial = value((0, d, d, 0))
    lo, hi = numerator(q, initial)
    good = set()
    gap = 100*divisor
    raw_points = {}
    for point in product(range(2), range(d+1), range(d+1), range(m+1)):
        current = value(point)
        l, u = numerator(q, current)
        if current == initial or l >= hi:
            good.add(point)
        else:
            assert u < lo
            gap = min(gap, lo-u)
        if point in ((1, 0, 0, m), (0, d, d, 0), (1, 0, d, 0), (1, 1, d-2, 0), (1, 0, d, 1)):
            a, b = [(2*f*10**10+divisor)//(2*divisor) for f in (l, u)]
            assert a == b
            raw_points[str(point)] = a
    assert gap*10**10 > divisor
    summary = widths(d, m, good)
    return dict(**summary, tasks=n, raw_sha256=sha256(raw).hexdigest(),
                base=base, gain_milli_fee_risk_milli=inc, fee_max=value((1, d, d, m))[1],
                bad_gap_floor_1e12=gap*10**12//divisor, points_1e10=raw_points)


if __name__ == "__main__":
    print(json.dumps(dict(concave=[abstract(d, b) for d in range(3, 9) for b in range(d, 2*d+2)],
                          physical=[verify(d) for d in SPEC]), indent=2))
