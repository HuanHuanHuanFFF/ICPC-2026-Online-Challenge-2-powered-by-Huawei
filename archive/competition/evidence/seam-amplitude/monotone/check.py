"""Exact checks on specified, fully legal ternary-window and chain charts."""
from collections import deque
from fractions import Fraction as F
from itertools import product
import argparse
import hashlib
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


def net(stream):
    return sum(a for a, _ in stream)


def split_front(s, amount):
    """A nonflat piece moves exactly one variable, in integer mass units."""
    delta, ((i, old),) = s.popleft()
    assert abs(delta) == old >= amount > 0
    a = amount if delta > 0 else -amount
    if old > amount:
        s.appendleft((delta-a, ((i, old-amount),)))
    return a, ((i, amount),)


def partition(stream, p):
    prefix = []
    rest = deque(stream)
    while p:
        if rest[0][0] == 0:
            prefix.append(rest.popleft())
        else:
            piece = split_front(rest, min(abs(rest[0][0]), p))
            prefix.append(piece)
            p -= abs(piece[0])
    return prefix, list(rest)


def cancel(plateau):
    pos, neg, still = deque(), deque(), []
    for stream in plateau:
        v = net(stream)
        (pos if v > 0 else neg if v < 0 else still).extend(stream)
    assert net(pos) == -net(neg)
    while pos or neg:
        if pos and not pos[0][0]:
            yield pos.popleft()
        elif neg and not neg[0][0]:
            yield neg.popleft()
        else:
            m = min(pos[0][0], -neg[0][0])
            a, u = split_front(pos, m)
            b, v = split_front(neg, m)
            assert a == -b
            yield 0, u+v
    yield from still


def envelope(streams):
    total = sum(map(net, streams))
    sign = 1 if total >= 0 else -1
    sums = [0]
    for s in streams:
        sums.append(sums[-1]+sign*net(s))
    i = sums.index(min(sums))
    pieces = streams[i:]+streams[:i]
    sums = [0]
    for s in pieces:
        sums.append(sums[-1]+sign*net(s))
    assert min(sums) == 0
    floor = sums.copy()
    for j in reversed(range(len(pieces))):
        floor[j] = min(floor[j], floor[j+1])
    packet = []
    for j, seq in enumerate(pieces):
        r = floor[j+1]-floor[j]
        if r:
            yield from cancel(packet)
            packet = []
            head, seq = partition(seq, r)
            assert net(head) == sign*r
            yield from head
        if seq:
            packet.append(seq)
    yield from cancel(packet)


def steps(u, arity):
    streams = [[(x, ((i, abs(x) or 1),))] for i, x in enumerate(u)]
    while len(streams) > 1:
        nxt = []
        for i in range(0, len(streams), arity):
            old = streams[i:i+arity]
            seq = list(envelope(old))
            assert net(seq) == sum(map(net, old))
            assert all(p*net(seq) >= 0 and (net(seq) or not p) for p, _ in seq)
            nxt.append(seq)
        streams = nxt
    return streams[0]


def rounded_order(u, series):
    order = []
    seen = [0]*len(u)
    partial = 0
    for change, moved in series:
        assert change == 0
        for i, _ in moved:
            if u[i] > 0 and not seen[i]:
                order.append(i)
        for i, n in moved:
            seen[i] += n
            assert 0 < seen[i] <= (abs(u[i]) or 1)
            partial += n*((u[i] > 0)-(u[i] < 0))
            if u[i] <= 0 and seen[i] == (abs(u[i]) or 1):
                order.append(i)
        assert partial == 0
    assert seen == [abs(x) or 1 for x in u]
    assert sorted(order) == list(range(len(u)))
    return order


def chart(tree, scale, seed):
    if tree:
        nodes = sorted(p for d in range(scale+1) for p in product(range(3), repeat=d))
        lab = [i for _, i in sorted((p+(a,), i)
               for i, p in enumerate(nodes) for a in (-1, 3))]
    else:
        lab = [j for j in range(scale) for _ in (0, 1)]
    n, k = len(lab), len(lab)//2
    assert n <= 500
    match = [sum(i for i, x in enumerate(lab) if x == y)-j for j, y in enumerate(lab)]
    rows = []
    def contact(i, j):
        if i == j:
            return 0, 0
        b = hashlib.sha256(f"{seed}/{i+1}/{j+1}".encode()).digest()
        return int.from_bytes(b[:8], "big") % 100001, int.from_bytes(b[8:16], "big") % 1001
    for j in range(n-1):
        rows.append([contact(j, j+1), contact(match[j], match[j+1])])
    # Q=0, all O=0, unit prices, L0=1, B=n, no DAG. Each edge is
    # assigned to its left slot. At most two assigned edges per switch.
    g, r = [0]*k, [0]*k
    for i, pair in enumerate(rows):
        g[lab[i]] += pair[1][0]-pair[0][0]
        r[lab[i]] += pair[1][1]-pair[0][1]
    sign = 1 if sum(g) >= 0 else -1
    p = [max(0, sign*x) for x in g] if sum(g) else [1]*k
    den = sum(p)
    u = [den*x-t*sum(g) for t, x in zip(p, g)]
    v = [den*x-t*sum(r) for t, x in zip(p, r)]
    assert max(map(abs, u)) <= 2*100000*den and sum(u) == sum(v) == 0
    links = list(zip(lab, lab[1:]))
    dtab = {}
    for a, b in links:
        if a != b:
            level = (a ^ b).bit_length()
            key = level, a >> level
            dtab[key] = dtab.get(key, 0)+1
    d = max(dtab.values(), default=0)
    def cut(z):
        return sum(z[i] != z[j] for i, j in links)
    def raw(z):
        word = [match[t] if z[x] else t for t, x in enumerate(lab)]
        assert sorted(word) == list(range(n))
        assert all(min(t, match[t]) <= i <= max(t, match[t]) for i, t in enumerate(word))
        return tuple(map(sum, zip(*(contact(i, j) for i, j in zip(word, word[1:])))))
    old, new = raw([0]*k), raw([1]*k)
    assert (new[0]-old[0], new[1]-old[1]) == (sum(g), sum(r))
    for t in (1, 2, 3):
        seq = steps(u, 2**t)
        order = rounded_order(u, seq)
        pref = [0]
        signed = 0
        z = [0]*k
        high_cut = width = 0
        for i in order:
            z[i] = 1
            signed += u[i]
            assert signed >= 0
            width = max(width, signed)
            high_cut = max(high_cut, cut(z))
            pref.append(pref[-1]+v[i])
        height = (k-1).bit_length()
        j = (height+t-1)//t
        assert width <= (j+1)*max(map(abs, u))
        assert high_cut <= j*d*(2**t-1)+3*d*t*j*(j-1)//2
        peak = pref.index(max(pref))
        z = [0]*k
        time = 0
        losses = []
        for i in order[peak:]+order[:peak]:
            assert not z[i]
            z[i] = 1
            time += p[i]
            x, y = raw(z)
            gu = den*(old[0]-x)+time*sum(g)
            rv = den*(y-old[1])-time*sum(r)
            assert cut(z) <= 2*high_cut
            assert gu <= width+den*100000*cut(z)
            assert rv <= den*1000*cut(z)
            losses.append((F(gu, den*100000), F(rv, den*1000), cut(z)))
        assert time == den
        yield {"shape": "ternary" if tree else "chain", "k": k, "t": t, "seed": seed,
               "linear_width": str(F(width, den*100000)), "old_cut": high_cut,
               "rotated_max_G_shortfall": str(max(x[0] for x in losses)),
               "rotated_max_R_excess": str(max(x[1] for x in losses)),
               "rotated_max_cut": max(x[2] for x in losses)}


def main():
    args = argparse.ArgumentParser()
    args.add_argument("--create", action="store_true")
    config = args.parse_args()
    assert __debug__
    out = [r for tree, scale in [(True, 2), (True, 3), (True, 4), (False, 250)]
           for seed in (11, 31, 79) for r in chart(tree, scale, seed)]
    raw = (json.dumps(out, indent=2)+"\n").encode()
    file = HERE/"checks.json"
    if config.create and not file.exists():
        with file.open("xb") as stream:
            stream.write(raw)
    assert file.read_bytes() == raw
    print(len(out), "profiles", "sha256", hashlib.sha256(raw).hexdigest())


if __name__ == "__main__":
    main()
