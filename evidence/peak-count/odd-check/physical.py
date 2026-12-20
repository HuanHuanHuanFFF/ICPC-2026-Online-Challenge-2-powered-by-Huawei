"""Produce and independently read CF input for each of the 592 fixed graph/table pairs."""
from decimal import Decimal as D, getcontext
from hashlib import sha256
from pathlib import Path
from itertools import product
import json
import sys

from tables import graphs, proposals, evaluate


HERE = Path(__file__).resolve().parent
getcontext().prec = 60
GRID = D("0.0000000001")


def bit_string(mask, length):
    return "".join(str(mask >> i & 1) for i in range(length))


def encode(k, links, terms, target, force):
    n = 2*k
    edges = [["0"]*n for _ in range(n)]
    used = 0
    for i, j, sign in terms:
        if j is None:
            x = 1 ^ sign
            edges[2*i+x][2*i+(1-x)] = "1"
        else:
            l, r = sorted((i, j))
            assert r == l+1 and not (used >> l & 1)
            used |= 1 << l
            for u, v in product(range(2), repeat=2):
                if u ^ v ^ sign:
                    edges[2*l+1-u][2*r+v] = "1"
    assert used & ~links == 0
    if force:
        for i in range(k-1):
            if (links ^ used) >> i & 1:
                edges[2*i][2*i+3] = "0.001"
    lines = [f"{n} 1 1000000000000000"]
    for i in range(n):
        qi = min(100, max(0, 500-target-100*i))
        lines.append(f"{qi} 0 1 1")
    lines.extend(" ".join(row) for row in edges)
    lines.extend(" ".join(row) for row in edges)
    lines.append("0")
    lines.extend(f"{i//2*2+1} {i//2*2+2}" for i in range(n))
    return ("\n".join(lines)+"\n").encode("ascii"), links if force else used


def decode(data):
    fields = iter(data.decode("ascii").split())
    n, start, budget = [int(next(fields)) for _ in range(3)]
    assert 1 <= n <= 500 and 1 <= start <= 200000 and 1 <= budget <= 10**15
    jobs = [(D(next(fields)), int(next(fields)), int(next(fields)), int(next(fields))) for _ in range(n)]
    assert all(0 <= q <= 100 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= r <= 10000
               for q, o, p, r in jobs)
    quality = sum(job[0] for job in jobs)
    gain = [[D(next(fields)) for _ in range(n)] for _ in range(n)]
    risk = [[D(next(fields)) for _ in range(n)] for _ in range(n)]
    for matrix, cap in ((gain, 100), (risk, 1)):
        for i, row in enumerate(matrix):
            assert row[i] == 0 and all(0 <= a <= cap and a.as_tuple().exponent >= -3 for a in row)
    assert int(next(fields)) == 0
    windows = [(int(next(fields)), int(next(fields))) for _ in range(n)]
    assert next(fields, None) is None
    assert all((l, r) == (i//2*2+1, i//2*2+2) for i, (l, r) in enumerate(windows))
    k = n//2
    scores, gains, risks = {}, {}, {}
    for choices in product((0, 1), repeat=k):
        sequence = []
        for i, bit in enumerate(choices):
            block = [2*i, 2*i+1]
            if bit:
                block.reverse()
            sequence.extend(block)
        assert sorted(sequence) == list(range(n))
        cost, tokens = 0, start
        for pos, j in enumerate(sequence, 1):
            l, r = windows[j]
            assert l <= pos <= r
            _, o, p, pout = jobs[j]
            cost += tokens*p+o*pout
            tokens += o
        assert cost <= budget
        key = sum(1 << i for i, a in enumerate(choices) if a)
        gains[key] = sum(gain[u][v] for u, v in zip(sequence, sequence[1:]))
        risks[key] = sum(risk[u][v] for u, v in zip(sequence, sequence[1:]))
        scores[key] = (D(100)*(quality+gains[key])/(quality+100*(n-1))
                       *(-D(cost)/budget-D("0.002")*risks[key]).exp())
        assert scores[key] > 0
    active = 0
    for i, j in product(range(k), repeat=2):
        if i >= j:
            continue
        x, y = 1 << i, 1 << j
        for vals in gains, risks:
            differences = {vals[p]+vals[p|x|y]-vals[p|x]-vals[p|y]
                           for p in scores if not p & (x|y)}
            assert len(differences) == 1
            if next(iter(differences)):
                assert j == i+1
                active |= x

    def strict(scores_by_word):
        return sum(1 << v for v in scores_by_word
                   if all(scores_by_word[v] > scores_by_word[v ^ (1 << i)] for i in range(k)))

    rounded = {v: score.quantize(GRID) for v, score in scores.items()}
    peak = strict(scores)
    assert strict(rounded) == peak
    gap = min(rounded[v]-rounded[v ^ (1 << i)] for v in scores if peak >> v & 1 for i in range(k))
    return active, peak, gap, rounded


def fixtures():
    tables = json.loads((HERE/"affine.json").read_bytes())
    saved = {}
    for (k, links, chosen), row in zip(graphs(), tables, strict=True):
        assert row["seams"] == bit_string(links, k-1)
        realized = set()
        for terms, target, kind in proposals(k, links, chosen):
            predicted = evaluate(k, terms, target)
            digests, gaps, masks = [], [], []
            for force in (True, False):
                data, graph = encode(k, links, terms, target, force)
                mask, peak, gap, _ = decode(data)
                assert mask == graph and peak == predicted
                digests.append(sha256(data).hexdigest())
                gaps.append(str(gap))
                masks.append(bit_string(mask, k-1))
                if (row["seams"], terms) in [
                    ("110", [(0, 1, 0), (2, 1, 0), (3, None, 0), (1, None, 1)]),
                    ("1111", [(0, 1, 0), (2, 1, 0), (4, 3, 0), (1, None, 1)]),
                    ("11111", [(0, 1, 0), (2, 3, 0), (4, None, 0), (5, None, 1)])]:
                    if force or k != 4:
                        saved[f"k{k}-{'exact' if force else 'optional'}.in"] = data
            assert predicted not in realized
            realized.add(predicted)
            yield [str(k), masks[0], masks[1], hex(predicted), kind, str(target),
                   json.dumps(terms, separators=(",", ":")), *digests, *gaps]
        assert list(map(hex, sorted(realized))) == row["peak_tables"]
    assert len(saved) == 5
    for name, data in saved.items():
        if sys.argv[1:] == ["--emit-fixtures"]:
            (HERE/name).write_bytes(data)
        assert (HERE/name).read_bytes() == data


if __name__ == "__main__":
    print("k\tseams\toptional_seams\tpeak_mask\tkind\ttarget\tterms\texact_sha256\toptional_sha256\texact_gap\toptional_gap")
    for values in fixtures():
        print("\t".join(values))
