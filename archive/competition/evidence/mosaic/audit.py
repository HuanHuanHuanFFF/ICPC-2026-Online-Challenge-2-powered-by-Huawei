"""Independent grading of explicit fixtures. Run with python -B audit.py.

All input arithmetic uses integers in milli-units. For a positive rational t,
successive even/odd Taylor sums bound exp(-t) from above/below.
"""
from __future__ import annotations

import hashlib
import json
import math
import re
from collections import Counter
from fractions import Fraction as F
from itertools import product
from pathlib import Path

import fixtures

HERE = Path(__file__).resolve().parent
N = 500_000
UNIT = F(1, 10**10)


def parse(raw):
    tokens = iter(raw.split())

    def read():
        t = next(tokens)
        assert t.isdigit()
        return int(t)

    def real(u):
        if u == b"0":
            return 0
        assert re.fullmatch(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?", u)
        a, _, b = u.partition(b".")
        return int(a) * 1000 + int(b.ljust(3, b"0"))

    n, L, B = read(), read(), read()
    assert L == 1
    tasks = {x: [real(next(tokens)), read(), read(), read()]
             for x in range(1, n+1)}
    dense = {}
    for t in (0, 1):
        for i in range(1, n+1):
            for j in range(1, n+1):
                v = real(next(tokens))
                if v:
                    dense.setdefault((i, j), [0, 0])[t] = v
    assert read() == 0  # no precedence edges
    windows = {x: (read(), read()) for x in range(1, n+1)}
    assert next(tokens, None) is None
    return n, B, tasks, dense, windows


def interval(t):
    assert 0 <= t < 2
    # E_25(t) <= exp(-t) <= E_24(t) by the signed Lagrange remainder.
    term = high = F(1)
    for i in range(1, 25):
        term *= -t / i
        high += term
    return high - term*t/25, high


def bounded(lo, hi, digits=18):
    scale = 10**digits
    a, b = (lo*scale).__floor__(), (hi*scale).__ceil__()

    def render(v):
        sgn = "-" if v < 0 else ""
        return f"{sgn}{abs(v)//scale}.{abs(v)%scale:0{digits}d}"
    return [render(a), render(b)]


def grade(data, family, k, pinned, direct):
    n, B, jobs, edges, windows = data
    assert 1 <= n <= 500 and 1 <= B <= 10**15
    assert set(jobs) == set(windows) == set(range(1, n + 1))
    for q, o, p, w in jobs.values():
        assert 0 <= q <= 100_000 and 0 <= o <= 50_000
        assert 1 <= p <= 10_000 and 1 <= w <= 10_000
    for (a, b), (g, r) in edges.items():
        assert a in jobs and b in jobs and a != b
        assert 0 <= g <= 100_000 and 0 <= r <= 1000
    groups = {}
    for j, win in windows.items():
        lo, hi = win
        assert 1 <= lo <= j <= hi <= n and hi - lo <= 1
        groups.setdefault(win, set()).add(j)
    pairs, other = [], {}
    for win, occupants in sorted(groups.items()):
        assert occupants == set(range(win[0], win[1]+1))
        if len(occupants) == 2:
            pairs.append(win)
            a, b = win
            other[a], other[b] = b, a
    assert len(pairs) == k
    if pinned:
        assert all(b + 1 < c for (_, b), (c, _) in zip(pairs, pairs[1:]))
    # Every legal order is a corner, by the disjoint windows. Compute
    # single-pair increments, checking mixed terms at each shared boundary.
    Q = sum(job[0] for job in jobs.values())
    U = Q + 100_000*(n-1)
    X, R, C, length = Q, 0, 0, 1
    delta = {}
    for i, j in pairs:
        _, oi, pi, _ = jobs[i]
        _, oj, pj, _ = jobs[j]
        delta[i] = [0, 0, oj*pi-oi*pj]
    for a in range(1, n+1):
        _, o, p, w = jobs[a]
        C += length*p + o*w
        length += o
        if a == n:
            break
        b = a+1
        v00 = edges.get((a, b), (0, 0))
        X += v00[0]
        R += v00[1]
        if other.get(a) == b:
            alt = edges.get((b, a), (0, 0))
            for j in (0, 1):
                delta[a][j] += alt[j] - v00[j]
            continue
        x, y = other.get(a, a), other.get(b, b)
        v10 = edges.get((x, b), (0, 0))
        v01 = edges.get((a, y), (0, 0))
        v11 = edges.get((x, y), (0, 0))
        for j in (0, 1):
            assert v11[j]+v00[j] == v01[j]+v10[j]
            if x != a:
                delta[min(a, x)][j] += v10[j] - v00[j]
            if y != b:
                delta[min(b, y)][j] += v01[j] - v00[j]
    assert X + sum(min(0, g) for g, _, _ in delta.values()) > 0
    assert C + sum(max(0, d) for _, _, d in delta.values()) <= B
    count = Counter(tuple(row) for row in delta.values())
    assert len(count) == 2
    large, small = sorted(count, reverse=True)
    assert large[0] > 0 > small[0]
    m, h = count[large], count[small]
    assert m+h == k
    if family == "scale":
        c = max(1, n//5)
        assert m == k-1 and h == 1 and B == C == n
        assert X == c*(N-3) and R == 8*m-3
        assert large == (8*c, 8, 0) and small == (-c*R, -R, 0)
        assert 4*X >= U and F(C, B)+F(R, N) <= F(1004, 1000)
    if family == "zero":
        assert m == k-1 and h == 1 and X == N and R == 0
        assert large == (500, 500, 0) and small == (-500*m, 0, -500_000_000)
        assert F(1, 4_000_000) <= F(-small[2], B)-F(m,1000) < F(251,10**9)
    if not direct:
        assert family in ("scale", "zero")
        return

    def grade_word(word):
        assert len(set(word)) == len(word) == n
        x, r, c, prefix, prior = 0, 0, 0, 1, None
        for i, j in enumerate(word, 1):
            assert windows[j][0] <= i <= windows[j][1]
            q, output, in_price, out_price = jobs[j]
            c += prefix*in_price+output*out_price
            prefix += output
            g, risk = edges.get((prior, j), (0, 0))
            x += q+g
            r += risk
            prior = j
        assert 0 < x <= U and 0 < c <= B and 0 <= r <= 1000*(n-1)
        return x, r, c

    pos, neg = ([i for i, d in delta.items() if tuple(d) == typ]
                for typ in (large, small))
    results = {}
    total = 0
    for i, j in product(range(m+1), range(h+1)):
        word = list(range(1, n+1))
        for a in pos[:i] + neg[:j]:
            word[a-1], word[a] = word[a], word[a-1]
        mom = grade_word(word)
        assert mom == tuple(v+i*w+j*z for v,w,z in zip((X,R,C),large,small))
        x, r, c = mom
        t = F(c,B)+F(r,N)
        lo, hi = (v*F(100*x,U) for v in interval(t))
        results[i, j] = lo, hi
        total += math.comb(m,i)*math.comb(h,j)
    assert total == 2**k
    old = results.pop((0, 0))
    new = results.pop((m, h))
    proper = max(results, key=lambda ij: results[ij][1])
    assert new[0] > old[1] + UNIT and old[0] > results[proper][1]
    if family not in ("extreme","nearest","floor"):
        assert old[0] > results[proper][1] + UNIT
    rounded = []
    truncated = []
    for score in (old,results[proper],new):
        a, b = (round(q/UNIT) for q in score)
        assert a == b
        rounded.append(a)
        a, b = (math.floor(q/UNIT) for q in score)
        assert a == b
        truncated.append(a)
    if family in ("nearest","floor"):
        a,b,c = rounded if family == "nearest" else truncated
        assert c > a > b
    return dict(n=n, k=k, pinned=pinned, family=family, B=B, Q=Q, U=U,
                base_X_R_C=[X,R,C], types=[[m,*large], [h,*small]],
                count_classes=(m+1)*(h+1), covered=str(total),
                base=bounded(*old), full=bounded(*new),
                gain=bounded(new[0]-old[1],new[1]-old[0]),
                closest_proper=proper, rounded_units_base_proper_full=rounded,
                floor_units_base_proper_full=truncated,
                loss=bounded(old[0]-results[proper][1],old[1]-results[proper][0]))


def main():
    assert __debug__
    checks, tables = [], []
    for pin, maximum in [(True,167), (False,250)]:
        for family in ("zero", "scale"):
            for k in range(2, maximum+1):
                grade(fixtures.instance(family,k,pin), family,k,pin,False)
            checks.append(dict(family=family, pinned=pin, first=2, last=maximum))
        for family,k in [("scale",2),("scale",maximum),("zero",2),
                         ("zero",maximum),("seven",7),("margin",maximum),
                         ("extreme",maximum),("nearest",maximum),("floor",maximum)]:
            raw = fixtures.stream(fixtures.instance(family,k,pin))
            report = grade(parse(raw),family,k,pin,True)
            report["sha256"] = hashlib.sha256(raw).hexdigest()
            tables.append(report)
    result = dict(exhaustive_parameter_checks=checks, exact_corner_type_checks=tables)
    path = HERE/"witnesses.json"
    path.write_bytes((json.dumps(result,indent=2)+"\n").encode("ascii"))
    print(f"OK ({len(tables)} full serializations). See {path.name}.")


if __name__ == "__main__":
    main()
