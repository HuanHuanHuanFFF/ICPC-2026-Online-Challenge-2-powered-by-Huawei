"""Independent rational enclosure of every score and every one-flip comparison."""
from fractions import Fraction as F
from itertools import combinations
from pathlib import Path
import json

ROOT = Path(__file__).resolve().parent


def enclosure(cost, budget, risk, quality, cap):
    v = F(cost, budget)+risk/500
    assert 0 < v < 2
    term = total = F(1)
    for j in range(1, 41):
        term *= -v/j
        total += term
    # The tail alternates with decreasing terms. Orders 39 and 40 bracket exp(-v).
    lo, hi = (total-term)*100*quality/cap, total*100*quality/cap
    assert 0 < lo < hi and hi-lo < F(1, 10**39)
    return lo, hi


def verify(case):
    tokens = iter((ROOT/(case["case"]+".in")).read_text().split())
    n, initial, budget = [int(next(tokens)) for _ in range(3)]
    q, out, pin, pout = zip(*(tuple(int(next(tokens)) for _ in range(4)) for _ in range(n)))
    gain, risk = [[[F(next(tokens)) for _ in range(n)] for j in range(n)] for table in range(2)]
    assert int(next(tokens)) == 0
    slots = [(int(next(tokens))-1, int(next(tokens))-1) for j in range(n)]
    assert next(tokens, None) is None
    assert n == 10 and budget == case["budget"]
    fixed = initial*sum(pin)+sum(a*b for a, b in zip(out, pout))
    intervals, inputs, valid = {}, {}, set()
    for x in range(32):
        seq = [i ^ (x >> (i//2) & 1) for i in range(n)]
        assert sorted(seq) == list(range(n))
        assert all(slots[t][0] <= i <= slots[t][1] for i, t in enumerate(seq))
        c = fixed+sum(out[a]*pin[b] for a, b in combinations(seq, 2))
        g = sum(gain[a][b] for a, b in zip(seq, seq[1:]))
        r = sum(risk[a][b] for a, b in zip(seq, seq[1:]))
        inputs[x] = (c, g, r)
        row = case["angles"][x]
        assert inputs[x] == (row["cost"], F(row["gain"]), F(row["risk"]))
        lo, hi = intervals[x] = enclosure(c, budget, r, sum(q)+g, sum(q)+100*(n-1))
        if c <= budget:
            valid.add(x)
            displayed = F(row["points"])
            assert displayed-F(1, 2*10**10) < lo < hi < displayed+F(1, 2*10**10)
        else:
            assert row["points"] == "invalid"
    for x in intervals:
        for i in range(5):
            y = x ^ (1 << i)
            assert (inputs[x] == inputs[y] or intervals[x][0] > intervals[y][1]
                    or intervals[y][0] > intervals[x][1])

    def peak(z, population):
        return all(intervals[z][0] > intervals[z ^ (1 << i)][1] for i in range(5)
                   if z ^ (1 << i) in population)

    mask = sum(1 << x for x in valid if peak(x, valid))
    assert hex(mask) == case["peak_mask"]
    assert sum(peak(x, intervals) for x in range(32)) == case["without_filter"]
    return dict(case=case["case"], valid=len(valid), exact_peak_mask=hex(mask),
                legal_unordered_edges=sum((x ^ (1 << i)) in valid for x in valid for i in range(5))//2,
                rational_width_below="1e-39")


if __name__ == "__main__":
    print(json.dumps([verify(row) for row in json.loads((ROOT/"examples.json").read_bytes())],
                     indent=2))
