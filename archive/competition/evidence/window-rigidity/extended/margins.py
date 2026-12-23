"""Small fixed families. All task and slot labels in this file are one-based."""
from collections import Counter
from itertools import permutations, combinations
from math import exp
import json
from pathlib import Path

B = 10**15


def edges(word):
    return tuple(zip(word,word[1:]))


def read(word,active):
    return sum(active.get(e,0) for e in edges(word))


def full_domain(t):
    # Start = 12...n. No computational optimization objective.
    n = len(t)
    s = tuple(range(1,n+1))
    before = {i:{j for j in s if j<i and t.index(j)<t.index(i)} for i in s}
    band = {i:sorted((i-1,t.index(i))) for i in s}
    full = set()
    def extend(w,todo):
        for i in todo:
            a,b = band[i]
            if not a<=len(w)<=b or todo.intersection(before[i]):
                continue
            if len(todo)==1:
                full.add(w+(i,))
            else:
                extend(w+(i,),todo-{i})
    extend((),set(s))
    slots = {w for w in full if all(u in (v,x) for u,v,x in zip(w,s,t))}
    assert s in slots and t in slots
    return s,slots,full


def ambiguous(n,observed):
    # Missing cells are edges of a row-column graph. Remove one cell at a
    # time and test reachability between its endpoints by the other cells.
    unknown = set(permutations(range(1,n+1),2))-observed
    result = set()
    for u,v in unknown:
        reached = {u}
        last = 0
        while len(reached)>last:
            last = len(reached)
            for x,y in unknown-{(u,v)}:
                if x in reached or -y in reached:
                    reached.update((x,-y))
        if -v in reached:
            result.add((u,v))
    return result


def minimality():
    report = {}
    for n in range(1,6):
        row = Counter()
        for t in permutations(range(1,n+1)):
            s,slots,full = full_domain(t)
            row['all'] += 1
            if len(slots)<4:
                continue
            row['two_or_more_switches'] += 1
            seen = set(e for w in slots for e in edges(w))
            extra = {e for w in full for e in edges(w)}-seen
            row['larger_full_domain'] += len(full)>len(slots)
            row['extra_read_edges'] += len(extra)
            assert not extra.intersection(ambiguous(n,seen)), (t,extra,seen)
        report[n]=dict(row)
    return report


def measures(n,words,active):
    all_edges = list(permutations(range(1,n+1),2))
    freq = Counter(e for w in words for e in edges(w))
    def grouped(table):
        table = tuple(table)
        return (Counter((i,active.get((i,j),0)) for i,j in table),
                Counter((j,active.get((i,j),0)) for i,j in table))
    return dict(rows_cols=grouped(all_edges),
                feasible_rows_cols=grouped(freq.keys()),
                weighted_rows_cols=grouped(freq.elements()),
                slot_hist=Counter((p,active.get(e,0)) for w in words for p,e in enumerate(edges(w))),
                pair_hist={(i,j):sorted((active.get((i,j),0),active.get((j,i),0)))
                           for i,j in combinations(range(1,n+1),2)},
                total=sum(read(w,active) for w in words))


def reach_at(s,t,words,values,threshold,h):
    allowed = {w for w in words if values[w]>=threshold}
    assert s in allowed and t in allowed
    reached = {s}
    last = 0
    while len(reached)>last:
        last = len(reached)
        reached |= {w for w in allowed-reached if any(sum(x!=y for x,y in zip(w,v))<=h for v in reached)}
    return t in reached


def fixture(label,t,a,b,expected,amplitude,changes_only_inside=False):
    n = len(t)
    s,slots,full = full_domain(t)
    assert len(slots)==4
    direct = set(e for w in slots for e in edges(w))
    possible = Counter(e for w in full for e in edges(w))
    different = {e for e in set(a)|set(b) if a.get(e,0)!=b.get(e,0)}
    assert not direct.intersection(different)
    if changes_only_inside:
        assert all(e in possible for e in different)
    measures_a,measures_b = (measures(n,full,x) for x in (a,b))
    same = sorted(k for k in measures_a if measures_a[k]==measures_b[k])
    def points(g):
        # All prices and L0=1, O=Q=S_ii=R=0. Positive base comes only from edges.
        return f'{100*g/(100*(n-1))*exp(-n/B):.10f}'
    for active,base in zip((a,b),expected):
        assert all(1<=i<=n and 1<=j<=n and i!=j and 0<=v<=100 for (i,j),v in active.items())
        assert read(s,active)==read(t,active)==amplitude
        assert {read(w,active) for w in slots-{s,t}}=={0}
        values = {w:read(w,active) for w in full}
        for h in (2,3):
            assert reach_at(s,t,full,values,base,h)
            if base<amplitude:
                assert not reach_at(s,t,full,values,base+1,h)
    def matrix(active):
        return [[active.get((i,j),0) for j in s] for i in s]
    return dict(label=label,n=n,second_endpoint=t,slot_count=len(slots),full_count=len(full),
                matrices=[matrix(a),matrix(b)],same_statistics=same,
                changed_reads=[[i,j,possible[i,j]] for i,j in sorted(different)],
                endpoint_gain=amplitude,endpoint_score=points(amplitude),
                floors=expected,floor_scores=list(map(points,expected)))


def checks():
    examples = []
    tiny = {(3,4):100,(2,5):100}
    examples.append(fixture('one_cell',(3,1,2,5,4),tiny,tiny|{(1,3):100},(0,100),100))
    seam = {(4,5):100,(2,6):100}
    examples.append(fixture('row_column',(3,4,1,2,6,5),seam|{(2,1):100,(5,4):100},
                            seam|{(2,4):100,(5,1):100},(0,100),100))
    assert 'rows_cols' in examples[-1]['same_statistics']
    t = (3,5,1,7,2,8,4,6,10,9)
    seam = {(8,9):100,(6,10):100}
    examples.append(fixture('pair_plus_row_column',t,
                            seam|{(4,2):100,(2,9):100,(9,4):100},
                            seam|{(2,4):100,(4,9):100,(9,2):100},(0,100),100))
    assert {'rows_cols','pair_hist'}<=set(examples[-1]['same_statistics'])
    # Pairs 2 and 3 are (2,5) and (4,7); positive local order is 2,5 then 4,7.
    base = {(8,9):99,(6,10):99,(2,5):33,(4,7):33}
    examples.append(fixture('all_four_cells_read',t,
                            base|{(2,4):33,(5,7):33},base|{(2,7):33,(5,4):33},
                            (66,99),99,True))
    assert {'rows_cols','feasible_rows_cols'}<=set(examples[-1]['same_statistics'])
    assert 'slot_hist' not in examples[-1]['same_statistics']
    base = {(6,7):99,(3,8):99,(2,4):33,(3,5):33}
    examples.append(fixture('guarded',(4,2,6,1,5,3,8,7),
                            base|{(1,3):33,(4,6):33},base|{(1,6):33,(4,3):33},
                            (66,99),99,True))
    assert {'rows_cols','feasible_rows_cols','weighted_rows_cols','slot_hist','total'}<=set(
        examples[-1]['same_statistics'])
    return examples


if __name__=='__main__':
    data = dict(minimality=minimality(),examples=checks())
    print(data['minimality'])
    for case in data['examples']:
        print(case['label'],case['full_count'],case['changed_reads'],case['same_statistics'],case['floor_scores'])
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
