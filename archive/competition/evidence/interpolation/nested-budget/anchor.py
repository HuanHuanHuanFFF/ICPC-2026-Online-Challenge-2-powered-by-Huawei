"""A single positive charge is forced last. Check the two rooted sides directly."""

from collections import Counter
from functools import cache
import json
from pathlib import Path

from chain import words
from fixtures import Check, digest, fee, instance, parse, profile

HERE = Path(__file__).resolve().parent


def threshold(states, target):
    full = len(states)-1
    bits = [1 << i for i in range(full.bit_length()) if target >> i & 1]
    for cap in range(max(states)+1):
        reached, q = {0}, [0]
        while q:
            x = q.pop()
            for bit in bits:
                y = x ^ bit
                if y not in reached and states[y] <= cap:
                    reached.add(y)
                    q.append(y)
        if target in reached:
            return cap
    raise AssertionError


def inspect(word):
    labels, pairs = parse(word)
    n = len(pairs)
    full = (1 << n)-1
    states = [sum((s >> i ^ s >> j) & 1 for i, j in zip(labels, labels[1:]))//2
              for s in range(full+1)]
    width = threshold(states, full)
    # Each row describes the branches in the complete tree at one ring.
    branches = []
    for i, (a, b) in enumerate(pairs):
        if b == a+1:
            continue
        row = []
        pos = a+1
        while pos < b:
            after = pairs[labels[pos]][1] + 1
            m = sum(1 << j for j in set(labels[pos:after]))
            row.append(m)
            pos = after
        branches.append(tuple(row+[full ^ sum(row)]))

    @cache
    def rank(area):
        if area.bit_count() <= 1:
            return 0
        top = 1
        for row in branches:
            parts = [x & area for x in row if x & area]
            if len(parts) >= 3:
                top = max(top, 1+sorted((rank(x) for x in parts))[-3])
        return top

    def anchored(area, bit):
        if area == bit:
            return 0
        top = 1
        for row in branches:
            others = [x & area for x in row if x & area and not x & bit]
            if len(others) >= 2:
                top = max(top, 1+sorted((rank(x) for x in others))[-2])
        return top

    assert rank(full) == width
    out = Counter()
    for j, (a, b) in enumerate(pairs):
        bit = 1 << j
        inside = sum(1 << t for t in set(labels[a+1:b]))
        sides = [inside | bit, full ^ inside]
        p, q = (anchored(x, bit) for x in sides)
        actual = threshold(states, full ^ bit)
        assert actual == max(p, q, 1+min(p, q)) <= width+1
        assert width <= actual
        if actual > width:
            assert n >= (3 if width == 1 else 8*3**(width-2)+1)
        out[width, actual] += 1
    return out


def tight(u):
    # Distinct vertices joined to the two ends of the forced final edge.
    adj = [[1], [0]]

    def add(old):
        new = len(adj)
        adj[old].append(new)
        adj.append([old])
        return new

    def arm(h, start):
        if h == 0:
            return add(add(start))
        mid = arm(h-1, start)
        arm(h-1, mid)
        return arm(h-1, mid)

    for center in (0, 1):
        arm(u-2, center)
        arm(u-2, center)
    root = next(i for i, neighbors in enumerate(adj) if len(neighbors) == 1)
    ids = []

    def emit(i, j):
        ids.append(max(i, j))
        return "("+"".join(emit(j, t) for t in adj[j] if t != i)+")"

    word = emit(root, adj[root][0])
    k = len(ids)
    assert k == 8*3**(u-2)+1
    c = [-1]*k
    anchor = ids.index(1)
    c[anchor] = k-1
    blob = instance(word, c)
    check = Check(blob)
    # Every added vertex identifies its incoming edge. The construction order
    # concatenates the four witnesses. Inserting the central edge between
    # the two pairs of arms gives an unconstrained optimal walk.
    moves = [ids.index(i) for i in range(2, k+1)]
    mid = len(moves)//2
    loose = profile(check, moves[:mid]+[anchor]+moves[mid:], c)
    exact = profile(check, moves+[anchor], c)
    assert loose["peak_lambda"] == u and loose["max_c"] > 0
    assert exact["peak_lambda"] == u+1 and exact["max_c"] == 0
    if u == 5:
        (HERE / "anchor-434.in").write_bytes(blob)
    return dict(u=u, n=2*k, word=word, anchor=anchor, B=check.B,
                sha256=digest(blob), no_budget=loose, constrained=exact)


def seven():
    word, c = "((((())(()))))", [-5, 6, -5, 1, 1, 1, 1]
    check = Check(instance(word, c))
    table = [check.judge(m) for m in range(128)]
    assert all(table[m][0] == fee(m, c) for m in range(128))
    loose = threshold([x[1] for x in table], 127)
    strict = threshold([x[1] if x[0] <= 0 else 10 for x in table], 127)
    assert (loose, strict) == (2, 3)
    return dict(word=word, c=c, no_budget=loose, constrained=strict, B=check.B,
                path=profile(check, [0, 2, 1, 3, 4, 5, 6], c))


def run():
    tests = []
    for n in range(2, 9):
        hist = Counter()
        for body in words(n-1):
            hist.update(inspect("(" + body + ")"))
        tests.append(dict(k=n, anchors=sum(hist.values()),
                          widths=[[u, p, nr] for (u, p), nr in sorted(hist.items())]))
    data = dict(tests=tests, witnesses=[tight(u) for u in range(2, 6)], multiple_positive=seven())
    (HERE / "anchor.json").write_bytes((json.dumps(data, indent=2, sort_keys=True)+"\n").encode())
    print("anchors", sum(r["anchors"] for r in tests))
    print([(r["n"], r["u"], r["constrained"]["peak_lambda"]) for r in data["witnesses"]])


if __name__ == "__main__":
    assert __debug__
    run()
