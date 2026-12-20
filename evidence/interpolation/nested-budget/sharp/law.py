"""Exact transfer to the whole three-switch-arm family. No floating prices."""

from hashlib import sha256
from itertools import combinations, product
from pathlib import Path
import json

HERE = Path(__file__).resolve().parent
TWO = {
    1: [2, 1, 0, 4, 3],
    2: [2, 1, 0, 3, 4, 8, 5, 6, 7],
    3: [2, 3, 7, 6, 1, 0, 4, 5, 8, 12, 9, 10, 11],
}
THREE = {
    1: [2, 0, 1, 4, 3],
    2: [2, 0, 1, 4, 8, 5, 6, 3, 7],
    3: [2, 1, 3, 6, 0, 4, 5, 8, 12, 9, 10, 7, 11],
    4: [2, 1, 3, 6, 7, 11, 10, 0, 4, 5, 3, 8, 9, 12, 16, 13, 14, 3, 15],
}
EXCEPTION = [2, 3, 7, 6, 1, 0, 4, 5, 3, 8, 12, 9, 10, 3, 11]


def state(s, d, m):
    a = [(m >> j) & 1 for j in range(4*s+1)]
    mixed = inner = p = 0
    for i in range(0, 4*s, 4):
        x, u, v, w, y = a[i:i+5]
        mixed += x != y or x != u
        inner += (u != v) + (v != w)
        p += u - 2*v + w
    assert abs(p) <= inner
    return mixed + inner, p, a[0]+a[-1]-2*a[4*d]


def cube(s, d, budget):
    # Enumerate changes at actual slot seams. In each window there must be
    # an even number of changes. Matching the two halves gives both words.
    count = 4*s+1
    tags = []
    for i in range(0, 4*s, 4):
        tags.extend([i, i+1, i+2, i+3, i+3, i+2, i+1])
    tags.extend([4*s, 4*s])
    tags.extend(range(4*s-4, -1, -4))
    assert len(tags) == 2*count
    cuts = []
    parity = 0
    active = full = (1 << count)-1
    for t, u in enumerate(tags[:-1]):
        parity ^= 1 << u
        active &= ~(1 << u)
        cuts.append((t, parity, active))
    low = {0: state(s, d, 0), full: state(s, d, full)}
    for h in range(1, budget+1):
        table = {}
        for choice in combinations(cuts, h):
            odd = toggle = 0
            for _, a, b in choice:
                odd ^= a
                toggle ^= b
            table.setdefault(odd, []).append((choice[0][0], choice[-1][0], toggle))
        for peers in table.values():
            for (_, end, x), (start, _, y) in product(peers, repeat=2):
                if end < start:
                    for m in (x ^ y, x ^ y ^ full):
                        assert m not in low
                        low[m] = state(s, d, m)
                        assert low[m][0] == h
    return low


def lower(s, d, b, threshold, mono=False):
    low = cube(s, d, b)
    todo, seen = [0], {0}
    full = (1 << (4*s+1))-1
    while todo:
        m = todo.pop()
        i, a, c = low[m]
        for j in range(4*s+1):
            z = m ^ (1 << j)
            if (mono and z < m) or z in seen or z not in low:
                continue
            t, e, f = low[z]
            slack = 0 if s == 3 else b - max(i, t)
            # Each strict test corresponds to (a-slack) M + c e < threshold.
            # All comparisons here are exact for the entire open range M>3e.
            if max((a-slack, c), (e-slack, f)) < threshold:
                seen.add(z)
                todo.append(z)
    assert full not in seen
    sha = sha256(" ".join(map(str, sorted(seen))).encode()).hexdigest()
    return dict(s=s, d=d, b=b, threshold=threshold, monotone=mono,
                allowed=len(low), reached=len(seen), sha256=sha)


def monotone_credit():
    low = cube(8, 4, 3)
    start = (0, 0)
    queue, seen = [start], {start}
    while queue:
        m, r = queue.pop()
        # Unretained arms can increase credit by two or reduce it by one.
        # Treat the number of arms and their ordering as unrestricted.
        choices = [(m, r+2), (m, r-1)]
        choices.extend((m | (1 << i), r) for i in range(33) if not m >> i & 1)
        for z, b in choices:
            if z not in low or (z, b) in seen:
                continue
            loss, p, q = low[z]
            if loss + abs(b) <= 3 and (p-b, q) < (0, 1):
                seen.add((z, b))
                queue.append((z, b))
    assert ((1 << 33)-1, 0) not in seen
    sha = sha256(" ".join(f"{x},{y}" for x, y in sorted(seen)).encode()).hexdigest()
    return dict(s=8, d=4, b=3, threshold=(0, 1), monotone=True, credit=True,
                allowed=len(low), reached=len(seen), sha256=sha)


def path(s, d, b, mono):
    if b == 2 and s == 3 and not mono:
        return EXCEPTION, (0, 0)
    if b == 2 and d >= 4:
        return list(range(4*s+1)), (1, 1)
    if b == 3 and (d >= 5 or (d == 4 and mono)):
        seq, j, bound = [0], 0, (0, 1)
    else:
        seq, j = (TWO if b == 2 else THREE)[d][:], d
        assert sum((seq.count(i) % 2) << i for i in set(seq)) == (1 << (4*d+1))-1
        bound = (1, -1) if b == 2 else (0, 0)
    order = (1, 2, 3, 4) if b == 2 else (2, 1, 3, 4)
    seq.extend(4*i+t for i in range(j, s) for t in order)
    return seq, bound


def upper(s, d, b, mono):
    seq, bound = path(s, d, b, mono)
    m = h = p = q = 0
    def local(x, j):
        score = 0
        for i in (j//4 - 1, j//4):
            if not 0 <= i < s:
                continue
            block = (x >> (4*i)) & 31
            score += ((block & 19) not in (0, 19))  # main trivalent ring
            score += (((block ^ (block >> 1)) & 6).bit_count())
        return score
    for v in seq:
        z = m ^ (1 << v)
        if mono:
            assert z > m
        sign = 1 if z > m else -1
        h += local(z, v)-local(m, v)
        p += sign * (0, 1, -2, 1)[v%4]
        q += sign * (int(v in (0, 4*s))-2*int(v == 4*d))
        m = z
        assert h <= b and (p, q) <= bound, (s, d, b, mono, seq, m, h, p, q)
    assert m == (1 << (4*s+1))-1 and (h, p, q) == (0, 0, 0)


def run():
    checks = [lower(4, d, 2, (1, -1)) for d in (1, 2)]
    checks += [lower(8, 4, 2, (1, 1)), monotone_credit(),
               lower(10, 5, 3, (0, 1)), lower(3, 1, 2, (1, -1), True)]
    total = 0
    for s in range(3, 63):
        for d in range(1, s//2+1):
            for b, mono in product((2, 3), (False, True)):
                upper(s, d, b, mono)
                total += 1
    data = dict(cuts=checks, startup_two=TWO, startup_three=THREE,
                special_three=EXCEPTION, upper_checks=total)
    (HERE / "law.json").write_bytes((json.dumps(data, indent=2, sort_keys=True)+"\n").encode())
    print("law", total, [(r["s"], r["d"], r["b"], r["reached"]) for r in checks])


if __name__ == "__main__":
    assert __debug__
    run()
