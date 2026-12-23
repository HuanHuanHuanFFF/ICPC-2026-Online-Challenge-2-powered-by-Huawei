"""Physical witnesses for a single active budget face. No external dependencies."""
from collections import Counter
from decimal import Decimal, getcontext
from fractions import Fraction
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import json
import zlib

HERE = Path(__file__).resolve().parent
getcontext().prec = 65
B = 500000


def milli(x):
    return f"{x//1000}.{x%1000:03d}" if x else "0"


def render(k, d, n=500):
    assert d >= 2 and 2*d-1 <= k <= 250
    assert n == 500 or (n, k, d) == (6, 3, 2)
    # x counts ordinary pairs. z and y are the last two pairs, in this order.
    m, b, p = k-2, d-2, k-d
    unit, X = (400, 50000000) if n == 500 else (4, 500000)
    base = X-unit*p - (unit//4)*(2*b-1)
    outputs = [0]*n
    for i in range(m+1):
        outputs[2*i+1] = 1
    outputs[2*m+2] = p
    # All input prices are one. All output prices except one are also one.
    fixed = sum((n-i)*o for i, o in enumerate(outputs))
    start, topup = divmod(B-(d-1)-fixed, n)
    assert 1 <= start <= 200000 and 1 <= topup+1 <= 10000
    lines = [f"{n} {start} {B}"]
    for t, o in enumerate(outputs):
        q = min(100000, base)
        base -= q
        lines.append(f"{milli(q)} {o} 1 {1+topup*int(t==1)}")
    assert not base
    for risk in (False, True):
        for i in range(n):
            row = ["0"]*n
            if i < 2*m and i%2:
                row[i-1] = milli(3 if risk else unit)
            if i == 2*m:
                row[i+1] = milli(4*p+1 if risk else unit*p)
            if i == 2*m+3 and risk:
                row[i-1] = milli(p+2)
            lines.append(" ".join(row))
    lines.append("0")
    for i in range(n):
        lines.append(f"{2*(i//2)+1} {2*(i//2)+2}" if i < 2*k else f"{i+1} {i+1}")
    return ("\n".join(lines)+"\n").encode("ascii")


def cube(k, used):
    full = (1 << k)-1
    assert 0 in used and full in used
    width = -1
    for j in range(k+1):
        bad = next(((p, mask) for index in combinations(range(k), j)
                    for p in [sum(1 << i for i in index)] for mask in range(1 << k)
                    if not mask & ~p and not any(x & p == mask for x in used)), None)
        if bad:
            break
        width = j
    end_radius = all_radius = None
    for t in range(1, k+1):
        reached = {0}
        todo = [0]
        while todo:
            a = todo.pop()
            for b in used-reached:
                if (a^b).bit_count() <= t:
                    reached.add(b)
                    todo.append(b)
        if end_radius is None and full in reached:
            end_radius = t
        if reached == used:
            all_radius = t
            break
    return dict(d=width, r_end=end_radius, r_all=all_radius, missing=bad)


def judge(k, d, raw):
    # Literal parsing and position-by-position accounting. Matrix entries are
    # read back as integer thousandths. No affine templates are used to score.
    it = iter(raw.split())
    def take():
        return int(next(it))
    def real():
        tok = next(it)
        a, _, b = tok.partition(b".")
        assert a.isdigit() and 1 <= len(a) <= 3 and len(b) <= 3
        return 1000*int(a)+int(b.ljust(3, b"0"))
    n, L, budget = take(), take(), take()
    assert n <= 500 and 0 < L <= 200000 and 0 < budget <= 10**15
    jobs = [(real(), take(), take(), take()) for _ in range(n)]
    assert all(0 <= a <= 100000 and 0 <= o <= 50000 and
               1 <= pi <= 10000 and 1 <= po <= 10000 for a, o, pi, po in jobs)
    S = [real() for _ in range(n*n)]
    R = [real() for _ in range(n*n)]
    assert max(S) <= 100000 and max(R) <= 1000 and min(S+R) >= 0
    assert not any(S[::n+1]+R[::n+1]) and take() == 0
    windows = [(take(), take()) for _ in range(n)]
    assert next(it, None) is None
    for i in range(n):
        assert windows[i] == ((2*(i//2)+1, 2*(i//2)+2) if i < 2*k else (i+1, i+1))
    # The large-cube collapse needs the boundary seams to vanish on every bit.
    for i in range(n):
        for j in range(n):
            if i//2 != j//2:
                assert S[n*i+j] == R[n*i+j] == 0
    Q = sum(row[0] for row in jobs)
    full, m, b, p = (1 << k)-1, k-2, d-2, k-d
    def run(s):
        order = list(range(n))
        for j in range(k):
            if s >> j & 1:
                order[2*j], order[2*j+1] = 2*j+1, 2*j
        assert sorted(order) == list(range(n))
        t, C, G, E = L, 0, 0, 0
        for i, a in enumerate(order):
            lo, hi = windows[a]
            assert lo <= i+1 <= hi
            _, o, pi, po = jobs[a]
            C += t*pi + o*po
            t += o
            if i:
                G += S[n*order[i-1]+a]
                E += R[n*order[i-1]+a]
        exponent = -Decimal(C)/budget-Decimal(E)/500000
        score = Decimal(100)*(Q+G)/(Q+100000*(n-1))*exponent.exp()
        return C, G, E, score
    endpoint = run(full)
    assert endpoint[0] == budget and run(0)[3] > endpoint[3]
    seen, masked, counts = set(), set(), Counter()
    rows, margin = [], Decimal(100)
    if k <= 10:
        cases = list(range(1 << k))
    else:
        cases = sorted({(1 << x)-1 | (z << m) | (y << (m+1))
                        for x in range(m+1) for z in (0, 1) for y in (0, 1)}
                       | {1 << i for i in range(k)})
    for s in cases:
        C, G, E, value = run(s)
        x = (s & ((1 << m)-1)).bit_count()
        z, y = (s >> m) & 1, (s >> (m+1)) & 1
        assert (C, G, E) == (B-(d-1)+x+z-p*y, (400 if n == 500 else 4)*(x+p*(1-z)),
                              3*x+(4*p+1)*(1-z)+(p+2)*y)
        expected = (x+z <= d-1 if not y else 0 <= x-p*z <= b)
        if C <= budget:
            masked.add(s)
        if C <= budget and value >= endpoint[3]:
            seen.add(s)
        actual = (s in seen)
        assert actual == expected
        assert (C <= budget and round(value, 10) >= round(endpoint[3], 10)) == expected
        if value != endpoint[3]:
            margin = min(margin, abs(value-endpoint[3]))
        counts["over" if C > budget else "good" if actual else "low"] += 1
        if k <= 10:
            rows.append(dict(s=s, C=C, G_milli=G, E_milli=E, good=actual,
                             points10=str(round(value, 10) if C <= budget else 0)))
    out = dict(k=k, d=d, n=n, P=p, r=k-2*d+3, B=budget, sha256=sha256(raw).hexdigest(),
               examined=len(cases), results=counts, endpoint10=str(round(endpoint[3], 10)),
               origin10=str(round(run(0)[3], 10)), min_nonzero_gap=f"{margin:.14g}")
    if k <= 10:
        out.update(all_angles=rows, direct=cube(k, seen))
        assert (out["direct"]["d"], out["direct"]["r_all"], out["direct"]["r_end"]) == (d, k-2*d+3, k-2*d+3)
    return out


def certify_bounds():
    theta = Fraction(8, 10**6)
    eps = Fraction(1, 500)
    lower = lambda t: (theta*t)**2/(2*(1+eps))
    upper = lambda t: (theta*t)**2/(2*(1-eps))
    margin = 1
    count = 0
    for d in range(2, 126):
        b = d-2
        h = Fraction(b, 2)-Fraction(1, 4)
        left, right = -1-h, b+1-h
        threshold = b-h
        gap = min(lower(left), lower(right)) - upper(threshold)
        if b:
            gap = min(gap, lower(threshold)-upper(-h))
        margin = min(margin, gap)
        for k in range(2*d-1, 251):
            count += 1
            p = k-d
            assert max(abs(theta*(-p-h)), abs(theta*(k-2-h))) < eps
            assert 0 < 4*p+1 <= 1000 and 0 < 400*p <= 100000
    subsidy = Fraction(4, 10**6)-eps*eps/(2*(1-eps))
    assert subsidy > Fraction(19, 10**7) and margin > Fraction(15, 10**12)
    return dict(parameters=count, log_gap_min=str(margin), bonus_gap_min=str(subsidy))


def run():
    out = {"bounds": certify_bounds(), "instances": []}
    for k, d, n in [(3, 2, 6), (5, 3, 500), (8, 3, 500), (10, 5, 500),
                    (250, 2, 500), (250, 64, 500), (250, 125, 500)]:
        raw = render(k,d,n)
        if k == 3:
            (HERE / "six.in").write_bytes(raw)
        if (k, d) == (250, 64):
            (HERE / "large.in.zlib").write_bytes(zlib.compress(raw, level=9))
        row = judge(k,d,raw)
        out["instances"].append(row)
        print(k, d, row["r"], row["results"], row["min_nonzero_gap"])
    (HERE / "native.json").write_bytes((json.dumps(out, indent=2, sort_keys=True)+"\n").encode())
    print(out["bounds"])


if __name__ == "__main__":
    assert __debug__
    run()
