"""The exact fee threshold for two-seam walks, tested on finite paired words."""

from collections import Counter
from functools import cache
from itertools import accumulate, product
from pathlib import Path
from random import Random
import json

from fixtures import parse

HERE = Path(__file__).resolve().parent


def exits(f, g, triangle=False):
    fm, gm = list(accumulate(f, min)), list(accumulate(g, min))
    a, b = len(f)-1, len(g)-1
    assert not triangle or a == b
    gates = [f[0]+g[0], f[-1]+g[-1] if not triangle else 0]
    for i in range(a+1):
        for j in range(b+1):
            if (i+j >= a if triangle else (i == a and j == b)):
                continue
            candidates = []
            if i < a:
                candidates.append(f[i+1]+gm[j])
            if j < b:
                candidates.append(g[j+1]+fm[i])
            gates.append(min(candidates))
    return max(gates)


def rectangle(f, g):
    return max(exits(f, g), exits(f[::-1], g[::-1]))


def interval(h):
    return exits([-x for x in h], h[::-1], True)


def rings(word):
    stack, cyclic = [], []
    for ch in word:
        if ch == "(":
            i = len(cyclic)
            if stack:
                cyclic[stack[-1]].append(i)
            cyclic.append([i])
            stack.append(i)
        else:
            stack.pop()
    groups = [x for x in cyclic if len(x) > 1]
    if len(groups) <= 1:
        return groups
    contacts = [[j for j, g in enumerate(groups) if j != i and set(g) & set(node)]
                for i, node in enumerate(groups)]
    if max(map(len, contacts)) > 2:
        return None
    first = next(i for i, row in enumerate(contacts) if len(row) == 1)
    chain = [first]
    while len(chain) < len(groups):
        chain.append(next(i for i in contacts[chain[-1]] if i not in chain))
    return [groups[j] for j in chain]


def orientation(groups, c):
    if len(groups) <= 1:
        return max(0, sum(c))
    gates = [next(iter(set(a) & set(b))) for a, b in zip(groups, groups[1:])]
    start, peak = 0, max(0, sum(c))
    for j, row in enumerate(groups):
        i = row.index(gates[max(0, j-1)])
        around = row[i+1:] + row[:i]
        if j == 0:
            h = list(accumulate([0]+[c[x] for x in around]))
            peak = max(peak, interval(h))
            start = h[-1]
        elif j == len(groups)-1:
            h = list(accumulate([0]+[-c[x] for x in around]))
            assert start-h[-1] == sum(c)
            return max(peak, sum(c)+interval(h))
        else:
            split = around.index(gates[j])
            f = list(accumulate([0]+[c[x] for x in around[:split]]))
            g = list(accumulate([0]+[c[x] for x in around[split+1:][::-1]]))
            peak = max(peak, start+rectangle(f, g))
            start += f[-1]+g[-1]
        start += c[gates[j]]
        peak = max(peak, start)
    raise AssertionError


def check_grid(f, g, triangle, predicted):
    p, q = len(f)-1, len(g)-1
    end = (lambda i, j: i+j == p) if triangle else (lambda i, j: i == p and j == q)
    for B, mono in ((predicted, True), (predicted-1, False)):
        reachable = set()
        if f[0]+g[0] <= B:
            reachable.add((0, 0))
        todo = list(reachable)
        while todo:
            i, j = todo.pop()
            if end(i, j):
                break
            moves = [(i+1, j), (i, j+1)]
            if not mono:
                moves.extend([(i-1, j), (i, j-1)])
            for a, b in moves:
                if 0 <= a <= p and 0 <= b <= q and (a, b) not in reachable and f[a]+g[b] <= B:
                    reachable.add((a, b))
                    todo.append((a, b))
        assert any(end(*t) for t in reachable) == mono, (f, g, predicted, B)


@cache
def words(n):
    if n == 0:
        return ("",)
    return tuple("(" + root + ")" + rest for i in range(n)
                 for root in words(i) for rest in words(n-1-i))


def check_word(word, groups, vectors):
    # The direct state graph uses actual consecutive label pairs only.
    labels, _ = parse(word)
    n, full = len(labels)//2, (1 << (len(labels)//2))-1
    valid = [m for m in range(1 << n) if sum((m >> i ^ m >> j) & 1
             for i, j in zip(labels, labels[1:])) <= 2]
    adj = {m: [v for v in valid if (m ^ v).bit_count() == 1] for m in valid}
    stats = Counter()
    for c in vectors:
        costs = [0]
        for price in c:
            costs += [x+price for x in costs]
        left, right = orientation(groups, c), orientation(groups[::-1], c)
        threshold = min(left, right)
        assert threshold >= max(0, sum(c))
        for bound, mono in ((threshold, True), (threshold-1, False)):
            seen = {0} if bound >= 0 else set()
            q = list(seen)
            while q:
                x = q.pop()
                for y in adj[x]:
                    if y not in seen and costs[y] <= bound and (not mono or x < y):
                        seen.add(y)
                        q.append(y)
            assert (full in seen) == mono, (word, c, left, right, bound)
        stats["tests"] += 1
        stats["endpoint_cap_not_enough"] += threshold > max(0, sum(c))
        stats["directions_differ"] += left != right
    return stats


def run():
    rng = Random(20261220)
    out = []
    for n in range(1, 9):
        count, stats = 0, Counter()
        for body in words(n-1):
            word = "(" + body + ")"
            groups = rings(word)
            if groups is None:
                continue
            count += 1
            if n <= 6:
                vectors = product((-1, 0, 1), repeat=n)
            else:
                vectors = [[rng.randint(-50, 50) for _ in range(n)] for _ in range(12)]
            stats.update(check_word(word, groups, vectors))
        out.append(dict(n=n, words=count, **stats))
    cells = Counter()
    for n in range(1, 9):
        for h in product((-1, 0, 1), repeat=n):
            check_grid([-x for x in h], h[::-1], True, interval(h))
            cells["triangle"] += 1
            for i in range(1, n):
                f, g = h[:i], h[i:]
                check_grid(f, g, False, rectangle(f, g))
                cells["rectangle"] += 1
    data = dict(chain=out, grids=cells)
    (HERE / "chain.json").write_bytes((json.dumps(data, sort_keys=True, indent=2)+"\n").encode())
    print(out, dict(cells))


if __name__ == "__main__":
    assert __debug__
    run()
