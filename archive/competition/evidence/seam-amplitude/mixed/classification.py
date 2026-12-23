"""Tests on fixed families of short noncrossing words and integer cap panels."""
from collections import Counter
from functools import lru_cache
from itertools import product
from hashlib import sha256
from pathlib import Path
import argparse
import json

HOME = Path(__file__).resolve().parent


@lru_cache(None)
def words(k):
    if k == 0:
        return [()]
    result = []
    for i in range(k):
        for a in words(i):
            for b in words(k-i-1):
                result.append((0,)+tuple(v+1 for v in a)+(0,)+tuple(v+1+i for v in b))
    return result


def graph_masks(k):
    # Insert fixed slots arbitrarily, deleting any set of original contacts.
    result = set()
    for word in words(k):
        arcs = [(a, b) for a, b in zip(word, word[1:]) if a != b]
        assert len(set(arcs)) == len(arcs)
        edges = {(1 << a) | (1 << b) for a, b in arcs}
        if k == 4:
            assert len(edges) <= 4
        sets = {0}
        for e in edges:
            sets |= {s | 1 << e for s in sets}
        result |= sets
    return result


def domains(k, largest):
    full = 2**k-1
    result = {}
    for v in product(range(largest+1), repeat=k):
        cost = [sum(x for i, x in enumerate(v) if s >> i & 1) for s in range(full+1)]
        for b in set(cost):
            if b*2 < sum(v):
                continue
            legal = frozenset(s for s, c in enumerate(cost) if c <= b)
            if legal in result:
                continue
            ends = [s for s in legal if (s ^ full) in legal and s < (s ^ full)]
            if ends:
                result[legal] = ends
    return result


def invert(legal, missing):
    # Expand a point mass by triangular elimination, without relying on the
    # upper-cone closed form. Integers suffice for every coefficient.
    coefficients = {}
    for v in sorted(legal):
        val = int(v == missing)
        val -= sum(c for s, c in coefficients.items() if s & v == s)
        if val:
            coefficients[v] = val
    result = {v: sum(c for s, c in coefficients.items() if s & v == s) for v in legal}
    assert all(result[v] == int(v == missing) for v in legal)
    support = {s for s in legal if s & missing == missing}
    assert coefficients == {s: (-1)**((s ^ missing).bit_count()) for s in support}
    return support


def run(k, largest):
    graphs = graph_masks(k)
    families = domains(k, largest)
    stats = Counter()
    for legal, ends in families.items():
        for u in legal:
            pairs = [a for a in ends if 2 <= (a ^ u).bit_count() <= k-2]
            if not pairs:
                continue
            stats["missing_with_endpoints"] += len(pairs)
            support = invert(legal, u)
            neighbors = [1 << i for i in range(k) if u ^ (1 << i) in legal]
            if any(s.bit_count() > 2 for s in support):
                assert len(neighbors) >= 3
                stats["has_cubic_face"] += len(pairs)*len(graphs)
                continue
            features = sum(1 << s for s in support if s.bit_count() == 2)
            for g in graphs:
                linear_ambiguity = (features & g) == features
                unique_contact = (len(neighbors) == 2 and g >> (neighbors[0] | neighbors[1]) & 1)
                if unique_contact:
                    assert support == {u} and u.bit_count() == 2
                    assert all(u ^ e in legal for e in neighbors) and 0 in legal
                    assert all((a & u).bit_count() == 1 for a in pairs)
                    stats["degree_two_half"] += len(pairs)
                if linear_ambiguity and not unique_contact:
                    assert k == 4 and u == 0 and len(legal) == 9 and len(neighbors) == 4
                    assert g.bit_count() == 4 and g == features
                    degrees = sorted(sum(1 for t in support if t.bit_count() == 2 and t >> j & 1)
                                     for j in range(k))
                    assert degrees == [1, 2, 2, 3]
                    stats["triangle_pendant_exception"] += len(pairs)
                else:
                    assert bool(unique_contact) == linear_ambiguity
                stats["no_cubic_face"] += len(pairs)
    assert stats["has_cubic_face"]+stats["no_cubic_face"] == stats["missing_with_endpoints"]*len(graphs)
    return {"k": k, "weights_max": largest, "noncrossing_words": len(words(k)),
            "contact_graphs": len(graphs), "ideals": len(families), **stats}


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("--create", action="store_true")
    par = p.parse_args()
    assert __debug__
    result = [run(*a) for a in [(4, 4), (5, 2), (6, 1)]]
    assert result[0]["triangle_pendant_exception"] > 0
    data = (json.dumps(result, indent=2)+"\n").encode()
    path = HOME/"classification.json"
    if par.create and not path.exists():
        with path.open("xb") as f:
            f.write(data)
    assert path.read_bytes() == data
    print(result)
    print(sha256(data).hexdigest())
