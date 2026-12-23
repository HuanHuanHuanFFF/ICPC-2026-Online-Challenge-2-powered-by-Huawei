"""Independent scorer and finite certificates for the frozen native fixtures.

This reader does not import construct.py. Plain Python 3.10+, no external code.
"""
import argparse
from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
import gzip
import hashlib
from itertools import product
import json
from math import comb
from pathlib import Path
import re

HOME = Path(__file__).resolve().parent
MAX_B = 10**15
TOKEN = re.compile(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?")


@lru_cache(maxsize=256)
def milli(word, limit):
    assert TOKEN.fullmatch(word)
    whole, _, dec = word.partition(b".")
    value = int(whole)*1000 + int((dec + b"000")[:3])
    assert 0 <= value <= limit
    return value


def read(blob):
    assert blob.isascii()
    tokens = iter(blob.split())

    def integer(a, b):
        word = next(tokens)
        assert word.isdigit()
        x = int(word)
        assert a <= x <= b
        return x

    n, first, budget = integer(1, 500), integer(1, 200000), integer(1, MAX_B)
    jobs = [(milli(next(tokens), 100000), integer(0, 50000),
             integer(1, 10000), integer(1, 10000)) for _ in range(n)]
    gain, risk = ([[milli(next(tokens), high) for _ in range(n)]
                   for _ in range(n)] for high in (100000, 1000))
    assert all(gain[i][i] == risk[i][i] == 0 for i in range(n))
    assert integer(0, 5000) == 0
    windows = [(integer(1, n), integer(1, n)) for _ in range(n)]
    assert next(tokens, None) is None
    assert first == 1 and budget == MAX_B and n % 2 == 0
    assert all(job[0] == 0 for job in jobs)
    assert windows == [(2*(i//2)+1, 2*(i//2)+2) for i in range(n)]
    return n, first, budget, jobs, gain, risk, windows


def grade_raw(data, bits):
    """One physical order. Sequence check, windows and literal context recurrence."""
    n, ctx, budget, jobs, gain, risk, windows = data
    order = []
    for i, bit in enumerate(bits):
        order.extend((2*i+bit, 2*i+1-bit))
    assert sorted(order) == list(range(n))
    cost = g = r = 0
    last = None
    for pos, u in enumerate(order, 1):
        assert windows[u][0] <= pos <= windows[u][1]
        _, size, pin, pout = jobs[u]
        cost += pin*ctx + pout*size
        ctx += size
        if last is not None:
            g += gain[last][u]
            r += risk[last][u]
        last = u
    assert cost <= budget
    return cost, g, r


def check_budget(data):
    """Separate pairwise fee account, exact cap for the whole given cube."""
    n, first, budget, jobs, *_ = data
    base = sum(first*p+o*q for _, o, p, q in jobs)
    base += sum(jobs[u][1]*jobs[v][2] for v in range(n) for u in range(v))
    changes = [jobs[u+1][1]*jobs[u][2]-jobs[u][1]*jobs[u+1][2]
               for u in range(0, n, 2)]
    assert base + sum(max(d, 0) for d in changes) <= budget
    return base, changes


def exp_minus(exponent):
    """Rational bracketing by adjacent alternating sums of degrees 26 and 27."""
    assert 0 <= exponent <= 1
    p, q = exponent.numerator, exponent.denominator
    num = den = term = 1
    for degree in range(1, 27):
        term *= -p
        num = num*degree*q + term
        den *= degree*q
    return F(num*27*q - term*p, den*27*q), F(num, den)


def points(n, budget, triple):
    cost, g, r = triple
    scale = F(100*g, (n-1)*100000)
    low, high = exp_minus(F(cost, budget)+F(r, 500000))
    assert scale*(high-low) < F(1, 10**24)
    return scale*low, scale*high


def rounded(interval, digits):
    lo, hi = interval
    # None of the intervals may touch a half-way case.
    scale = 10**digits
    target = (lo*scale+F(1, 2))//1
    assert target-F(1, 2) < lo*scale <= hi*scale < target+F(1, 2)
    return target


def fixed(value, digits):
    sign = "-" if value < 0 else ""
    whole, frac = divmod(abs(value), 10**digits)
    return f"{sign}{whole}.{frac:0{digits}d}"


def show(interval, digits=17):
    return fixed(rounded(interval, digits), digits)


def difference(left, right):
    return left[0]-right[1], left[1]-right[0]


def predicted(case, k, p, h):
    """The closed accounts under test, in integer input units."""
    tip = {"opt": 1, "show": 40, "record": 60, "no-mix": 1}.get(case)
    cost = 2*k if tip is None else 4*k+3*(tip-1)+tip*p
    crossed = 0 if case == "no-mix" else h
    missing = (99999 if case in ("joint-milli", "quality") else 100000)*(2-p)
    g = 100000*(2*k-1) - (0 if case == "risk" else missing+100000*crossed)
    r = 0 if case == "quality" else (999 if case == "risk" else 1000)*(2-p)+1000*crossed
    return cost, g, r


def orbit(bits):
    return bits[0]+bits[-1], sum(a != b for a, b in zip(bits, bits[1:]))


def audit_case(path, rows):
    case, k = path.name.removesuffix(".in.gz").rsplit("-", 1)
    k = int(k)
    assert case in {"quality", "risk", "opt", "show", "record", "no-mix", "ties", "joint-milli"}
    blob = gzip.decompress(path.read_bytes())
    data = read(blob)
    n, _, budget, *_ = data
    assert n == 2*k
    base, deltas = check_budget(data)
    seen = set()

    def check_word(bits):
        got = grade_raw(data, bits)
        assert got == predicted(case, k, *orbit(bits)), (case, k, bits, got)
        assert got[0] == base+sum(b*d for b, d in zip(bits, deltas))
        seen.add(bits)
        return got

    # C is affine. G and R have only constant, singleton and adjacent-pair
    # terms, as do the proposed accounts. These 2k values determine them.
    if k <= 10:
        for bits in product((0, 1), repeat=k):
            check_word(bits)
    else:
        check_word((0,)*k)
        for length in (1, 2):
            for i in range(k-length+1):
                check_word((0,)*i+(1,)*length+(0,)*(k-i-length))

    samples = {}
    counts = Counter()
    # Choose the starting bit and h changes among k-1 boundaries.
    # The representative changes at precisely the first h boundaries.
    for h in range(k):
        for start in (0, 1):
            bits = tuple(start ^ (min(i, h) & 1) for i in range(k))
            triple = check_word(bits)
            key = orbit(bits)
            assert key[1] == h
            assert samples.setdefault(key, triple) == triple
            counts[key] += comb(k-1, h)
    assert sum(counts.values()) == 2**k
    scores = {key: points(n, budget, triple) for key, triple in samples.items()}
    root, full = scores[0, 0], scores[2, 0]
    assert full[0] > root[1]
    truth = Counter()
    display = Counter()
    for (p, h), count in sorted(counts.items()):
        triple, val = samples[p, h], scores[p, h]
        if h > 0:
            if val[1] < root[0]:
                relation = -1
            elif val[0] > root[1]:
                relation = 1
            else:
                assert triple == samples[0, 0]
                relation = 0
            truth[relation] += count
            delta = rounded(val, 10) - rounded(root, 10)
            display[(delta > 0)-(delta < 0)] += count
        rows.append([case, k, p, h, count, *triple, show(val), show(val, 10)])
    assert sum(truth.values()) == 2**k-2
    if case == "no-mix":
        assert truth[1] > 0
    elif case == "ties":
        assert truth[0] and not truth[1]
    else:
        assert truth[-1] == 2**k-2
    if case == "show":
        assert display[-1] == 2**k-2
    if case in ("opt", "record") and k == 250:
        assert display[0] > 0
    if case == "record":
        assert rounded(full, 10)-rounded(root, 10) == 7984026646
    if case == "opt" and k == 250:
        assert show(difference(full, root)) == "0.79840266453532189"
    return {
        "input": path.name, "native_sha256": hashlib.sha256(blob).hexdigest(),
        "n": n, "k": k, "distinct_orders_graded": len(seen),
        "account_orbits": len(samples), "all_corners": str(2**k),
        "max_fee": base+sum(max(d, 0) for d in deltas),
        "root": show(root), "full": show(full),
        "gain": show(difference(full, root)), "gain_round10": show(difference(full, root), 10),
        "full10_minus_root10": fixed(rounded(full, 10)-rounded(root, 10), 10),
        "first_prefix_minus_root": show(difference(scores[1, 1], root)),
        "proper_true_lt_eq_gt": [str(truth[i]) for i in (-1, 0, 1)],
        "proper_round10_lt_eq_gt": [str(display[i]) for i in (-1, 0, 1)]
    }


def scalar_checks():
    """Check the numerical slack used in the proof, for every legal order k."""
    gamma = F(1, 500)
    eps, tau = F(12, 10**15), F(1, 10**13)
    wlo, whi = exp_minus(2*gamma)
    assert 8*eps < tau and F(249, 1)*tau/F(26, 100) < F(1, 10**10)
    # e^(2.002)<8 follows by splitting 2.002 into three equal parts.
    assert exp_minus(F(2002, 3000))[0]**3 > F(1, 8)
    assert 2*gamma*F(1, 100000*999) > 400*tau
    assert eps < F(79, 10000)*(1-exp_minus(F(2, 10**12))[1])
    for k in range(2, 251):
        d = F(1, 2*k-1)
        h_lo = 1-(1-2*d)*whi
        assert h_lo > F(79, 10000) and h_lo-eps > 2*d
        assert (4*k*(2*d+2*gamma)+2)/MAX_B < eps
        assert 2*d/F(999*100000) > 400*tau
        assert d >= gamma and 2*(k-1)*(d-F(1, 2*k)) >= d/2
        assert (d*d/(2*(1-d))+4*d*gamma+2*gamma**2+k*tau) < d/2
        assert (k-F(1, 2))*2*d == 1
        if k >= 3:
            assert (k-2)*2*d >= F(2, 5)
            assert 4*F(2, 5)*F(2, 3) > 1 and 4*F(2, 5) > F(126, 100)**2
        assert tau/(2*d) < F(1, 10**10)
        assert F(1, 100000*(2*k-1)) > F(2, 10**8)
        assert 3*(k-1)*tau < F(1, 10**9)
    return 249


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true",
                        help="Create missing frozen outputs without overwriting.")
    args = parser.parse_args()
    assert __debug__, "run without -O"
    rows = [["case", "k", "new_endpoints", "changes", "multiplicity", "cost",
             "gain_milli", "risk_milli", "points17", "points10"]]
    report = {"scalar_k_checks": scalar_checks(),
              "inputs": [audit_case(p, rows) for p in sorted((HOME/"cases").glob("*.in.gz"))]}
    assert len(report["inputs"]) == 23
    summary = (json.dumps(report, ensure_ascii=False, indent=2)+"\n").encode("utf8")
    raw = "".join("\t".join(map(str, row))+"\n" for row in rows).encode("ascii")
    for name, content in (("summary.json", summary), ("accounts.tsv.gz", raw)):
        file = HOME / name
        if args.create and not file.exists():
            with file.open("xb") as stream:
                stream.write(gzip.compress(content, mtime=0) if name.endswith(".gz") else content)
        actual = file.read_bytes()
        assert (gzip.decompress(actual) if name.endswith(".gz") else actual) == content
        print(name, "uncompressed sha256", hashlib.sha256(content).hexdigest())
    print("scalar k", report["scalar_k_checks"], "fixtures", len(report["inputs"]),
          "account orbits", len(rows)-1, "distinct case/orders",
          sum(f["distinct_orders_graded"] for f in report["inputs"]))


if __name__ == "__main__":
    main()
