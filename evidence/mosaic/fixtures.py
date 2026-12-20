"""Write one of the explicitly defined two-state fixtures in CF2291A syntax.

No input reading. The old order is 1..n, and each given block can be reversed.
"""
from __future__ import annotations

import argparse
from pathlib import Path


def instance(family: str, k: int, pinned: bool):
    stride = 3 if pinned else 2
    n = stride * (k - 1) + 2
    assert 2 <= k and n <= 500
    pairs = [(i, i + 1) for i in range(1, n, stride)]
    windows = {i: (i, i) for i in range(1, n + 1)}
    agents = {i: [0, 0, 1, 1] for i in windows}
    edges = {}
    for i, j in pairs:
        windows[i] = windows[j] = i, j

    def put(a, b, g, r):
        assert (a, b) not in edges
        edges[a, b] = g, r

    if family == "long":
        m = k-1
        ell = max(2, (707*m+1000)//1000 - 1)
        sizes = [ell, 2] if m == 1 else [2,ell]+[2]*(m-1)
        n = B = sum(sizes)+pinned*m
        assert n <= 500
        scale = min(10,n//2)
        windows = {i: (i, i) for i in range(1, n+1)}
        agents = {i: [0, 0, 1, 1] for i in windows}
        blocks = []
        i = 1
        for size in sizes:
            segment = list(range(i,i+size))
            blocks.append(segment)
            for item in segment:
                windows[item] = segment[0],segment[-1]
            i += size+pinned
        index = int(m > 1)
        for idx,block in enumerate(blocks):
            if idx != index:
                put(block[-1],block[0],283*scale,707)
        special = blocks[index]
        start, end = special[0],special[-1]
        contacts = ell + int(m>1)
        q = (200_000-283*m-100*contacts)*scale
        for job in agents.values():
            job[0] = min(q,100_000)
            q -= job[0]
        assert q == 0
        for orientation in (0,1):
            order = special if not orientation else special[::-1]
            arcs = []
            if start > 1:
                before = [start-1] if pinned else blocks[index-1]
                arcs.append([(u,order[0]) for u in before])
            arcs.extend([arc] for arc in zip(order,order[1:]))
            after = [end+1] if pinned else blocks[index+1]
            arcs.append([(order[-1],v) for v in after])
            g, r = (0,0) if orientation else (283*m,707*m+1)
            for copies in arcs:
                gi, ri = (400,1000) if r > 1000 else (g,r)
                for a,b in copies:
                    put(a,b,scale*(100+gi),ri)
                g -= gi
                r -= ri
            assert g == r == 0
    elif family == "seven":
        assert k == 7
        # Four runs (+,-), (+,-), (+,-), (+), or seven pinned pairs.
        runs = [[1], [-1], [1], [-1], [1], [-1], [1]] if pinned else (
            [[1, -1], [1, -1], [1, -1], [1]])
        n = B = 15 + len(runs)
        windows = {i: (i, i) for i in range(1, n + 1)}
        agents = {i: [0, 0, 1, 1] for i in windows}
        agents[1][0], agents[2][0] = 100_000, 96_604
        a = 2
        for run in runs:
            for index, sign in enumerate(run):
                i = a + 2 * index
                j = i + 1
                windows[i] = windows[j] = i, j
                # Active orientation is new for +, old for -.
                f, t = (j, i) if sign == 1 else (i, j)
                put(f, t, 849 if sign == 1 else 1132, 1000)
                if index == 0:
                    put(i - 1, f, 0, 1000)
                if index == len(run) - 1:
                    put(t, j + 1, 0, (123 if sign == 1 else 831)
                        if index == 0 else 1000)
            if len(run) == 2:
                for u in (a, a+1):
                    for v in (a+2, a+3):
                        put(u, v, 0, 123 * (u == a) + 831 * (v == a+2))
            a += 2 * len(run) + 1
    elif family == "zero":
        m = k - 1
        B = 500_000_000 * 4_000_000 // (4000 * m + 1)
        q = 500_000 - 500 * m
        for agent in agents.values():
            agent[0] = min(q, 100_000)
            q -= agent[0]
        if q:
            put(1, 2, q, 0)
        for i, j in pairs[:-1]:
            put(j, i, 500 + (q if i == 1 else 0), 500)
        i, j = pairs[-1]
        agents[i][1], agents[j][2] = 50_000, 10_000
        put(i, j, min(100_000, 500 * m), 0)
        if m > 200:
            for u in ((i - 1,) if pinned else pairs[-2]):
                put(u, i, 500 * m - 100_000, 0)
    elif family == "scale":
        c = max(1, n // 5)
        B = n
        q = c * (500_000 - 8 * (k - 1))
        for agent in agents.values():
            agent[0] = min(q, 100_000)
            q -= agent[0]
        if q:
            put(1, 2, q, 0)
        for i, j in pairs[:-1]:
            put(j, i, 8 * c + (q if i == 1 else 0), 8)
        r_old = 8 * (k - 1) - 3
        i, j = pairs[-1]
        put(i, j, c * min(r_old, 1000), min(r_old, 1000))
        if r_old > 1000:
            for u in ((i - 1,) if pinned else pairs[-2]):
                put(u, i, c * (r_old - 1000), r_old - 1000)
    elif family in ("margin", "extreme", "nearest", "floor"):
        assert n == 500
        if family == "nearest" and pinned:
            X, b, r, B, O, short = 356235, 806, 1130, 500213174, 49999, 0
            agents[1][2] = 7
        elif family == "floor" and pinned:
            X, b, r, B, O, short = 356235, 806, 1130, 500061106, 49984, 2
        elif family in ("extreme", "nearest", "floor"):
            X, b, r, B, O, short = ((356235, 806, 1130, 500169153, 49995, 4)
                                     if pinned else
                                     (356685, 534, 748, 500172503, 49992, 0))
            if family == "floor":
                agents[1][2] = 21
        else:
            X, b, r, B = ((356235, 806, 1130, 500223179) if pinned else
                          (356686, 534, 748, 500253787))
            O, short = 50_000, 0
        # The pair one block before the end alone has nonzero token variation.
        a, z = pairs[-2]
        agents[a][1] = O
        agents[z][2] = 10_000
        put(a, z, 100_000, 1_000-short)
        for u in ((a - 1,) if pinned else pairs[-3]):
            put(u, a, 100_000, 1_000)
        for u in ((z + 1,) if pinned else pairs[-1]):
            put(z, u, 100_000, 1_000)
        for i, j in pairs[:-2] + pairs[-1:]:
            h = X - 300_000 if i == 1 else 0
            if h:
                put(i, j, h, 0)
            put(j, i, b + h, min(r, 1000))
            if r > 1000:
                assert pinned
                if i == 1:
                    put(i, j + 1, 0, r - 1000)
                else:
                    put(i - 1, j, 0, r - 1000)
    else:
        raise ValueError(family)
    return n, B, agents, edges, windows


def decimal(milli: int) -> str:
    return f"{milli // 1000}.{milli % 1000:03d}"


def tokens(data):
    n, budget, agents, edges, windows = data
    yield f"{n} 1 {budget}"
    for i in range(1, n + 1):
        q, o, p, t = agents[i]
        yield f"{decimal(q)} {o} {p} {t}"
    for table in (0, 1):
        rows = {}
        for (i, j), v in edges.items():
            rows.setdefault(i, {})[j] = decimal(v[table])
        for i in range(1, n + 1):
            row = ["0"] * n
            for j, val in rows.get(i, {}).items():
                row[j - 1] = val
            yield " ".join(row)
    yield "0"
    for i in range(1, n + 1):
        yield "%d %d" % windows[i]


def stream(data):
    return ("\n".join(tokens(data)) + "\n").encode("ascii")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("family", choices=["scale", "margin", "extreme",
                                          "nearest", "floor", "seven", "zero", "long"])
    parser.add_argument("k", type=int)
    parser.add_argument("file", type=Path)
    parser.add_argument("--pinned", action="store_true")
    args = parser.parse_args()
    with args.file.open("xb") as out:
        out.write(stream(instance(args.family, args.k, args.pinned)))
