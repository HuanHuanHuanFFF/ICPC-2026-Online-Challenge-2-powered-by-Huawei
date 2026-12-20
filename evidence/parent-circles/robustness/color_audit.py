"""Independent cofactor audit by signed subsets, never interpolating a determinant."""
from collections import Counter
from fractions import Fraction as F
from itertools import combinations, permutations, product
from math import factorial
import json


def partitions(nodes, minimum=1):
    if not nodes:
        yield ()
        return
    first,*rest = nodes
    for size in range(minimum-1, len(rest)+1):
        for extra in combinations(rest,size):
            one = frozenset((first,*extra))
            for others in partitions([v for v in rest if v not in one], minimum):
                yield (one,)+others


def representative(clusters,n):
    return min(tuple(sorted(tuple(sorted((v-j)%n for v in color)) for color in clusters))
               for j in range(n))


def cycles(mapping):
    seen = set()
    out = []
    for u in mapping:
        if u in seen:
            continue
        length = 0
        while u not in seen:
            length += 1
            seen.add(u)
            u = mapping[u]
        out.append(length)
    return out


def cofactor(p,parts,root=0):
    # J selects columns, rows forced to be I = P^{-1}(J).
    # Eliminate a monochrome expected minor by comparing it to the bijection
    # fixing common labels and directly joining its unmatched column to its unmatched row.
    n = len(p)
    total = F(0)
    for bits in range(1 << n):
        if bits >> root & 1:
            continue
        targets = {v for v in range(n) if bits >> v & 1}
        starts = {v for v in range(n) if p[v] in targets}
        mapping = {v:p[v] for v in starts & targets}
        weight = F(1)
        for color in parts:
            m = len(color)
            w = color & targets
            u = color & starts
            q = len(w)
            if len(u)!=q:
                break
            if q==0:
                continue
            if q==m:
                weight *= (-1)**(m-1)
                continue
            if len(w-u)!=1:
                break
            source, = w-u
            sink, = u-w
            mapping[source]=p[sink]
            weight *= F((-1)**(q-1)*factorial(q-1)*factorial(m-q-1),factorial(m-1))
        else:
            assert set(mapping)==set(mapping.values())==targets
            total += (-1)**len(cycles(mapping))*weight
    return total


def axis_tally(p,parts,axes=False):
    good = total = one = two = jumps = 0
    idx = range(len(p))
    domains = []
    for group in parts:
        first = min(group)
        domains.append([(first,)+perm for perm in permutations(sorted(group-{first}))])
    for circles in product(*domains):
        total += 1
        local = {}
        for row in circles:
            local.update(zip(row,row[1:]+row[:1]))
        q = {v:p[local[v]] for v in idx}
        if len(cycles(q))!=1:
            continue
        good += 1
        if not axes:
            continue
        for row in circles:
            if len(row)>3:
                jumps += sum(p[v] in (row[(j+1)%len(row)],row[(j-2)%len(row)])
                             for j,v in enumerate(row))
        for origins in product(*(range(len(c)) for c in circles)):
            mid = {}
            for c,t in zip(circles,origins):
                for j,v in enumerate(c):
                    mid[v]=p[c[(1+2*t-j)%len(c)]]
            lengths = cycles(mid)
            one += lengths.count(1)
            two += lengths.count(2)
    w = good
    for g in parts:
        w *= len(g)
    return (F(good,total), F(one,w) if w else None, F(two,w) if w else None, total, F(jumps,total))


def collision_key(parts,n):
    palette = range(len(parts))
    def data(perm):
        w = {v:i for part,i in zip(parts,perm) for v in part}
        hist = Counter((w[j],w[(j+1)%n],w[(j+2)%n]) for j in range(n))
        return tuple(sorted(hist.items()))
    return min(map(data,permutations(palette)))


def run():
    extra = 0
    for n in range(1,6):
        for parts in partitions(range(n)):
            for p in permutations(range(n)):
                exact = axis_tally(p,parts)[0]
                assert cofactor(p,parts)==exact==cofactor(p,parts,n-1)
                extra += 1
    numbers, collisions = Counter(), {}
    for n in range(3,10):
        p = list(range(1,n))+[0]
        seen, classes = set(), {}
        for parts in partitions(range(n),2):
            if (n-len(parts))%2:
                continue
            key = representative(parts,n)
            if key in seen:
                continue
            seen.add(key)
            prob, one, two, total, jumps = axis_tally(p,parts,True)
            assert cofactor(p,parts)==prob
            numbers["eligible"] += 1
            numbers["possible"] += bool(prob)
            numbers["cycles"] += total
            numbers[f"size_{n}"] += 1
            if n <= 8:
                ck = collision_key(parts,n)
                pair = (prob,None if one is None else one+two)
                old = classes.setdefault(ck,pair)
                if old!=pair:
                    collisions[n] = collisions.get(n,0)+1
    assert min(collisions) == 8
    samples = []
    for raw in ("00001001","00010001"):
        p = list(range(1,8))+[0]
        parts = tuple(frozenset(j for j,c in enumerate(raw) if c==t) for t in "01")
        prob,one,two,total,jumps = axis_tally(p,parts,True)
        samples.append({"word":raw,"p":str(prob),"one":str(one),"two":str(two),
                        "sum":str(one+two),"jump_mass_above_three":str(jumps)})
    assert [(s["p"],s["sum"]) for s in samples]==[("4/15","13/12"),("3/10","13/9")]
    assert (numbers["eligible"],numbers["possible"],numbers["cycles"]) == (279,185,45174)
    return {"all_bases_through_five":extra, "color_counts":numbers,
            "first_triple_collision":min(collisions),"examples":samples}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
