"""Separate checker for the literal paired-position inputs. Exact integer score bounds."""

from collections import Counter
from functools import lru_cache
from hashlib import sha256
from itertools import product
from math import comb, factorial
from pathlib import Path
from tempfile import TemporaryDirectory
import json
import sys
import zlib

HERE = Path(__file__).resolve().parent
SCRIPT = HERE.parents[1] / "structural-discovery/scripts"
assert sha256((SCRIPT / "judge.py").read_bytes()).hexdigest() == (
    "90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3")
sys.path.insert(0, str(SCRIPT))
from judge import Instance


@lru_cache(maxsize=4096)
def exponential(delta, B):
    # Return lower numerator, upper numerator and denominator for exp(delta/B).
    # In all comparisons, both nonnegative exponents are at most 1.5.
    assert 0 < delta and 2*delta <= 3*B
    N = 15
    den = factorial(N)*B**N
    term, total = den, den
    for j in range(1, N+1):
        term, rem = divmod(term*delta, B*j)
        assert rem == 0
        total += term
    # Terms after N have successive ratios <= 1.5/16, so < term_N.
    return total, total+term, den


def compare(x, cost, x0, cost0, B, U):
    # cost/B includes risk. x and U are both in thousandths.
    assert 0 < x <= U and 0 < x0 <= U and 2*max(cost, cost0) <= 3*B
    if cost < cost0:
        return -compare(x0, cost0, x, cost, B, U)
    if cost == cost0:
        if x == x0:
            return 0
        num, den = x-x0, 1
    else:
        lo, hi, den = exponential(cost-cost0, B)
        a, b = den*x-hi*x0, den*x-lo*x0
        assert a > 0 or b < 0
        num = a if a > 0 else b
    # exp(-max cost/B)>1/5. Strict scores are separated by more than one
    # displayed unit. The singular case is an exact equality of both ledgers.
    assert abs(num)*20*10**10 > U*den
    return 1 if num > 0 else -1


def shape(k, good):
    full = (1 << k)-1
    assert full in good and 0 in good
    d = min((j.bit_count() for j in range(full+1)
             if len({s & j for s in good}) < 1 << j.bit_count()), default=k+1)-1
    masks = sorted(range(1, full+1), key=int.bit_count)
    result = []
    for radius in range(1, k+1):
        seen = {0}
        todo = [0]
        while todo:
            x = todo.pop()
            for m in masks:
                if m.bit_count() > radius:
                    break
                t = x ^ m
                if t in good and t not in seen:
                    seen.add(t)
                    todo.append(t)
        result.append(len(seen))
        if full in seen:
            assert len(seen) == len(good)
            return dict(d=d, r=radius, reached=result)
    raise AssertionError


def audit(file, groups, kind, d, R, chosen):
    raw = file.read_bytes()
    if file.suffix == ".zlib":
        raw = zlib.decompress(raw)
    with TemporaryDirectory(prefix="given-pairs-") as folder:
        path = Path(folder)/"case.in"
        path.write_bytes(raw)
        inst = Instance(path)
    k, n, B = sum(groups), inst.n, inst.B
    assert not inst.edges and 2*k <= n <= 500 and B % 500000 == 0
    assert 1 <= inst.L <= 200000 and 1 <= B <= 10**15
    assert inst.windows == [((i&~1)+1, (i|1)+1) if i < 2*k else (i+1, i+1) for i in range(n)]
    assert all(0 <= q <= 100000 and 0 <= o <= 50000 and
               1 <= pin <= 10000 and 1 <= pout <= 10000 for q, o, pin, pout in inst.items)
    assert 0 <= min(inst.S) <= max(inst.S) <= 100000
    assert 0 <= min(inst.R) <= max(inst.R) <= 1000
    assert all(inst.S[n*i+j] == inst.R[n*i+j] == 0 for i in range(n) for j in range(n)
               if i >= 2*k or j != (i^1))
    def physical(m):
        order = [j ^ ((m >> (j//2)) & 1) for j in range(n)]
        return b" ".join(str(x+1).encode("ascii") for x in order)
    root, end = inst.judge(physical(0)), inst.judge(physical((1<<k)-1))
    assert root["valid"] and end["valid"]
    U, den = inst.Q+100000*(n-1), B//500000
    baseline = (root["quality_milli"], root["cost"], root["risk_milli"])
    low_end = end if kind == "pivot" else root
    cutoff = (low_end["quality_milli"], low_end["cost"]+den*low_end["risk_milli"])
    assert low_end["score"] < max(root["score"], end["score"])
    vectors = []
    for i in range(k):
        a, b = 2*i, 2*i+1
        _, u, p, _ = inst.items[a]
        _, v, q, _ = inst.items[b]
        vectors.append((inst.S[n*b+a]-inst.S[n*a+b], v*p-u*q,
                        inst.R[n*b+a]-inst.R[n*a+b]))
    coeff = []
    i = 0
    for g in groups:
        assert g > 0 and len(set(vectors[i:i+g])) == 1
        coeff.append(vectors[i])
        i += g
    chosen_set = set(range(1 << k)) if k <= 12 else chosen
    def bucket(s):
        i, bins = 0, []
        for size in groups:
            bins.append(((s >> i) & ((1 << size)-1)).bit_count())
            i += size
        return tuple(bins)
    need = {bucket(s) for s in chosen_set}
    claims, tested = {}, 0
    counts = Counter()
    for bins in product(*(range(g+1) for g in groups)):
        quality, C, E = (base+sum(t*v[h] for t, v in zip(bins, coeff))
                         for h, base in enumerate(baseline))
        if kind == "pivot":
            x, z, y = bins
            wanted = x+z <= d-1 if not y else 0 <= x-(k-d)*z <= d-2
        else:
            x, y, paid = bins[:2]+bins[-1:]
            h = d-groups[-1]
            if paid:
                wanted = C <= B
            elif R == 2:
                wanted = x == y
            elif R % 2:
                wanted = x == y == 0 or (y == x+1 and x >= R//2)
            else:
                z = bins[2]
                wanted = (x == y == z == 0) or (y == x+1 and x >= R//2-z)
        sign = None if C > B else compare(quality, C+den*E, *cutoff, B, U)
        assert (sign is not None and sign >= 0) == wanted
        number = 1
        for g, t in zip(groups, bins):
            number *= comb(g, t)
        if bins in need:
            claims[bins] = (sign, C, quality, E)
        tested += 1
        counts[{None:"over", 0:"equal", 1:"above", -1:"below"}[sign]] += number
    assert sum(counts.values()) == 1 << k
    good, float_ties = set(), 0
    for s in chosen_set:
        result = inst.judge(physical(s))
        sign, cost, quality, error = claims[bucket(s)]
        assert result["cost"] == cost and result["valid"] == (sign is not None)
        if sign is None:
            continue
        assert result["quality_milli"] == quality and result["risk_milli"] == error
        if sign == 0 and result["score"] != low_end["score"]:
            float_ties += 1
        assert (round(result["score"],10) >= round(low_end["score"], 10)) == (sign >= 0)
        if sign >= 0:
            good.add(s)
    out = dict(file=file.name, groups=groups, k=k, d=d, R=R, raw_sha256=sha256(raw).hexdigest(),
               tested_classes=tested, exact_counts={a:str(b) for a,b in counts.items()},
               judged_words=len(chosen_set), binary64_tie_drift=float_ties)
    if k <= 12:
        out["physical"] = shape(k, good)
        assert (out["physical"]["d"], out["physical"]["r"]) == (d,R)
    return out


def run():
    cases = [
        ("six.in", (1,1,1), "pivot", 2,2),
        ("large.in.zlib", (248,1,1), "pivot",64,125),
        ("bonus-6.in", (2,2,2), "regular",4,2),
        ("bonus-9.in", (3,4,2), "regular",5,3),
        ("bonus-12.in", (4,5,1,2), "regular",6,4),
        ("bonus-249.in.zlib", (83,83,83), "regular",166,2),
        ("bulk-7.in", (2,3,2), "bulk",4,3),
        ("bulk-10.in", (3,4,1,2), "bulk",5,4),
        ("bulk-250.in.zlib", (83,84,83), "bulk",166,3),
        ("trigger-125.in.zlib", (124,125,1), "bulk",64,125),
    ]
    rows=[]
    for name, groups, kind, d, r in cases:
        full = (1 << sum(groups))-1
        checked = {0, full, full//3, 2*full//3} | {1<<j for j in range(sum(groups))}
        out=audit(HERE/name, groups, kind, d, r, checked)
        rows.append(out)
        print(name, out["tested_classes"], out["judged_words"], out["binary64_tie_drift"])
    (HERE / "certified.json").write_bytes((json.dumps(rows, indent=2, sort_keys=True)+"\n").encode())


if __name__ == "__main__":
    assert __debug__
    run()
