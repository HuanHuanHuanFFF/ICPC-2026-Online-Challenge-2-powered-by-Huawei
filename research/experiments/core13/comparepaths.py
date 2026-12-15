"""Summarize fixed-start kernel probes by map; do not use for promotion."""
from probe import root
import csv,sys,statistics

def stats(name):
    modes={}
    for r in csv.DictReader((root/name/'table.csv').open()):
        mode,wide,nt,ns,no,nw,nd,nb,b=[float(i)for i in r['metrics'].split()]
        modes.setdefault(int(mode),{})[r['case']]=(float(r['gain']),wide,nt,ns,no,nw,nd,nb,b)
    print(name,'mode, sum, w/l, trimBest, wide, other, nodes/tree, branches/node, moved%, length, deep%')
    for k,rows in modes.items():
        total,a,nt,ns,no,nw,nd,nb,b=[sum(col)for col in zip(*rows.values())]
        delta=[r[0]-modes[0][c][0]for c,r in rows.items()]
        wide=sum(r[0]-modes[0][c][0]for c,r in rows.items() if r[1])
        print('%2d %+6.3f %2d/%2d %+6.3f %+6.3f %+6.3f %5.2f %4.2f %4.1f %3.2f %5.2f'%(
            k,total,sum(x>1e-7 for x in delta),sum(x< -1e-7 for x in delta),
            sum(delta)-max(delta),wide,sum(delta)-wide,ns/max(1,nt),no/max(1,ns),
            100*nw/max(1,nt),nd/max(1,nw),100*nb/max(1,nw)))
for a in sys.argv[1:]:stats(a)
