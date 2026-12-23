"""Two fixed CF inputs. Independent rational score intervals and full binary projections."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import json
import sys


ROOT = Path(__file__).resolve().parent


def encode(k):
    weights = [26, 26, 20, 20, 20, 3, 3, 1][:k]
    high = "11000111"[:k]
    n = 3*k-1
    rows = [f"{n} 1 {n}"]
    for i in range(n):
        q = "100" if i < 4 else ("97.809" if k == 8 else "97.823") if i == 4 else "0"
        rows.append(f"{q} 0 1 1")
    matrix = [["0"]*n for _ in range(n)]
    for j, w in enumerate(weights):
        src, dst = 3*j, 3*j+1
        if high[j] == "0":
            src, dst = dst, src
        matrix[src][dst] = f"0.{35*w:03d}"
    rows += [" ".join(row) for row in matrix]*2
    rows.append("0")
    for i in range(n):
        if i % 3 == 2:
            rows.append(f"{i+1} {i+1}")
        else:
            a = i//3*3+1
            rows.append(f"{a} {a+1}")
    return ("\n".join(rows)+"\n").encode("ascii")


def read_input(raw):
    tokens = iter(raw.decode("ascii").split())
    n, initial, budget = [int(next(tokens)) for _ in range(3)]
    assert 1 <= n <= 500 and 1 <= initial <= 200000 and 1 <= budget <= 10**15
    jobs = [(F(next(tokens)), int(next(tokens)), int(next(tokens)), int(next(tokens)))
            for _ in range(n)]
    assert all(0 <= q <= 100 and 1000 % q.denominator == 0 and 0 <= out <= 50000 and
               1 <= pin <= 10000 and 1 <= pout <= 10000 for q, out, pin, pout in jobs)
    gain, risk = [[[F(next(tokens)) for _ in range(n)] for _ in range(n)] for _ in range(2)]
    for array, maximum in [(gain, 100), (risk, 1)]:
        for j, row in enumerate(array):
            assert row[j] == 0
            assert all(0 <= v <= maximum and 1000 % v.denominator == 0 for v in row)
    assert int(next(tokens)) == 0
    win = [tuple(int(next(tokens)) for _ in range(2)) for _ in range(n)]
    assert next(tokens, None) is None
    assert all(pair == ((j+1, j+1) if j % 3 == 2 else (3*(j//3)+1, 3*(j//3)+2))
               for j, pair in enumerate(win))

    def measure(z):
        seq = [j if j % 3 == 2 else j + (1-2*(j % 3))*(z >> (j//3) & 1) for j in range(n)]
        assert sorted(seq) == list(range(n))
        fee, tokens = 0, initial
        for slot, j in enumerate(seq, 1):
            assert win[j][0] <= slot <= win[j][1]
            _, out, pin, pout = jobs[j]
            fee += tokens*pin+out*pout
            tokens += out
        assert fee <= budget
        g = sum(gain[x][y] for x, y in zip(seq, seq[1:]))
        r = sum(risk[x][y] for x, y in zip(seq, seq[1:]))
        return fee, g, r

    return sum(q for q, *_ in jobs), budget, measure


def bounds(q, n, budget, fee, g, risk):
    t = F(fee, budget)+risk/500
    assert 0 < t < 2
    term = acc = F(1)
    for i in range(1, 41):
        term *= -t/i
        acc += term
    factor = 100*(q+g)/(q+100*(n-1))
    lo, hi = factor*(acc-term), factor*acc
    assert 0 < lo < hi and hi-lo < F(1, 10**40)
    lower = (lo*10**10+F(1, 2))//1
    upper = (hi*10**10+F(1, 2))//1
    assert lower == upper
    return lo, hi, lower


def sizes(k, good):
    def radius(states):
        for r in range(1, k+1):
            seen = {0: None}
            todo = [0]
            for x in todo:
                for y in sorted(states):
                    if y not in seen and (x ^ y).bit_count() <= r:
                        seen[y] = x
                        todo.append(y)
            y = (1 << k)-1
            if y in seen:
                path = []
                while y is not None:
                    path.append(y)
                    y = seen[y]
                return r, path[::-1]
        raise AssertionError

    result = []
    for d in range(1, k+1):
        allowed = set(range(1 << k))
        for coords in combinations(range(k), d):
            m = sum(1 << i for i in coords)
            patterns = {x & m for x in good}
            allowed = {x for x in allowed if x & m in patterns}
        r, path = radius(allowed)
        result.append(dict(d=d, kept=len(allowed), r=r, path=path))
    return result


def check(k):
    file = ROOT/("eight.in" if k == 8 else "seven.in")
    raw = encode(k)
    if sys.argv[1:] == ["--emit"]:
        file.write_bytes(raw)
    assert raw == file.read_bytes()
    q, budget, measure = read_input(raw)
    values = {x: measure(x) for x in range(1 << k)}
    for z, data in values.items():
        for j in range(3):
            assert data[j] == values[0][j]+sum(values[1 << i][j]-values[0][j]
                                                  for i in range(k) if z >> i & 1)
    scores = {x: bounds(q, 3*k-1, budget, *readings) for x, readings in values.items()}
    assert scores[0][1] < scores[(1 << k)-1][0]
    good = {x for x, (lo, hi, value) in scores.items() if lo >= scores[0][1] or values[x] == values[0]}
    assert all(scores[x][1] < scores[0][0] for x in scores if x not in good)
    assert good == {x for x, triple in scores.items() if triple[2] >= scores[0][2]}
    sign = int("11000111"[:k][::-1], 2)
    weight = [26, 26, 20, 20, 20, 3, 3, 1][:k]
    layers = {x: sum(w for i, w in enumerate(weight) if (sign ^ x) >> i & 1) for x in scores}
    assert good == {x for x, w in layers.items() if (59 if k == 8 else 58) <= w <= 66}
    assert all(values[x][0] == budget and values[x][1] == values[x][2] == F(35*layers[x], 1000)
               for x in scores)
    views = sizes(k, good)
    r = views[-1]["r"]
    d = max(row["d"] for row in views if row["kept"] == 1 << k)
    width = min(row["d"] for row in views if row["r"] == r)
    assert (d, r) == (2, k-2)
    fake = int("00111111"[:k][::-1], 2) ^ sign
    assert min(x.bit_count() for x in good if x) == r
    if k == 7:
        assert fake in good and fake.bit_count() == r
        assert (sign & (fake ^ sign)).bit_count() == 2
    if k == 8:
        assert width == 4 and fake not in good
        for coord in combinations(range(k), 3):
            mask = sum(1 << i for i in coord)
            assert any((x & mask) == (fake & mask) for x in good)
        assert (fake.bit_count(), k-fake.bit_count()) == (5, 3)
    def view(x):
        return dict(flip_bits=format(x, f"0{k}b")[::-1], reoriented=format(x ^ sign, f"0{k}b")[::-1],
                    layer=layers[x], points_1e10=scores[x][2])
    best_bad = max((x for x in scores if x not in good), key=lambda x: scores[x][2])
    return dict(k=k, input_sha256=sha256(raw).hexdigest(), tested=1 << k, d=d, r=r, width=width,
                two_cohort_cap=k-r-d+3, abstract_cap=k-r+2, views=views,
                good=[view(x) for x in sorted(good)], best_bad=view(best_bad), probe=view(fake))


if __name__ == "__main__":
    print(json.dumps([check(7), check(8)], indent=2))
