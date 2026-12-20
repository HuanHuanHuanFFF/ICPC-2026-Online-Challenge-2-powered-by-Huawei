"""Finite checks for deliberately too-strong claims in the proof notes."""

import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


def masks(word, costs):
    tags, stack, count = [], [], 0
    for token in word:
        if token == "(":
            stack.append(count)
            count += 1
        tags.append(stack[-1])
        if token == ")":
            stack.pop()
    assert count == len(costs)
    internal, anchor, fees = [], [], []
    for s in range(1 << count):
        chain = [(s >> i) & 1 for i in tags]
        changes = sum(a != b for a, b in zip(chain, chain[1:]))
        internal.append((changes+1)//2)
        anchor.append((changes+chain[0]+chain[-1])//2)
        fees.append(sum(x for i, x in enumerate(costs) if s >> i & 1))
    return tags, internal, anchor, fees


def reach(k, start, keep, link=lambda a, b, i: True):
    if not keep(start):
        return {}
    seen, q = {start: []}, [start]
    while q:
        s = q.pop()
        for i in range(k):
            t = s ^ (1 << i)
            if t not in seen and keep(t) and link(s, t, i):
                seen[t] = seen[s] + [i]
                q.append(t)
    return seen


def fixed():
    word, c = "(((())((()))))", [-4, 3, 3, -4, 3, -4, 3]
    tags, _, gate, fee = masks(word, c)
    small = reach(7, 0, lambda s: gate[s] <= 3 and fee[s] <= 0)
    larger = reach(7, 0, lambda s: gate[s] <= 4 and fee[s] <= 0)
    assert 127 not in small and 127 in larger and len(small) == 26
    return dict(word=word, labels=tags, c=c, seen=sorted(small), path_cap4=larger[127])


def parking():
    word, c = "(())()((())(()))", [-10, 13, 6, -10, 5, 2, 4, 1]
    tags, internal, gate, fee = masks(word, c)
    low = {s for s in range(256) if internal[s] <= 1}
    left = reach(8, 0, lambda s: gate[s] <= 3 and fee[s] <= 0)
    right = reach(8, 255, lambda s: gate[s ^ 255] <= 3 and fee[s] <= sum(c))
    available = sorted(low & left.keys() & right.keys())
    cheapest = min(fee[s] for s in low)
    options = sorted(s for s in low if fee[s] == cheapest)
    assert options == [253] and cheapest == -2 and min(fee[s] for s in available) == -1
    return dict(word=word, labels=tags, c=c, cheapest=options, available=available,
                prices=[fee[s] for s in available])


def light_only():
    word = "(((())((())(()))))"
    c = [-1, -1, -1, -1, 8, -1, -1, -1, -1]
    tags, internal, _, fee = masks(word, c)
    tips = {0} | {u for u, v in zip(tags, tags[1:]) if u == v}
    seen = reach(9, 0, lambda x: fee[x] <= 0, lambda s, t, i:
                 i not in tips or max(internal[s], internal[t]) <= 2)
    assert tips == {0, 3, 6, 8} and 511 not in seen
    return dict(word=word, labels=tags, c=c, tips=sorted(tips), reached=len(seen))


def potential():
    word = "((((())((())))(((())((()))))))"
    n, cap = len(word)//2, 3
    _, actual, _, _ = masks(word, [0]*n)
    full = (1 << n)-1
    allowed = {s for s, h in enumerate(actual) if h <= cap}
    current = set(allowed)
    counts = [len(current)]
    while current:
        def desc(m):
            todo, seen = [m], {m}
            while todo:
                s = todo.pop()
                if not s:
                    return True
                bits = m
                while bits:
                    one = bits & -bits
                    bits -= one
                    t = s ^ one
                    if t in current and t not in seen and m ^ t in allowed:
                        todo.append(t)
                        seen.add(t)
            return False

        new = set()
        for x in current:
            if x < full-x and desc(x) and desc(full-x):
                new.update((x, full-x))
        assert len(new) < len(current)
        counts.append(len(new))
        current = new
    return dict(word=word, b=cap, allow_backtrack=True, sizes=counts)


def run():
    out = dict(exposed=fixed(), minimum=parking(), tips=light_only(), potential=potential())
    (HERE / "diagnostics.json").write_bytes((json.dumps(out, indent=2, sort_keys=True)+"\n").encode())
    print("negative refinements", len(out["exposed"]["seen"]), out["minimum"]["available"],
          out["tips"]["reached"], out["potential"]["sizes"])


if __name__ == "__main__":
    assert __debug__
    run()
