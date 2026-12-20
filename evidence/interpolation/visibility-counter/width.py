"""Filtering every position pattern on prescribed 5, 6, 7, and 8 bit bands."""
from itertools import combinations_with_replacement, combinations
import json


def represent(k):
    axis = [1 << i for i in range(k)]
    fullmask = (1 << (1 << k))-1
    first = {i: sum(1 << s for s in range(1 << k) if not s & i) for i in axis}
    def step(h):
        w = h
        for i in axis:
            w |= ((h & first[i]) << i) | ((h >> i) & first[i])
        return w

    def component(h, x, r):
        z = 1 << x
        while True:
            current = z
            for i in range(r):
                current = step(current)
            current &= h
            if current == z:
                return current
            z = current

    def view(h, d):
        z = fullmask
        for free in combinations(axis, k-d):
            w = h
            for i in free:
                w |= ((w & first[i]) << i) | ((w >> i) & first[i])
            z &= w
        return z

    def audit(weights, low, high):
        values = [sum(a for i, a in enumerate(weights) if x >> i & 1) for x in range(1 << k)]
        h = sum(1 << x for x, value in enumerate(values) if low <= value <= high)
        m = (1 << k)-1
        candidates = {x for x in range(1 << (k-1)) if (h >> x & 1) and (h >> (x ^ m) & 1)}
        if not candidates:
            return []
        selected = set()
        visited = 0
        for x in candidates:
            if visited >> x & 1:
                continue
            cc = component(h, x, 1)
            visited |= cc
            # Check every pair in this component, even if the first pair already connects.
            selected.update(z for z in candidates if cc >> z & 1 and not cc >> (z ^ m) & 1)
        if not selected:
            return []
        d = next(j for j in range(1, k+1) if view(h, j) != fullmask)-1
        if d < 2:
            return []
        out = []
        for x in sorted(selected):
            y = m ^ x
            r = next(j for j in range(2, k+1) if component(h, x, j) >> y & 1)
            cap = k-r-d+3
            if cap < k:
                bad = (component(view(h, cap), x, r-1) >> y & 1)
            else:
                bad = 0
            out.append(dict(weights=weights, low=low, high=high, x=x, d=d, r=r, cap=cap, fail=bad))
        return out

    return audit


def run(k):
    audit = represent(k)
    trials = active = 0
    failures = []
    for weights in combinations_with_replacement(range(1, 5), k):
        for lo in range(sum(weights)//2-2, sum(weights)//2+1):
            for hi in range(lo, lo+5):
                for row in audit(weights, lo, hi):
                    trials += 1
                    active += row["cap"] < k
                    if row["fail"]:
                        failures.append(row)
    return dict(k=k, antipodal_pairs=trials, nontrivial_caps=active, failures=failures)


if __name__ == "__main__":
    print(json.dumps([run(k) for k in (5, 6, 7, 8)], indent=2))
