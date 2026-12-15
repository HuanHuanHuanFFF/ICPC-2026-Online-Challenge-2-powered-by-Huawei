"""Check winner selection bias by contrasting long reversals with short leave-one-out targets."""
from prepare import a,d
import sys,csv,itertools,random,statistics,json,math
from functools import reduce
from operator import and_
sys.path.insert(0,str(a.parent/'reference15'))
from analyze import Instance,write_rows
orders={r['id']:list(map(int,r['order'].split())) for r in csv.DictReader((a/'ref/orders.csv').open())}
records={r['id']:r for r in csv.DictReader((a/'ref/runs.csv').open())}
def masks(z):
    bits=0
    p=[0]*len(z)
    for x in z:
        x-=1
        p[x]=bits
        bits|=1<<x
    return p
def agree(ids):return [reduce(and_,v) for v in zip(*(masks(orders[i]) for i in ids))]
def opposite(one,two):return [(x+1,j+1) for x,v in enumerate(one) for j in range(len(one)) if v>>j&1 and two[j]>>x&1]
def count(a,b):return sum((x&~y).bit_count() for x,y in zip(a,b))
summary=[]; detailed=[]
for name in ['chains','wide','tight']:
    P=Instance(d/'R16Ref1/inputs'/('bench0-'+name+'.in'))
    short=[k for k in orders if k.startswith(name+'-') and k.endswith('-5')]
    long=[k for k in orders if k.startswith(name+'-') and k.endswith(('-100','-300'))]
    assert len(short)==60 and len(long)==5
    ref=agree(short);tgt=agree(long)
    lst=opposite(ref,tgt)
    loo=[count(agree([t for t in short if t!=s]),masks(orders[s])) for s in short]
    def saving(pair):
        i,j=pair;oi,pi,_=P.jobs[i];oj,pj,_=P.jobs[j]
        return (oj*pi-oi*pj)/P.B
    savings=[saving(z) for z in lst]
    stat=[count(ref,masks(orders[s])) for s in long]
    for k,x in enumerate(lst):
        i,j=x
        detailed.append(dict(case=name,old_first=j,old_second=i,saved_fraction=savings[k],mean_old_gap=statistics.mean(orders[t].index(i)-orders[t].index(j) for t in short),mean_new_gap=statistics.mean(orders[t].index(j)-orders[t].index(i) for t in long)))
    row=dict(case=name,opposite=len(lst),positive=sum(x>0 for x in savings),net=sum(savings),short_loo_median=statistics.median(loo),short_loo_max=max(loo),long_median=statistics.median(stat),long_min=min(stat))
    print(row)
    summary.append(row)
write_rows(a/'ref/robust.csv',summary)
write_rows(a/'ref/robust-pairs.csv',detailed)
