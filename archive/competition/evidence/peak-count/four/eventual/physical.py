"""Generate and independently read the one-special-triangle panel."""
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
import gzip
from hashlib import sha256
from itertools import permutations, product
from math import comb, factorial
from pathlib import Path
import sys


def item(x):
    return str(x//1000) if x%1000 == 0 else f"{x//1000}.{x%1000:03d}"


def panel(g):
    n = 6*g+1
    q = 249125-501*(g-1)
    matrix = [[0]*n for _ in range(n)]
    windows = [(1, 1)]
    for a in range(1, n, 6):
        windows.extend((a+i, a+j) for i, j in ((1, 6), (2, 3), (2, 3), (4, 5), (4, 5), (1, 6)))
        for x, y, z in product((0, 1), repeat=3):
            p, u = a+5*x, a+5-5*x
            v, w = a+1+y, a+2-y
            s, t = a+3+z, a+4-z
            if a == 1:
                matrix[0][p] = 250*x
                matrix[p][v] = 250*(x == y)
                matrix[v][w] = 250*y
                matrix[w][s] = 250*(y == z)
                matrix[s][t] = 250*z
                matrix[t][u] = 250*(z == x)
            else:
                matrix[p][v] = 500*(x ^ y)
                matrix[w][s] = y ^ z
                matrix[s][t] = 500*z
                matrix[t][u] = z ^ x
    rows = [f"{n} 1 {n}"]
    rows.extend(item(min(100000, max(0, q-i*100000)))+" 0 1 1" for i in range(n))
    for multiplier in (1, 2):
        rows.extend(" ".join(item(v*multiplier) for v in row) for row in matrix)
    rows.append("0")
    rows.extend(f"{i} {j}" for i, j in windows)
    return ("\n".join(rows)+"\n").encode("ascii")


def binomial_checks():
    outer = F(293**2, 2*250293**2)
    inner = F(207**2, 2*249793**2)
    absolute = F(100*200000, 50150000*8)*(outer-inner)
    assert absolute > F(1, 10**8)
    for g in range(1, 84):
        n = 6*g+1
        q = 249125-501*(g-1)
        upper = 1500+(g-1)*1002
        assert n <= 500 and 200000 < q < 250000 and q+upper < 300000
        assert 1+F(upper, 250000) < 2 and q+100000*(n-1) <= 50150000
        target = 2**g*comb(2*g, g)
        count = 0
        for f, multiplicity in ((-1, 3), (0, 4), (3, 1)):
            for j in range(2*g-1):
                principal = 2*(j-g+1)+f
                central = principal in (0, 1)
                if central:
                    count += 2**(g-1)*multiplicity*comb(2*g-2, j)
                for extra in (0, 2*(g-1)):
                    x = q+250*(f+3)+500*j+extra
                    assert x == 250000+250*principal-125+extra-(g-1)
                    assert abs(x-250000) <= 207 if central else abs(x-250000) >= 293
        assert count == target
    print("panel counts and uniform separation checked for g=1..83")
    print("log gap lower", float(outer-inner), "raw gap lower", float(absolute))


def read(raw):
    fields = iter(raw.split())

    def milli():
        token = next(fields)
        left, _, right = token.partition(b".")
        assert left.isdigit() and len(right) <= 3
        return 1000*int(left)+int(right.ljust(3, b"0"))

    n, initial, budget = (int(next(fields)) for _ in range(3))
    g = n//6
    assert n == 6*g+1 <= 500 and initial == 1 and budget == n
    tasks = [(milli(), int(next(fields)), int(next(fields)), int(next(fields))) for i in range(n)]
    assert all(0 <= q <= 100000 and o == 0 and p == r == 1 for q, o, p, r in tasks)
    quality = sum(t[0] for t in tasks)
    assert quality == 249125-501*(g-1)
    gain, risk = [[[milli() for j in range(n)] for i in range(n)] for k in range(2)]
    for i in range(n):
        for j in range(n):
            assert 0 <= gain[i][j] <= 500 and risk[i][j] == 2*gain[i][j]
            assert i != j or gain[i][j] == 0
            if i == 0 or j == 0:
                assert (i == 0 and 1 <= j <= 6) or gain[i][j] == 0
            elif (i-1)//6 != (j-1)//6:
                assert gain[i][j] == 0
    assert int(next(fields)) == 0
    windows = [(int(next(fields))-1, int(next(fields))-1) for i in range(n)]
    assert next(fields, None) is None and windows[0] == (0, 0)
    vocab = []
    for offset in range(1, n, 6):
        ids = range(offset, offset+6)
        assert all(offset <= windows[i][0] <= windows[i][1] < offset+6 for i in ids)
        pieces = {}
        weights = {}
        for word in permutations(ids):
            if not all(windows[i][0] <= j <= windows[i][1] for i, j in zip(word, ids)):
                continue
            mask = sum((word[j] != offset+j) << h for h, j in enumerate((0, 1, 3)))
            assert mask not in pieces
            pieces[mask] = word
            seq = (0,)+word if offset == 1 else word
            actual = sum(gain[i][j] for i, j in zip(seq, seq[1:]))
            if offset == 1:
                expected = 250*(3, 2, 3, 6)[mask.bit_count()]
            else:
                x, y, z = (mask >> i & 1 for i in range(3))
                expected = 500*((x ^ y)+z) + (x ^ z)+(y ^ z)
            assert actual == expected
            weights[mask] = actual
        assert len(pieces) == 8
        for a, b in ((1, 2), (2, 4), (1, 4)):
            assert weights[0]+weights[a+b] != weights[a]+weights[b]
        vocab.append(pieces)

    bounds = {}
    denominator = (quality+100000*(n-1))*factorial(36)*250000**36

    def read_word(state):
        word = (0,)+sum((v[state >> (3*j) & 7] for j, v in enumerate(vocab)), ())
        assert sorted(word) == list(range(n))
        tokens, bill, x, t = initial, 0, 0, 0
        for j, i in enumerate(word):
            assert windows[i][0] <= j <= windows[i][1]
            q, o, p, r = tasks[i]
            bill += tokens*p+o*r
            tokens += o
            x += q
            if j:
                x += gain[word[j-1]][i]
                t += risk[word[j-1]][i]
        assert bill == budget and t == 2*(x-quality)
        sign = (state & 7).bit_count()
        rank = (0, -1, 0, 1)[sign]
        f0 = (0, -1, 0, 3)[sign]
        extra = 0
        for j in range(1, g):
            u, v, w = (state >> (3*j+i) & 1 for i in range(3))
            rank += (u ^ v)+w-1
            extra += (u ^ w)+(v ^ w)
        assert x == 250000+500*(rank-(0, -1, 0, 1)[sign])+250*f0-125+extra-(g-1)
        if x not in bounds:
            a = 250000+x-quality
            assert 0 < a < 500000
            power = value = 1
            for degree in range(1, 37):
                power *= -a
                value = value*degree*250000+power
            lo, hi = 100*x*(value-power), 100*x*value
            low, high = ((2*t*10**10+denominator)//(2*denominator) for t in (lo, hi))
            assert low == high
            with localcontext() as ctx:
                ctx.prec = 65
                direct = D(100)*x/(quality+100000*(n-1))*(-D(bill)/budget-D(t)/500000).exp()
                assert D(lo)/denominator < direct < D(hi)/denominator
                assert direct.quantize(D("1e-10")) == D(low)/10**10
            bounds[x] = lo, hi, low
        return *bounds[x], rank

    if g <= 4:
        data = [read_word(x) for x in range(1 << (3*g))]
        count = rounded = 0
        separation = denominator
        decimal_gap = 10**12
        for x, (lo, hi, number, rank) in enumerate(data):
            adjacent = [data[x ^ (1 << j)] for j in range(3*g)]
            if rank == 0:
                assert all(lo > b and number > c for a, b, c, _ in adjacent)
                separation = min(separation, min(lo-b for a, b, c, _ in adjacent))
                decimal_gap = min(decimal_gap, min(number-c for a, b, c, _ in adjacent))
            else:
                assert any(hi < a for a, b, c, _ in adjacent)
            count += all(lo > b for a, b, c, _ in adjacent)
            rounded += all(number > c for a, b, c, _ in adjacent)
        assert count == rounded == 2**g*comb(2*g, g)
        print("g", g, "words", len(data), "peaks", count, "gap lower",
              float(F(separation, denominator)), "ten-place units", decimal_gap)
    else:
        for i in range(g):
            for j in range(8):
                read_word(j << (3*i))
        print("g", g, "local assignments", 8*g, "expanded SHA256", sha256(raw).hexdigest())


if __name__ == "__main__":
    binomial_checks()
    root = Path(__file__).resolve().parent
    for g in (1, 2, 3, 4, 83):
        source = panel(g)
        if g in (4, 83):
            path = root / ("one25.in" if g == 4 else "one499.in.gz")
            if "--fixtures" in sys.argv and not path.exists():
                path.write_bytes(source if g == 4 else gzip.compress(source, mtime=0))
            raw = path.read_bytes()
            if g == 83:
                raw = gzip.decompress(raw)
            assert source == raw
        else:
            raw = source
        read(raw)
