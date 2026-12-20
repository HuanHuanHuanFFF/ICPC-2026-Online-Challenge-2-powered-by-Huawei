"""Finite falsification of the fixed-endpoint claims. Python 3.10+, one thread.

Every bit is one legal endpoint-window assignment. Transitions on the reference
side use actual permutations and raw windows only. No contest instance reader.
"""
from collections import Counter, deque
from itertools import permutations
from math import prod


def repeat(block, width, times):
    bits = 0
    while times:
        if times & 1:
            bits = bits << width | block
        times >>= 1
        if times:
            block |= block << width
            width *= 2
    return bits


def raw_windows(t):
    n = len(t)
    tasks = range(n)
    # One lower and one upper bound digit per task. The low bit corresponds
    # to all digits zero. Digits advance in order l_0, r_0, l_1, r_1, ...
    sizes = [(1 + min(x, t[x]), n - max(x, t[x])) for x in tasks]
    count = prod(u * v for u, v in sizes)
    full = (1 << count) - 1
    stride = 1
    low, high = [], []
    for x, (u, v) in enumerate(sizes):
        # Indicators of l_x >= a and r_x <= b.
        low.append([repeat(((1 << ((u - a) * stride)) - 1)
                           << (a * stride), u * stride,
                           count // (u * stride))
                    if a < u else 0 for a in tasks])
        stride *= u
        high.append([repeat((1 << ((b - n + v + 1) * stride)) - 1,
                            v * stride, count // (v * stride))
                     if b >= n - v else 0 for b in tasks])
        stride *= v
    assert stride == count
    ok = [[full ^ ((low[x][i+1] if i+1 < n else 0) |
                   (high[x][i-1] if i else 0)) for i in tasks] for x in tasks]
    assert all(ok[x][x] == ok[x][t[x]] == full for x in tasks)
    return full, low, high, ok


def obstruction(t, lo, hi, full):
    n = len(t)
    # Paired propagation over the common order, independent of transitions.
    for x in range(n):
        for y in range(x):
            if t[y] < t[x]:
                for i in range(1, n):
                    lo[x][i] |= lo[y][i - 1]
    for x in reversed(range(n)):
        for y in range(x+1, n):
            if t[x] < t[y]:
                for i in range(n-1):
                    hi[x][i] |= hi[y][i + 1]
    blocked = 0
    for a in range(1, n-1):
        for b in range(a, n-1):
            if max(t[:a]) > b:
                mask = full
                for x in range(a, b+1):
                    mask &= lo[x][a] & hi[x][b]
                blocked |= mask
    return blocked


def interchange(w, i):
    return w[:i] + (w[i+1], w[i]) + w[i+2:]


def short_words(t, full, ok):
    n = len(t)
    start = tuple(range(n))
    goal = tuple(sorted(start, key=t.__getitem__))
    masks = {start: full}
    queue = deque([start])
    attained = [set() for x in start]
    all_legal = full
    while queue:
        w = queue.popleft()
        for i, x in enumerate(w):
            attained[x].add(i)
            all_legal &= ok[x][i]
        for i, (x, y) in enumerate(zip(w, w[1:])):
            if t[x] < t[y]:
                continue
            nxt = interchange(w, i)
            if nxt not in masks:
                masks[nxt] = 0
                queue.append(nxt)
            masks[nxt] |= masks[w] & ok[x][i+1] & ok[y][i]

    # Predictions for all possible ranks, all shortest words, and one-sided
    # sufficiency use endpoint counts and no generated intermediate states.
    predicted_all = left = right = full
    monotone = True
    for x in start:
        a = sum(t[z] < t[x] for z in range(x))
        b = n - 1 - sum(t[z] > t[x] for z in range(x+1, n))
        assert attained[x] == set(range(a, b+1))
        predicted_all &= ok[x][a] & ok[x][b]
        left &= ok[x][max(0, min(x, t[x]) - 1)]
        right &= ok[x][min(n - 1, max(x, t[x]) + 1)]
        monotone &= a == min(x, t[x]) and b == max(x, t[x])
    assert all_legal == predicted_all
    assert not ((left | right) & ~masks[goal])
    has321 = any(t[x] > t[y] > t[z] for z in start for y in range(z)
                 for x in range(y))
    assert monotone == (not has321) == (all_legal == full)
    return masks[goal], all_legal, len(masks)


def arbitrary_paths(t, missing, ok, keep_common):
    start = tuple(range(len(t)))
    goal = tuple(sorted(start, key=t.__getitem__))
    seen, layer = {start: missing}, {start: missing}
    arrivals = Counter()
    distance = 0
    while layer:
        following = {}
        distance += 1
        for w, bits in layer.items():
            for i, (x, y) in enumerate(zip(w, w[1:])):
                if keep_common and (x < y) == (t[x] < t[y]):
                    continue
                nxt = interchange(w, i)
                delta = bits & ok[x][i+1] & ok[y][i] & ~seen.get(nxt, 0)
                if not delta:
                    continue
                seen[nxt] = seen.get(nxt, 0) | delta
                if nxt == goal:
                    arrivals[distance] += delta.bit_count()
                else:
                    following[nxt] = following.get(nxt, 0) | delta
        layer = following
    return arrivals


def one_sided(t, shift_left):
    # Check the actual construction, independently testing adjacency,
    # crossed pairs, range of every intermediate rank and final distance.
    n = len(t)
    w = list(range(n))
    crossed = set()
    while True:
        open_slots = [i for i, x in enumerate(w) if i != t[x]]
        if not open_slots:
            break
        a, b = next((a, b) for a, b in zip(open_slots, open_slots[1:])
                    if t[w[a]] > a and t[w[b]] < b)
        word = (list(range(a, b)) + list(range(b-2, a-1, -1)) if shift_left
                else list(range(b-1, a-1, -1)) + list(range(a+1, b)))
        for i in word:
            x, y = w[i:i+2]
            assert x < y and t[x] > t[y] and (x, y) not in crossed
            crossed.add((x, y))
            w[i], w[i+1] = y, x
            assert all(min(z, t[z])-shift_left <= j <=
                       max(z, t[z])+(not shift_left) for j, z in enumerate(w))
    assert crossed == {(x, y) for y in range(n) for x in range(y)
                       if t[x] > t[y]}


def main():
    for n in range(1, 7):
        counts, excess = Counter(), Counter()
        for t in permutations(range(n)):
            full, lo, hi, ok = raw_windows(t)
            shortest, universal, visited = short_words(t, full, ok)
            missing = full ^ shortest
            assert missing == obstruction(t, lo, hi, full), t
            if missing:
                assert not arbitrary_paths(t, missing, ok, True), t
                d = sum(t[x] > t[y] for y in range(n) for x in range(y))
                for steps, total in arbitrary_paths(t, missing, ok, False).items():
                    assert steps > d and (steps-d) % 2 == 0
                    excess[steps-d] += total
            counts.update(cases=full.bit_length(), every=universal.bit_count(),
                          none=missing.bit_count(), extensions=visited)
        print(f"n={n}", dict(counts), "detour_extra",
              dict(sorted(excess.items())),
              flush=True)
    for n in range(1, 9):
        for t in permutations(range(n)):
            one_sided(t, True)
            one_sided(t, False)
        print(f"n={n} both one-sided constructions passed", flush=True)


if __name__ == "__main__":
    main()
