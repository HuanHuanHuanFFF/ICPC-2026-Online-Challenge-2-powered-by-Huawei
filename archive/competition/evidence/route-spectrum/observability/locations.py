"""Parity lower bounds for any location, including off-axis subtrees."""
from fractions import Fraction as F
from itertools import product
import json

from nested import Tree, size
from paths import arc_tables


def prepare(tree, path, bits, mode, post):
    b = len(path)
    state, tape = 0, [0]

    def paint(p, color):
        nonlocal state
        old = int(bool(state & tree.bit[p]))
        assert state & tree.sub[p] in (0, tree.sub[p])
        for group in tree.sweep(p, b):
            if old != color:
                state ^= group
            tape.append(state)

    if mode == "proposal" and path[-1] != 1:
        assert b == 1 and not post
        paint((2-path[-1],), 1)
        state ^= bits & 1
        tape.append(state)
        paint((1,), bits >> 1 & 1)
        return tape
    pcolor = int(mode == "proposal")
    paint((), pcolor)
    for i in range(b-1):
        aux = path[:i]+(next(j for j in range(3) if j != path[i]),)
        paint(aux+(1,), 1-pcolor)
        paint(aux+(0,), bits >> (2*i) & 1)
        paint(aux+(2,), bits >> (2*i+1) & 1)
    p = path[:-1]
    if mode == "proposal":
        paint(path, 0)
        paint(p+(0,), bits >> (2*b-2) & 1)
        paint(p+(2,), bits >> (2*b-1) & 1)
    elif path[-1] == 1:
        paint(p+(2,), 1 if mode == "exact" else bits >> (2*b-2) & 1)
        paint(path, int(post))
    else:
        paint(p+(1,), 1)
        paint(p+(2-path[-1],), bits >> (2*b-2) & 1)
        paint(path, int(post))
    return tape


def compare(tree, path, mode):
    b = len(path)
    degree = 2*b if mode == "proposal" else 2*b-1-int(mode == "exact" and path[-1] == 1)
    if degree == 0:
        return None
    even = odd = 0
    hit = tree.proposed(path)
    tapes = []
    for bits in range(1 << degree):
        one = prepare(tree, path, bits, mode, False)
        source = one[-1]
        assert not source & tree.sub[path]
        dest = source ^ tree.sub[path]
        layer, vote, bad = tree.read(source)
        new_layer, new_vote, _ = tree.read(dest)
        critical = int(new_layer <= b and vote < new_vote)
        assert hit(source, bad) == critical
        if mode == "proposal":
            tape = one+one[-2::-1]
        else:
            two = prepare(tree, path, bits, mode, True)
            assert dest == two[-1]
            tape = one+two[::-1]
            if mode == "exact":
                assert layer == new_layer == b
        for mask in tree.sweep((), b):
            tape.append(tape[-1] ^ mask)
        assert tape[0] == 0 and tape[-1] == tree.all
        assert max(tree.read(state)[0] for state in tape) <= b
        assert max((x ^ y).bit_count() for x, y in zip(tape, tape[1:])) <= size(tree.h-b)
        tapes.append(tape)
        if bits.bit_count() % 2:
            odd += critical
        else:
            even += critical
    assert even != odd
    patterns = arc_tables(tree, tapes)
    if mode == "proposal" and path[-1] != 1:
        # The two signs on the exceptional four-cycle are opposite vertices.
        assert len(patterns) == 6
    parity = sum(1 << i for i in range(1 << degree) if i.bit_count() % 2)
    full = (1 << (1 << degree))-1
    span = {full}
    for r in range(1, degree+1):
        span = {a & x for a in span for x in patterns}
        different = any((x & parity).bit_count() != (x & (full ^ parity)).bit_count() for x in span)
        assert different == (r == degree)
    return dict(h=tree.h, path="".join("LMR"[i] for i in path), mode=mode, degree=degree,
                frames=len(tapes[0]), assignments=len(tapes),
                probability=[str(F(u, 1 << (degree-1))) for u in (even, odd)])


def cases(tree, path):
    if path[-1] == 1 or len(path) == 1:
        yield compare(tree, path, "proposal")
    if path[-1] == 1:
        yield compare(tree, path, "both")
    if path[-1] != 1 or len(path) > 1:
        yield compare(tree, path, "exact")


if __name__ == "__main__":
    all_rows = []
    for h in (1, 2):
        tree = Tree(h)
        for b in range(1, h+1):
            for path in product(range(3), repeat=b):
                all_rows.extend(cases(tree, path))
    tree = Tree(4)
    for path in [(0, 2, 1), (2, 0, 2)]:
        all_rows.extend(cases(tree, path))
    print(json.dumps(all_rows, indent=2))
