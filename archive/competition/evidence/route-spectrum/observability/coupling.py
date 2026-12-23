"""Two path laws with identical state marginals and identical change-set marginals."""
from collections import Counter
from fractions import Fraction as F
import json

from nested import Tree, size
from paths import arc_tables


def prefix(tree, b, bits):
    state = 0
    out = [state]

    def paint(p, target):
        nonlocal state
        source = int(bool(state & tree.bit[p]))
        assert (state & tree.sub[p]) in (0, tree.sub[p])
        for step in tree.sweep(p, b):
            if source != target:
                state ^= step
            out.append(state)

    color = (b-2) % 2
    paint((), color)
    for j in range(b-2):
        p = (1,)*j
        paint(p+(1,), 1-color)
        paint(p+(0,), 0)
        paint(p+(2,), 1)
        color = 1-color
    assert color == 0
    p = (1,)*(b-2)
    # Middle child vote X OR A, left child vote 1, right child vote 0.
    for branch, left, right in [(1, bits & 1, bits >> 1 & 1), (0, 1, bits >> 2 & 1)]:
        paint(p+(branch, 1), 1)
        paint(p+(branch, 0), left)
        paint(p+(branch, 2), right)
    assert tree.read(state)[0:2] == (b, int(bool(bits & 3)))
    return out


def verify(h, b):
    tree = Tree(h)
    pre = [prefix(tree, b, bits) for bits in range(8)]
    times = len(pre[0])
    all_paths = [[], []]
    counts = []
    for rule in (0, 1):
        changed = forward = 0
        for bits in range(8):
            active = (bits >> 1 & 1) == rule
            post = bits ^ (1 if active else 4)
            tape = pre[bits]+pre[post][::-1]
            for step in tree.sweep((), b):
                tape.append(tape[-1] ^ step)
            assert tape[0] == 0 and tape[-1] == tree.all
            assert max(tree.read(x)[0] for x in tape) == b
            assert max((x ^ y).bit_count() for x, y in zip(tape, tape[1:])) == size(h-b)
            left, right = tape[times-1:times+1]
            assert (left ^ right).bit_count() == size(h-b)
            start = tree.read(left)[1]
            end = tree.read(right)[1]
            changed += start != end
            forward += start < end
            all_paths[rule].append(tape)
        counts.append([str(F(changed, 8)), str(F(forward, 8))])
    assert counts == [["1/2", "1/4"], ["0", "0"]]
    previous = None
    for t in range(len(all_paths[0][0])):
        states = [[tuple(tree.order(path[t])) for path in paths] for paths in all_paths]
        assert Counter(states[0]) == Counter(states[1])
        arcs = [[frozenset(zip(order, order[1:])) for order in side] for side in states]
        if previous is not None:
            differences = [Counter((a-bb, bb-a) for a, bb in zip(before, after))
                           for before, after in zip(previous, arcs)]
            assert differences[0] == differences[1]
        previous = arcs
    events = arc_tables(tree, all_paths[0]+all_paths[1])
    intersections = {65535}
    counts_by_order = []
    for r in range(1, 4):
        intersections = {a & bb for a in events for bb in intersections}
        difference = sum((x & 255).bit_count() != (x >> 8).bit_count() for x in intersections)
        counts_by_order.append([len(intersections), difference])
        assert bool(difference) == (r == 3)
    return dict(h=h, b=b, tasks=tree.n, paths_per_rule=8, marked_from=times-1, marked_to=times,
                frames=len(all_paths[0][0]), identical_state_and_move_marginals=True,
                crossing_and_forward=counts, intersections_total_and_different=counts_by_order)


if __name__ == "__main__":
    print(json.dumps([verify(2, 2), verify(4, 3)], indent=2))
