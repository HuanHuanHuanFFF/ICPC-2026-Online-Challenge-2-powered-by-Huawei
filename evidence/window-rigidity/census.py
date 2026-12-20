"""Finite census of permutation pairs. No instance or score input."""
from collections import Counter, defaultdict
from itertools import permutations, product
from math import prod
import json
from pathlib import Path


def cycles(b):
    taken = set()
    for i in range(len(b)):
        if i in taken:
            continue
        cycle = []
        while i not in taken:
            taken.add(i)
            cycle.append(i)
            i = b[i]
        if len(cycle) > 1:
            yield sorted(cycle)


def direct_sum_of_shifts(b, parts):
    moving = [i for i, j in enumerate(b) if i != j]
    for part in parts:
        if part != [i for i in moving if part[0] <= i <= part[-1]]:
            return False
        if [b[i] for i in part] not in (part[1:] + part[:1], part[-1:] + part[:-1]):
            return False
    return True


def count(b):
    # Every word is counted at its first missing position, subject to predecessor sets.
    # Finite permutation counts only. No optimization, pricing, or instance-specific input.
    n = len(b)
    prec = [sum(1 << j for j in range(i) if b[j] < b[i]) for i in range(n)]
    band = [[i for i in range(n) if (t-i)*(t-b[i]) <= 0] for t in range(n)]
    old = {0: 1}
    for choices in band:
        new = defaultdict(int)
        for mask, ways in old.items():
            for i in choices:
                bit = 1 << i
                if not mask & bit and mask & prec[i] == prec[i]:
                    new[mask | bit] += ways
        old = new
    return old[(1 << n)-1]


def test_slot_mixes(b, parts):
    def ok(x, y, c, d):
        return all((p < q) == (b[p] < b[q]) == ((b[p] if x else p) < (b[q] if y else q))
                   or (p < q) != (b[p] < b[q]) for p in c for q in d)
    edges = [(i,j) for i,c in enumerate(parts) for j,d in enumerate(parts)
             if i != j and not ok(1, 0, c, d)]
    return sum(all(x[i] <= x[j] for i,j in edges) for x in product((0,1), repeat=len(parts))), edges


def census(n):
    stat = Counter()
    example = {}
    groups = {}
    for b in permutations(range(n)):
        parts = list(cycles(b))
        lengths = tuple(sorted(map(len, parts)))
        m, c = sum(lengths), len(parts)
        h = count(b)
        s, edges = test_slot_mixes(b, parts)
        assert 1 <= s <= h
        group = groups.setdefault(lengths, {'all': 0, 'min': h, 'max': h, 'min_count': 0, 'min_b': b,
                                             'slot_min': s, 'slot_min_count': 0})
        group['all'] += 1
        if h < group['min']:
            group.update(min=h, min_count=0, min_b=b)
        group['max'] = max(group['max'], h)
        group['min_count'] += h == group['min']
        if s < group['slot_min']:
            group.update(slot_min=s, slot_min_count=0)
        group['slot_min_count'] += s == group['slot_min']
        def record(label, condition):
            if condition:
                stat[label] += 1
                example.setdefault(label, dict(b=b, parts=parts, h=h, s=s, edges=edges))
        record('all', True)
        record('violates_product', h < prod(lengths))
        record('violates_power', h*h < 2**m)
        record('violates_linear', h < max(m,m-c+1))
        record('unexpected_equal', (h == prod(lengths)) != direct_sum_of_shifts(b, parts))
        record('one_way', any((j,i) not in edges for i,j in edges))
        record('all_locked', s == 2 and c > 1)
    return dict(n=n, stat=stat, first=example,
                groups={','.join(map(str,k)):v for k,v in sorted(groups.items())})


if __name__ == '__main__':
    data = []
    for n in range(1,8):
        item = census(n)
        print(n, dict(item['stat']))
        data.append(item)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8') == json.dumps(data,indent=2)+'\n'
