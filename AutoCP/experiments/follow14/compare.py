"""Compare supplementary receipts with the frozen round on the same 25 preliminary cases."""
from collections import defaultdict
from audit import read, dump, d, a

scores = defaultdict(dict)
for row in read(a/'online.csv')[50:] + read(d/'points.csv'):
    v, i = row['version'], int(row['test'])
    assert i not in scores[v]
    scores[v][i] = float(row['points'])

def compare(v, base):
    assert scores[v].keys() == scores[base].keys() == set(range(1, 26))
    delta = {i: scores[v][i] - scores[base][i] for i in scores[v]}
    hi, lo = max(delta, key=delta.get), min(delta, key=delta.get)
    total = sum(delta.values())
    return dict(version=v, base=base, delta=round(total, 6),
                wins=sum(x>0 for x in delta.values()), ties=sum(x==0 for x in delta.values()),
                losses=sum(x<0 for x in delta.values()), best_test=hi, best=round(delta[hi], 6),
                worst_test=lo, worst=round(delta[lo], 6), without_best=round(total-delta[hi], 6),
                without_worst=round(total-delta[lo], 6))

if __name__ == '__main__':
    pairs = [compare(r['version'], base) for r in read(d/'queue.csv') if r['submission']
             for base in ('V29', 'V35.1', 'V44.3', 'V53', 'V54.1')]
    dump('paired.csv', pairs)
