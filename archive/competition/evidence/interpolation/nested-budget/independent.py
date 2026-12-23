"""Read .in files only for the state spaces. No imports from the constructive checks."""

from collections import defaultdict
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


def read(file):
    raw = file.read_bytes()
    data = list(map(int, raw.split()))
    n, t0, B = data[:3]
    agent = [data[i:i+4] for i in range(3, 3+4*n, 4)]
    j = 3+4*n
    S, R = data[j:j+n*n], data[j+n*n:j+2*n*n]
    j += 2*n*n
    assert data[j] == 0 and len(data) == j+1+2*n
    limits = [(data[t]-1, data[t+1]-1) for t in range(j+1, len(data), 2)]
    pairs = list(dict.fromkeys(limits))
    k = len(pairs)
    assert 2*k == n
    for a, b in pairs:
        assert limits[a] == limits[b] == (a, b)

    def bill(m):
        order = list(range(n))
        for t, (a, b) in enumerate(pairs):
            if m >> t & 1:
                order[a], order[b] = b, a
        # Reverse accumulation differs from the forward token simulation.
        total, later = 0, 0
        for pos in range(n-1, -1, -1):
            task = order[pos]
            assert limits[task][0] <= pos <= limits[task][1]
            base, out, pin, pout = agent[task]
            assert base == 0
            total += pin*t0 + out*(pout+later)
            later += pin
        gain = sum(S[n*x+y] for x, y in zip(order, order[1:]))
        risk = sum(R[n*x+y] for x, y in zip(order, order[1:]))
        assert risk % 2 == 0 and gain == 100*(n-1-risk)
        return total-B, risk//2

    assert bill(0) == bill((1 << k)-1) == (0, 0)
    deltas = [bill(1 << j)[0] for j in range(k)]
    assert sum(deltas) == 0
    return sha256(raw).hexdigest(), pairs, deltas, bill


def low_angles(pairs):
    # Each set of at most six changes of slot color gives two complementary
    # slot words. Require the same color at each task's two window endpoints.
    # No use of the generating polynomial or the layout of the comb.
    k = len(pairs)
    full = (1 << k)-1
    checks = [sum(1 << i for i, (a, b) in enumerate(pairs) if a < pos <= b)
              for pos in range(1, 2*k)]
    first = [sum(1 << i for i, (a, b) in enumerate(pairs) if pos <= a)
             for pos in range(1, 2*k)]
    found = {0: 0, full: 0}
    for h in range(1, 4):
        groups = defaultdict(list)
        for cut in combinations(range(2*k-1), h):
            odd = chosen = 0
            for j in cut:
                odd ^= checks[j]
                chosen ^= first[j]
            groups[odd].append((cut[0], cut[-1], chosen))
        for parts in groups.values():
            for _, stop, left in parts:
                for start, _, right in parts:
                    if start > stop:
                        m = left ^ right
                        assert m not in found and full ^ m not in found
                        found[m] = found[full ^ m] = h
    return found


def closure(legal, k, mono):
    full = (1 << k)-1
    # Explore from the target, removing a set bit in the monotone case.
    remaining, active = set(legal), {full}
    remaining.remove(full)
    while active:
        adj = {x ^ (1 << j) for x in active for j in range(k) if not mono or x >> j & 1}
        active = remaining & adj
        remaining -= active
    return dict(connected=0 not in remaining, size=len(legal)-len(remaining))


def replay(file, original, traces, test_angles):
    digest, pairs, c, bill = read(HERE / file)
    k = len(pairs)
    assert original["sha256"] == digest
    if "c" in original:
        assert c == original["c"]
    out = dict(file=file, sha256=digest, max_charge=max(map(abs, c)))
    for record in traces:
        m, high_fee, high_loss = 0, 0, 0
        for j in record["flips"]:
            m ^= 1 << j
            price, penalty = bill(m)
            high_fee, high_loss = max(high_fee, price), max(high_loss, penalty)
        assert m == (1 << k)-1 and high_fee == 0 == record["max_c"]
        assert high_loss == record["peak_lambda"]
    if test_angles:
        low = low_angles(pairs)
        free = set()
        for m, h in low.items():
            delta, true_h = bill(m)
            assert true_h == h
            if delta <= 0:
                free.add(m)
        caps = []
        for h, row in enumerate(original["caps"], 1):
            allowed = {m for m in low if low[m] <= h}
            legal = allowed & free
            assert len(allowed) == row["allowed"] and len(legal) == row["valid"]
            rev = closure(legal, k, False)
            mono = closure(legal, k, True)
            assert rev["connected"] == bool(row["backtrack"]["flips"])
            assert mono["connected"] == bool(row["monotone"]["flips"])
            if rev["connected"]:
                assert rev["size"] == row["backtrack"]["reached"]
            caps.append(dict(cap=h, total=len(allowed), legal=len(legal), backward=rev, monotone=mono))
        out["caps"] = caps
    return out


def run():
    examples = json.loads((HERE / "fixtures.json").read_bytes())["examples"]
    records = []
    for file, case in zip(("comb-8.in", "comb-10.in", "dense.in"), examples):
        paths = [case["rotated"]] + [x["profile"] for x in case.get("caps", []) if "profile" in x]
        records.append(replay(file, case, paths, file != "dense.in"))
    large = json.loads((HERE / "anchor.json").read_bytes())["witnesses"][-1]
    records.append(replay("anchor-434.in", large, [large["constrained"]], False))
    (HERE / "independent.json").write_bytes((json.dumps(records, sort_keys=True, indent=2)+"\n").encode())
    print("independent", [(r["file"], r.get("caps", [None])[-1]) for r in records])


if __name__ == "__main__":
    assert __debug__
    run()
