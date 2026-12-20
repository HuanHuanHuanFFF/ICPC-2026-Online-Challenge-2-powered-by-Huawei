"""Exact disclosure rows on the fixed three fee panels; no path inference."""
from collections import Counter, defaultdict
from fractions import Fraction as F
from itertools import combinations, product
from pathlib import Path
import argparse
import json

from audit_paid import Raw, H, freeze

HERE = Path(__file__).resolve().parent
ALL_D = tuple((j, 1) for j in range(125))


def rank(rows):
    pivots = {}
    for r in sorted(set(rows), key=lambda v: (len(v), v)):
        vector = {j: F(c) for j, c in r}
        while vector:
            lead = min(vector)
            a = vector[lead]
            if lead not in pivots:
                pivots[lead] = {j: c/a for j, c in vector.items()}
                break
            for j, c in pivots[lead].items():
                value = vector.get(j, 0)-a*c
                if value:
                    vector[j] = value
                else:
                    vector.pop(j, None)
    return len(pivots)


def disclosure(other_end, pair):
    # Variables are D0,...,D124,U1,V1,...,U124,V124.
    # At the far end the known row sum D has been subtracted.
    val = (lambda i: i not in pair) if other_end else (lambda i: i in pair)
    row = []
    if val(0) and val(H):
        if not other_end:
            row.append((0, 1))
    elif other_end:
        row.append((0, -1))
    for j in range(1, 125):
        x, y, z = val(2*j-2), val(2*j-1), val(2*j)
        if x*z != other_end:
            row.append((j, x*z-other_end))
        if y and not x:
            row.append((123+2*j, 1))
        if y and not z:
            row.append((124+2*j, 1))
    return tuple(sorted(row))


def basis(family):
    # One literal basis, chosen before evaluating the row values.
    hefty = (1,) if family == "first" else (1, 3)
    for i in range(1, 125):
        yield 0, (2*i-2, 2*i)
        if i not in hefty:
            yield 0, (2*i-2, 2*i-1)
            yield 0, (2*i-1, 2*i)
        elif len(hefty) == 2:
            p = 5 if i == 1 else 1
            yield 1, tuple(sorted((p, 2*i-2)))
            yield 1, tuple(sorted((p, 2*i)))


def halo(chart):
    family = chart.family
    probes, pattern = {}, Counter()
    block = defaultdict(set)
    for a, b in combinations(range(250), 2):
        delta = chart.gaps[a]+chart.gaps[b]
        for side in (0, 1):
            if (delta if not side else -delta) <= 0:
                row = disclosure(side, (a, b))
                probes[side, (a, b)] = row
                neg = [i for i, c in row if c < 0]
                pos = [i for i, c in row if c > 0]
                pattern[f"{side}:{len(neg)}:{len(pos)}"] += 1
                if side == 0:
                    assert not neg and len(pos) <= 2
                    if len(pos) == 2:
                        assert pos[0] >= 125 and pos[0] % 2 and pos[0]+1 == pos[1]
                elif not neg:
                    assert not pos
                else:
                    owner, = [j for j in (a, b) if chart.gaps[j] < 0]
                    assert len(neg) <= 2 and max(neg) <= 124
                    assert len(pos) <= 2 and all(j >= 125 for j in pos)
                    block[owner].add((tuple(neg), tuple(pos)))
    # At each connector the observed far rows are nested, and any
    # difference of two distinct rows is a singleton.
    owners = {}
    multi = []
    for i, rows in block.items():
        assert 1 <= len(rows) <= 2 and len({ds for ds, _ in rows}) == 1
        if len(rows) == 2:
            a, b = (set(terms) for ds, terms in rows)
            assert len(a ^ b) == 1
            multi.append(i)
        for ds, terms in rows:
            assert len(ds) <= 2 and len(terms) <= 2
            for col in terms:
                assert owners.setdefault(col, i) == i
    assert max(sum(any(j in ds for ds, _ in rows) for rows in block.values())
               for j in range(125)) <= 2
    used = set(basis(family))
    assert used <= probes.keys()
    actual = rank([ALL_D, *probes.values()])-1
    assert actual == len(used) == rank([ALL_D, *(probes[j] for j in used)])-1
    assert actual == (370 if family == "first" else 372)
    missed = sorted(set(range(373))-{j for row in probes.values() for j, _ in row})
    assert missed == ([125, 126] if family == "first" else [])
    out = dict(two_step_corners=len(probes), distinct_rows=len(set(probes.values())), rank=actual,
               missed_columns=missed, far_vertex_blocks=len(block), two_row_blocks=sorted(multi),
               patterns=dict(sorted(pattern.items())))
    return out, sorted(used)


def entropy():
    for a, p, b in product((0, 1), repeat=3):
        x, y, z = a*b, p*(1-a), p*(1-b)
        assert (x, y, z) in ((0, 0, 0), (1, 0, 0), (0, 0, 1), (0, 1, 0), (0, 1, 1))
        # Multiply all transformed coordinates by 4 before squaring.
        assert (4*x-1)**2+(4*y+2*x-2)**2+(4*z+2*x-2)**2 == 9
        assert x*x+(y+x/2)**2+(z+x/2)**2 <= 2
    assert F(22, 7)*F(2719, 1000)/6 < F(57, 40)
    m = 33332
    z = m*m-1

    def plain(q):
        return F(m**746*40**(q+2)*4**q, 57**(q+2)*(125*z+1)*(248*z+1)*(373*z+6)**q)

    def refined(q):
        # Gram volume bound after one shear per triangle, with unit noise.
        d = q+1
        row = F(q*1125, 16*(q-1))*z+2
        norm = (187*z+2)*(249*q*z+2)*row**(q-1)
        return m**746/(2**(373-d)*F(57, 40)**d*norm)

    assert plain(300) > 1 >= plain(301)
    assert refined(302) > 1 >= refined(303)
    return dict(side_length=m, plain_lower=301, refined_lower=303,
                plain_integer_ratio_floor=plain(300).__floor__(),
                refined_integer_ratio_floor=refined(302).__floor__())


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    args = p.parse_args()
    assert __debug__
    out = dict(series={}, entropy=entropy())
    records = [["series", "endpoint", "label1", "label2"]]
    for name in ("first", "base", "wide"):
        panel = Raw(HERE/"inputs"/(name+"-zero.in.gz"))
        rec, questions = halo(panel)
        out["series"][name] = rec
        records.extend([name, side, i+1, j+1] for side, (i, j) in questions)
        print(name, rec)
    assert out["series"]["base"] == out["series"]["wide"]
    print(out["entropy"])
    freeze("halo.json", (json.dumps(out, indent=2)+"\n").encode(), args.create)
    freeze("questions.tsv", "".join("\t".join(map(str, row))+"\n" for row in records).encode(), args.create)


if __name__ == "__main__":
    main()
