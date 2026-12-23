"""Signs forced by legal neighbors only, for the fixed a=3 path cases."""
from pathlib import Path
from itertools import combinations
from collections import defaultdict
from functools import cache
import json
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/"odd-check"))
from tables import graphs, candidates


@cache
def frozen_indices(nbr, changed):
    return tuple(i for i, neighbors in enumerate(nbr) if not changed & (neighbors | (1 << i)))


def signs_possible(k, links, peaks):
    nbr = [0]*k
    for i in range(k-1):
        if links >> i & 1:
            nbr[i] |= 1 << (i+1)
            nbr[i+1] |= 1 << i
    nbr = tuple(nbr)
    ok = {p for p in range(1 << k) if peaks >> p & 1}
    for i in range(k):
        ok |= {x & ~(1 << i) for x in ok}
    adj = defaultdict(list)

    def var(x, i):
        return i, x & nbr[i]

    prefs = {}
    for x in ok:
        row = {}
        for i in range(k):
            z = x ^ (1 << i)
            if z not in ok:
                continue
            if peaks >> x & 1:
                row[i] = x >> i & 1
            elif peaks >> z & 1:
                row[i] = z >> i & 1
        prefs[x] = row
    for x, y in combinations(ok, 2):
        changed = x ^ y
        indices = frozen_indices(nbr, changed)
        if not indices or (len(indices) == 1 and changed.bit_count() > 1):
            continue
        both = [i for i in indices if i in prefs[x] and prefs[y].get(i) == 1-prefs[x][i]]
        for i, j in combinations(both, 2):
            adj[var(x, i)].append((var(x, j), prefs[x][i] ^ prefs[x][j]))
            adj[var(x, j)].append((var(x, i), prefs[x][i] ^ prefs[x][j]))
        if changed.bit_count() == 1:
            j = changed.bit_length()-1
            for i in both:
                parity = 1 ^ prefs[x][i] ^ (x >> j & 1)
                adj[var(x, i)].append((var(x, j), parity))
                adj[var(x, j)].append((var(x, i), parity))
    seen = set()
    for root in adj:
        if root in seen:
            continue
        assign, todo = {}, [(root, 0)]
        while todo:
            v, value = todo.pop()
            if v in assign:
                if assign[v] != value:
                    return False
                continue
            assign[v] = value
            seen.add(v)
            todo.extend((u, value ^ d) for u, d in adj[v])
        for i in range(1, k-1):
            li, ri = 1 << (i-1), 1 << (i+1)
            row = [assign.get((i, ctx)) for ctx in (0, li, ri, li|ri)]
            if row == [0, 1, 1, 0] or row == [1, 0, 0, 1]:
                return False
    return True


def main():
    previous = json.loads((Path(__file__).resolve().parents[1]/"odd-check"/"affine.json").read_bytes())
    results = []
    for (k, links, independent), old in zip(graphs(), previous, strict=True):
        allowed = {int(p, 16) for p in old["peak_tables"]}
        all_candidates = set(candidates(k, independent))
        passed = {p for p in all_candidates if signs_possible(k, links, p)}
        assert allowed <= passed
        results.append(dict(k=k, seams=old["seams"], initial=len(all_candidates),
                            old=len(allowed), passed=len(passed),
                            extra=[hex(p) for p in sorted(passed-allowed)]))
    print(json.dumps(results, indent=2))


if __name__ == "__main__":
    main()
