"""Physical mixed g=3 panel. All admissible six-slot words and all corner edges are read back."""
from fractions import Fraction as F
from itertools import permutations, product
from math import factorial
from pathlib import Path
import sys


def construct():
    n = 19
    gains = [[0]*n for _ in range(n)]
    windows = [(1, 1)]
    for i, a in enumerate((1, 7, 13)):
        windows += [(a+x, a+y) for x, y in ((1, 6), (2, 3), (2, 3), (4, 5), (4, 5), (1, 6))]
        for x, y, z in product(range(2), repeat=3):
            start, end = a+5*x, a+5-5*x
            u, v = a+1+y, a+2-y
            w, t = a+3+z, a+4-z
            if i < 2:
                for prev in ([0] if i == 0 else [1, 6]):
                    gains[prev][start] = 240*(x ^ i)
                gains[start][u] = 240*((x == y) ^ i)
                gains[u][v] = 240*(y ^ i)
                gains[v][w] = 240*((y == z) ^ i)
                gains[w][t] = 240*(z ^ i)
                gains[t][end] = 240*((x == z) ^ i)
            else:
                gains[start][u] = 420*(x ^ y)
                gains[v][w] = y ^ z
                gains[w][t] = 420*z
                gains[t][end] = z ^ x
    rows = ["19 1 19", "100 0 1 1", "100 0 1 1", "48.139 0 1 1"]+["0 0 1 1"]*16
    for r in (1, 2):
        rows.extend(" ".join("0" if not x else f"0.{r*x:03d}" for x in row) for row in gains)
    rows.append("0")
    rows.extend(f"{x} {y}" for x, y in windows)
    return ("\n".join(rows)+"\n").encode("ascii")


def inspect(raw):
    fields = iter(raw.split())

    def units():
        y = 1000*F(next(fields).decode())
        assert y.denominator == 1
        return int(y)

    n, first, B = (int(next(fields)) for _ in range(3))
    assert n == B == 19 and first == 1
    tasks = [(units(), int(next(fields)), int(next(fields)), int(next(fields))) for i in range(n)]
    assert all(0 <= v <= 100000 and (o, p, t) == (0, 1, 1) for v, o, p, t in tasks)
    Q = sum(v for v, *_ in tasks)
    S, R = [[[units() for i in range(n)] for j in range(n)] for t in range(2)]
    for i, j in product(range(n), repeat=2):
        assert 0 <= S[i][j] <= 100000 and 0 <= R[i][j] <= 1000
        assert i != j or S[i][j] == R[i][j] == 0
    assert int(next(fields)) == 0
    windows = [(int(next(fields))-1, int(next(fields))-1) for i in range(n)]
    assert windows[0] == (0, 0) and next(fields, None) is None
    pieces = []
    for a in range(1, n, 6):
        ids = range(a, a+6)
        assert all(a <= windows[i][0] <= windows[i][1] < a+6 for i in ids)
        allowed = {}
        for word in permutations(ids):
            if all(windows[i][0] <= j <= windows[i][1] for i, j in zip(word, ids)):
                code = sum((1 << i) for i, pos in enumerate((0, 1, 3)) if word[pos] != a+pos)
                assert code not in allowed
                allowed[code] = word
        assert len(allowed) == 8
        pieces.append(allowed)
    scores = []
    denom = (Q+100000*(n-1))*250000**36*factorial(36)
    for mask in range(512):
        x, y, z = (mask >> i & 7 for i in (0, 3, 6))
        word = (0,)+pieces[0][x]+pieces[1][y]+pieces[2][z]
        assert sorted(word) == list(range(n))
        bill, tokens, gain, risk = 0, first, 0, 0
        for pos, i in enumerate(word):
            assert windows[i][0] <= pos <= windows[i][1]
            q, o, p, t = tasks[i]
            bill += tokens*p+o*t
            tokens += o
            gain += q
            if pos:
                gain += S[word[pos-1]][i]
                risk += R[word[pos-1]][i]
        assert bill == B and risk == 2*(gain-Q)
        f = (0, -1, 0, 3)
        rank = (0, -1, 0, 1)
        a, b, c = (z >> i & 1 for i in range(3))
        ordinary = (a ^ b)+c-1
        extra = (a ^ c)+(b ^ c)-1
        assert gain == 250000+240*(f[x.bit_count()]-f[y.bit_count()])+420*ordinary+extra
        central = rank[x.bit_count()]-rank[y.bit_count()]+ordinary == 0
        value = power = 1
        for j in range(1, 37):
            power *= -(250000+gain-Q)
            value = value*j*250000+power
        lo, hi = 100*gain*(value-power), 100*gain*value
        s, t = ((2*v*10**10+denom)//(2*denom) for v in (lo, hi))
        assert s == t
        scores.append((lo, hi, s, central, gain))
    true = rounded = 0
    gap = denom
    digitgap = 10**12
    for mask, (lo, hi, n, central, _) in enumerate(scores):
        neighbors = [scores[mask ^ (1 << j)] for j in range(9)]
        if central:
            assert all(lo > row[1] for row in neighbors)
            gap = min(gap, min(lo-row[1] for row in neighbors))
            digitgap = min(digitgap, min(n-row[2] for row in neighbors))
        else:
            assert any(hi < row[0] for row in neighbors)
        true += all(lo > row[1] for row in neighbors)
        rounded += all(n > row[2] for row in neighbors)
    assert true == rounded == 168
    for i in range(9):
        for j in range(i):
            mixed = scores[0][4]+scores[(1 << i)+(1 << j)][4] != scores[1 << i][4]+scores[1 << j][4]
            assert mixed == (i//3 == j//3)
    print("g 3 admissible", len(scores), "strict peaks", true, "rounded", rounded,
          "raw gap lower", float(F(gap, denom)), "ten-place units", digitgap)


if __name__ == "__main__":
    path = Path(__file__).with_name("mixed19.in")
    if "--fixtures" in sys.argv and not path.exists():
        path.write_bytes(construct())
    assert path.read_bytes() == construct()
    inspect(path.read_bytes())
