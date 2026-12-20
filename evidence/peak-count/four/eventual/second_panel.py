"""The one-special plus one three-unary family, read through the native windows and tariffs."""
from fractions import Fraction as F
import gzip
from hashlib import sha256
from itertools import permutations
from math import factorial
from pathlib import Path
import sys
from physical import panel, item
from second import next_size


def source(g, adjacent):
    n = 6*g+1
    lines = panel(g).decode("ascii").splitlines()
    for t in range(2):
        begin = 1+n*(t+1)
        for i in (1, 6, 7, 8, 9, 10, 11, 12):
            row = lines[begin+i].split()
            for j in range(7, 13):
                val = 0
                if i in (1, 6):
                    val = 500*(j == 12)
                elif i in (7, 12) and j in (8, 9):
                    val = (500 if adjacent else 1)*((i == 12) ^ (j == 9))
                elif i == 9 and j == 8:
                    val = 0 if adjacent else 500
                elif i in (8, 9) and j in (10, 11):
                    val = (i == 8) ^ (j == 11)
                elif i == 11 and j == 10:
                    val = 0 if adjacent else 500
                elif i in (10, 11) and j in (7, 12):
                    val = (500 if adjacent else 1)*((i == 10) ^ (j == 7))
                row[j] = item((t+1)*val)
            lines[begin+i] = " ".join(row)
    return ("\n".join(lines)+"\n").encode("ascii")


def inspect(raw, adjacent):
    tokens = iter(raw.split())

    def units():
        text = next(tokens)
        whole, _, frac = text.partition(b".")
        assert whole.isdigit() and len(frac) <= 3
        return int(whole)*1000+int(frac.ljust(3, b"0"))

    n, L, budget = (int(next(tokens)) for _ in range(3))
    g = n//6
    assert n == 6*g+1 <= 500 and n == budget and L == 1
    tasks = [(units(), int(next(tokens)), int(next(tokens)), int(next(tokens))) for _ in range(n)]
    assert all(0 <= q <= 100000 and o == 0 and a == b == 1 for q, o, a, b in tasks)
    Q = sum(q for q, o, a, b in tasks)
    assert Q == 249125-501*(g-1)
    S, R = [[[units() for i in range(n)] for j in range(n)] for k in range(2)]
    for i in range(n):
        for j in range(n):
            assert 0 <= S[i][j] <= 500 and R[i][j] == 2*S[i][j]
            assert i != j or S[i][j] == 0
            if (i-1)//6 != (j-1)//6:
                assert S[i][j] == 500*(i in (1, 6) and j == 12)+250*(i == 0 and j == 6)
    assert int(next(tokens)) == 0
    windows = [(int(next(tokens))-1, int(next(tokens))-1) for i in range(n)]
    assert windows[0] == (0, 0) and next(tokens, None) is None
    pieces = []
    for start in range(1, n, 6):
        ids = range(start, start+6)
        assert all(start <= windows[i][0] <= windows[i][1] < start+6 for i in ids)
        block, table = {}, {}
        for word in permutations(ids):
            if not all(windows[i][0] <= pos <= windows[i][1] for i, pos in zip(word, ids)):
                continue
            x, y, z = (int(word[i] != start+i) for i in (0, 1, 3))
            index = x+2*y+4*z
            assert index not in block
            block[index] = word
            t = (start-1,)+word
            val = sum(S[i][j] for i, j in zip(t, t[1:]))
            if start == 1:
                assert val == 250*(3, 2, 3, 6)[x+y+z]
            elif start == 7:
                if adjacent:
                    assert val == 500*(x+(x ^ y)+(x ^ z))+(y ^ z)
                else:
                    assert val == 500*(x+y+z)+(x ^ y)+(y ^ z)+(z ^ x)
            else:
                assert val == 500*((x ^ y)+z)+(y ^ z)+(z ^ x)
            table[index] = val
        assert len(block) == 8
        assert all(table[0]+table[i+j] != table[i]+table[j] for i, j in ((1, 2), (2, 4), (1, 4)))
        pieces.append(block)

    cache = {}
    denom = (Q+100000*(n-1))*factorial(36)*250000**36

    def point(mask):
        word = (0,)+sum((block[mask >> (3*j) & 7] for j, block in enumerate(pieces)), ())
        assert sorted(word) == list(range(n))
        tokens, bill, gain, risk = L, 0, 0, 0
        for j, i in enumerate(word):
            assert windows[i][0] <= j <= windows[i][1]
            q, o, a, b = tasks[i]
            bill += tokens*a+o*b
            tokens += o
            gain += q
            if j:
                gain += S[word[j-1]][i]
                risk += R[word[j-1]][i]
        assert bill == budget and risk == 2*(gain-Q)
        x, y, z = (mask >> i & 1 for i in (3, 4, 5))
        extended = x+(x ^ y)+(x ^ z) if adjacent else x+y+z
        rank = (0, -1, 0, 1)[(mask & 7).bit_count()]+extended-1
        for j in range(2, g):
            x, y, z = ((mask >> (3*j+i)) & 1 for i in range(3))
            rank += (x ^ y)+z-1
        assert (abs(gain-250000) <= 208) == (rank == 0)
        if gain not in cache:
            s = power = 1
            for i in range(1, 37):
                power *= -(250000+gain-Q)
                s = s*250000*i+power
            lo, hi = 100*gain*(s-power), 100*gain*s
            left, right = ((2*v*10**10+denom)//(2*denom) for v in (lo, hi))
            assert left == right
            cache[gain] = lo, hi, left
        return *cache[gain], rank

    if g <= 5:
        values = [point(x) for x in range(1 << (3*g))]
        found = ten = 0
        minstep = 10**13
        for x, (lo, hi, q, rank) in enumerate(values):
            others = [values[x ^ (1 << j)] for j in range(3*g)]
            if rank == 0:
                assert all(lo > v[1] for v in others)
                minstep = min(minstep, min(q-v[2] for v in others))
            else:
                assert any(hi < v[0] for v in others)
            found += all(lo > v[1] for v in others)
            ten += all(q > v[2] for v in others)
        assert next_size(g) == found == ten
        print("g", g, "words", len(values), "peaks both", found, "minimum ten-place units", minstep)
    else:
        for i in range(g):
            for j in range(8):
                point(j << (3*i))
        print("g", g, "local assignments", 8*g, "expanded SHA256", sha256(raw).hexdigest())


if __name__ == "__main__":
    loggap = F(292**2, 2*250292**2)-F(208**2, 2*249792**2)
    assert F(100*200000, 50150000*8)*loggap > F(1, 10**8)
    print("uniform raw lower", float(F(100*200000, 50150000*8)*loggap))
    for adjacent in (False, True):
        print("adjacent extreme states", adjacent)
        for g in (2, 3, 4, 5, 83):
            raw = source(g, adjacent)
            if g == 83:
                path = Path(__file__).with_name("second-star499.in.gz" if adjacent else "second499.in.gz")
                if "--fixtures" in sys.argv and not path.exists():
                    path.write_bytes(gzip.compress(raw, mtime=0))
                assert gzip.decompress(path.read_bytes()) == raw
            inspect(raw, adjacent)
