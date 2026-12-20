"""Independent extraction of every forced comparison on the seven-bit face."""
from itertools import combinations, product
import json


def bits(n):
    return list(product((0, 1), repeat=n))


def lower(x, y):
    return all(a <= b for a, b in zip(x, y))


def seven_face(alpha):
    def peak(x):
        a, y, b, z, c, d, e = x
        return ((a ^ (1-y)) + (b ^ y ^ z) + (c ^ (1-z)) + d + e
                == 2 + (alpha ^ y ^ z))

    cube = bits(7)
    peaks = {x for x in cube if peak(x)}
    covers = {x: min(y for y in peaks if lower(x, y)) for x in cube
              if any(lower(x, y) for y in peaks)}
    # A preference is recorded only if the two vertices are legal by
    # downward closure and exactly one of them is an asserted peak.
    def pref(x, j):
        a, b = (x[:j] + (v,) + x[j+1:] for v in range(2))
        if a not in covers or b not in covers or (a in peaks) == (b in peaks):
            return None
        return int(b in peaks)

    by_ab = {}
    for a, b in bits(2):
        group = [x for x in cube if x[0] == a and x[2] == b]
        all_checks = []
        for x, y in combinations(group, 2):
            sx, sy = pref(x, 5), pref(y, 5)
            if sx is None or sy is None or sx == sy:
                continue
            xy = [i for i in range(7) if x[i] != y[i]]
            if xy == [1] and x[5] == 0:
                # Raw y increased. D's preference drops iff signs agree.
                all_checks.append((sx > sy, x, y, "one-coordinate"))
            elif x[1] == y[1] and x[5] == y[5]:
                ux, uy = pref(x, 1), pref(y, 1)
                if ux is not None and uy is not None and ux != uy:
                    # Both comparisons see the same shift in base X.
                    all_checks.append((sx == ux, x, y, "two-preferences"))
        assert all_checks
        signs = {same for same, *_ in all_checks}
        assert signs == {bool(a ^ b ^ alpha)}
        sample = min(all_checks, key=lambda t: (sum(i != j for i, j in zip(t[1], t[2])), t))
        same, x, y, reason = sample
        witnesses = {}
        for base in [x, y]:
            for i in ([1, 5] if reason == "two-preferences" else [5]):
                for value in (0, 1):
                    v = base[:i] + (value,) + base[i+1:]
                    witnesses[word(v)] = word(covers[v])
        by_ab[str(a)+str(b)] = dict(same=same, total=len(all_checks), method=reason,
                                   bases=[word(x), word(y)], costs=witnesses)
    assert by_ab["00"]["same"] == by_ab["11"]["same"] != by_ab["01"]["same"]
    assert by_ab["01"]["same"] == by_ab["10"]["same"]
    return dict(alpha=alpha, peaks=len(peaks), covered=len(covers), signs=by_ab)


def word(x):
    return "".join(map(str, x))


def four_face():
    # Enumerate the two disjoint pairs of local direction changes around
    # a square with nonzero circulation modulo simultaneous flips.
    tested = 0
    for u, v in product((0, 1), (2, 3)):
        rows = {(1, 1): 0, (0, 1): 1 << u, (1, 0): 1 << v,
                (0, 0): (1 << u) | (1 << (5-v))}
        for orient in [0, 15]:
            signs = {k: p ^ orient for k, p in rows.items()}
            assert (signs[0, 0] ^ signs[0, 1]) == 1 << (5-v)
            demanded = set()
            for z in (0, 1):
                x = z << v
                y = x | (1 << (5-v))
                assert (x ^ rows[0, z]).bit_count() == 2
                assert (y ^ rows[1, z]).bit_count() == 2
                # For each z, the y and far B direction must be opposite.
                demanded.add(1 ^ (signs[0, z] >> (5-v) & 1))
            assert demanded == {0, 1}
            tested += 1
    return tested


def small_face():
    rows = []
    for mode in ("OR", "XOR"):
        for u, v in bits(2):
            solutions = []
            for a, b, c in bits(3):
                needed = []
                for y, z in ((0, 0), (1, 0), (0, 1), (1, 1)):
                    f = (y | z) if mode == "OR" else (y ^ z)
                    target = 1 + (y ^ z ^ (u*y) ^ (v*z) ^ f)
                    needed.append(target - ((a ^ (u*y)) + (b ^ f) + (c ^ (v*z))))
                if min(needed) >= 0 and max(needed) <= 1:
                    solutions.append([word((a, b, c)), word(needed)])
            assert bool(solutions) != (mode == "XOR" and u == v == 1)
            rows.append(dict(mode=mode, u=u, v=v, witnesses=solutions))
    return rows


def main():
    return json.dumps(dict(four=four_face(), small=small_face(),
                           last=[seven_face(a) for a in (0, 1)]), sort_keys=True, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
