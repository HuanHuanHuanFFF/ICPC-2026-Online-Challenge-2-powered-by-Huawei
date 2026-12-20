"""Exact two-ledger interpolation on explicit two-appearance words."""
from collections import deque
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
import argparse
import json
from pathlib import Path

from check import split_front

HERE = Path(__file__).resolve().parent


def partition(circle):
    # Each start gap is a possible contour origin. Split at returns to origin.
    limit = ((len(circle)//2+1)//2)*2
    for q in range(len(circle)):
        rem = circle[q:]+circle[:q]
        buckets, stack = [], []
        start = 0
        for i, v in enumerate(rem):
            if stack and v == stack[-1]:
                stack.pop()
            else:
                stack.append(v)
            if not stack:
                buckets.append(rem[start:i+1])
                start = i+1
        assert not stack
        if max(map(len, buckets)) <= limit:
            break
    else:
        raise AssertionError("no balanced gap")
    while len(buckets) > 3:
        for p, group in enumerate(buckets):
            if len(group)+len(buckets[p-1]) <= limit:
                buckets[p-1] += group
                del buckets[p]
                break
        else:
            raise AssertionError("no merge")
    assert 2 <= len(buckets) <= 3
    assert all(len(group) <= limit for group in buckets)
    assert sum(len(set(group)) for group in buckets) == len(set(circle))
    return buckets


def trajectory(circle, u, v):
    if len(circle) == 2:
        i = circle[0]
        return u[i], v[i], [(u[i], ((i, abs(u[i]) or 1),))]
    children = [trajectory(child, u, v) for child in partition(circle)]
    U = sum(c[0] for c in children)
    V = sum(c[1] for c in children)
    a = F(V, U) if U else F()
    if U:
        children.append((-U, -a*U, [(-U, ((-1, abs(U)),))]))
    streams = []
    for sign in (1, -1):
        chosen = [c for c in children if c[0]*sign > 0]
        chosen.sort(key=lambda c: (c[1]-a*c[0])/abs(c[0]))
        streams.append(deque(row for _, _, stream in chosen for row in stream))
    pos, neg = streams
    result = [r for x, y, s in children if x == 0 and y <= 0 for r in s]
    while pos or neg:
        if pos and not pos[0][0]:
            result.append(pos.popleft())
        elif neg and not neg[0][0]:
            result.append(neg.popleft())
        else:
            z = min(pos[0][0], -neg[0][0])
            _, l = split_front(pos, z)
            _, r = split_front(neg, z)
            moves = tuple((i, m) for i, m in l+r if i != -1)
            delta = sum((1 if u[i] > 0 else -1)*m for i, m in moves)
            result.append((delta, moves))
    result.extend(r for x, y, s in children if x == 0 and y > 0 for r in s)
    du, dv = 0, F()
    for dz, changes in result:
        assert (dz == 0 or dz*U > 0) and (dz == 0 or len(changes) == 1)
        du += dz
        dv += sum(F(v[i]*m, abs(u[i]) or 1) for i, m in changes)
        assert dv <= (a*du if U else max(0, V))
    assert (du, dv) == (U, V)
    return U, V, result


def graph(labels, seed):
    n = len(labels)
    spots = [[i for i, v in enumerate(labels) if v == tag] for tag in labels]
    assert all(len(pair) == 2 for pair in spots)
    rev = [a+b-i for i, (a, b) in enumerate(spots)]
    G = [[0]*n for _ in range(n)]
    R = [[1000 if i != j else 0 for j in range(n)] for i in range(n)]
    used = set()
    for state, word in enumerate([list(range(n)), rev]):
        for j, (x, y) in enumerate(zip(word, word[1:])):
            assert (x, y) not in used
            used.add((x, y))
            h = int.from_bytes(sha256(f"{seed}-{x}-{y}".encode()).digest()[:8], "big")
            if seed == "aligned":
                R[x][y] = h % 1001
                G[x][y] = R[x][y]*100
            elif seed == "flat":
                G[x][y] = R[x][y] = 0
            else:
                G[x][y], R[x][y] = h % 100001, h//100001 % 1001
    # All Q and O zero. Unit prices, L0=1, B=n, no DAG, pair windows.
    def grade(bits):
        word = [rev[j] if bits[i] else j for j, i in enumerate(labels)]
        assert sorted(word) == list(range(n))
        assert all(spots[v][0] <= j <= spots[v][1] for j, v in enumerate(word))
        return tuple(sum(mat[x][y] for x, y in zip(word, word[1:])) for mat in (G, R))
    return grade, rev, G, R


def verify(name, labels, seed):
    k = len(labels)//2
    grade, rev, G, R = graph(labels, seed)
    g, r = [0]*k, [0]*k
    for j, i in enumerate(labels[:-1]):
        g[i] += G[rev[j]][rev[j+1]]-G[j][j+1]
        r[i] += R[rev[j]][rev[j+1]]-R[j][j+1]
    u = [k*x-sum(g) for x in g]
    v = [k*x-sum(r) for x in r]
    U, V, steps = trajectory(labels, u, v)
    assert U == V == 0
    height = (k-1).bit_length()
    den = [abs(x) or 1 for x in u]
    before, after = grade([0]*k), grade([1]*k)
    assert (sum(g), sum(r)) == (after[0]-before[0], after[1]-before[1])
    progress = [0]*k
    bits = [0]*k
    order, worst, worst_j = [], [0, 0], [0, 0]
    top_cut = live_max = 0
    for delta, moves in steps:
        assert delta == 0
        events = []
        start = progress.copy()
        for i, inc in moves:
            progress[i] += inc
            assert progress[i] <= den[i]
            if 2*start[i] < den[i] <= 2*progress[i]:
                events.append((F(den[i]-2*start[i], 2*inc), i))
        live = sum(not (progress[i] == 0 or start[i] == den[i]) for i in range(k))
        live_max = max(live_max, live)
        assert live <= height+1
        for z, i in sorted(events):
            assert bits[i] == 0
            bits[i] = 1
            order.append(i)
            pos = [F(start[j], den[j]) for j in range(k)]
            for j, inc in moves:
                pos[j] += z*inc/den[j]
            assert all(abs(pos[j]-bits[j]) <= F(1, 2) for j in range(k))
            assert sum(x*y for x, y in zip(pos, u)) == 0
            assert sum(x*y for x, y in zip(pos, v)) <= 0
            cut = sum(bits[a] != bits[b] for a, b in zip(labels, labels[1:]+labels[:1]))
            top_cut = max(top_cut, cut)
            assert cut <= height*(height+1)
            raw = grade(bits)
            for t, holder, extra in [(sum(pos)/k, worst, live),
                                     (F(len(order), k), worst_j, 2*live)]:
                for j, signed_unit in enumerate((100000, -1000)):
                    loss = (before[j]+t*(after[j]-before[j])-raw[j])/signed_unit
                    assert loss <= cut+extra
                    holder[j] = max(holder[j], loss)
    assert progress == den and sorted(order) == list(range(k))
    return dict(chart=name, seed=seed, k=k, order=order, height_bound=height,
                live=live_max, closed_cut=top_cut,
                maximum_loss=list(map(str, worst)), fixed_time_loss=list(map(str, worst_j)))


def charts():
    for k in (2, 13, 250):
        yield "chain", [i for i in range(k) for _ in (0, 1)]
    for k in (25, 250):
        yield "deep", list(range(k))+list(reversed(range(k)))
    for h in (1, 2, 3, 4):
        nodes = sorted(p for d in range(h+1) for p in product(range(3), repeat=d))
        yield "ternary", [i for _, i in sorted((p+(a,), i)
                          for i, p in enumerate(nodes) for a in (-1, 3))]
    for code in range(3):
        order = []
        for i in range(250):
            p = int.from_bytes(sha256(f"slot-{code}-{i}".encode()).digest()[:6], "big")
            j = p % (len(order)+1)
            order[j:j] = [i, i]
        yield f"mixed-{code}", order


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    rows = [verify(name, labels, seed) for name, labels in charts()
            for seed in ("7", "19", "aligned", "flat")]
    content = (json.dumps(rows, separators=(",", ":"))+"\n").encode("ascii")
    file = HERE/"slope.json"
    if args.create and not file.exists():
        with file.open("xb") as f:
            f.write(content)
    assert file.read_bytes() == content
    print("words", len(rows), "steps", sum(e["k"] for e in rows), "sha256", sha256(content).hexdigest())
    print("peak", max(e["closed_cut"] for e in rows), max(e["live"] for e in rows))


if __name__ == "__main__":
    main()
