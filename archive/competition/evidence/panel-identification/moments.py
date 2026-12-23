"""Arithmetic on the frozen route ledgers, with integer-scaled enclosures."""
import csv
from collections import defaultdict
from dataclasses import dataclass
from functools import lru_cache
from itertools import combinations, permutations
from math import gcd
from pathlib import Path

SOURCE = Path(__file__).resolve().parents[1] / "given-routes"
N = 500_000


@dataclass(frozen=True)
class Word:
    label: str
    sha: str
    C: int
    R: int
    H: int
    B: int
    normalizer: int


def tables(dataset):
    def rows(which):
        with (SOURCE / f"{dataset}-{which}.tsv").open(encoding="ascii") as f:
            yield from csv.DictReader(f, delimiter="\t")
    n = {r["case"]: int(r["n"]) for r in rows("graphs")}
    graphs = defaultdict(dict)
    for r in rows("routes"):
        g, key = r["case"], r["label"]
        q, gain, risk = (int(r[k+"_milli"]) for k in ("Q", "G", "R"))
        graphs[g][key] = Word(key, r["word_sha"], int(r["C"]), risk,
                              q+gain, int(r["B"]), q+100_000*(n[g]-1))
    return graphs


@lru_cache(maxsize=None)
def score(w, budget, digits=60):
    """Bracket the raw points by adjacent odd and even Taylor sums for exp(-t)."""
    if not 1 <= budget <= 10**15:
        raise ValueError("invalid budget")
    if w.C > budget:
        return 0, 0
    a, b = w.C*N + budget*w.R, budget*N
    if not 0 <= a <= 2*b:
        raise ValueError("penalty range")
    num = den = term = 1
    degree = {60:64, 180:136}[digits]
    for i in range(1, degree+1):
        term *= -a
        num = num*i*b + term
        den *= i*b
    scale = 100*w.H*10**digits
    last = (degree+1)*b
    lo = (num*last - term*a)*scale // (den*last*w.normalizer)
    hi = -((-num*scale) // (den*w.normalizer))
    if not lo <= hi <= lo+2:
        raise ArithmeticError("insufficient enclosure")
    return lo, hi


def value(weights, budget, digits=60):
    lo = hi = 0
    for w, k in weights.items():
        a, b = score(w, budget, digits)
        lo += k*(a if k >= 0 else b)
        hi += k*(b if k >= 0 else a)
    return lo, hi


def sign(interval):
    lo, hi = interval
    if lo > 0:
        return 1
    if hi < 0:
        return -1
    if lo == hi == 0:
        return 0
    raise ArithmeticError("indeterminate interval sign")


def determinant(matrix):
    """At most 4 x 4. Integer interval products keep common scaling explicit."""
    n = len(matrix)
    lo = hi = 0
    for p in permutations(range(n)):
        parity = sum(u > v for u,v in combinations(p,2)) % 2
        a = b = (-1)**parity
        for i, j in enumerate(p):
            l, h = matrix[i][j]
            prods = (a*l, a*h, b*l, b*h)
            a, b = min(prods), max(prods)
        lo += a
        hi += b
    return lo, hi


def supplements(words, sparse):
    """Test d extra costs or d score receipts on the given arc-and-fee kernel."""
    basis = [{words[label]: v for label,v in dep.items()} for dep in sparse]
    d = len(basis)
    if not d:
        return {}
    if d > 4:
        raise ValueError("unplanned dimension")
    B = next(iter(words.values())).B
    if any(w.B != B or w.C > B for w in words.values()) or d*B > 10**15:
        raise ValueError("budget check")
    costs = [[sum(k*w.C**p for w,k in v.items()) for v in basis] for p in range(2,d+2)]
    prices = [[value(v,i*B) for v in basis] for i in range(1,d+1)]
    fee_det = determinant([[(a,a) for a in row] for row in costs])[0]
    fdet = determinant(prices)
    if not fee_det or not sign(fdet):
        raise ArithmeticError("supplementary observations are dependent")
    out = dict(d=d, cost_det=fee_det, score_det=fdet, score_det_scale_power=60*d,
               original_contrasts=prices[0])
    if d > 1:
        for i,j in combinations(range(d), 2):
            minor = determinant([[row[i], row[j]] for row in prices[:2]])
            if sign(minor):
                out.update(two_budget_columns=[i,j], two_budget_minor=minor)
                break
    return out


def volume(a,b,c,d):
    """Signed volume of four given (C,R,H) points, times 6."""
    x,y,z = b.C-a.C, b.R-a.R, b.H-a.H
    p,q,r = c.C-a.C, c.R-a.R, c.H-a.H
    u,v,w = d.C-a.C, d.R-a.R, d.H-a.H
    return x*(q*w-r*v) + y*(r*u-p*w) + z*(p*v-q*u)


def mixtures(words):
    unique = {}
    for w in words.values():
        unique.setdefault(w.sha, w)
    rank = sorted(unique.values(), key=lambda w: score(w,w.B))
    if any(score(a,a.B)[1] >= score(b,b.B)[0] for a,b in zip(rank,rank[1:])):
        raise ValueError("uncertified score order")
    B = rank[0].B
    coplanar = sum(volume(*t) == 0 for t in combinations(rank,4))
    checked = five_way = 0
    reversed_at = []
    first = None
    for i in range(len(rank)-4):
        five = rank[i:i+5]
        w = [(-1)**j*volume(*(five[:j]+five[j+1:])) for j in range(5)]
        if not any(w):
            continue
        five_way += int(all(w))
        v = {e: k//gcd(*w) for e,k in zip(five,w)}
        if sum(v.values()) or any(sum(getattr(e,s)*k for e,k in v.items()) for s in ("C","H","R")):
            raise ArithmeticError("moments")
        d0 = value(v,B)
        d1 = value(v,11*B//10)
        if not sign(d0):
            continue
        checked += 1
        record = dict(start=i+1, coefficients={e.label: k for e,k in v.items()},
                      positive_mass=sum(max(0,k) for k in v.values()), at_B=d0, at_110pct=d1)
        if sign(d0) != sign(d1):
            reversed_at.append(record)
        if first is None:
            first = record
    return dict(coplanar_fours=coplanar, windows=max(0,len(rank)-4), verified=checked, five_way=five_way,
                first=first, reversed=reversed_at)
