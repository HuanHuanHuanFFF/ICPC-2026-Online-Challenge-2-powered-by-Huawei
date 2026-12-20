"""Finite small-mass specialization on two fixed 500-job input files."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
import json
import sys

from trigger_clock import Carrier, Clock, pair

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from audit import milli, points, show, MAX_B

SIGN = [1]*66+[-1]*58+[-1]*67+[1]*59
K, N = len(SIGN), 2*len(SIGN)


def small_constants():
    assert (7**128)*47000*100 < 85*(8**128)
    for p in range(8, 40):
        a, b = (7*p+10)//20, (8*p+5)//10
        assert 2*a*100 <= 85*p and b*100 <= 85*p
        assert 10*(a+b-p) >= p and 5*(a+b-p) <= p and a+b <= 45


def labels(n, i):
    yield i
    i += 1
    start = i-1
    for j in range(3):
        count = (n-1+j)//3
        if count:
            yield from labels(count, i)
            i += count
    yield start


def instance(kind):
    tags = [u for m, i in ((66, 0), (58, 66), (67, 124), (59, 191)) for u in labels(m, i)]
    assert len(tags) == N and set(tags) == set(range(K))
    win = [[i for i, y in enumerate(tags) if x == y] for x in tags]
    assert all(len(t) == 2 for t in win)
    G = [["0"]*N for _ in range(N)]
    R = [["1" if i != j else "0" for j in range(N)] for i in range(N)]
    seen = set()
    for bit in [0, 1]:
        seq = [sum(win[i])-i if bit else i for i in range(N)]
        for j, (a, b) in enumerate(zip(seq, seq[1:])):
            assert (a, b) not in seen
            seen.add((a, b))
            i = tags[j]
            charge = j == win[j][0]
            active = int((SIGN[i] > 0) == bool(bit))
            G[a][b] = str(100*active if charge else 100)
            if not charge:
                R[a][b] = "0"
            elif kind == "aligned":
                R[a][b] = str(active)
            else:
                val = ((i*73) if not bit else (937-i*47)) % 1001
                R[a][b] = f"{val//1000}.{val%1000:03d}"
    out = [f"{N} 1 {MAX_B}"] + ["0 0 1 1"]*N
    out.extend(" ".join(line) for line in G+R)
    out.extend(["0"]+[f"{l+1} {u+1}" for l, u in win])
    return ("\n".join(out)+"\n").encode("ascii")


class Native:
    def __init__(self, blob):
        src = iter(blob.split())
        assert [int(next(src)) for _ in range(3)] == [N, 1, MAX_B]
        self.jobs = [tuple(int(next(src)) for _ in range(4)) for _ in range(N)]
        assert all(job == (0, 0, 1, 1) for job in self.jobs)
        self.g, self.r = ([[milli(next(src), hi) for _ in range(N)] for _ in range(N)]
                          for hi in (100000, 1000))
        assert int(next(src)) == 0
        self.win = [(int(next(src))-1, int(next(src))-1) for _ in range(N)]
        assert next(src, None) is None
        self.spots = sorted(set(self.win))
        self.names = [self.spots.index(x) for x in self.win]
        assert len(self.spots) == K
        for i, (a, b) in enumerate(self.spots):
            assert self.names[a] == self.names[b] == i
            assert sum(a <= x <= y <= b for x, y in self.win) == b-a+1
        assert all(self.g[i][i] == self.r[i][i] == 0 for i in range(N))
        self.deltas = []
        for i, (a, b) in enumerate(self.spots):
            c = sum(self.win[a+1])-a-1
            assert self.g[b][c]-self.g[a][a+1] == SIGN[i]*100000
            self.deltas.append(self.r[b][c]-self.r[a][a+1])

    def read(self, z):
        seq = [sum(self.win[i])-i if z[u] else i for i, u in enumerate(self.names)]
        assert sorted(seq) == list(range(N))
        g = r = cost = 0
        context = 1
        for j, a in enumerate(seq):
            assert self.win[a][0] <= j <= self.win[a][1]
            _, out, pin, pout = self.jobs[a]
            cost += pin*context+pout*out
            context += out
            if j:
                prev = seq[j-1]
                g += self.g[prev][a]
                r += self.r[prev][a]
        assert cost == N <= MAX_B
        closed = self.names+self.names[:1]
        cut = sum(z[i] != z[j] for i, j in zip(closed, closed[1:]))
        return cost, g, r, cut

    def report(self, order, name, rows):
        assert sorted(order) == list(range(K))
        z = [0]*K
        root, full = self.read(z), self.read([1]*K)
        assert root[1] == full[1]
        assert full[2]-root[2] == sum(self.deltas)
        scores = []
        max_cut, max_net = 0, 0
        max_g, max_r = F(), F()
        partial = delta = 0
        for j, who in enumerate([-1]+order):
            if j:
                z[who] = 1
                partial += SIGN[who]
                delta += self.deltas[who]
            c, x, r, cut = self.read(z)
            score = points(N, MAX_B, (c, x, r))
            g_loss = F(root[1]-x, 100000)
            r_loss = F(K*(r-root[2])-j*(full[2]-root[2]), K*1000)
            assert abs(root[1]+100000*partial-x) <= 100000*cut
            assert abs(root[2]+delta-r) <= 1000*cut
            if name == "rotated":
                assert K*delta <= j*sum(self.deltas)
                assert r_loss <= cut
            max_net = max(max_net, abs(partial))
            max_cut = max(max_cut, cut)
            max_g = max(max_g, g_loss)
            max_r = max(max_r, r_loss)
            scores.append(score)
            rows.append([name, j, who+1, c, x, r, cut, partial, str(g_loss), str(r_loss), show(score)])
        return {"max_cut": max_cut, "max_abs_signed": max_net,
                "max_quality_shortfall": str(max_g), "max_risk_excess": str(max_r),
                "old": show(scores[0]), "new": show(scores[-1]), "lowest": show(min(scores))}


def group(ids, tag):
    if len(ids) < 8:
        leaf = Carrier(len(ids), tag)
        leaf.ids = ids
        return leaf
    i = len(ids)//2
    left = group(ids[:i], tag+"a")
    right = group(ids[i:], tag+"b")
    return pair(left, right)


def opposing(same, other, tag):
    assert len(same)-len(other) == 8 and len(same) > 64
    # p=8, A=3, B=6, z=1. The positive and negative homogeneous
    # remainders are W and N respectively. At this smaller cutoff A/p
    # can be above .35, while 2A/p and B/p are still both below .85.
    c = Carrier(8, tag)
    c.a = group(same[:3], tag+"a")
    c.b = group(same[3:9], tag+"b")
    c.n = group(other, tag+"n")
    c.w = group(same[9:], tag+"w")
    c.z = c.a.p+c.b.p-c.p
    assert c.z == 50 and c.n.p-c.w.p == c.z
    assert 100*max(2*c.a.p, c.b.p) <= 85*c.p
    return c


class LiveClock(Clock):
    def __init__(self):
        super().__init__(opposing(list(range(66)), list(range(66, 124)), "left"),
                         opposing(list(range(124, 191)), list(range(191, 250)), "right"))
        self.leaves = [t for t in self.nodes if not t.a]
        self.snapshot = {t: 0 for t in self.leaves}
        self.emitted = []
        for t in self.leaves:
            assert all(SIGN[i] == t.sign for i in t.ids)

    def halfway(self):
        changes = []
        for t in self.leaves:
            a, b = self.snapshot[t], t.x
            if 2*a < t.p <= 2*b:
                changes.append((F(t.p-2*a, 2*(b-a)), t.tag, t.ids))
            self.snapshot[t] = b
        for _, _, ids in sorted(changes):
            self.emitted.extend(ids)

    def check(self, *args):
        super().check(*args)
        self.halfway()


def store(path, data, create):
    if create and not path.exists():
        with path.open("xb") as stream:
            stream.write(gzip.compress(data, mtime=0) if path.suffix == ".gz" else data)
    saved = path.read_bytes()
    assert (gzip.decompress(saved) if path.suffix == ".gz" else saved) == data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    small_constants()
    clock = LiveClock()
    log = clock.run()
    clock.halfway()
    assert sorted(clock.emitted) == list(range(K))
    assert log["requests"] == 4 and log["conflicts"]
    result = {"clock": log, "events": clock.events}
    for kind in ("aligned", "offset"):
        blob = instance(kind)
        name = HERE/f"{kind}-500.in.gz"
        store(name, blob, args.create)
        chart = Native(gzip.decompress(name.read_bytes()))
        t = [0]
        for i in clock.emitted:
            t.append(t[-1]+K*chart.deltas[i]-sum(chart.deltas))
        assert t[-1] == 0
        p = t.index(max(t))
        sequence = clock.emitted[p:]+clock.emitted[:p]
        columns = ["sequence", "j", "flipped_pair", "C", "gain_milli", "risk_milli",
                   "closed_cut", "signed", "quality_shortfall", "risk_excess", "points17"]
        raw = [columns]
        report = {"sha256": sha256(blob).hexdigest(), "rotation": p}
        for arm, word in [("first", list(range(K))), ("before", clock.emitted), ("rotated", sequence)]:
            report[arm] = chart.report(word, arm, raw)
        assert report["rotated"]["max_abs_signed"] <= 2*report["before"]["max_abs_signed"]
        assert report["rotated"]["max_cut"] <= 2*report["before"]["max_cut"]
        data = "".join("\t".join(map(str, r))+"\n" for r in raw).encode()
        store(HERE/f"{kind}-steps.tsv.gz", data, args.create)
        report["steps_sha256"] = sha256(data).hexdigest()
        result[kind] = report
        print(kind, report)
    content = (json.dumps(result, indent=2)+"\n").encode()
    store(HERE/"native.json", content, args.create)
    print("native", sha256(content).hexdigest())


if __name__ == "__main__":
    main()
