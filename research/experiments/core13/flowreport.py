from probe import root
from collections import defaultdict
import csv,sys

def run(name):
    r=defaultdict(dict)
    with (root/name/'events.csv').open()as f:
        for row in csv.DictReader(f):
            stage=int(row['stage'])
            r[row['name']][stage]={k:float(v)for k,v in row.items()if k!='name'}
    print('case                       warm: delta/chain gain | mid: delta/gap max | surge: delta/gain | total')
    for key,p in r.items():
        def at(k,field):return p.get(k,{}).get(field,0)
        def sum10(k,field):return sum(at(j,field)for j in range(k,k+10))
        print('%-24s %6.3f %6.3f | %6.3f %6.1f | %6.3f %6.3f | %6.3f'%(key,
             at(9,'end')-at(0,'start'),sum10(0,'gain'),at(19,'end')-at(10,'start'),
             max(at(j,'maxGap')for j in range(10,20)),
             at(20,'points')-at(20,'start'),sum10(20,'gain'),at(19,'points')))
    print('stage: n, temp, mean deficit, changed, trees, accepted%, depth>1 %, net, paid, goal')
    for j in range(30):
        group=[p[j]for p in r.values() if j in p]
        if not group:continue
        def agg(k):return sum(v[k]for v in group)
        def avg(k):return agg(k)/len(group)
        print('%02d %2d %.3f %5.2f %6.1f %6d %5.2f %5.2f %+8.2f %6.3f %6.3f'%(j,len(group),
             avg('temp'),avg('gap'),avg('changed'),agg('count'),100*agg('accepted')/max(1,agg('count')),
             100*agg('deep')/max(1,agg('count')),agg('net'),agg('gain'),agg('end')-agg('start') if j<20 else 0))
run(sys.argv[1])
