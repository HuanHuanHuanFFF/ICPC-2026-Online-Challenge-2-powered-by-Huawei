"""Read back the saturated matching panels, including the actual decimal format."""
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
import gzip
from hashlib import sha256
from itertools import product
from math import comb, factorial
from pathlib import Path
import sys


def panel(b):
    n = 4*b
    quality = 250000 - 250*b
    data = [f"{n} 1 500800"]
    for i in range(n):
        q = max(0, min(100000, quality - 100000*i))
        data.append(f"{q//1000}.{q%1000:03d} {i%2} 1 1")
    for marker in ("0.500", "1"):
        rows = [["0"]*n for _ in range(n)]
        for g in range(b):
            for x, y in product((0, 1), repeat=2):
                if (x ^ y) ^ (g < b//2):
                    rows[4*g+1-x][4*g+2+y] = marker
        data.extend(" ".join(row) for row in rows)
    data.append("0")
    data.extend(f"{2*(i//2)+1} {2*(i//2)+2}" for i in range(n))
    return ("\n".join(data)+"\n").encode("ascii")


def read(raw):
    data = iter(raw.split())

    def milli():
        num = next(data)
        a, _, b = num.partition(b".")
        assert a.isdigit() and len(b) <= 3
        return int(a)*1000 + int(b.ljust(3, b"0"))

    n, L, B = (int(next(data)) for _ in range(3))
    assert 2 <= n <= 500 and L == 1 and B == 500800
    tasks = [(milli(), int(next(data)), int(next(data)), int(next(data))) for i in range(n)]
    assert all(0 <= q <= 100000 and o == i%2 and p == r == 1
               for i, (q, o, p, r) in enumerate(tasks))
    matrices = [[[milli() for j in range(n)] for i in range(n)] for _ in range(2)]
    assert int(next(data)) == 0
    win = [(int(next(data))-1, int(next(data))-1) for _ in range(n)]
    assert next(data, None) is None
    assert all((a, z) == (i-(i%2), i-(i%2)+1) for i, (a, z) in enumerate(win))
    k, b = n//2, n//4
    assert 4*b == n and b%2 == 0
    Q = sum(x[0] for x in tasks)
    assert Q+500*(b//2) == 250000
    for i in range(n):
        for j in range(n):
            hit = (i//4 == j//4 and i%4 <= 1 and j%4 >= 2 and
                   ((i%2 != j%2) == (i < n//2)))
            assert matrices[0][i][j] == 500*hit
            assert matrices[1][i][j] == 1000*hit

    def record(mask):
        word = [i ^ ((mask >> (i//2)) & 1) for i in range(n)]
        assert sorted(word) == list(range(n))
        tokens, cost, gain, risk = L, 0, 0, 0
        for pos, i in enumerate(word):
            assert win[i][0] <= pos <= win[i][1]
            q, o, p, r = tasks[i]
            cost += tokens*p + o*r
            tokens += o
            gain += q
            if pos:
                gain += matrices[0][word[pos-1]][i]
                risk += matrices[1][word[pos-1]][i]
        z = sum(((mask >> (2*g)) & 3 in (0, 3)) == (g < b//2) for g in range(b))
        h = mask.bit_count()
        assert cost == k*k + 2*k + h <= B
        assert gain == Q+500*z and risk == 1000*z
        return z, h

    # Every possible single-bit step has delta Z=+-1 and delta H=+-1.
    # Check even unattainable pairs of those totals, which gives a uniform bound.
    den0 = 5*B
    denom = (Q+100000*(n-1))*factorial(22)*den0**22

    def endpoint(z, h):
        x = Q+500*z
        cost = k*k + 2*k + h
        numer = 5*cost + (B//100)*z
        assert 0 < numer < den0 and 100*(B//100) == B
        p = acc = 1
        for degree in range(1, 23):
            p *= -numer
            acc = acc*den0*degree + p
        lo, hi = 100*x*(acc-p), 100*x*acc
        low, high = ((2*v*10**10+denom)//(2*denom) for v in (lo, hi))
        assert low == high
        return lo, hi, low

    table = {(z, h): endpoint(z, h) for z in range(b+1) for h in range(k+1)}
    min_gap, min_step, checked = denom, 10**12, 0
    for z in range(b):
        for h in range(k+1):
            for h2 in (h-1, h+1):
                if 0 <= h2 <= k:
                    improved, other = table[z, h], table[z+1, h2]
                    if z < b//2:
                        improved, other = other, improved
                    min_gap = min(min_gap, improved[0]-other[1])
                    min_step = min(min_step, improved[2]-other[2])
                    checked += 1
    assert min_gap > 0 and min_step > 0
    assert record(0) == (b//2, 0)
    assert record((1 << k)-1) == (b//2, k)
    peaks = 2**b * comb(b, b//2)
    if k < 20:
        words = [record(i) for i in range(1 << k)]
        count = rounded = 0
        for i, totals in enumerate(words):
            value = table[totals]
            others = [table[words[i ^ (1 << j)]] for j in range(k)]
            count += all(value[0] > near[1] for near in others)
            rounded += all(value[2] > near[2] for near in others)
        assert count == rounded == peaks
        print("small full words", len(words), "both peak counts", count)
    else:
        for group in range(b):
            for state in range(4):
                record(state << (2*group))
        print("large local assignments", 4*b, "expanded SHA256", sha256(raw).hexdigest())
    with localcontext() as ctx:
        ctx.prec = 110
        reference = (D(100)*250000/(Q+100000*(n-1)) *
                     (-D(k*k+2*k+b)/B-D(b)/1000).exp())
        for h in (0, k):
            raw_end = (D(100)*250000/(Q+100000*(n-1)) *
                       (-D(k*k+2*k+h)/B-D(b)/1000).exp())
            lo, hi, rounded = table[b//2, h]
            assert D(lo)/denom < raw_end < D(hi)/denom
            assert raw_end.quantize(D("1e-10")) == D(rounded)/10**10
            coefficient = (raw_end/reference).ln()/(D(b)/10**6)
            assert abs(coefficient-(1 if h == 0 else -1)*D(10**6)/B) < D("1e-50")
    print("n", n, "budget", B, "bill range", k*k+2*k, k*k+3*k, "Z,H grid", len(table),
          "comparisons", checked)
    print("strict peaks unrounded and rounded", peaks, "max log coefficient", F(10**6, B))
    print("raw gap lower", float(F(min_gap, denom)), "ten-place gap units", min_step)


if __name__ == "__main__":
    read(panel(6))
    path = Path(__file__).with_name("sharp496.in.gz")
    if "--fixtures" in sys.argv and not path.exists():
        path.write_bytes(gzip.compress(panel(124), compresslevel=9, mtime=0))
    uncompressed = gzip.decompress(path.read_bytes())
    assert uncompressed == panel(124)
    read(uncompressed)
