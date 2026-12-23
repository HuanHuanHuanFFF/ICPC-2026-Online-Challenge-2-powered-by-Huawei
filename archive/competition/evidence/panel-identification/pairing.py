"""Finite cyclic relabellings of three already recorded multisets, never new routes."""
from fractions import Fraction as F
from itertools import product
from moments import score, N


def comparison(a, b):
    if a.sha == b.sha:
        return 0, F(0), None
    direction = 1
    if score(a,a.B) > score(b,b.B):
        a,b,direction = b,a,-1
    if score(a,a.B)[1] >= score(b,b.B)[0]:
        raise ArithmeticError("tied or unresolved comparison")
    dt = N*(b.C-a.C)+a.B*(b.R-a.R)
    dh = b.H-a.H
    if dt == 0:
        if dh <= 0:
            raise ValueError("incompatible linear order")
        return direction,F(0),None
    cut = F(dh*N*a.B,dt)
    return (direction,cut,None) if dt < 0 else (direction,F(0),cut)


def pairings(words):
    seeds = sorted({int(key.split(":")[0]) for key in words})
    if len(seeds) != 12:
        raise ValueError("seed count")
    def arm(a):
        return [words[f"{s}:{a}"] for s in seeds]

    def matched(a,b,offset):
        left,right = arm(a),arm(b)
        cells = [comparison(w,right[(i+offset)%12]) for i,w in enumerate(left)]
        lo = max([F(0)]+[x for _,x,_ in cells])
        hi = min((x for _,_,x in cells if x is not None), default=None)
        return (lo,hi), [sum(i==d for i,_,_ in cells) for d in (1,0,-1)]

    def allowed(*pairs):
        lower = max(lo for lo,hi in pairs)
        return all(hi is None or lower < hi for lo,hi in pairs)

    pairs = [(1,4),(1,6),(4,6)]
    shifts = {p:[matched(*p,i) for i in range(12)] for p in pairs}
    feasible, triad = [], []
    for i,j in product(range(12), repeat=2):
        a,b,c = shifts[1,4][i][0],shifts[1,6][j][0],shifts[4,6][(j-i)%12][0]
        feasible.append(allowed(a,b))
        triad.append(allowed(a,b,c))
    def report(flags, include_last):
        def tight(i,j):
            allcells = []
            for (a,b), offset in zip(pairs if include_last else pairs[:2], (i,j,(j-i)%12)):
                right = arm(b)
                for t,x in enumerate(arm(a)):
                    y = right[(t+offset)%12]
                    _,lo,hi = comparison(x,y)
                    allcells.append((lo,hi,x.label,y.label))
            lower = max(allcells,key=lambda r:r[0])
            upper = min((c for c in allcells if c[1] is not None),key=lambda r:r[1],default=None)
            return dict(lower=str(lower[0]), lower_labels=lower[2:] if lower[0] else [],
                        upper=str(upper[1]) if upper else "inf", upper_labels=upper[2:] if upper else [])
        changed = next((divmod(i,12) for i,x in enumerate(flags) if x!=flags[0]),None)
        return dict(observed=flags[0], feasible=sum(flags), first_difference=changed,
                    original_interval=tight(0,0), changed_interval=tight(*changed) if changed else None)
    return dict(two_contrasts=report(feasible,False), triad=report(triad,True),
                WTL={f"{a}-{b}":[wtl for cut,wtl in shifts[a,b]] for a,b in pairs})
