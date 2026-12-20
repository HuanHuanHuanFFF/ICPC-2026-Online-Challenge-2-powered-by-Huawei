"""Sharp conditional X spread with one exceptional switch."""
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
import gzip
from hashlib import sha256
from math import comb, factorial
from pathlib import Path
import sys


def panel(r):
    n = 4*r+2
    lines = [f"{n} 1 {n}"]
    q = 250000-499*r-250
    for i in range(n):
        value = min(100000, max(0, q-i*100000))
        lines.append(f"{value//1000}.{value%1000:03d} 0 1 1")
    for gain, special in (("0.499", "0.500"), ("0.998", "1")):
        for i in range(n):
            row = ["0"]*n
            if i%2:
                row[i-1] = special if i == n-1 else gain
            lines.append(" ".join(row))
    lines.append("0")
    lines.extend(f"{2*(i//2)+1} {2*(i//2)+2}" for i in range(n))
    return ("\n".join(lines)+"\n").encode("ascii")


def read(raw):
    items = iter(raw.split())
    n, initial, budget = (int(next(items)) for j in range(3))
    r = n//4
    assert n == 4*r+2 <= 500 and initial == 1 and budget == n

    def milli():
        t = next(items).decode()
        assert "." not in t or len(t.split(".")[1]) <= 3
        return int(D(t)*1000)

    quality = 0
    for i in range(n):
        q = milli()
        assert 0 <= q <= 100000
        quality += q
        assert tuple(int(next(items)) for j in range(3)) == (0, 1, 1)
    assert quality == 250000-499*r-250
    gain, risk = [[[milli() for i in range(n)] for j in range(n)] for t in range(2)]
    for i in range(n):
        for j in range(n):
            assert gain[i][j] == ((500 if i == n-1 else 499) if i == j+1 and i%2 else 0)
            assert risk[i][j] == 2*gain[i][j]
    assert int(next(items)) == 0
    windows = [(int(next(items))-1, int(next(items))-1) for i in range(n)]
    assert next(items, None) is None
    assert all((i & ~1, i | 1) == w for i, w in enumerate(windows))
    denom = (quality+100000*(n-1))*250000**36*factorial(36)

    def score(h, z):
        g = 499*h+500*z
        a = 250000+g
        assert a < 500000
        p = value = 1
        for j in range(1, 37):
            p *= -a
            value = value*250000*j+p
        lo, hi = 100*(quality+g)*(value-p), 100*(quality+g)*value
        p, q = ((2*u*10**10+denom)//(2*denom) for u in (lo, hi))
        assert p == q
        with localcontext() as ctx:
            ctx.prec = 70
            ref = D(100)*(quality+g)/(quality+100000*(n-1))*(-D(a)/250000).exp()
            assert D(lo)/denom < ref < D(hi)/denom
        return lo, hi, p

    values = {(h, z): score(h, z) for h in range(2*r+1) for z in range(2)}
    peak_states = set()
    worst, units, count = denom, 10**10, 0
    for (h, z), (lo, hi, p) in values.items():
        neighbors = [values[h, z ^ 1]]
        if h:
            neighbors.append(values[h-1, z])
        if h < 2*r:
            neighbors.append(values[h+1, z])
        if all(lo > end for _, end, _ in neighbors):
            assert all(p > q for _, _, q in neighbors)
            peak_states.add((h, z))
            worst = min(worst, min(lo-end for _, end, _ in neighbors))
            units = min(units, min(p-q for _, _, q in neighbors))
            count += comb(2*r, h)
        else:
            assert any(hi < start for start, _, _ in neighbors)
    assert peak_states == {(r+1, 0), (r-1, 1)}
    assert count == 2*comb(2*r, r+1)
    ratio = F(count, comb(2*r+1, r))
    assert ratio == F(2*r, 2*r+1)
    if r <= 6:
        all_values = []
        for mask in range(1 << (2*r+1)):
            order = [i ^ ((mask >> (i//2)) & 1) for i in range(n)]
            assert all(windows[i][0] <= j <= windows[i][1] for j, i in enumerate(order))
            g = sum(gain[i][j] for i, j in zip(order, order[1:]))
            t = sum(risk[i][j] for i, j in zip(order, order[1:]))
            z, h = mask >> (2*r), (mask & ((1 << (2*r))-1)).bit_count()
            assert g == 499*h+500*z and t == 2*g
            all_values.append(values[h, z])
        true = rounded = 0
        for i, s in enumerate(all_values):
            near = [all_values[i ^ (1 << j)] for j in range(2*r+1)]
            true += all(s[0] > d[1] for d in near)
            rounded += all(s[2] > d[2] for d in near)
        assert true == rounded == count
        print("small words", len(all_values))
    else:
        print("expanded SHA256", sha256(raw).hexdigest())
    var_ratio = F((2*r+1)*498**2, 2*r*499**2+500**2)
    print("n", n, "distinct totals", len(values), "peak states", sorted(peak_states),
          "counts", count, "central ratio", ratio)
    print("raw gap lower", float(F(worst, denom)), "ten-place gap units", units,
          "conditional variance ratio", var_ratio, float(var_ratio))


if __name__ == "__main__":
    read(panel(5))
    path = Path(__file__).with_name("width498.in.gz")
    if "--fixtures" in sys.argv and not path.exists():
        path.write_bytes(gzip.compress(panel(124), compresslevel=9, mtime=0))
    raw = gzip.decompress(path.read_bytes())
    assert raw == panel(124)
    read(raw)
