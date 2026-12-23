"""Fixed 10-bit local consistency check, no larger domains or fitted score."""
from itertools import combinations, product
from functools import cache


def units(mask):
    return [1 << i for i in range(10) if mask >> i & 1]


# In the normal form X=I+A, Y=I+B the two-element group A dominates B.
full = 1023
a = 3
b = 28
i = 224
o = 768
x = a | i
y = b | i


@cache
def pair(s, t):
    d = (s ^ t).bit_count()
    if d < 5 or s & t == s or s & t == t:
        return None
    if d > 5:
        return ()
    common = (s & t).bit_count()
    if common not in (2, 3):
        return None
    flip = full if common == 2 else 0
    aa, bb = (s ^ flip) & ~(t ^ flip), (t ^ flip) & ~(s ^ flip)
    col = 1
    if aa.bit_count() > bb.bit_count():
        aa, bb = bb, aa
        col = 0
    if aa.bit_count() != 2 or (aa & b and bb & a):
        return None
    return tuple(((j | (bb ^ k)) ^ flip, col) for j in units(aa) for k in units(bb))


def allowed(s, color, forced, table):
    for t, other in forced:
        if color != other:
            terms = pair(s, t) if color == 0 else pair(t, s)
            if terms is None or not all(z in table for z in terms):
                return False
    return True


def pattern(s):
    return tuple((s & mask).bit_count() for mask in (a, b, i, o))


def main():
    forced = [(x, 0), (y, 1), *pair(x, y)]
    table = set(product(range(1024), range(2)))
    while True:
        new = {(s, color) for s, color in table if allowed(s, color, forced, table)}
        print("remaining", len(new))
        if new == table:
            break
        table = new
    for color in (0, 1):
        print("color", color, sorted({pattern(s) for s, c in table if c == color}))
    base = {s for s, c in table}
    misses = []
    for subset in combinations(range(10), 4):
        mask = sum(1 << j for j in subset)
        hits = {s & mask for s in base}
        for value in range(1024):
            if value & mask == value and value not in hits:
                misses.append((mask, value))
    print("missing", len(misses), misses[:8])


if __name__ == "__main__":
    main()
