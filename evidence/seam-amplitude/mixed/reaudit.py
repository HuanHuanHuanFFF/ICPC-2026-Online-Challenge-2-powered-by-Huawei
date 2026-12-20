"""Decimal cross-check of the frozen physical ledgers, independent of all writers."""
from collections import defaultdict
from decimal import Decimal as D, getcontext
from hashlib import sha256
from itertools import permutations
from pathlib import Path
import argparse
import gzip
import json

HERE = Path(__file__).resolve().parent
getcontext().prec = 70


class Physical:
    def __init__(self, file):
        raw = gzip.decompress(file.read_bytes())
        self.digest = sha256(raw).hexdigest()
        lines = iter(raw.decode("ascii").splitlines())
        n, self.initial, self.budget = map(int, next(lines).split())
        assert 1 <= n <= 500 and 1 <= self.initial <= 200000 and 1 <= self.budget <= 10**15
        self.n = n
        self.out = []
        self.q = D(0)
        for _ in range(n):
            q, out, c, d = map(int, next(lines).split())
            assert 1 <= q <= 100 and 1 <= out <= 50000 and c == d == 1
            self.q += q
            self.out.append(out)

        def matrix(high):
            # Parse as decimal numbers directly, reusing identical values.
            parsed = {}
            table = []
            for i in range(n):
                row = []
                for tok in next(lines).split():
                    if tok not in parsed:
                        v = D(tok)
                        assert 0 <= v <= high and v.as_tuple().exponent >= -3
                        parsed[tok] = v
                    row.append(parsed[tok])
                assert len(row) == n and not row[i]
                table.append(row)
            return table
        self.g = matrix(100)
        self.r = matrix(1)
        assert int(next(lines)) == 0
        self.pair = [tuple(int(s)-1 for s in next(lines).split()) for _ in range(n)]
        assert next(lines, None) is None
        self.slots = list(dict.fromkeys(self.pair))
        assert len(self.slots) == n//2
        for i, j in self.slots:
            assert 0 <= i < j < n and self.pair[i] == self.pair[j] == (i, j)
            assert all(i <= u <= v <= j for u, v in self.pair[i:j+1])
            assert self.pair.count((i, j)) == 2

    def legal_window(self, seq):
        return all(self.pair[v][0] <= i <= self.pair[v][1] for i, v in enumerate(seq))

    def read(self, seq):
        assert self.legal_window(seq) and sorted(seq) == list(range(self.n))
        # Every output is paid for once and in all subsequent contexts.
        fee = self.initial*self.n + sum((self.n-i)*self.out[v] for i, v in enumerate(seq))
        if fee > self.budget:
            return None
        g = sum(self.g[u][v] for u, v in zip(seq, seq[1:]))
        r = sum(self.r[u][v] for u, v in zip(seq, seq[1:]))
        points = 100*(self.q+g)/(self.q+100*(self.n-1))
        points *= (-D(fee)/self.budget).exp()*(-r/500).exp()
        return fee, g*1000, r*1000, points


def eight(graph, expected, exc):
    assert graph.n == 8
    values = {}
    syntactic = set()
    for seq in permutations(range(8)):
        if graph.legal_window(seq):
            v = sum((seq[i] == j) << h for h, (i, j) in enumerate(graph.slots))
            assert v not in syntactic
            syntactic.add(v)
            actual = graph.read(seq)
            if actual:
                values[v] = actual[-1]
    assert len(syntactic) == 16 and len(values) in (9, 11, 13)
    s, t = (6, 9) if exc else (0, 15)
    checked = matched = 0
    for perm in permutations((1, 2, 4, 8)):
        x = s
        seen = [values[s]]
        for d in perm:
            x ^= d
            if x not in values:
                break
            seen.append(values[x])
        if len(seen) == 5:
            assert x == t
            checked += 1
            floor = f"{min(seen):.17f}"
            assert D(floor) <= D(expected)
            matched += int(floor == expected)
    assert matched > 0
    # Sixteen simultaneous expansions suffice on this fixed four-bit chart.
    high = {v for v, raw in values.items() if D(f"{raw:.17f}") > D(expected)}
    reachable = {s} & high
    for _ in range(16):
        reachable |= {v ^ d for v in reachable for d in (1, 2, 4, 8)} & high
    assert t not in reachable
    distinct = sorted(set(values.values()))
    assert all(v-u > D("1e-15") for u, v in zip(distinct, distinct[1:]))
    return dict(legal=len(values), legal_monotone=checked, matches=matched,
                strictly_above_from_old=sorted(reachable))


def verify_rows(group, chart, rows):
    seq = list(range(chart.n))
    k = chart.n//2
    assert len(rows) == k+1
    start = 2+((2**124-1) << 5) if group == "star" else 0

    def swap(h):
        i, j = chart.slots[h]
        seq[i], seq[j] = seq[j], seq[i]
    for i in range(k):
        if start >> i & 1:
            swap(i)
    mask, toggled = start, set()
    for j, row in enumerate(rows):
        if not group:
            name, arm, step, core, flip, fee, g, r, grade, grade10 = row
        elif group == "star":
            name, step, flip, known, fee, g, r, grade = row
        else:
            name, step, flip, fee, g, r, grade = row
        i = int(flip)-1
        assert int(step) == j
        if j == 0:
            assert i == -1
        else:
            assert 0 <= i < k and i not in toggled
            swap(i)
            toggled.add(i)
            mask ^= 1 << i
        c, gain, risk, points = chart.read(seq)
        assert (c, gain, risk) == (int(fee), int(g), int(r))
        assert f"{points:.17f}" == grade
        if not group:
            assert int(core[::-1], 2) == mask % 16 and f"{points:.10f}" == grade10
        elif group == "star":
            assert mask == int(known, 16)
    assert mask ^ start == (1 << k)-1


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    results = {"eight": {}, "series": {}}
    for group in ("", "star", "rings", "triangles"):
        d = HERE/group
        table = gzip.decompress((d/"steps.tsv.gz").read_bytes()).decode("ascii").splitlines()
        grouped = defaultdict(lambda: defaultdict(list))
        for line in table[1:]:
            row = line.split("\t")
            grouped[row[0]][row[1] if not group else "main"].append(row)
        summary = json.loads((d/"summary.json").read_bytes())["panels"]
        for name, routes in grouped.items():
            chart = Physical((d if group else d/"inputs")/f"{name}.in.gz")
            match = next(v for v in summary if v.get("case", v.get("name")) == name)
            assert chart.digest in match.values()
            if chart.n == 8:
                results["eight"][name] = eight(chart, match["floor"], False)
            for rows in routes.values():
                verify_rows(group, chart, rows)
        assert len(grouped) == len(summary)
        results["series"][group or "inputs"] = dict(charts=len(grouped), records=len(table)-1)
    for row in json.loads((HERE/"exception/summary.json").read_bytes()):
        name = "four-"+str(row["t"])
        chart = Physical(HERE/"exception"/f"{name}.in.gz")
        assert chart.digest == row["sha256"]
        results["eight"][name] = eight(chart, row["optimum"], True)
    assert len(results["eight"]) == 9
    content = (json.dumps(results, indent=2, sort_keys=True)+"\n").encode()
    path = HERE/"reaudit.json"
    if args.create and not path.exists():
        with path.open("xb") as f:
            f.write(content)
    assert path.read_bytes() == content
    print(results["series"])
    print(sha256(content).hexdigest())


if __name__ == "__main__":
    main()
