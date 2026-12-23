"""Small signed plane-tree certificates. Only checks proposed cut identities."""
from collections import Counter
from functools import lru_cache
from itertools import combinations, product
import json


@lru_cache(maxsize=None)
def trees(n, first=0):
    if n == 1:
        return (first,)
    return tuple((u, v) for a in range(1, n)
                 for u in trees(a, first) for v in trees(n-a, first+a))


def encode(tree):
    children = {}

    def mask(t):
        if isinstance(t, int):
            return 1 << t
        a, b = mask(t[0]), mask(t[1])
        children[a | b] = a, b
        return a | b

    root = mask(tree)
    sides = [c for pair in children.values() for c in pair]
    cuts = {0, root}
    for x in sides:
        cuts.update([x, x ^ root])
    for x, y in combinations(sides, 2):
        cuts.update([x ^ y, x ^ y ^ root])
    return root, children, sides, cuts


def certify(structure, weights, a, stats):
    root, kids, sides, cuts = structure
    plus = sum(1 << j for j, z in enumerate(weights) if z == 1)
    minus = sum(1 << j for j, z in enumerate(weights) if z == -1)

    def mass(mask):
        return (mask & plus).bit_count() - (mask & minus).bit_count()

    def f(mask):
        # Original edge sides restricted to the labels that remain.
        return max([1, abs(mass(mask))] +
                   [max(abs(mass(u & mask)), abs(mass(mask & ~u))) for u in sides])

    def terminal_negatives(r):
        here = []
        if r in kids:
            for child in kids[r]:
                here.extend(terminal_negatives(child))
        return here if here or mass(r) > -a else [r]

    assert mass(root) >= a > 1
    # Minimal among all descendants, not just the two immediate children.
    current = min((v for v in kids if mass(v) >= a), key=int.bit_count)
    assert a <= mass(current) < 2*a
    targets = terminal_negatives(current)
    if not targets:
        answers = [current]
        stats["ordinary"] += 1
    else:
        branches = []
        hit = sum(targets)

        def fork(v, side):
            if v in targets:
                branches.append(side)
                return
            x, y = kids[v]
            if x & hit and y & hit:
                branches.append(side)
                fork(x, [])
                fork(y, [])
            elif x & hit:
                fork(x, side+[y])
            else:
                fork(y, side+[x])

        fork(current, [])
        assert len(branches) == 2*len(targets)-1
        assert sum(map(sum, branches)) + hit == current
        answers = []
        for seq in branches:
            assert all(abs(mass(j)) < a for j in seq)
            if 2 * mass(sum(seq)) <= a:
                continue
            opts = [(j-i, i, j) for i in range(len(seq)) for j in range(i+1, len(seq)+1)
                    if 2 * mass(sum(seq[i:j])) >= a]
            shortest = min(opts)[0]
            for size, i, j in opts:
                if size != shortest:
                    continue
                for k in range(i+1, j):
                    assert 0 <= 2*mass(sum(seq[i:k])) < a
                    assert 0 <= 2*mass(sum(seq[k:j])) < a
                answers.append(sum(seq[i:j]))
        stats["hidden_negative"] += 1
    assert answers
    for answer in answers:
        assert a <= 2 * mass(answer) <= 4*a
        assert answer in cuts
        assert f(answer) <= 4*a
        stats["certified_fragments"] += 1
    return dict(a=a, minimal_net=mass(current), minimal_F=f(current),
                selected=[(mass(z), f(z)) for z in answers])


def bracket_words(n, stack=(), opens=0, prefix=()):
    if not stack and opens == n:
        yield prefix
        return
    if opens < n:
        yield from bracket_words(n, stack+(opens,), opens+1, prefix+(opens,))
    if stack:
        yield from bracket_words(n, stack[:-1], opens, prefix+(stack[-1],))


def changes(word, mask):
    return sum(((mask >> a) ^ (mask >> b)) & 1 for a, b in zip(word, word[1:] + word[:1]))


def check_word(w, counts):
    n = len(w)//2
    first = tuple(dict.fromkeys(w))
    assert first == tuple(range(n))
    edges = set()

    def segments(seq):
        children = []
        while seq:
            v = seq[0]
            stop = seq.index(v, 1)
            child = segments(seq[1:stop])
            whole = child | (1 << v)
            edges.update([1 << v, whole])
            children.append(whole)
            seq = seq[stop+1:]
        for i in range(len(children)):
            for j in range(i+1, len(children)+1):
                # Stronger than one particular binary grouping.
                edges.add(sum(children[i:j]))
        return sum(children)

    assert segments(w) == (1 << n)-1
    assert all(changes(w, e) <= 4 for e in edges)
    counts["word_edge_cuts"] += len(edges)
    for a, b in combinations(edges, 2):
        assert changes(w, a ^ b) <= 8
        counts["word_two_cuts"] += 1
    g = [((w.index(i) + 5*w[::-1].index(i)) % 9) - 4 for i in first]
    delta = [n*x-sum(g) for x in g]
    rounded = [(sum(delta[:i])+4*n)//(8*n) for i in range(n+1)]
    units = [b-a for a, b in zip(rounded, rounded[1:])]
    assert sum(units) == 0 and max(map(abs, units)) <= 1
    for mask in range(1 << n):
        diff = sum(delta[i]-8*n*units[i] for i in first if mask >> i & 1)
        assert 2*abs(diff) <= 8*n*changes(w, mask)
        counts["rounding_checks"] += 1
    counts["words"] += 1


def run():
    stats = Counter()
    for n in range(2, 9):
        palette = (-1, 0, 1) if n <= 6 else (-1, 1)
        cases = [(w, a) for w in product(palette, repeat=n) for a in range(2, sum(w)+1)]
        for tree in trees(n):
            rep = encode(tree)
            for values, threshold in cases:
                certify(rep, values, threshold, stats)
    for n in range(1, 8):
        for word in bracket_words(n):
            check_word(word, stats)
    # With a=2 this uncut minimal positive tree has F=9>8.
    tree = 0
    for j in range(1, 16):
        tree = (tree, j)
    witness = certify(encode(tree), [-1]*7+[1]*9, 2, stats)
    assert witness["minimal_F"] == 9 and witness["minimal_net"] == 2
    naive = (0, (1, ((2, 3), (4, 5))))
    values = [1, 1, -1, -1, 1, 1]
    root_only = dict(tree=naive, raw=values, threshold=2, immediate=[1, 1],
                     proper_descendant=sum(values[-2:]))
    assert root_only["proper_descendant"] >= root_only["threshold"]
    return json.dumps(dict(counts=stats, negative_comb=witness, naive_stop=root_only),
                      sort_keys=True, indent=2) + "\n"


if __name__ == "__main__":
    print(run(), end="")
