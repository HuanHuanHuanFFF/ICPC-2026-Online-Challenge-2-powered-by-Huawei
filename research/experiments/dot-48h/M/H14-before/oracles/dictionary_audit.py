"""Offline T127 unranking, witness and direct independent cost DP, unexecuted by M.
Run with Python >=3.10, normal assertions: python3 -B oracles/dictionary_audit.py [rank].
One 500-job synthetic instance per invocation. Requires bridge_audit.py beside this file.
No file output, network, contest input or submission code.
"""
from argparse import ArgumentParser
from fractions import Fraction
from itertools import accumulate
from math import comb, exp
from bridge_audit import Bridge, pair_check

H, R = 125, 61
RADICES = [comb(117, 60), comb(124, 60), comb(124, 60), comb(117, 60)]
TOTAL = (RADICES[0]*RADICES[1])**2


def comp(total, parts, rank):
    """Lexicographic composition of total into strictly positive parts."""
    assert 0 <= rank < comb(total-1, parts-1)
    out = []
    while parts > 1:
        for z in range(1, total-parts+2):
            count = comb(total-z-1, parts-2)
            if rank < count:
                out.append(z)
                total -= z
                parts -= 1
                break
            rank -= count
        else:
            raise AssertionError
    return out+[total]


def lengths(rank):
    ans = []
    for arm, radix in enumerate(RADICES):
        rank, index = divmod(rank, radix)
        ll = comp(118 if arm in (0,3) else H, R, index)
        if arm == 0:
            ll[-1] += 7
        if arm == 3:
            ll[0] += 7
        assert sum(ll) == H and min(ll) >= 1
        ans.append(ll)
    assert rank == 0
    return ans


def residue(b, delta):
    pref = list(accumulate(b))[:-1]
    pairs = {}
    for i, x in enumerate(pref):
        for j, y in enumerate(pref):
            pairs[(x+y) % H] = i, j
    assert len(pairs) >= 63
    for key, ij in pairs.items():
        other = (delta-key) % H
        if other in pairs:
            inds = ij + pairs[other]
            w = sum(pref[i] for i in inds)
            assert (delta-w) % H == 0
            return inds, (delta-w)//H
    raise AssertionError


def expand(ll, off):
    jobs = []
    for m, z in zip(ll, off, strict=True):
        vv, r = divmod(z + 22000*m, m)
        os = [vv+1]*r+[vv]*(m-r)
        if m > 1:
            os[0] += 2
            os[-1] -= 2
        assert all(1 <= o <= 50000 for o in os)
        assert sum(os) == z+22000*m
        jobs += [(1,o) for o in os]
    return jobs


def witness(rank):
    a,b,c,d = lengths(rank)
    ix = range(R)
    u = [2250+8*(i+1) for i in ix]
    v = [4*(i+1) for i in ix]
    hg = sum(b[i]*u[i]-c[i]*v[i] for i in ix)
    ps = sum(b[i]*a[j]*(u[j]+2-u[i]) for i in ix for j in range(i,R))
    ts = sum(c[j]*d[i]*(v[j]-v[i]+2) for j in ix for i in range(j+1))
    alpha = Fraction(hg,2)-Fraction(ps,H)
    beta = Fraction(hg,2)-Fraction(ts,H)
    delta = 1 + (alpha-int(alpha)+beta-int(beta))*H
    assert 1 <= delta <= 250 and delta.denominator == 1
    select, shift = residue(b, int(delta))
    assert -3 <= shift <= 2
    A = [(u[i]+2)*a[i]+select.count(i) for i in ix]
    B = [u[i]*b[i] for i in ix]
    C = [v[i]*c[i] for i in ix]
    D = [(v[i]-2)*d[i] for i in ix]
    A[-1] += int(alpha)+shift
    D[0] -= int(beta)
    g = Bridge(expand(a,A),expand(b,B),expand(c,C),expand(d,D))
    w = (''.join('V'*b[i]+'U'*a[i] for i in ix)
         + ''.join('V'*d[i]+'U'*c[i] for i in ix))
    return g, 'U'*250+'V'*250, w


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('rank', nargs='?', type=int, default=0)
    args = parser.parse_args()
    if not __debug__:
        raise SystemExit("checks require Python without -O")
    if not 0 <= args.rank < TOTAL:
        parser.error(f"rank must be in [0,{TOTAL})")
    assert TOTAL > 2**465
    g,x,y = witness(args.rank)
    top = pair_check(g,x,y,243)
    budget, ex = g.eval(x)
    cost, ey = g.eval(y)
    assert budget-cost == 1 and budget < 2**33
    assert (249,250) in ex and (249,250) not in ey
    # Only for a display number: integer proof in T127 does not require floating point.
    gain = 100*(exp(-cost/budget) - (50300/50400)*exp(-1.0))
    assert gain > .07
    print("T127 rank, total:",args.rank,TOTAL)
    print("top distinct costs and ways:",top)
    print("budget, d, score increase:",budget,len(ex-ey),gain)


if __name__ == "__main__":
    main()

