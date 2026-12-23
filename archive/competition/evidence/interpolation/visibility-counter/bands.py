"""Finite one-dimensional visibility checks, only the four declared sizes."""
from itertools import combinations_with_replacement, combinations
from collections import Counter
import json


def check(k):
    all_mask = (1 << k)-1
    counts = Counter()
    first = {}
    for weights in combinations_with_replacement(range(1, 5), k):
        w = [sum(a for i, a in enumerate(weights) if x >> i & 1) for x in range(1 << k)]
        for lo in range(sum(weights)//2-2, sum(weights)//2+1):
            for hi in range(lo, lo+5):
                good = [x for x in range(1 << k) if lo <= w[x] <= hi]
                if not good:
                    continue
                members = set(good)
                antipodes = any(x ^ all_mask in members for x in good)
                d = 0
                for t in range(1, k+1):
                    # Fixed weight order. Also check all mixed assignments up to d.
                    if sum(weights[-t:]) > hi or sum(weights[:-t]) < lo:
                        break
                    subsets = (sum(1 << j for j in s) for s in combinations(range(k), t))
                    if not all(len({x & mask for x in good}) == 1 << t for mask in subsets):
                        break
                    d = t
                if d < 2 or k < 2*d:
                    continue
                cap = k-2*d+2
                masks = [[m for m in range(1, all_mask+1) if m.bit_count() == r]
                         for r in range(1, cap+1)]
                def visit(radius):
                    free = members.copy()
                    label = {}
                    while free:
                        head = free.pop()
                        todo = [head]
                        while todo:
                            x = todo.pop()
                            label[x] = head
                            for r in range(radius):
                                for m in masks[r]:
                                    if x ^ m in free:
                                        free.remove(x ^ m)
                                        todo.append(x ^ m)
                    return label
                counts["tested"] += 1
                below = visit(cap-1)
                if len(set(below.values())) == 1:
                    continue
                counts["tight"] += 1
                assert len(set(visit(cap).values())) == 1
                for a, b in combinations(good, 2):
                    if below[a] == below[b] or (a ^ b).bit_count() != cap:
                        continue
                    if (a & b).bit_count() != d-1:
                        key = "with_antipodes" if antipodes else "no_antipodes"
                        counts[key] += 1
                        first.setdefault(key, dict(weights=weights, lo=lo, hi=hi, d=d, cap=cap,
                                                   pair=[a, b], good=good))
                        break
    return dict(k=k, counts=counts, first=first)


if __name__ == "__main__":
    print(json.dumps([check(k) for k in (5, 6, 7, 8)], indent=2))
