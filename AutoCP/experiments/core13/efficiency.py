"""Attribute activity and record changes, not causal improvements, to size strata."""
import csv,sys
from collections import defaultdict
from probe import root

for label in sys.argv[1:]:
    data=list(csv.DictReader((root/label/'rate.csv').open()))
    by=defaultdict(list)
    for row in data:
        by[row['name']].append(row)
    print(label,'maps',len(by))
    print('map            time share b=1 2 3 4 5 R11 R22+ / record share / cost per tree(us)')
    for case,rows in by.items():
        def total(key,j=-1):
            return sum(float(x[key]) for x in rows if j==-1 or int(x['channel'])==j)
        def ratio(key):
            return ' '.join('%2d'%round(100*total(key,j)/max(1e-8,total(key))) for j in range(7))
        duration=[round(1e6*total('time',j)/max(total('trials',j),1))for j in range(7)]
        print(f'{case:15}',ratio('time'),'/',ratio('earned'),'/',*duration)
    for p in range(4):
        s=[r for r in data if int(r['phase'])==p]
        print('phase',p,'time, earned by group: ',end='')
        for x in (range(5),[5],[6]):
            print([round(sum(float(r[k]) for r in s if int(r['channel'])in x),2)for k in ('time','earned')],end=' ')
        print()
