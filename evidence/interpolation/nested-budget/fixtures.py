"""Synthetic nested-window instances and independent checks. Python 3.10+."""

from collections import deque
from hashlib import sha256
from itertools import combinations
from pathlib import Path
from random import Random
import json
import math

HERE = Path(__file__).resolve().parent


def digest(obj):
    return sha256(obj).hexdigest()


def parse(word):
    names, pairs, stack = [], [], []
    for i, c in enumerate(word):
        if c == "(":
            stack.append(len(pairs))
            pairs.append([i])
            names.append(stack[-1])
        else:
            u = stack.pop()
            names.append(u)
            pairs[u].append(i)
    assert not stack and pairs[0] == [0, len(word)-1]
    return names, pairs


def physical(word, c):
    names, pairs = parse(word)
    n = len(names)
    assert n <= 500 and len(c) == len(pairs) and all(abs(x) <= 50000 for x in c)
    agents = [(0, 0)] * n
    for i in reversed(range(len(pairs))):
        a, b = pairs[i]
        inner = agents[a+1:b]
        U = sum(x for _, x in inner)
        price = 3 * (len(inner)//2) + 1
        d = (U+abs(c[i])+price-1)//price
        x = d*price - U - abs(c[i])
        first, last = (1, x), (2, x+d)
        agents[a], agents[b] = (first, last) if c[i] >= 0 else (last, first)
    assert all(p in (1, 2) and 0 <= x <= 50000 for p, x in agents)
    return agents


def direct(agents, order):
    t, fee = 200000, 0
    for i in order:
        p, out = agents[i]
        fee += p*t + out * 10000
        t += out
    return fee


def instance(word, c):
    agents = physical(word, c)
    names, pairs = parse(word)
    n = len(names)
    old = list(range(n))
    new = old[:]
    for a, b in pairs:
        new[a], new[b] = b, a
    good = set(zip(old, old[1:])) | set(zip(new, new[1:]))
    B = direct(agents, old)
    assert B == direct(agents, new) <= 10**15
    lines = [f"{n} 200000 {B}"]
    lines.extend(f"0 {o} {p} 10000" for p, o in agents)
    for risk in (False, True):
        for i in range(n):
            lines.append(" ".join(str(int((i, j) not in good and i != j) if risk
                                      else 100 * int((i, j) in good)) for j in range(n)))
    lines.append("0")
    lines.extend(f"{pairs[i][0]+1} {pairs[i][1]+1}" for i in names)
    return ("\n".join(lines)+"\n").encode("ascii")


class Check:
    """Read the literal instance back. Construct the physical order by windows."""
    def __init__(self, blob):
        it = iter(map(int, blob.split()))
        self.n, self.start, self.B = next(it), next(it), next(it)
        n = self.n
        assert 1 <= n <= 500 and 1 <= self.start <= 200000 and 1 <= self.B <= 10**15
        self.jobs = [(next(it), next(it), next(it), next(it)) for _ in range(n)]
        assert all(q == 0 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= t <= 10000
                   for q, o, p, t in self.jobs)
        self.S, self.R = [[next(it) for _ in range(n*n)] for _ in range(2)]
        assert all(0 <= x <= 100 for x in self.S) and all(0 <= x <= 1 for x in self.R)
        assert not any(self.S[::n+1]) and not any(self.R[::n+1])
        assert next(it) == 0
        self.windows = [(next(it)-1, next(it)-1) for _ in range(n)]
        assert next(it, None) is None
        self.pairs = sorted(set(self.windows))
        assert len(self.pairs)*2 == n
        for a, b in self.pairs:
            assert 0 <= a < b < n and self.windows[a] == self.windows[b] == (a, b)
        self.indices = [self.pairs.index(ab) for ab in self.windows]

    def judge(self, m):
        order = [a+b-i if (m >> self.indices[i]) & 1 else i
                 for i, (a, b) in enumerate(self.windows)]
        assert sorted(order) == list(range(self.n))
        total, tokens, gain, risk = 0, self.start, 0, 0
        for pos, task in enumerate(order):
            lo, hi = self.windows[task]
            assert lo <= pos <= hi
            _, o, p, t = self.jobs[task]
            total += tokens*p + t*o
            tokens += o
            if pos:
                edge = order[pos-1]*self.n+task
                gain += self.S[edge]
                risk += self.R[edge]
        assert gain == 100*(self.n-1-risk) and risk % 2 == 0
        points = gain/(self.n-1)*math.exp(-total/self.B-0.002*risk) if total <= self.B else 0
        return total-self.B, risk//2, points


def fee(m, c):
    return sum(x for i, x in enumerate(c) if m >> i & 1)


def comb(s, dense):
    # s triples of incident switches, each side arm contains three switches.
    M = 9 if dense else 4
    c = [0, M, -2*M, M]*s + [M if dense else 1]
    c[0] = c[-1]
    if dense:
        for j in range(1, s):
            c[4*j] = -1
    else:
        c[4*(s//2)] = -2
    assert sum(c) == 0
    return "(((()))"*s+"()"+")"*s, c


def hist_cube(s, cap):
    # For each triad, the side arm, the forward tail, or both may differ from
    # the entry color. Each internal two-edge arm joint has one possible defect.
    k = 4*s+1
    full = (1 << k)-1
    toggles = []
    for i in range(s):
        arm = 14 << (4*i)
        tail = full ^ ((1 << (4*i+4))-1)
        toggles.extend([(arm, tail, arm ^ tail), (12 << (4*i),), (8 << (4*i),)])
    from itertools import product
    low = {}
    for h in range(cap+1):
        for selected in combinations(toggles, h):
            for moves in product(*selected):
                m = 0
                for t in moves:
                    m ^= t
                assert m not in low and full ^ m not in low
                low[m] = low[full ^ m] = h
    return low


def visit(k, valid, mono=False, ok=None):
    full = (1 << k)-1
    prev, q = {0: None}, deque([0])
    while q:
        x = q.popleft()
        for i in range(k):
            y = x ^ (1 << i)
            if (mono and y < x) or y not in valid or y in prev:
                continue
            if ok is not None and not ok(x, y):
                continue
            prev[y] = x
            q.append(y)
    moves = None
    if full in prev:
        trail = []
        t = full
        while t:
            trail.append((prev[t]^t).bit_length()-1)
            t = prev[t]
        moves = trail[::-1]
    h = digest(" ".join(map(str, sorted(prev))).encode("ascii"))
    return dict(reached=len(prev), reachable_sha256=h, flips=moves)


def profile(judge, flips, c):
    order = [0]
    for i in flips:
        order.append(order[-1] ^ (1 << i))
    assert order[-1] == (1 << len(c))-1
    actual = [judge.judge(m) for m in order]
    assert all(delta == fee(m, c) for (delta, _, _), m in zip(actual, order))
    return dict(flips=flips, peak_lambda=max(x[1] for x in actual), max_c=max(x[0] for x in actual),
                min_score_approx=round(min(x[2] for x in actual), 10),
                endpoint_score_approx=round(actual[0][2], 10))


def case(s, dense=False):
    word, c = comb(s, dense)
    k = len(c)
    blob = instance(word, c)
    judge = Check(blob)
    label = "dense" if dense else f"comb-{s}"
    (HERE / (label+".in")).write_bytes(blob)
    row = dict(s=s, word=word, c=c, B=judge.B, sha256=digest(blob))
    natural = list(range(k))
    pos = max(range(k+1), key=lambda j: sum(c[:j]))
    row["natural"] = profile(judge, natural, c)
    row["rotated"] = profile(judge, natural[pos:] + natural[:pos], c)
    assert row["natural"]["peak_lambda"] == 2
    assert row["rotated"]["max_c"] == 0 and row["rotated"]["peak_lambda"] == 4
    if not dense:
        low = hist_cube(s, 3)
        costs = {}
        for m, h in low.items():
            delta, observed, _ = judge.judge(m)
            assert observed == h and delta == fee(m, c)
            costs[m] = delta
        row["caps"] = []
        for cap in (1, 2, 3):
            allowed = {m for m in low if low[m] <= cap}
            valid = {m for m in allowed if costs[m] <= 0}
            charged = visit(k, valid)
            monotone = visit(k, valid, True)
            q = dict(allowed=len(allowed), valid=len(valid), cap=cap, backtrack=charged,
                     monotone=monotone)
            if charged["flips"]:
                q["profile"] = profile(judge, charged["flips"], c)
            row["caps"].append(q)
        if s == 10:
            # Hypothetical external credit. Compare simultaneous vs separate maxima.
            relaxed = {m for m in low if 4*low[m]+costs[m] <= 12}
            row["vertex_relaxation"] = visit(k, relaxed)
            row["edge_relaxation"] = visit(k, relaxed, False, lambda x, y:
                4*max(low[x], low[y]) + max(costs[x], costs[y]) <= 12)
            assert row["vertex_relaxation"]["flips"] and not row["edge_relaxation"]["flips"]
        assert not row["caps"][1]["backtrack"]["flips"]
        assert bool(charged["flips"]) == (s == 8)
        assert not monotone["flips"]
    return row


def stress():
    rng = Random(20261220)
    checks = []
    for k in (1, 2, 40, 250):
        for word in sorted({"("*k+")"*k, "("+"()"*(k-1)+")"}):
            c = [rng.randrange(-50000, 50001) for _ in range(k)]
            c[0], c[-1] = -50000, 50000
            if k > 1:
                c[1] = -50000
            agents = physical(word, c)
            _, pairs = parse(word)
            base = direct(agents, list(range(2*k)))
            masks = [1 << i for i in range(k)]+[rng.getrandbits(k) for _ in range(20)]
            for m in masks:
                order = list(range(2*k))
                for i, (a, b) in enumerate(pairs):
                    if m >> i & 1:
                        order[a], order[b] = b, a
                assert direct(agents, order)-base == fee(m, c)
            checks.append(dict(word=word, c=c, checks=len(masks)))
    return checks


def run():
    fixtures = [case(8), case(10), case(19, True)]
    data = dict(examples=fixtures, stress=stress())
    for row in fixtures:
        print(row["s"], row["B"], row["rotated"])
        for z in row.get("caps", []):
            print(z["cap"], z["allowed"], z["valid"], z["monotone"]["reached"],
                  z["backtrack"]["reached"], z.get("profile"))
    (HERE / "fixtures.json").write_bytes((json.dumps(data, sort_keys=True, indent=2)+"\n").encode())


if __name__ == "__main__":
    assert __debug__
    run()
