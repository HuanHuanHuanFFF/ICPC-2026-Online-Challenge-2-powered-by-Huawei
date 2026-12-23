"""Small complete check of the abstract two-group rule on four positions."""

from functools import cache
from itertools import combinations
from pathlib import Path
import json

HERE = Path(__file__).resolve().parent
ALL = tuple(range(16))


@cache
def stats(family):
    members = [x for x in ALL if family >> x & 1]
    widths = []
    for bit in (0, 1):
        failures = [mask.bit_count() for mask in ALL
                    if not any((x & mask) == mask*bit for x in members)]
        widths.append(min(failures, default=5)-1)
    seen = {members[0]}
    for r in (1, 2, 3, 4):
        q = list(seen)
        while q:
            x = q.pop()
            for y in members:
                if y not in seen and (x ^ y).bit_count() <= r:
                    seen.add(y)
                    q.append(y)
        if len(seen) == len(members):
            return (*widths, r)
    raise AssertionError


def test(w):
    masses = [sum(c for i, c in enumerate(w) if s >> i & 1) for s in ALL]
    excluded = set()
    for a, b in combinations(ALL, 2):
        diff = a^b
        for group in ALL:
            if group and group != diff and not group & ~diff:
                x, y = a^group, b^group
                if (masses[x]-masses[a])*(masses[y]-masses[a]) >= 0:
                    excluded.add(((1 << a) | (1 << b), (1 << x) | (1 << y)))
    rows = dict(weights=w, axioms=len(excluded), accepted=0, checked=0,
                one_hole=0, two_holes=0, without_neighbor=0, outside=0)
    for superset in range(1, 1 << 16):
        if any(superset & pair == pair and not superset & alts for pair, alts in excluded):
            continue
        rows["accepted"] += 1
        whole = [x for x in ALL if superset >> x & 1]
        for count in range(1, min(3, len(whole))):
            for missing in combinations(whole, count):
                f = superset ^ sum(1 << x for x in missing)
                lower, upper, r = stats(f)
                rows["checked"] += 1
                if r < 3:
                    continue
                if count == 2 and (missing[0]^missing[1]).bit_count() < r:
                    if lower+upper > 6-r:
                        rows["outside"] += 1
                        rows.setdefault("outside_example", dict(whole=whole, missing=missing,
                                                               d0=lower, d1=upper, r=r))
                    continue
                assert lower+upper <= 6-r, (w, whole, missing, lower, upper, r)
                rows["one_hole" if count == 1 else "two_holes"] += 1
                rows["without_neighbor"] += int(any(not any((x^v).bit_count() == 1
                                               for x in whole if x not in missing) for v in missing))
    return rows


def run():
    rows = [test(w) for w in [(1, 1, 1, 1), (1, 2, 4, 8), (2, 3, 5, 7)]]
    (HERE / "holes.json").write_bytes((json.dumps(rows, sort_keys=True, indent=2)+"\n").encode())
    print("holes", [(r["checked"], r["one_hole"], r["two_holes"], r["outside"]) for r in rows])


if __name__ == "__main__":
    assert __debug__
    run()
