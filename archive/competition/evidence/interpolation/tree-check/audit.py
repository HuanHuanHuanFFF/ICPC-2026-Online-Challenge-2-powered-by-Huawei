"""Independent exhaustive checks on nested paired-position words. Python 3.10+."""

from collections import Counter
from functools import cache
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


@cache
def forests(n):
    if not n:
        return ("",)
    return tuple("(" + root + ")" + rest
                 for m in range(n)
                 for root in forests(m)
                 for rest in forests(n-1-m))


def bits(x):
    while x:
        y = x & -x
        yield y
        x -= y


class Layout:
    def __init__(self, word):
        n, stack, names, rings, pairs = 0, [], [], [], []
        for j, ch in enumerate(word):
            if ch == "(":
                rings.append(1 << n)
                if stack:
                    rings[stack[-1]] |= 1 << n
                stack.append(n)
                pairs.append([j])
                names.append(n)
                n += 1
            else:
                i = stack.pop()
                pairs[i].append(j)
                names.append(i)
        assert not stack and len(word) == 2*n
        assert all(j == 0 or k+1 < len(word) for j, k in pairs)
        self.n, self.word, self.names, self.pairs = n, word, names, pairs
        self.all = (1 << n)-1
        self.dual = {u: v for j, k in pairs for u, v in ((j, k), (k, j))}
        self.good = set()
        for m in [0, self.all]:
            route = self.route(m)
            self.good.update(zip(route, route[1:]))
        assert len(self.good) == 4*n-2
        self.rings = [m for m in rings if m.bit_count() > 1]
        self.sides = {}
        self.cost = {}

    def route(self, m):
        return tuple(self.dual[t] if m >> i & 1 else t for t, i in enumerate(self.names))

    def losses(self, m):
        route = self.route(m)
        assert sorted(route) == list(range(2*self.n))
        for t, x in enumerate(route):
            lo, hi = self.pairs[self.names[x]]
            assert lo <= t <= hi
        bad = sum((u, v) not in self.good for u, v in zip(route, route[1:]))
        assert bad == sum((m >> x ^ m >> y) & 1 for x, y in zip(self.names, self.names[1:]))
        assert not bad % 2
        return bad // 2

    def components(self, included):
        # Components of incident edges after deleting a ring, retaining its edges.
        if included not in self.sides:
            inside = [g for g in self.rings if g & included == g]
            cuts = {}
            for center in inside:
                if center.bit_count() < 3:
                    continue
                parts = []
                union = 0
                for attachment in bits(center):
                    area = attachment
                    prev = -1
                    while prev != area:
                        prev = area
                        for g in inside:
                            if g != center and g & area:
                                area |= g
                    assert area & center == attachment and not (union & area)
                    union |= area
                    parts.append(area)
                assert union == included
                cuts[center] = parts
            self.sides[included] = cuts
        return self.sides[included]

    def threshold(self, marked, budget, included=None):
        if included is None:
            included = self.all
        marked &= included
        if not budget:
            return marked.bit_count()
        key = (included, marked, budget)
        if key not in self.cost:
            score = 0
            for parts in self.components(included).values():
                values = sorted(self.threshold(marked, budget-1, part) for part in parts)
                score = max(score, values[-3])
            self.cost[key] = score
        return self.cost[key]

    def wrong_rules(self, marked):
        answers = dict(drop=1, downward=1, average=1)
        for center, parts in self.components(self.all).items():
            kept = sorted((p & marked).bit_count() for p in parts[1:])
            dropped = sorted((p & marked & ~center).bit_count() for p in parts)
            answers["drop"] = max(answers["drop"], dropped[-3])
            if len(kept) >= 3:
                answers["downward"] = max(answers["downward"], kept[-3])
            answers["average"] = max(answers["average"], marked.bit_count()//3)
        return answers


@cache
def coordinate_masks(n):
    return {j: sum(1 << s for s in range(1 << n) if s & j == 0)
            for j in bits((1 << n)-1)}


def reachable(n, allowed, marked, r, mono, split=False):
    # One bit per full angle, including unmarked coordinates. No intermediate
    # filter inside a simultaneous step. No recursion on ring components.
    masks = coordinate_masks(n)
    paid = [(j, lo) for j, lo in masks.items() if j & marked]
    free = [(j, lo) for j, lo in masks.items() if not j & marked]
    end, visited = 1 << ((1 << n)-1), 1
    while True:
        free_move = visited
        for j, lo in free:
            v = free_move
            free_move |= (v & lo) << j
            if not mono:
                free_move |= (v >> j) & lo
        next_step = visited if split else free_move
        for _ in range(r):
            v = next_step
            for j, lo in paid:
                next_step |= (v & lo) << j
                if not mono:
                    next_step |= (v >> j) & lo
        more = (next_step | free_move) & allowed
        if more & end:
            return True
        if more == visited:
            return False
        visited = more


def literal(n, allowed, marked, r, mono):
    todo = {s for s in range(1 << n) if allowed >> s & 1}
    todo.remove(0)
    stack = [0]
    while stack:
        s = stack.pop()
        found = {t for t in todo if ((s ^ t) & marked).bit_count() <= r
                 and (not mono or (s & t) == s)}
        todo -= found
        stack.extend(found)
    return (1 << n)-1 not in todo


def table(n, bad):
    hist = Counter()
    typed = dict(trees=0, labels=n, corners=0, projections=0, cap_tests=0, literal_tests=0)
    for body in forests(n-1):
        inst = Layout("(" + body + ")")
        typed["trees"] += 1
        losses = [inst.losses(x) for x in range(1 << n)]
        typed["corners"] += len(losses)
        assert losses.count(0) == 2
        for k in (1, 2):
            allowed = sum(1 << s for s, cost in enumerate(losses) if cost <= k)
            for marked in range(1 << n):
                if k == 1:
                    typed["projections"] += 1
                typed["cap_tests"] += 1
                expected = max(1, inst.threshold(marked, k))
                info = dict(word=inst.word, marked=marked, b=k, expected=expected)
                hist[k, expected] += 1
                # The upper test is stricter than general reachability. The
                # lower test allows all backtracking and all hidden changes.
                for r, mono, want in ((expected, True, True), (expected-1, False, False)):
                    if r < 1:
                        continue
                    seen = reachable(n, allowed, marked, r, mono)
                    assert seen == want, (info, r, mono, seen)
                    if n <= 5:
                        assert literal(n, allowed, marked, r, mono) == seen
                        typed["literal_tests"] += 1
                if k == 1:
                    for key, value in inst.wrong_rules(marked).items():
                        if expected != value:
                            bad.setdefault(key, dict(**info, wrong=value))
                    if "split" not in bad and not reachable(n, allowed, marked, expected, False, True):
                        bad["split"] = dict(**info)
    typed["distribution_b1_b2"] = [[b, r, v] for (b, r), v in sorted(hist.items())]
    return typed


def run():
    assert __debug__
    counter = {}
    rows = [table(n, counter) for n in range(1, 9)]
    data = dict(rows=rows, failed_variants=counter)
    (HERE / "small.json").write_bytes((json.dumps(data, indent=2, sort_keys=True)+"\n").encode())
    print({k: sum(row[k] for row in rows) for k in rows[0] if k not in ("labels", "distribution_b1_b2")})
    print(counter)


if __name__ == "__main__":
    run()
