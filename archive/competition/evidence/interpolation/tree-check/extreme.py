"""Stress the paired-position interpolation conjecture on explicit finite fixtures."""

from collections import Counter, defaultdict, deque
from hashlib import sha256
from itertools import combinations
from pathlib import Path
from random import Random
import json

from audit import Layout, bits, forests

HERE = Path(__file__).resolve().parent


def seams(inst, cap):
    # An edge between consecutive positions can be a color toggle. A subset
    # corresponds to a consistent word iff every pair sees an even number of
    # toggles. Nothing in this test uses the decomposition into rings.
    parity, unseen = 0, inst.all
    table = []
    for i, label in enumerate(inst.names[:-1]):
        parity ^= 1 << label
        unseen &= ~(1 << label)
        table.append((i, parity, unseen))
    found = {0: 0, inst.all: 0}
    for h in range(1, cap+1):
        # Pair the first h and last h toggles, uniquely ordered. Equal parity
        # vectors are exactly the valid splits. The initial bit fixes all others.
        bins = defaultdict(list)
        for choice in combinations(table, h):
            parity, flip = 0, 0
            for _, p, u in choice:
                parity ^= p
                flip ^= u
            bins[parity].append((choice[0][0], choice[-1][0], flip))
        for group in bins.values():
            for _, end, left in group:
                for start, _, right in group:
                    if end < start:
                        state = left ^ right
                        assert state not in found and state ^ inst.all not in found
                        found[state] = found[state ^ inst.all] = h
        del bins
    return found


def fingerprint(seq):
    return sha256(" ".join(map(str, sorted(seq))).encode("ascii")).hexdigest()


def graph(depth, length):
    incidence = []

    def vertex():
        incidence.append([])
        return len(incidence)-1

    def attach(u, v):
        incidence[u].append(v)
        incidence[v].append(u)

    # Start from independent chains. Three exposed ends coincide at each fork.
    def arm(h, start):
        if not h:
            for _ in range(length):
                z = vertex()
                attach(start, z)
                start = z
            return start
        pivot = arm(h-1, start)
        tail = arm(h-1, pivot)
        arm(h-1, pivot)
        return tail

    arm(depth, vertex())
    assert len(incidence)-1 == length*3**depth
    return incidence


def encode(graph, leaf, marked, seed):
    random = Random(seed)
    assert len(graph[leaf]) == 1
    edges = []
    flags = 0

    def edge(a, b):
        nonlocal flags
        pair = tuple(sorted((a, b)))
        if pair in marked:
            flags |= 1 << len(edges)
        edges.append(pair)
        children = [c for c in graph[b] if c != a]
        if seed:
            random.shuffle(children)
        return "(" + "".join(edge(b, c) for c in children) + ")"

    word = edge(leaf, graph[leaf][0])
    assert len(edges) == len(set(edges)) == len(graph)-1
    return Layout(word), flags


def below(inst, allowed, marked, r):
    # Every projected endpoint can take any allowed full completion for free.
    projected = {s & marked for s in allowed}
    shifts = [sum(team) for length in range(1, r+1) for team in combinations(bits(marked), length)]
    todo = [0]
    island = {0}
    while todo:
        x = todo.pop()
        for y in shifts:
            other = x ^ y
            if other not in island and other in projected:
                island.add(other)
                todo.append(other)
    assert marked not in island
    return dict(projected=len(projected), reachable=len(island), reachable_sha256=fingerprint(island))


def witness(inst, allowed, marked, r):
    # Direct search over the admitted full words in this fixture. Generate only
    # increases, so even unobserved coordinates on this path never backtrack.
    failed = set()
    order = sorted(allowed, key=lambda x: (-x.bit_count(), x))

    def choices(x):
        if (inst.all ^ marked).bit_count() <= 1:
            hidden = inst.all & ~(marked | x)
            for k in range(r+1):
                for group in combinations(bits(marked & ~x), k):
                    y = x | sum(group)
                    if y != x and y in allowed:
                        yield y
                    if hidden and (y | hidden) in allowed:
                        yield y | hidden
        else:
            for y in order:
                if x != y and x & y == x and ((x ^ y) & marked).bit_count() <= r:
                    yield y

    def path(x):
        if x == inst.all:
            return [x]
        for y in choices(x):
            if y not in failed:
                rest = path(y)
                if rest:
                    return [x] + rest
        failed.add(x)
        return None

    seq = path(0)
    assert seq and seq[-1] == inst.all
    for a, b in zip(seq, seq[1:]):
        assert a & b == a and ((a ^ b) & marked).bit_count() <= r
    assert all(inst.losses(x) == allowed[x] for x in seq)
    return seq


def run_case(name, g, leaf, marked, seed, cap, expect):
    inst, flags = encode(g, leaf, marked, seed)
    print(name, "n", inst.n, "b", cap, flush=True)
    allowed = seams(inst, cap)
    pred = max(1, inst.threshold(flags, cap))
    assert pred == expect, (name, pred, expect)
    row = dict(name=name, word=inst.word, marked=flags, k=inst.n, b=cap, predicted=pred,
               allowed=len(allowed), allowed_sha256=fingerprint(allowed),
               layers=dict(Counter(allowed.values())))
    if pred > 1:
        row["below_threshold"] = below(inst, allowed, flags, pred-1)
    row["path"] = witness(inst, allowed, flags, pred)
    if name == "minimal-18":
        # Compare against the entire cube directly, independently of toggles.
        pairs = [(1 << a) ^ (1 << b) for a, b in zip(inst.names, inst.names[1:])]
        complete = {s for s in range(1 << inst.n)
                    if sum((p & s).bit_count() & 1 for p in pairs) <= 2*cap}
        assert complete == set(allowed)
        row["removed_one"] = []
        for edge in bits(flags):
            visible = flags ^ edge
            assert inst.threshold(visible, cap) <= 1
            seq = witness(inst, allowed, visible, 1)
            row["removed_one"].append(dict(removed=edge, path=seq))
    return row


def false_rules():
    inst = Layout("(((())(())))")
    allowed = [i for i in range(1 << inst.n) if inst.losses(i) <= 1]

    def trace(marked, r, split):
        todo, paths = deque([0]), {0: [0]}
        while todo:
            s = todo.popleft()
            for t in allowed:
                change = s ^ t
                if (change & marked).bit_count() > r or t in paths:
                    continue
                if split and change & marked and change & ~marked:
                    continue
                paths[t] = paths[s] + [t]
                todo.append(t)
        return dict(marked=marked, r=r, split=split, reachable=sorted(paths),
                    path=paths.get(inst.all))
    rows = [trace(*args) for args in [(63, 1, False), (63, 2, False),
                                      (21, 1, False), (21, 1, True)]]
    assert [bool(r["path"]) for r in rows] == [False, True, True, False]
    return dict(word=inst.word, labels=inst.names, allowed=allowed, cases=rows)


def main():
    for n in range(1, 8):
        for body in forests(n-1):
            inst = Layout("(" + body + ")")
            direct = {m: inst.losses(m) for m in range(1 << n)}
            assert seams(inst, 3) == {m: d for m, d in direct.items() if d <= 3}
    rows = []
    for depth, length in [(2, 2), (2, 3), (3, 2)]:
        g = graph(depth, length)
        keep = {(x, y) for x, adj in enumerate(g) for y in adj if x < y}
        n = len(keep)
        rows.append(run_case("minimal-"+str(n), g, 0, keep, 0, depth, length))
        if n == 18:
            # Same core with asymmetric hidden chains and a high-degree ring.
            for joint, extra in [(1, 9), (7, 4), (8, 2), (13, 6)] + [(5, 1)]*6:
                for _ in range(extra):
                    i = len(g)
                    g[joint].append(i)
                    g.append([joint])
                    joint = i
            for i, start in enumerate([0, 27, len(g)-1]):
                rows.append(run_case("irregular-"+str(i), g, start, keep, 311+i, 2, 2))
        elif n == 54:
            # One hidden coordinate on a critical bottom witness.
            rows.append(run_case("one-hidden-54", g, 0, keep-{(0, 1)}, 109, 3, 1))
    result = dict(variants=false_rules(), cases=rows)
    (HERE / "extreme.json").write_bytes((json.dumps(result, sort_keys=True, indent=2)+"\n").encode())
    print([(x["name"], x["allowed"], x["predicted"], len(x["path"])-1) for x in rows])


if __name__ == "__main__":
    assert __debug__
    main()
