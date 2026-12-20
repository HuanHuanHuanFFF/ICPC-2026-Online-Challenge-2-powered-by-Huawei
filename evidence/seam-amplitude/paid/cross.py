"""Independent physical check of all stored question and witness permutations."""
from collections import defaultdict
from decimal import Decimal as D, getcontext
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
import json

HOME = Path(__file__).resolve().parent
getcontext().prec = 70


class Chart:
    def __init__(self, name):
        data = gzip.decompress((HOME/"inputs"/f"{name}.in.gz").read_bytes())
        self.sha = sha256(data).hexdigest()
        it = iter(data.decode("ascii").splitlines())
        n, self.l0, self.cap = map(int, next(it).split())
        assert n == 500 and self.l0 == 200000 and self.cap <= 10**15
        self.jobs = [tuple(map(int, next(it).split())) for _ in range(n)]
        assert all(q == 1 and 0 < o <= 50000 and 0 < p <= 10000 and r == 10000
                   for q, o, p, r in self.jobs)

        def table(high):
            lookup = {}
            result = []
            for i in range(n):
                vals = []
                for token in next(it).split():
                    if token not in lookup:
                        value = D(token)*1000
                        assert value == int(value) and 0 <= value <= high
                        lookup[token] = int(value)
                    vals.append(lookup[token])
                assert len(vals) == n and not vals[i]
                result.append(vals)
            return result
        self.g = table(100000)
        self.r = table(1000)
        assert int(next(it)) == 0
        self.win = [tuple(int(x)-1 for x in next(it).split()) for _ in range(n)]
        assert next(it, None) is None
        self.pairs = list(dict.fromkeys(self.win))
        assert len(self.pairs) == 250
        for i, j in self.pairs:
            assert 0 <= i < j < n and self.win[i] == self.win[j] == (i, j)
            assert self.win.count((i, j)) == 2
            assert all(i <= a <= b <= j for a, b in self.win[i:j+1])
        self.old = list(range(500))
        self.new = self.old.copy()
        for k in range(250):
            self.flip(self.new, k)

    def flip(self, seq, j):
        a, b = self.pairs[j]
        seq[a], seq[b] = seq[b], seq[a]

    def read(self, seq):
        assert sorted(seq) == self.old
        prices = fee = 0
        for i in range(499, -1, -1):
            v = seq[i]
            assert self.win[v][0] <= i <= self.win[v][1]
            _, size, pin, pout = self.jobs[v]
            fee += size*(pout+prices)+pin*self.l0
            prices += pin
        assert 0 < fee <= self.cap
        g = sum(self.g[a][b] for a, b in zip(seq, seq[1:]))
        r = sum(self.r[a][b] for a, b in zip(seq, seq[1:]))
        score = D(500000+g)/504000
        score *= (-D(fee)/self.cap).exp()*(-D(r)/500000).exp()
        return fee, g, r, score

    def query(self, side, i, j):
        seq = (self.old, self.new)[side].copy()
        self.flip(seq, i)
        self.flip(seq, j)
        return self.read(seq)

    def path(self, data, expected):
        seq = self.old.copy()
        seen = set()
        scores = []
        assert len(data) == 251
        for step, row in enumerate(data):
            number, label, cost, g, r, raw, display = row
            whom = int(label)-1
            if step:
                assert 0 <= whom < 250 and whom not in seen
                seen.add(whom)
                self.flip(seq, whom)
            else:
                assert whom == -1
            c, gain, risk, score = self.read(seq)
            assert (step, c, gain, risk) == tuple(map(int, (number, cost, g, r)))
            assert f"{score:.17f}" == raw and f"{score:.10f}" == display
            scores.append(score)
        assert seq == self.new
        assert f"{min(scores):.17f}" == expected["floor"]
        assert f"{scores[0]:.17f}" == expected["old"] and f"{scores[-1]:.17f}" == expected["new"]


def recover(base, trial, questions):
    assert (base.win, base.jobs, base.cap, base.r) == (trial.win, trial.jobs, trial.cap, trial.r)
    differences = {}
    for key in questions:
        c0, a, r0, p0 = base.query(*key)
        c1, b, r1, p1 = trial.query(*key)
        assert (c0, r0) == (c1, r1)
        assert (p0 == p1) == (a == b)
        differences[key] = b-a
    x = [0]*125
    u, v = x.copy(), x.copy()
    for i in range(1, 125):
        x[i] = differences[0, 2*i-2, 2*i]
        if i not in (1, 3):
            u[i] = differences[0, 2*i-1, 2*i]
            v[i] = differences[0, 2*i-2, 2*i-1]
    x[0] = -sum(x)
    if len(questions) == 372:
        for i, other in ((1, 5), (3, 1)):
            l, r = 2*i-2, 2*i
            u[i] = differences[1, min(l, other), max(l, other)]+x[i-1]+x[i]-v[i-1]
            v[i] = differences[1, min(r, other), max(r, other)]+x[i]+x[i+1]-u[i+1]
    else:
        assert len(questions) == 370 and not any(differences.values())
    # The candidate perturbations must equal the literal changed cells.
    actual = {(i, j): b-a for i, (row0, row1) in enumerate(zip(base.g, trial.g))
              for j, (a, b) in enumerate(zip(row0, row1)) if a != b}
    predicted = {}
    if x[0]:
        predicted[0, 499] = x[0]
    for j in range(1, 125):
        left = base.pairs[2*j-2]
        p = base.pairs[2*j-1]
        right = base.pairs[2*j]
        if x[j]:
            predicted[right[0], left[0]] = x[j]
        if u[j]:
            predicted[left[0], p[1]] = u[j]
        if v[j]:
            predicted[p[0], right[0]] = v[j]
    if len(questions) == 372:
        assert actual == predicted
    else:
        assert actual in ({}, {(0, 2): 1})
    return dict(changes=len(actual), nonzero_answers=sum(bool(z) for z in differences.values()),
                differing_entries=[[i+1, j+1, v] for (i, j), v in sorted(actual.items())] if len(actual) < 6 else None)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    opts = p.parse_args()
    assert __debug__
    targets = {row["name"]: row for row in json.loads((HOME/"summary.json").read_bytes())["panels"]}
    qs, data = defaultdict(list), defaultdict(list)
    for row in (HOME/"questions.tsv").read_text("ascii").splitlines()[1:]:
        group, side, i, j = row.split("\t")
        qs[group].append((int(side), int(i)-1, int(j)-1))
    for row in gzip.decompress((HOME/"steps.tsv.gz").read_bytes()).decode("ascii").splitlines()[1:]:
        name, *values = row.split("\t")
        data[name].append(values)
    out = dict(path_states=0, double_queries=0, panels={})
    for group in qs:
        first = Chart(group+"-zero")
        for name, row in sorted(targets.items()):
            if not name.startswith(group+"-"):
                continue
            trial = Chart(name)
            assert trial.sha == row["raw_sha256"]
            trial.path(data[name], row)
            out["path_states"] += len(data[name])
            out["panels"][name] = recover(first, trial, qs[group])
            out["double_queries"] += len(qs[group])
    assert len(out["panels"]) == 13
    blob = (json.dumps(out, indent=2)+"\n").encode()
    path = HOME/"cross.json"
    if opts.create and not path.exists():
        with path.open("xb") as f:
            f.write(blob)
    assert blob == path.read_bytes()
    print(out["path_states"], out["double_queries"], sha256(blob).hexdigest())


if __name__ == "__main__":
    main()
