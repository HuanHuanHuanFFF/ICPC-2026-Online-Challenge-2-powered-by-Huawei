"""Finite test tables for the special case of disjoint transpositions."""
from collections import Counter
import json
from pathlib import Path

from census import count


def matchings(slots):
    if not slots:
        yield ()
        return
    a = slots[0]
    for i, b in enumerate(slots[1:], 1):
        for tail in matchings(slots[1:i] + slots[i+1:]):
            yield ((a,b),) + tail


def graph(pairs):
    return [{j for j,(c,d) in enumerate(pairs) if a<c<b<d or c<a<d<b} for a,b in pairs]


def connected(g):
    reached = {0}
    while True:
        expanded = reached.union(*(g[i] for i in reached))
        if expanded == reached:
            return len(expanded) == len(g)
        reached = expanded


def cycle_witness(g):
    if len(g) == 2:
        return 1 in g[0]
    if any(len(row)<2 for row in g):
        return False
    def chase(i,used):
        if len(used)==len(g):
            return 0 in g[i]
        return any(chase(j, used | {j}) for j in g[i]-used)
    return chase(0,{0})


def word_count(pairs):
    # Both signs have the same allowed slots on each pair.
    n = 2*len(pairs)
    choices = {0}
    for a,b in pairs:
        choices = {mask | 1<<i for mask in choices for i in range(a,b+1) if not mask & 1<<i}
    return len({mask for mask in choices if mask ^ ((1<<n)-1) in choices})


def run(k):
    number = Counter()
    record = {}
    def update(tag,v,ps):
        if tag not in record or record[tag]['value']>v:
            record[tag] = dict(value=v, example=ps, frequency=0)
        if record[tag]['value']==v:
            record[tag]['frequency'] += 1
    for ps in matchings(tuple(range(2*k))):
        number['all'] += 1
        g = graph(ps)
        if not connected(g):
            continue
        number['connected'] += 1
        b = [0]*(2*k)
        for i,j in ps:
            b[i],b[j] = j,i
        d = max(j-i for i,j in ps)
        if cycle_witness(g):
            update('cycle_span',d,ps)
        w = word_count(ps)
        h = count(b)
        assert w <= h
        forest = sum(map(len,g)) == 2*(k-1)
        proper = all(b<d for i,(a,b) in enumerate(ps) for c,d in ps[i+1:])
        assert (w == 2*3**(k-1)) == forest
        assert (h == 2*3**(k-1)) == (forest and proper)
        update('words',w,ps)
        update('full',h,ps)
        number['word_violations'] += w < 2*3**(k-1)
        number['full_violations'] += h < 2*3**(k-1)
    return dict(k=k, number=number, record=record)


if __name__ == '__main__':
    table = []
    for k in range(2,7):
        item = run(k)
        print(item, flush=True)
        table.append(item)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8') == json.dumps(table,indent=2)+'\n'
