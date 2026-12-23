"""Count actual low-loss components, plus the one-hidden-switch check."""

from collections import Counter
from pathlib import Path
from random import Random
import json

from audit import Layout, bits, forests
from extreme import seams, graph, encode, fingerprint

HERE = Path(__file__).resolve().parent


def regions(low, marked, r):
    unseen = {x & marked for x in low}
    clusters = []
    while unseen:
        x = unseen.pop()
        q = [x]
        piece = {x}
        while q:
            root = q.pop()
            nxt = {s for s in unseen if (s ^ root).bit_count() <= r}
            unseen -= nxt
            q.extend(nxt)
            piece.update(nxt)
        clusters.append(piece)
    return clusters


def predicted(inst, marked, r):
    degrees = [sum((part & marked).bit_count() > r for part in sides)
               for sides in inst.components(inst.all).values()]
    return sorted(d for d in degrees if d >= 3)


def check(inst, low, marked, r):
    hubs = predicted(inst, marked, r)
    count = max(1, sum((d-1)*(d-2) for d in hubs))
    observed = regions(low, marked, r)
    assert len(observed) == count, (inst.word, marked, r, count, observed)
    return hubs, observed


def small():
    samples, first = [], None
    for n in range(1, 9):
        observed = Counter()
        for body in forests(n-1):
            inst = Layout("(" + body + ")")
            low = [x for x in range(1 << n) if inst.losses(x) <= 1]
            for marked in range(1 << n):
                for r in range(1, max(1, marked.bit_count())+1):
                    hubs, clusters = check(inst, low, marked, r)
                    observed[len(clusters)] += 1
                    if len(clusters) > 2 and not first:
                        first = dict(word=inst.word, labels=inst.names, marked=marked, r=r,
                                     degrees=hubs, projected=[sorted(c) for c in clusters])
        samples.append(dict(n=n, histogram=dict(observed)))
    return samples, first


def extra():
    rnd = Random(20261220)
    results = []
    for i in range(24):
        g = graph(2, 2+i%2)
        for _ in range(5 + i%7):
            j = rnd.randrange(1, len(g))
            tail = 1+rnd.randrange(4)
            for _ in range(tail):
                g[j].append(len(g))
                g.append([j])
                j = len(g)-1
        inst, _ = encode(g, 0, set(), 1000+i)
        low = seams(inst, 1)
        for flags in [inst.all, rnd.randrange(inst.all), rnd.randrange(inst.all)]:
            for r in (1, 2, 3, 4):
                hubs, clusters = check(inst, low, flags, r)
                results.append(dict(word=inst.word, marked=flags, r=r, degrees=hubs,
                                    sizes=sorted(len(c) for c in clusters)))
    return results


def hidden54():
    g = graph(3, 2)
    inst, _ = encode(g, 0, set(), 0)
    low = seams(inst, 3)
    before, q = {0: 0}, [0]
    while q:
        x = q.pop()
        for y in bits(inst.all ^ x):
            other = x | y
            if other in low and other not in before:
                before[other] = x
                q.append(other)
    assert inst.all not in before

    def path(x):
        out = [x]
        while x:
            x = before[x]
            out.append(x)
        return out[::-1]

    paths, missing = [], inst.all
    for x in sorted(before, key=lambda v: (-v.bit_count(), v)):
        if not missing:
            break
        for a in bits(missing & ~x):
            for b in bits(inst.all & ~(x | a)):
                target = inst.all ^ x ^ a ^ b
                if target in before:
                    p = path(x) + [inst.all ^ v for v in reversed(path(target))]
                    for u, v in zip(p, p[1:]):
                        assert u & v == u and ((u ^ v) & ~a).bit_count() <= 1
                    assert len(p) == 54 and p[0] == 0 and p[-1] == inst.all
                    assert all(inst.losses(s) <= 3 for s in p)
                    assert inst.threshold(inst.all ^ a, 3) == 1
                    paths.append(dict(hidden=a, path=p))
                    missing ^= a
                    break
    assert not missing
    return dict(word=inst.word, monotone_single=len(before), single_digest=fingerprint(before), paths=paths)


def first_backtrack():
    for n in range(1, 6):
        for body in forests(n-1):
            inst = Layout("(" + body + ")")
            allowed = {m for m in range(1 << n) if inst.losses(m) <= 1}
            visits = []
            for mono in (False, True):
                path, q = {0: [0]}, [0]
                while q:
                    x = q.pop()
                    for bit in bits(inst.all ^ x if mono else inst.all):
                        y = x ^ bit
                        if y not in path and y in allowed:
                            q.append(y)
                            path[y] = path[x] + [y]
                visits.append(path)
            full, one_way = visits
            if full.keys() != one_way.keys():
                extra = min(full.keys()-one_way.keys())
                return dict(word=inst.word, full=sorted(full), monotone=sorted(one_way),
                            target=extra, path=full[extra], endpoints=one_way.get(inst.all))
    raise AssertionError("expected a strict inclusion by size five")


def run():
    rows, first = small()
    extra_rows = extra()
    hidden = hidden54()
    print("small", sum(sum(r["histogram"].values()) for r in rows), "first", first)
    print("large", len(extra_rows), "most", max(len(r["sizes"]) for r in extra_rows))
    print("single flips", hidden["monotone_single"], "omission witnesses", len(hidden["paths"]))
    result = dict(small=rows, first_extra=first, stress=extra_rows, one_hidden_54=hidden,
                  first_backtrack=first_backtrack())
    (HERE / "components.json").write_bytes((json.dumps(result, indent=2, sort_keys=True)+"\n").encode())


if __name__ == "__main__":
    assert __debug__
    run()
