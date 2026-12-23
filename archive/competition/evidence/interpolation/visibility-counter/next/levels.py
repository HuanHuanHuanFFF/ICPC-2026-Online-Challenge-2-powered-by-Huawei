"""Prescribed four-group equality tables only. All bounds are fixed."""
from collections import Counter
from itertools import product
from math import gcd
import json


def check(sizes, weights, r):
    a, b, i, o = sizes
    u, v, g, h = weights
    target = b*v+i*g
    truth = []
    for x, y, z in product(range(a+1), range(b+1), range(i+1)):
        rem = target-x*u-y*v-z*g
        if 0 <= rem <= o*h and rem % h == 0:
            truth.append((x, y, z, rem//h))
    x, y = (a, 0, i, 1), (0, b, i, 0)
    assert x in truth and y in truth and (a, 1, i-2, 0) in truth
    assert (a, 0, i, 0) not in truth
    reached = {x}
    queue = [x]
    for v0 in queue:
        for v1 in truth:
            if v1 in reached:
                continue
            if sum(abs(s-t) for s, t in zip(v0, v1)) < r:
                if v1 == y:
                    return "already_joined"
                reached.add(v1)
                queue.append(v1)
    d = r//2+1
    for fixed in product(*(range(min(n, d)+1) for n in sizes)):
        if sum(fixed) != d:
            continue
        for ones in product(*(range(t+1) for t in fixed)):
            if not any(all(w <= t <= n-m+w for w, t, n, m in zip(ones, point, sizes, fixed))
                       for point in truth):
                return "projection_gap"
    return "unresolved"


def run():
    counts = {}
    examples = []
    for r in range(5, 10):
        stat = Counter()
        for a in range(1, r-3):
            b = r-a-1
            for q in range(2, b):
                for k in range(r+2*(r//2), 21):
                    o = k-r-q
                    if o < 1:
                        continue
                    sizes = (a, b, q+1, o)
                    for g, h in product(range(1, 9), range(1, 13)):
                        if gcd(g, h) > 1:
                            continue
                        v = h+2*g
                        total = (b-1)*v+2*g
                        if total % a:
                            # Common denominator a on the first weight forbids x=1.
                            assert a <= r//2+1
                            stat["one_in_A_impossible"] += 1
                            continue
                        weights = (total//a, v, g, h)
                        result = check(sizes, weights, r)
                        stat[result] += 1
                        if result == "unresolved":
                            examples.append([r, sizes, weights])
        counts[r] = stat
    print(json.dumps(dict(by_radius=counts, examples=examples), indent=2))


if __name__ == "__main__":
    run()
