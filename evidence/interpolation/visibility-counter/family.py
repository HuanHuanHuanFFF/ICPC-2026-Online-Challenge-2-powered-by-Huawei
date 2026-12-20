"""Prescribed three-group family. Tiny full Boolean checks and physical readback at N=500."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
from math import comb
from pathlib import Path
import gzip
import json
import sys

from physical import bounds


ROOT = Path(__file__).resolve().parent


def parameters(k, d):
    e = k % 2
    u = k//2-d
    n_light = 2*d-1+e
    assert 250 >= k >= 4*d and u >= d >= 2
    assert 2*u+1+n_light == k
    offset = (k+2)*u+n_light
    base_milli = 40_000_000-240*offset-120*n_light-40
    return u, n_light, offset, base_milli


def radius(k, d, width):
    u, l, _, _ = parameters(k, d)
    if width <= d:
        return 1
    if width <= l:
        return 2*u+1-2*(l-width)
    return 2*u+2


def tiny(k, d):
    """Project every Boolean pattern by eliminating each unobserved bit explicitly."""
    u, l, _, _ = parameters(k, d)
    truth = set()
    zeros = {}
    coords = range(k)
    weights = [-(k+2)]*u+[k]*(u+1)+[-1]*l
    for z in range(1 << k):
        val = sum(a for i, a in enumerate(weights) if z >> i & 1)
        x = (z & ((1 << u)-1)).bit_count()
        y = ((z >> u) & ((1 << (u+1))-1)).bit_count()
        j = (z >> (2*u+1)).bit_count()
        zeros[z] = (u-x, u+1-y, l-j)
        predicted = not z or (y == x+1 and j >= 2*(u-x)+1)
        assert (0 <= val <= l) == predicted
        if 0 <= val <= l:
            truth.add(z)
    anchor = sum(1 << z for z in truth)
    first = [sum(1 << z for z in range(1 << k) if not z >> i & 1) for i in coords]
    all_states = (1 << (1 << k))-1

    def expand(h, i):
        m = 1 << i
        return h | ((h & first[i]) << m) | ((h >> m) & first[i])

    def connects(h, r):
        reached = 1
        while True:
            temp = reached
            for _ in range(r):
                old = temp
                for i in coords:
                    temp |= expand(old, i)
            temp &= h
            if temp == reached:
                return bool(temp >> ((1 << k)-1) & 1)
            reached = temp

    out = []
    min_quality = sum(1 << i for i, w in enumerate(weights) if w < 0)
    max_quality = ((1 << k)-1) ^ min_quality
    d0 = d1 = 0
    for width in range(1, k+1):
        keep = all_states
        for free in combinations(coords, k-width):
            item = anchor
            for i in free:
                item = expand(item, i)
            keep &= item
        r = radius(k, d, width)
        assert (keep == all_states) == (width <= d)
        if keep >> min_quality & 1:
            d0 = width
        if keep >> max_quality & 1:
            d1 = width
        for z, (a, b, j) in zeros.items():
            i = max(a, b)
            predicted = (width <= d or z == 0 or
                         (i < d and (2*i+j < l or width <= l-i)
                          and (a <= b or width <= u+1) and (b <= a or width <= u)))
            assert bool(keep >> z & 1) == predicted
        assert (keep == anchor) == (width >= max(l+1, u+2))
        assert not connects(keep, r-1) and connects(keep, r)
        out.append([width, keep.bit_count(), r])
    assert d0 == d1 == d
    return dict(k=k, d=d, d0=d0, d1=d1, reconstruction=max(l+1, u+2),
                words=1 << k, high=len(truth), views=out)


def token(x):
    return f"{x//1000}.{x%1000:03d}" if x % 1000 else str(x//1000)


def raw_input(k, d, separators):
    u, l, _, base = parameters(k, d)
    step = 3 if separators else 2
    assert step*k-(step-2) <= 500
    jobs = [f"{token(min(100000, max(0, base-100000*j)))} 0 1 1" for j in range(500)]
    windows = [f"{i+1} {i+1}" for i in range(500)]
    rows = ["500 1 1000000000000000", *jobs]
    for coeff in (240, 3):
        table = [["0"]*500 for _ in range(500)]
        for i, z in enumerate([-(k+2)]*u+[k]*(u+1)+[-1]*l):
            a = step*i
            windows[a] = windows[a+1] = f"{a+1} {a+2}"
            x, y = (a, a+1) if z < 0 else (a+1, a)
            table[x][y] = token(abs(z)*coeff)
        rows.extend(" ".join(line) for line in table)
    return ("\n".join(rows+["0", *windows])+"\n").encode("ascii")


def readback(k, d, separators):
    u, l, offset, base = parameters(k, d)
    path = ROOT/f"family-{k}-{d}.in.gz"
    raw = raw_input(k, d, separators)
    if sys.argv[1:] == ["--emit"]:
        path.write_bytes(gzip.compress(raw, compresslevel=9, mtime=0))
    assert gzip.decompress(path.read_bytes()) == raw
    fields = iter(raw.decode("ascii").split())
    n, init, budget = [int(next(fields)) for _ in range(3)]
    q = F()
    for j in range(n):
        x, out, pin, pout = [F(next(fields)) for _ in range(4)]
        assert 0 <= x <= 100 and 1000 % x.denominator == 0 and (out, pin, pout) == (0, 1, 1)
        q += x
    assert q == F(base, 1000) and n == 500 and init == 1 and budget == 10**15
    tables = []
    for upper in (100, 1):
        tab = {}
        for i in range(n):
            for j in range(n):
                val = next(fields)
                if val != "0":
                    val = F(val)
                    assert i != j and 0 < val <= upper and 1000 % val.denominator == 0
                    tab[i, j] = val
        tables.append(tab)
    assert int(next(fields)) == 0
    windows = [tuple(int(next(fields)) for _ in range(2)) for _ in range(n)]
    assert next(fields, None) is None
    starts = [j for j, (a, b) in enumerate(windows) if a == j+1 and b == j+2]
    assert len(starts) == k and all(windows[j] == windows[j+1] for j in starts)
    assert min(b-a for a, b in zip(starts, starts[1:])) == (3 if separators else 2)
    assert all(w == (j+1, j+1) or j in starts or j-1 in starts for j, w in enumerate(windows))
    for tab, coeff in zip(tables, (240, 3)):
        assert len(tab) == k
        for i, w in enumerate([-(k+2)]*u+[k]*(u+1)+[-1]*l):
            j = starts[i]
            assert tab.get((j+1, j), 0)-tab.get((j, j+1), 0) == F(w*coeff, 1000)

    def physical(x, y, z):
        seq = list(range(n))
        for ix in list(range(x))+list(range(u, u+y))+list(range(2*u+1, 2*u+1+z)):
            j = starts[ix]
            seq[j], seq[j+1] = seq[j+1], seq[j]
        assert sorted(seq) == list(range(n))
        assert all(windows[task][0] <= h+1 <= windows[task][1] for h, task in enumerate(seq))
        fee = sum(init for _ in seq)
        assert fee == n <= budget
        g, risk = [sum(tab.get(p, 0) for p in zip(seq, seq[1:])) for tab in tables]
        layer = k*y-(k+2)*x-z
        assert g == F(240*(offset+layer), 1000) and risk == F(3*(offset+layer), 1000)
        _, _, display = bounds(q, n, budget, fee, g, risk)
        return dict(x=x, y=y, z=z, s=layer, points_1e10=display)

    entries = [physical(0, 0, 0), physical(u, u+1, l), physical(0, 0, 1),
               physical(u, u+1, 0), physical(u, u+1, 1)]
    assert {e["s"] for e in entries} == {-1, 0, 1, l, l+1}
    scores = {e["s"]: e["points_1e10"] for e in entries}
    assert max(scores[-1], scores[l+1]) < scores[0] < min(scores[l], scores[1])
    number = 1+sum(comb(u, i)*comb(u+1, i)*sum(comb(l, j) for j in range(2*i+1, l+1))
                   for i in range(d))
    return dict(k=k, d=d, u=u, group_sizes=[u, u+1, l], isolated=separators,
                high_count=number, input_sha256=sha256(raw).hexdigest(), raw_examples=entries,
                radius=radius(k, d, k), width=l+1, reconstruction=max(l+1, u+2),
                two_cohort_cap=d+(k % 2)+1)


def uniform():
    count = isolated = 0
    margin = F(1)
    for k in range(8, 251):
        for d in range(2, k//4+1):
            count += 1
            isolated += 3*k-1 <= 500
            u, l, offset, base = parameters(k, d)
            assert 32000000 <= base <= 40000000
            assert (k+2)*240 <= 100000 and (k+2)*3 <= 1000
            h = F(l, 2)+F(1, 6)
            assert F(base, 1000)+F(240, 1000)*(offset+h) == 40000
            assert 0 <= F(3, 1000)*(offset+h) < F(1, 5)*500
            delta = F(6, 10**6)
            assert delta*(h+1) < F(4, 10000)
            loss = 35*delta**2/2*(F(9995, 10000)*(l+1-h)**2 - F(10005, 10000)*h*h)
            margin = min(margin, loss)
            assert radius(k, d, l+1) == 2*u+2
    assert margin > F(10, 10**10)
    return dict(parameter_pairs=count, fully_separated_pairs=isolated, bad_to_start_gap_lower=str(margin))


if __name__ == "__main__":
    print(json.dumps(dict(all_parameters=uniform(),
                          tiny=[tiny(k, d) for k in range(8, 15) for d in range(2, k//4+1)],
                          actual=[readback(167, 41, True), readback(250, 62, False)]), indent=2))
