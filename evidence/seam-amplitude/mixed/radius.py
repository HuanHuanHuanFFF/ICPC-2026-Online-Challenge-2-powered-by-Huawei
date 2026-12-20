"""Two-step disclosure on fixed small additive-cube panels, by exact linear rank."""
from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
from hashlib import sha256
from pathlib import Path
import argparse
import json

from classification import domains, words

HOME = Path(__file__).resolve().parent


def order(k, legal):
    # Recover the weak order of substitutions from legality only.
    moves = [[all((s ^ 1 << i ^ 1 << j) in legal
                  for s in legal if s >> j & 1 and not s >> i & 1)
              for j in range(k)] for i in range(k)]
    assert all(moves[i][j] or moves[j][i] for i in range(k) for j in range(k))
    ranking = sorted(range(k), key=lambda i: -sum(moves[i]))
    assert all(moves[i][j] for p, i in enumerate(ranking) for j in ranking[p+1:])
    return ranking


def span(rows):
    return reduced(tuple(sorted(set(rows))))


@lru_cache(None)
def reduced(rows):
    # All eliminations are over Q. A bitset encodes 0/1 column entries.
    pivots = {}
    for row in rows:
        w = {j: F(1) for j in range(row.bit_length()) if row >> j & 1}
        while w:
            p = min(w)
            a = w[p]
            if p not in pivots:
                pivots[p] = {j: c/a for j, c in w.items()}
                break
            for j, c in pivots[p].items():
                val = w.get(j, F())-a*c
                if val:
                    w[j] = val
                else:
                    w.pop(j, None)
    return len(pivots)


def run(k, highest):
    full = 2**k-1
    graph_deg = []
    for word in words(k):
        graph = {tuple(sorted((a, b))) for a, b in zip(word, word[1:]) if a != b}
        graph_deg.append(max(sum(i in s for s in graph) for i in range(k)))
    assert max(graph_deg) <= 4
    ds = domains(k, highest)
    stats = Counter()
    for legal, endpoints in ds.items():
        ranked = order(k, legal)
        for a in endpoints:
            b = a ^ full
            star = None
            for p, i in enumerate(ranked):
                late = [j for j in ranked[p+1:] if (a >> i ^ a >> j) & 1]
                if len(late) == 1:
                    star = late[0]
                    break
            # More unknowns than any contact chart: retain the entire
            # complete bipartite cross basis, regardless of the physical tree.
            cols = [s for s in sorted(legal) if s.bit_count() == 2 and s & a and s & b]
            known = [s for s in legal if min((a ^ s).bit_count(), (b ^ s).bit_count()) <= 2]
            rows = [sum(1 << j for j, t in enumerate(cols) if s & t == t) for s in known]
            rank = span(rows)
            extras = [1 << j for j, t in enumerate(cols) if star is not None and t >> star & 1]
            assert span(rows+extras) == len(cols)
            outside = [1 << j for j, t in enumerate(cols) if star is None or not t >> star & 1]
            assert span(rows+outside) == rank
            stats[len(cols)-rank] += 1
    return {"k": k, "cost_upper": highest, "ideals": len(ds),
            "words": len(graph_deg), "max_contact_degree": max(graph_deg),
            "cross_nullity_counts": dict(sorted(stats.items()))}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    args = p.parse_args()
    assert __debug__
    out = [run(k, v) for k, v in ((4, 4), (5, 2), (6, 2), (7, 1))]
    raw = (json.dumps(out, indent=2)+"\n").encode()
    path = HOME/"radius.json"
    if args.create and not path.exists():
        with path.open("xb") as stream:
            stream.write(raw)
    assert raw == path.read_bytes()
    print(out)
    print(sha256(raw).hexdigest())


if __name__ == "__main__":
    main()
