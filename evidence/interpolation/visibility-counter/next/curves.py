"""All observation widths of the five fixed physical examples."""
from itertools import product
from math import comb
import gzip
import json

import four


def row_intervals(n):
    # The observation contains lo ones and n-hi zeros of this group.
    return [(lo, hi, lo+n-hi) for lo in range(n+1) for hi in range(lo, n+1)]


def one(d):
    raw = gzip.decompress((four.ROOT/f"d{d}.in.gz").read_bytes())
    n, q, m, base, inc, value = four.read(raw, d)
    k = 1+2*d+m
    sizes = (1, d, d)
    width = m+1
    count = 2*(d+1)**2
    rows = list(product(*(range(s+1) for s in sizes)))
    dst = (0, d, d, 0)
    origin = rows.index((1, 0, 0))*width+m
    target = rows.index(dst[:3])*width
    full_row = (1 << width)-1
    all_states = (1 << (count*width))-1
    _, lim = four.numerator(q, value(dst))
    truth = []
    for abc in rows:
        mask = 0
        for e in range(width):
            point = abc+(e,)
            if point == dst or four.numerator(q, value(point))[0] >= lim:
                mask |= 1 << e
        truth.append(mask)
    actual = sum(h << (width*i) for i, h in enumerate(truth))
    drop = [0]*(k+1)
    selectors = 0
    for pattern in product(*(row_intervals(s) for s in sizes)):
        extra = sum(parts[2] for parts in pattern)
        allowed = 0
        col = 0
        for a, b, i in product(*(range(lo, hi+1) for lo, hi, _ in pattern)):
            row = (a*(d+1)+b)*(d+1)+i
            allowed |= truth[row]
            col |= 1 << (row*width)
        # Consecutive forbidden E counts [left,right] need left pins of 1,
        # and m-right pins of 0. Multiplication copies the mask to disjoint rows.
        holes = full_row ^ allowed
        while holes:
            left = (holes & -holes).bit_length()-1
            step = (holes >> left)+1
            span = (step & -step).bit_length()-1
            right = left+span-1
            run = ((1 << span)-1) << left
            drop[extra+left+m-right] |= run*col
            holes ^= run
        selectors += 1
    keep = []
    state = all_states
    for removed in drop:
        state &= ~removed
        keep.append(state)
    assert keep[k] == actual and keep[d] == all_states and keep[d+1] != all_states
    assert all(state >> target & 1 and state >> origin & 1 for state in keep)
    strides = [width*(d+1)**2, width*(d+1), width, 1]
    allowed_steps = []
    for j, stride in enumerate(strides):
        # Destination mask for shift by one in each direction.
        lower = 0
        for index, abc in enumerate(rows):
            if j == 3:
                lower |= (full_row >> 1) << (index*width)
            elif abc[j] < sizes[j]:
                lower |= full_row << (index*width)
        allowed_steps.append((stride, lower, lower << stride))

    def connected(obs, radius):
        seen = 1 << origin
        while True:
            current = seen
            for _ in range(radius):
                old = current
                for stride, lo, hi in allowed_steps:
                    current |= ((old >> stride) & lo) | ((old << stride) & hi)
            current &= keep[obs]
            if current >> target & 1:
                return True
            if current == seen:
                return False
            seen = current

    result = []
    low = 0
    for radius in range(1, d+3):
        high = k+1
        while high-low > 1:
            mid = (low+high)//2
            if connected(mid, radius):
                low = mid
            else:
                high = mid
        assert connected(low, radius)
        if low < k:
            assert not connected(low+1, radius)
        if not result or result[-1][1] < low:
            result.append([result[-1][1]+1 if result else 0, low, radius])
    assert result[-1] == [m+d, k, d+2]
    assert result[-2][2] == d+1 and result[-2][0] <= m-d+2
    # Count labeled words at every change of radius.
    mult = [comb(m, h) for h in range(m+1)]
    def labels(h):
        total = 0
        for j, (a, b, i) in enumerate(rows):
            row = h >> (j*width) & full_row
            total += comb(d, b)*comb(d, i)*sum(w for e, w in enumerate(mult) if row >> e & 1)
        return str(total)
    changes = [(a, keep[a].bit_count(), labels(keep[a])) for a, _, _ in result]
    return dict(d=d, k=k, selectors=selectors, bands=result, labels_at_start=changes,
                first_exact_membership=keep.index(actual))


if __name__ == "__main__":
    print(json.dumps([one(d) for d in four.SPEC], indent=2))
