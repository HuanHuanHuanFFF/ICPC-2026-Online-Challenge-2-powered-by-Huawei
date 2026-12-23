"""Read only the pinned self-generated endpoints. Report fixed contrasts, never score-search."""
from collections import Counter
import csv
from fractions import Fraction as F
from hashlib import sha256
from io import StringIO
from pathlib import Path
from statistics import median
import sys


HERE = Path(__file__).resolve().parent
GIVEN = HERE.parent / "given-routes"
sys.path.insert(0, str(GIVEN))
from given_routes import Graph, route_sha
from route_sources import CACHE, dev_rows, h10_sources, probe_rows, verified


def read_table(name):
    return list(csv.DictReader((GIVEN / name).read_text(encoding="utf-8").splitlines(), delimiter="\t"))


def bits(mask):
    while mask:
        pick = mask & -mask
        yield pick.bit_length()-1
        mask -= pick


def log_interval(a, b):
    """Integer log ratio with a rational two-sided atanh bound."""
    assert a > 0 and b > 0
    if a == b:
        return F(0), F(0)
    if a < b:
        lo, hi = log_interval(b, a)
        return -hi, -lo
    z = F(a-b, a+b)
    t = z
    lo = F(0)
    for k in range(1, 24, 2):
        lo += 2*t/k
        t *= z*z
    return lo, lo+2*t/(25*(1-z*z))


def abs_interval(a, b):
    if b < 0:
        return -b, -a
    return max(a, F(0)), max(b, -a)


def compare(a, b):
    if a[0] > b[1]:
        return 1
    if a[1] < b[0]:
        return -1
    if a[0] == a[1] == b[0] == b[1]:
        return 0
    raise ArithmeticError("increase the rational log precision")


def score_gap(g, a, b):
    """log score of b less log score of a, for positive quality, without clipping."""
    diff = F(a.C-b.C, g.B) + F(a.R-b.R, 500000)
    return tuple(v+diff for v in log_interval(g.Q+b.G, g.Q+a.G))


def invoice(g, word):
    length, fee = g.L, 0
    for v in word:
        fee += length*g.p[v] + g.O[v]*g.q[v]
        length += g.O[v]
    return fee


def get_cases(dataset):
    index = {t["case"]: t for t in read_table(dataset+"-graphs.tsv")}
    ref = {(t["case"], t["label"]): t for t in read_table(dataset+"-routes.tsv")}
    if dataset == "probes":
        entries = probe_rows(h10_sources()[1])
    else:
        entries = dev_rows({name: {"sha256": r["graph_sha"]} for name, r in index.items()})
    seen = set()
    for name, rows in entries:
        graph = CACHE / "native" / (name+".in")
        g = Graph.parse(verified(graph.read_bytes(), index[name]["native_sha"]))
        assert all(g.G[i][i] == g.R[i][i] == 0 for i in range(1, g.n+1))
        assert g.Q > 0 and len(rows) == int(index[name]["rows"])
        values = {}
        for label, (word, _) in rows.items():
            seen.add((name, label))
            row = ref[name, label]
            s = g.judge(word)
            assert route_sha(word) == row["word_sha"]
            assert s.legal and invoice(g, word) == s.C
            assert (s.C, s.G, s.R, g.B, g.Q) == tuple(int(row[k]) for k in ("C", "G_milli", "R_milli", "B", "Q_milli"))
            values[label] = word, s
        yield name, g, values
    assert seen == set(ref)


def projection(kern, degree, i, j, common):
    """Six times the projection onto the orthogonal complement of the hidden basis."""
    if not common:
        return 0
    if min(degree[i], degree[j]) >= 3:
        return 6*kern[i, j]
    assert common.bit_count() == 1
    k = common.bit_length()-1
    triple = (i, j, k)
    low = [v for v in triple if degree[v] == 2]
    if len(low) == 3:
        return 0
    if len(low) == 1:
        if i == low[0]:
            return 3*(kern[i, j] - kern[k, i])
        return 3*(kern[i, j] - kern[j, k])
    x = next(v for v in triple if v not in low)
    u, v = low
    cost = kern[u, v] + kern[u, x] - kern[v, x]
    return (2 if (i, j) in ((u, v), (u, x), (x, v)) else -2)*cost


class Pair:
    def __init__(self, g, A, B):
        self.g, self.A, self.B = g, A, B
        n = self.n = g.n
        baseline = {v: i for i, v in enumerate(A)}
        self.order = [tuple(range(n)), tuple(baseline[v] for v in B)]
        pos = [0]*n
        below = [0]*n
        visited = 0
        for k, i in enumerate(self.order[1]):
            pos[i] = k
            below[i] = visited
            visited |= 1 << i
        self.pos = [self.order[0], tuple(pos)]
        self.pred, self.succ, self.H = [], [], []
        cover = 0
        for i in range(n):
            lower = (1 << i)-1
            before = below[i] & lower
            after = visited & ~(lower | below[i] | (1 << i))
            self.pred.append(before)
            self.succ.append(after)
            self.H.append(lower ^ below[i])
            threshold = n
            for j in range(i+1, n):
                if pos[i] < pos[j] < threshold:
                    cover += 1
                    threshold = pos[j]
                    if threshold == pos[i]+1:
                        break
        self.cover = cover
        self.degree = [v.bit_count() for v in self.H]

    def analyze(self, ref):
        H, A, g = self.H, self.A, self.g
        degree = self.degree
        pairs = [(i, j) for i in range(self.n) for j in bits(H[i]) if i < j]
        K = {}
        for i, j in pairs:
            K[i, j] = g.O[A[i]]*g.p[A[j]]-g.O[A[j]]*g.p[A[i]]
            K[j, i] = -K[i, j]
        den = sum(K[e]**2 for e in pairs)
        net = sum(K[e] for e in pairs)
        assert len(pairs) == int(ref["flips"])
        assert net == int(ref["fee_down"])-int(ref["fee_up"])
        low = sum(degree[i] == 2 and bool(H[next(bits(H[i]))] & H[i]) for i in range(self.n))
        tri_edges = k4 = triangles = zero_rows = rows = 0
        first = best = None
        V = {}
        for i, j in pairs:
            common = H[i] & H[j]
            v6 = projection(K, degree, i, j, common)
            V[i, j], V[j, i] = v6, -v6
            if not common:
                continue
            tri_edges += 1
            k4 += int(any(H[k] & common for k in bits(common)))
            for k in bits(common & ~((1 << (j+1))-1)):
                triangles += 1
                for x, u, v in ((i, j, k), (j, i, k), (k, i, j)):
                    if degree[x] < 3:
                        continue
                    r = K[u, v]+K[u, x]-K[v, x]
                    rows += 1
                    zero_rows += int(not r)
                    item = (x, u, v, r)
                    if first is None or item < first:
                        first = item
                    if best is None or abs(r) > abs(best[3]) or (abs(r) == abs(best[3]) and item < best):
                        best = item
        for i, v in enumerate(H):
            if degree[i] == 2:
                u, w = bits(v)
                if H[u] & (1 << w):
                    assert V[u, i]+V[i, w] == 0
        # V/6 is perpendicular to every hidden direction. Conversely the
        # remainder must vanish on every observable triangle contrast.
        residual = {e: 6*K[e]-V[e] for e in K}
        for u, v in pairs:
            for x in bits(H[u] & H[v]):
                if degree[x] >= 3:
                    assert residual[u, v]+residual[u, x]-residual[v, x] == 0
        assert sum((6*K[e]-V[e])*V[e] for e in pairs) == 0
        dim = tri_edges-low
        assert k4 <= dim <= len(pairs) and bool(dim) == bool(rows)
        vu = sum(V[e]**2 for e in pairs)
        assert bool(vu) == (rows > zero_rows)
        net6 = sum(V[e] for e in pairs)
        e = 2*len(pairs) + self.cover + self.pred.count(0)+self.succ.count(0)
        adj = e - 2*self.n + degree.count(0)
        self.select = {"lex": first, "max": best}
        return dict(q=len(pairs), A_rank=adj, cover=self.cover, tri=triangles, tri_edges=tri_edges,
                    low=low, extra=dim, four=k4, S2=den, V2_36=vu, old_minus_new=net,
                    visible6=net6, rows=rows, zero_rows=zero_rows)

    def choose(self, x, u, v, host):
        pos = self.pos[host]
        options = []
        for w in bits(self.H[x] & ~((1 << u) | (1 << v))):
            T = (1 << x) | (1 << u) | (1 << v) | (1 << w)
            P = (self.pred[u] | self.pred[v] | self.pred[w] | self.pred[x]) & ~T
            S = (self.succ[u] | self.succ[v] | self.succ[w] | self.succ[x]) & ~T
            if P & S:
                continue
            pivot = [pos[z] for z in (x, u, v, w)]
            options.append((max(pivot)-min(pivot), pos[w], w, P, S, T, sum(pivot)))
        _, _, w, P, S, T, cut = min(options)
        if (self.pred[u] | self.pred[v]) & (1 << w):
            left = True
        elif (self.succ[u] | self.succ[v]) & (1 << w):
            left = False
        else:
            left = 2*pos[w] < pos[u]+pos[v]
        before, after = [], []
        for y in self.order[host]:
            if T & (1 << y):
                continue
            early = (P & (1 << y)) or (not (S & (1 << y)) and 4*pos[y] < cut)
            (before if early else after).append(y)
        return w, left, before, after

    def test(self, mode, host, endpoint, gap):
        g, A = self.g, self.A
        x, u, v, contrast = self.select[mode]
        w, left, prefix, suffix = self.choose(x, u, v, host)
        csum = gsum = rsum = 0
        plus = minus = 1
        edges = Counter()
        outcomes = []
        in_window = in_budget = in_tight = True
        hashes = []
        for k in range(4):
            factor = -2 if k == (0 if left else 3) else 1
            for a, b, sign in ((u, v, factor), (v, u, -factor)):
                tri = [w, a, b] if left else [a, b, w]
                tri.insert(k, x)
                route = prefix + tri + suffix
                seen = 0
                for j, i in enumerate(route):
                    assert not self.pred[i] & ~seen
                    seen |= 1 << i
                    if not (min(i, self.pos[1][i]) <= j <= max(i, self.pos[1][i])):
                        in_tight = False
                assert seen.bit_count() == self.n
                path = tuple(A[i] for i in route)
                score = g.judge(path)
                assert invoice(g, path) == score.C
                assert score.reason in ("ok", "budget", "window")
                hashes.append(route_sha(path))
                outcomes.append(score)
                in_window &= score.reason != "window"
                in_budget &= score.C <= g.B
                G = g.Q + score.G
                assert G > 0
                if sign > 0:
                    plus *= G**sign
                else:
                    minus *= G**(-sign)
                csum += sign*score.C
                gsum += sign*score.G
                rsum += sign*score.R
                for e in zip(path, path[1:]):
                    edges[e] += sign
        assert len(set(hashes)) == 8 and not any(edges.values())
        assert csum == contrast and gsum == rsum == 0
        assert not in_tight or in_window
        legal = in_window and in_budget
        assert legal == all(s.legal for s in outcomes)
        fee_bound = F(abs(contrast), 10*g.B)
        actual = abs_interval(*((p-F(contrast, g.B))/10 for p in log_interval(plus, minus)))
        beats = compare((fee_bound, fee_bound), gap) > 0
        beats_log = compare(actual, gap) > 0
        worst = max((score_gap(g, value, endpoint) for value in outcomes), key=lambda t: t[0])
        near = compare(worst, (F(1, 100), F(1, 100))) <= 0
        return dict(mode=mode, host="AB"[host], x=A[x], u=A[u], v=A[v], w=A[w],
                    w_left=int(left), start=len(prefix)+1, contrast=contrast,
                    window=int(in_window), tight=int(in_tight), budget=int(in_budget), legal=int(legal),
                    fee_bound=float(fee_bound), log_bound=float(actual[0]),
                    fee_gt=int(beats), log_gt=int(beats_log), near=int(near), worst=float(worst[0]),
                    path8_sha=sha256("".join(hashes).encode("ascii")).hexdigest())


def measure(dataset):
    fixed = read_table(dataset+"-pairs.tsv")
    tally, witnesses = [], []
    for name, g, values in get_cases(dataset):
        for ref in fixed:
            if ref["case"] != name:
                continue
            k, arm = ref["k"], ref["arm"]
            i, j = ((str(int(k)-1), k) if arm == "rec" else (k+":1", k+":"+arm))
            (A, a), (B, b) = values[i], values[j]
            signed = score_gap(g, a, b)
            direction = compare(signed, (F(0), F(0)))
            assert direction == int(ref["direction"])
            gap = abs_interval(*signed)
            pair = Pair(g, A, B)
            meta = dict(case=name, k=k, arm=arm)
            s = pair.analyze(ref)
            assert s["old_minus_new"] == a.C - b.C and bool(s["q"]) == (A != B)
            tally.append(dict(**meta, n=g.n, direction=direction, gap=float(gap[0]), **s))
            if s["extra"]:
                for mode in ("lex", "max"):
                    for host in (0, 1):
                        row = pair.test(mode, host, b if direction > 0 else a, gap)
                        witnesses.append(dict(**meta, **row))
    assert len(tally) == len(fixed)
    return tally, witnesses


def key(row):
    return row["case"], row["k"], row["arm"]


def report(rows, witnesses):
    lines = []
    for label, arms in (("probes", ["rec"]), ("dev4", ["4"]), ("dev6", ["6"]),
                        ("dev", ["4", "6"]), ("all", ["rec", "4", "6"])):
        group = [r for r in rows if r["arm"] in arms]
        nontrivial = [r for r in group if r["q"]]
        visible = [r for r in nontrivial if r["extra"]]
        cost = [r for r in visible if r["old_minus_new"]]
        flips = sum(r["old_minus_new"]*r["visible6"] < 0 for r in cost)
        stats = dict(total=len(group), different=len(nontrivial), visible=len(visible),
                     realized=sum(bool(r["V2_36"]) for r in visible),
                     four_positive=sum(bool(r["four"]) for r in nontrivial),
                     rank_sum=sum(r["extra"] for r in group), pair_sum=sum(r["q"] for r in group),
                     rank_fraction=median(r["extra"]/r["q"] for r in nontrivial),
                     norm_fraction=median(r["V2_36"]/(36*r["S2"]) for r in nontrivial if r["S2"]),
                     flipped=flips, cost_pairs=len(cost))
        lines.append(label+" "+" ".join(f"{k}={v}" for k,v in stats.items()))
        for mode in ("lex", "max"):
            pick = [w for w in witnesses if w["arm"] in arms and w["mode"] == mode]
            def count(*flags):
                return len({key(w) for w in pick if all(w[f] for f in flags)})
            assert len(pick) == 2*len(visible)
            stats = dict(window=count("window"), budget=count("budget"), legal=count("legal"),
                         tight=count("tight"), tight_legal=count("legal", "tight"),
                         fee_gt=count("fee_gt"), valid_fee=count("legal","fee_gt"),
                         valid_log=count("legal","log_gt"), near=count("legal","near"),
                         near_fee=count("legal","near","fee_gt"), near_log=count("legal","near","log_gt"))
            lines.append("  "+mode+" "+" ".join(f"{k}={v}" for k,v in stats.items()))
    return "\n".join(lines)+"\n"


def tsv(rows):
    buf = StringIO()
    writer = csv.DictWriter(buf, fieldnames=list(rows[0]), delimiter="\t", lineterminator="\n")
    writer.writeheader()
    writer.writerows(rows)
    return buf.getvalue()


if __name__ == "__main__":
    assert __debug__
    rows, tests = [], []
    for dataset in ("probes", "dev"):
        pairs, certificates = measure(dataset)
        rows.extend(pairs)
        tests.extend(certificates)
    summary = report(rows, tests)
    print(summary, end="")
    files = {"panel.tsv": tsv(rows), "certificates.tsv": tsv(tests), "panel.txt": summary}
    for name, text in files.items():
        file = HERE / name
        if "--record" in sys.argv:
            with file.open("x", encoding="utf-8", newline="\n") as f:
                f.write(text)
        else:
            assert file.read_text(encoding="utf-8") == text
