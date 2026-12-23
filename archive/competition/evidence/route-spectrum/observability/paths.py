"""Build explicit timed distributions and compare all products of observed arc events."""
from fractions import Fraction as F
from itertools import product
import json

from nested import Tree, size


def schedule(tree, b, kind, bits, post=False):
    """Return the masks from all 0 through the marked state, including optional holds."""
    t = 0
    timeline = [0]

    def paint(p, source, target):
        nonlocal t
        assert t & tree.sub[p] == (tree.sub[p] if source else 0)
        for mask in tree.sweep(p, b):
            if source != target:
                t ^= mask
            timeline.append(t)
        assert t & tree.sub[p] == (tree.sub[p] if target else 0)

    if kind in ("levels", "peaks"):
        base = (bits & 1) if kind == "peaks" else 0
        paint((), 0, base)
        for j, p in enumerate(list(product(range(3), repeat=b-1))[:b]):
            if kind == "levels":
                paint(p+(0,), 0, bits >> j & 1)
            else:
                paint(p+(0,), base, bits >> (2*j+1) & 1)
                paint(p+(1,), base, bits >> (2*j+2) & 1)
        return timeline

    levels = b if kind == "vote" else b-1
    base = levels % 2
    paint((), 0, base)
    for j in range(levels):
        p = (1,)*j
        # Put the middle child opposite its parent before touching either side child.
        paint(p+(1,), base, 1-base)
        paint(p+(0,), base, bits >> (2*j) & 1)
        paint(p+(2,), base, bits >> (2*j+1) & 1)
        base = 1-base
    if kind != "vote":
        assert base == 0
        p = (1,)*(b-1)
        if kind == "outer":
            paint(p+(1,), 0, 1)
            paint(p+(2,), 0, bits >> (2*b-2) & 1)
            paint(p+(0,), 0, int(post))
        elif kind in ("middle", "middle_exact"):
            paint(p+(2,), 0, 1 if kind == "middle_exact" else bits >> (2*b-2) & 1)
            paint(p+(1,), 0, int(post))
        else:
            raise ValueError(kind)
    return timeline


def build(tree, b, kind, bits):
    before = schedule(tree, b, kind, bits)
    mark = len(before)-1
    is_jump = kind in ("outer", "middle", "middle_exact")
    if is_jump:
        after = schedule(tree, b, kind, bits, True)
        tape = before+after[::-1]
        old, new = (tree.order(tape[i]) for i in (mark, mark+1))
        assert len(set(zip(old, old[1:]))-set(zip(new, new[1:]))) == 2*size(tree.h-b)+1
    else:
        tape = before+before[-2::-1]
    assert tape[-1] == 0
    for mask in tree.sweep((), b):
        tape.append(tape[-1] ^ mask)
    assert tape[0] == 0 and tape[-1] == tree.all
    assert max((a ^ c).bit_count() for a, c in zip(tape, tape[1:])) <= size(tree.h-b)
    assert max(tree.read(state)[0] for state in tape) <= b
    pre = tape[mark]
    layer, vote, bad = tree.read(pre)
    event = {}
    if kind == "levels":
        for j in range(b+1):
            event[f"layer_{j}"] = int(layer == j)
    elif kind == "peaks":
        event["all_0"] = int(pre == 0)
        event["all_1"] = int(pre == tree.all)
    else:
        path = (1,)*(b-1)+(0 if kind == "outer" else 1,)
        assert not pre & tree.sub[path]
        alt = pre ^ tree.sub[path]
        if is_jump:
            assert alt == tape[mark+1]
        layer2, vote2, _ = tree.read(alt)
        critical = int(layer2 <= b and vote == 0 and vote2 == 1)
        if kind != "middle":
            assert layer == b
        if kind == "vote":
            event["vote_1"] = vote
            event["proposed_critical"] = critical
        else:
            assert layer2 <= b
            if kind in ("outer", "middle_exact"):
                assert layer2 == b
            assert tree.witness(path)(bad) == critical
            if layer == layer2 == b:
                assert tree.witness(path, True)(bad) == critical
            event["observed_critical"] = critical
    return tape, mark, event


def arc_tables(tree, trajectories):
    """Exact truth tables over all assignments for individual physical arcs at any fixed time."""
    nrows = len(trajectories)
    all_rows = (1 << nrows)-1
    patterns = {0, all_rows}
    physical = {0, all_rows}
    arcs = {}
    # Each ordered physical label pair occurs at one and only one seam in this family.
    # At a fixed seam the two task identifiers are determined by two orientation bits.
    for sample in zip(*trajectories, strict=True):
        raw = {}
        for j, state in enumerate(sample):
            if state not in arcs:
                order = tree.order(state)
                arcs[state] = list(zip(order, order[1:]))
            bit = 1 << j
            for edge in arcs[state]:
                raw[edge] = raw.get(edge, 0) | bit
        physical.update(raw.values())
        tables = [0]*tree.k
        for j, state in enumerate(sample):
            while state:
                bit = state & -state
                tables[bit.bit_length()-1] |= 1 << j
                state ^= bit
        for i, j in tree.pairs:
            left, right = tables[i], tables[j]
            patterns.add(left & right)
            patterns.add(left & (all_rows ^ right))
            patterns.add((all_rows ^ left) & right)
            patterns.add(all_rows ^ (left | right))
    assert patterns == physical
    return physical


def compare(tree, b, kind, nbits, degree):
    nrows = 1 << nbits
    assert nbits >= 1
    even = sum(1 << j for j in range(nrows) if j.bit_count() % 2 == 0)
    unit = (1 << nrows)-1
    odd = unit ^ even
    data = [build(tree, b, kind, bits) for bits in range(nrows)]
    mark = data[0][1]
    assert all(row[1] == mark for row in data)
    patterns = arc_tables(tree, [row[0] for row in data])
    target = {}
    for label in data[0][2]:
        mask = sum(1 << j for j in range(nrows) if data[j][2][label])
        target[label] = [str(F((mask & side).bit_count(), nrows//2)) for side in (even, odd)]
    assert all(x != y for x, y in target.values())
    if "observed_critical" in target:
        exponent = b-2 if kind == "middle_exact" else b-1
        assert set(target["observed_critical"]) == {"0", str(F(1, 1 << exponent))}
    by_degree = []
    cylinders = {unit}
    # Intersections of all distinct truth tables are exactly the joint edge indicators.
    for r in range(1, degree+1):
        cylinders = {a & c for a in cylinders for c in patterns}
        different = sum((x & even).bit_count() != (x & odd).bit_count() for x in cylinders)
        assert bool(different) == (r == degree)
        by_degree.append([len(cylinders), different])
    return dict(h=tree.h, b=b, tasks=tree.n, kind=kind, free_bits=nbits,
                trajectories_per_side=nrows//2, frames=len(data[0][0]), mark=mark,
                moments_total_and_different=by_degree, first_difference=degree, targets=target)


def main():
    rows = []
    for h, b in [(2, 1), (2, 2), (4, 3)]:
        tree = Tree(h)
        for kind, bits, degree in [("levels", b, b), ("peaks", 2*b+1, b+1),
                                   ("vote", 2*b, 2*b), ("outer", 2*b-1, 2*b-1),
                                   ("middle", 2*b-1, 2*b-1), ("middle_exact", 2*b-2, 2*b-2)]:
            if bits:
                rows.append(compare(tree, b, kind, bits, degree))
    print(json.dumps(rows, indent=2))


if __name__ == "__main__":
    main()
