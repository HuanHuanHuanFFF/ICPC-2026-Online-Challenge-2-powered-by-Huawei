"""Certificates for stored permutations. No alternative solutions are generated."""
from array import array
from bisect import bisect_left
from collections import defaultdict
from decimal import Decimal as D, localcontext
from itertools import pairwise, combinations
import json

from archive import BENCH, CAR, DESIGN, sha


def milli(s):
    u, _, v = s.partition(b".")
    assert len(v) <= 3
    return 1000 * int(u) + int(v.ljust(3, b"0"))


class Instance:
    """Read in original units. Price all outputs backwards using suffix prices."""
    def __init__(self, b):
        self.digest = sha(b)
        tokens = iter(b.split())
        count = lambda: int(next(tokens))
        n, length, self.B = count(), count(), count()
        self.jobs = [(0, 0, 0, 0)] + [(milli(next(tokens)), count(), count(), count()) for _ in range(n)]
        self.Q = sum(j[0] for j in self.jobs)
        self.fixed = sum(length * p + o * q for _, o, p, q in self.jobs)
        self.G, self.R = [array("I", (milli(next(tokens)) for _ in range(n*n))) for _ in range(2)]
        self.dag = [(count(), count()) for _ in range(count())]
        self.windows = [(count(), count()) for _ in range(n)]
        assert next(tokens, None) is None
        self.n = n

    def check(self, w, bill=None):
        n = self.n
        assert len(w) == n and set(w) == set(range(1, n+1))
        pos = {x: i for i, x in enumerate(w, 1)}
        assert all(l <= pos[x] <= r for x, (l, r) in enumerate(self.windows, 1))
        assert all(pos[x] < pos[y] for x, y in self.dag)
        c, price = self.fixed, 0
        for x in reversed(w):
            _, o, p, _ = self.jobs[x]
            c += o * price
            price += p
        assert c <= self.B
        g, r = (sum(m[(x-1)*n+y-1] for x, y in pairwise(w)) for m in (self.G, self.R))
        with localcontext() as ctx:
            ctx.prec = 56
            val = (D(100) * (self.Q + g) / (self.Q + 100000*(n-1))
                   * (-D(c)/self.B).exp() * (-D(r)/500000).exp())
        digest = sha((" ".join(map(str, w)) + "\n").encode())
        if bill is not None:
            assert bill["legal"] and bill["order_sha256"] == digest
            assert (c, self.B, g, r, self.Q, self.B-c) == tuple(
                bill[k] for k in ("C", "B", "G_milli", "R_milli", "Q_milli", "budget_slack"))
            assert format(val, ".24f") == bill["score"]
        return val, (c, self.Q + g, r), digest


def verify_runs(u, w, pieces):
    # Each entry is (old first, old last, new first), all positions one-based.
    touched = set()
    for left, right, dest in pieces:
        assert 1 <= left <= right <= len(u)
        old = u[left-1:right]
        assert old == w[dest-1:dest+right-left] and touched.isdisjoint(old)
        touched.update(old)
    assert [x for x in u if x not in touched] == [x for x in w if x not in touched]


def actual_subsets(u, w, paid):
    """The cards already nominated are indivisible. Only forget some labels."""
    verify_runs(u, w, paid)
    valid = []
    for k in range(1, len(paid)+1):
        for pieces in combinations(paid, k):
            touched = {x for l, r, _ in pieces for x in u[l-1:r]}
            if [x for x in u if x not in touched] == [x for x in w if x not in touched]:
                valid.append(pieces)
    minimum = valid[0]
    verify_runs(u, w, minimum)
    equal = next((z for z in valid if len({r-l for l, r, _ in z}) == 1), None)
    return dict(subsets_reproducing=len(valid), minimum_paid_subset=minimum, equal_paid_subset=equal)


def monotone_length(seq):
    ends = []
    for x in seq:
        i = bisect_left(ends, x)
        if i == len(ends):
            ends.append(x)
        else:
            ends[i] = x
    return len(ends)


def certificate(u, w):
    """All subsets of maximal common runs on one FIXED pair. See proof in knowledge/receipt-audit.md."""
    orig = {x: i for i, x in enumerate(u, 1)}
    indices = [orig[x] for x in w]
    runs = []
    for dest, x in enumerate(indices, 1):
        if runs and x == runs[-1][1] + 1:
            runs[-1][1] += 1
        else:
            runs.append([x, x, dest])
    assert 1 <= len(runs) <= 10 and u != w
    choices = []
    for mask in range(1 << len(runs)):
        keep = [a for i, a in enumerate(runs) if mask >> i & 1]
        if keep != sorted(keep):
            continue
        take = [a for i, a in enumerate(runs) if not mask >> i & 1]
        sizes = [r-l+1 for l, r, _ in take]
        choices.append((len(take), sum(sizes), max(sizes), take))
    choices.sort()
    mobile = [c for c in choices if all(l != dst for l, _, dst in c[-1])]
    k, n, _, pieces = choices[0]
    assert k == len(runs) - monotone_length([a[0] for a in runs])
    singles, single_pieces = min((c[1], c[-1]) for c in choices)
    assert singles == len(u) - monotone_length(indices)
    names = [[i, i, dst+i-l] for l, r, dst in single_pieces for i in range(l, r+1)]
    for witness in (pieces, names, mobile[0][-1]):
        verify_runs(u, w, witness)
    return dict(runs=runs, minimum_blocks=k, cheapest_at_minimum_blocks=n, blocks=pieces,
                minimum_moving_blocks=mobile[0][0], minimum_singletons=singles,
                singletons=names), choices


def designed(files, g):
    """Different definitions on the exact same archived pair."""
    u, t = [list(map(int, files[DESIGN + key + ".out"].split())) for key in ("root", "target")]
    a = json.loads(files[DESIGN + "audit.json"])
    base, (c, q, _), _ = g.check(u, a["root_bill"])
    end, (b, v, _), target_sha = g.check(t, a["target_bill"])
    assert b == g.B and c < b and base < end and g.n == 500
    assert all((g.windows[x-1] == (i, i)) == (x == y) for i, (x, y) in enumerate(zip(u, t), 1))
    for key, key2, key3 in (("bare-real", "word", "bill"), ("release", "raw", "judge")):
        data = (json.loads(files[DESIGN + "bare-real.json"]) if key == "bare-real" else
                json.loads(files[CAR + "designed-release.json"])["release"])
        assert data["input"] == g.digest
        assert g.check(list(map(int, data[key2].split())), data[key3])[2] == target_sha

    # All positive arcs are exactly the union of the two stored words.
    positive = {(idx//g.n+1, idx % g.n+1) for idx, x in enumerate(g.G) if x}
    assert positive == set(pairwise(u)) | set(pairwise(t))
    assert g.Q == max(g.R) == 0 and max(g.G) == 100000
    assert (q, v) == (49810000, 49882000)
    floor = g.fixed + g.jobs[u[0]][1] * sum(g.jobs[x][2] for x in u[1:])
    assert (q-49800000)*b > q*(c-floor) and (v-q)*b > v*(b-c)
    cert, choices = certificate(u, t)
    pos = {x: i for i, x in enumerate(t, 1)}
    # The design audit stores the quoted spans as zero-based inclusive indices.
    paid = [[l+1, r+1, pos[u[l]]] for l, r in a["bid"][0][0]]
    fixed = actual_subsets(u, t, paid)
    assert fixed["subsets_reproducing"] == 1 and len(paid) == 6
    assert cert["minimum_blocks"] == 5 and cert["minimum_moving_blocks"] == 6
    assert cert["minimum_singletons"] == 21
    five = [c for c in choices if c[0] == 5]
    assert len(five) == 1 and five[0][1:3] == (362, 179)
    lengths = {z for z in range(1, g.n+1) if any(
        all((r-l+1) % z == 0 for l, r, _ in c[-1]) for c in choices)}
    assert lengths == {1}
    return dict(**cert, **fixed, input_sha256=g.digest, root=a["root_bill"], target=a["target_bill"],
                fee_floor=floor, five_block_normal_forms=five, equal_lengths=sorted(lengths))


def observers(files, graphs):
    records, stats = [], {}
    for line in files[BENCH + "source-observers/raw.jsonl"].splitlines():
        q = json.loads(line)
        role, name = q["arm"], q["case"]
        group = stats.setdefault(role, dict(stages=0, proposals=0, written=0, added=0, retained=0,
                                           outside_sources=0, retained_outside_sources=0,
                                           nomination_without_change=0, single_block=0))
        g = graphs[name]
        stages, words, scores = {}, defaultdict(dict), defaultdict(dict)
        for line in q["stderr"].splitlines():
            tag, stage, *data = line.split()
            k = int(stage)
            if tag == "CARAUD":
                stages[k] = data
            else:
                assert tag == "CARWORD"
                label = data[0]
                w = list(map(int, data[4:]))
                score, fields, digest = g.check(w)
                assert fields == tuple(map(int, data[1:4]))
                words[k][label] = w
                scores[k][label] = score, digest
        final = words[0]["final"]
        assert scores[0]["final"][1] == q["output_sha256"]
        assert sorted(stages) == list(range(1, len(stages)+1)) and len(stages) <= 4
        for k, line in stages.items():
            group["stages"] += 1
            w = words[k]
            assert set(w) == {"U", "hold", "parent", "first", "selected", "written"}
            u, sel = w["U"], w["selected"]
            delta = scores[k]["selected"][0] - scores[k]["U"][0]
            used_h, used_p, hit_h, hit_p, chosen, write = map(int, line[4:10])
            assert chosen == (2 if hit_p else 1 if hit_h else 0)
            assert bool(chosen) == (delta > 0) == (u != sel)
            assert write == (role == "active" and chosen > 0)
            assert w["written"] == (sel if write else u)
            if not chosen:
                group["nomination_without_change"] += 1
                continue
            k1, k2, *span = map(int, line[14:])
            assert 1 <= k2 <= 6 and len(span) == 2*(k1+k2)
            pos = {x: i for i, x in enumerate(sel, 1)}
            paid = [[l, r, pos[u[l-1]]] for l, r in zip(span[2*k1::2], span[2*k1+1::2])]
            fixed = actual_subsets(u, sel, paid)
            c, _ = certificate(u, sel)
            assert c["minimum_blocks"] == c["minimum_moving_blocks"]
            assert len(fixed["minimum_paid_subset"]) == c["minimum_blocks"]
            assert all(l != dst for l, r, dst in fixed["minimum_paid_subset"])
            edge = set(pairwise(sel)) - set(pairwise(u))
            new = edge - set(pairwise(w["hold"])) - set(pairwise(w["parent"]))
            kept = set(pairwise(final))
            cnt = dict(added=len(edge), retained=len(edge & kept), outside_sources=len(new),
                       retained_outside_sources=len(new & kept))
            for field, value in cnt.items():
                group[field] += value
            group["written"] += write
            group["proposals"] += 1
            group["single_block"] += c["minimum_blocks"] == 1
            records.append(dict(case=name, role=role, stage=k, written=write,
                                root_sha256=scores[k]["U"][1], selected_sha256=scores[k]["selected"][1],
                                used_held=used_h, used_parent=used_p, chosen=chosen,
                                gain=str(delta), paid_cards=paid, **c, **fixed, **cnt))
    for role, item in stats.items():
        rows = [x for x in records if x["role"] == role]
        item["immediate_sum"] = str(sum(D(x["gain"]) for x in rows))
        single = sum(D(x["gain"]) for x in rows if x["minimum_blocks"] == 1)
        item["single_block_sum"] = str(single)
        item["single_block_fraction"] = float(single / D(item["immediate_sum"]))
        heterogeneous = [x for x in rows if x["equal_paid_subset"] is None]
        item["requires_unequal_paid_cards"] = len(heterogeneous)
        item["unequal_sum"] = str(sum(D(x["gain"]) for x in heterogeneous))
        item["unequal_fraction"] = float(D(item["unequal_sum"]) / D(item["immediate_sum"]))
    return records, stats
