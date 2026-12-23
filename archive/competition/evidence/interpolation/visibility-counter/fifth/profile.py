"""Profiles with the extra task pair either free or fixed at zero."""
from itertools import product
import json

import verify


def partial(n):
    return [(lo, hi, n+lo-hi) for lo in range(n+1) for hi in range(lo, n+1)]


def check(cap, base):
    sizes = (1, 9, 9, cap)
    stride = 231
    k = sum(sizes)+stride-1
    rows = list(product(*(range(n+1) for n in sizes)))
    index = {r: i for i, r in enumerate(rows)}
    src = (1, 0, 0, cap)
    start = 1 << (index[src]*stride+230)
    goal = 1 << (index[0, 9, 9, 0]*stride)
    full = (1 << (len(rows)*stride))-1
    e_mask = (1 << stride)-1
    ref, upper = verify.interval(verify.V, base)
    good = []
    for x, y, z, u in rows:
        bits = 0
        for e in range(stride):
            p = (x, y, z, e, u)
            if p == verify.V or verify.interval(p, base)[0] > upper:
                bits |= 1 << e
        good.append(bits)
    truth = sum(h << (stride*i) for i, h in enumerate(good))
    assert truth & start and truth & goal
    early = False
    exclusions = [0]*(k+1)
    for pattern in product(*(partial(n) for n in sizes)):
        allowed = 0
        pointers = 0
        for coords in product(*(range(a, b+1) for a, b, _ in pattern)):
            j = index[coords]
            pointers |= 1 << (j*stride)
            allowed |= good[j]
        used = sum(term[2] for term in pattern)
        remaining = allowed ^ e_mask
        while remaining:
            first = (remaining & -remaining).bit_length()-1
            later = (remaining >> first)+1
            span = (later & -later).bit_length()-1
            selected = ((1 << span)-1) << first
            width = used+stride-span
            exclusions[width] |= selected*pointers
            remaining ^= selected
            if pattern[0][:2] == (0, 0) and pattern[1][:2] == (0, 1):
                if used == width == 9:
                    early = True
    current = full
    permitted = []
    for remove in exclusions:
        current &= ~remove
        permitted.append(current)
    assert current == truth
    d = next(t for t, v in enumerate(permitted) if v != full)-1
    assert early == (not cap)
    assert d == 8+cap
    steps = [(1, (e_mask >> 1)*(full//e_mask))]
    skip = stride
    for g in range(len(sizes)-1, -1, -1):
        if sizes[g]:
            lower = sum(e_mask << (j*stride) for j, row in enumerate(rows) if row[g] < sizes[g])
            steps.append((skip, lower))
        skip *= sizes[g]+1

    def joined(level, r):
        seen = start
        while True:
            state = seen
            for _ in range(r):
                old = state
                for jump, mask in steps:
                    state |= ((old >> jump) & mask) | ((old & mask) << jump)
            state &= permitted[level]
            if state & goal:
                return True
            if state == seen:
                return False
            seen = state

    lo = 0
    last = []
    for r in range(1, 12):
        hi = k+1
        while hi-lo > 1:
            md = (lo+hi)//2
            if joined(md, r):
                lo = md
            else:
                hi = md
        assert joined(lo, r)
        if lo < k:
            assert not joined(lo+1, r)
        last.append(lo)
    r = last.index(k)+1
    w = last[r-2]+1
    assert r == 11 and w == 239+cap
    return dict(M_free=bool(cap), k=k, d=d, r=r, w=w, earliest_full=permitted.index(truth),
                A0_and_eight_B0_forbidden=early, last_width_for_each_radius=last,
                high_count_vectors=truth.bit_count())


if __name__ == "__main__":
    result = json.loads((verify.ROOT/"result.json").read_text(encoding="utf-8-sig"))
    print(json.dumps([check(x, result["base_fee"]) for x in (0,1)], indent=2))
