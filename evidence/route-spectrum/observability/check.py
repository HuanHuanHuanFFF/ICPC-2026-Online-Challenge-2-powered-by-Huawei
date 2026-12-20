"""Exhaustive finite comparison of the formulas with actual nested-window permutations."""
from itertools import product
from math import prod
import json

from nested import Tree


def candidate_test(tree, b, words):
    rows = []
    for path in product(range(3), repeat=b):
        hit = tree.witness(path)
        proposed = tree.proposed(path)
        hit_exact = tree.witness(path, True)
        group = tree.sub[path]
        legal = exact = pre = 0
        for state, charge, vote, bad, _ in words:
            if state & group:
                continue
            pre += 1
            target, end_vote, _ = tree.read(state | group)
            assert proposed(state, bad) == int(target <= b and vote == 0 and end_vote == 1)
            if target > b:
                continue
            legal += 1
            crossing = int(vote == 0 and end_vote == 1)
            assert hit(bad) == crossing
            if target == charge == b:
                exact += 1
                assert hit_exact(bad) == crossing
        rows.append(dict(path="".join("LMR"[i] for i in path), before=pre,
                         both_within=legal, exact_layer=exact))
    return rows


def atom_test(tree, b):
    words = []
    for state in range(tree.all+1):
        charge, vote, bad = tree.read(state)
        if charge > b:
            continue
        physical = tree.order(state)
        missing = frozenset(zip(physical, physical[1:]))-tree.endpoints
        assert len(missing) == 2*charge
        words.append((state, charge, vote, bad, missing))
    for j in range(b+1):
        denominator = prod(t-j for t in range(b+1) if t != j)
        for state, charge, *_ in words:
            polynomial = prod(t-charge for t in range(b+1) if t != j)
            assert polynomial == int(charge == j)*denominator
            if j == 0:
                assert ((state & 1) == 0)*polynomial == int(state == 0)*denominator
                assert ((state & 1) > 0)*polynomial == int(state == tree.all)*denominator
    for state, j, _, _, mask in words:
        if j == 0:
            continue
        denominator = prod(t-j for t in range(j+1, b+1))
        for other, q, _, _, seen in words:
            term = int(mask <= seen)*prod(t-q for t in range(j+1, b+1))
            assert term == (state == other)*denominator
    return dict(h=tree.h, b=b, tasks=tree.n, states=len(words),
                nonpeak_atom_evaluations=len(words)*(len(words)-2),
                designated=candidate_test(tree, b, words))


if __name__ == "__main__":
    print(json.dumps([atom_test(Tree(h), b) for h in (1, 2) for b in range(1, h+1)],
                     indent=2))
