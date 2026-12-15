"""Matched seeds by graph. No pooling of scores across different input families."""
from prepare import r,a,d,sha
import csv,statistics as st,sys
from functools import reduce
from operator import and_
sys.path.insert(0,str(a.parent/'reference15'))
from analyze import Instance,edges,delta,write_rows
def load(f):return list(csv.DictReader(f.open(encoding='utf8')))
def prec(order):
    bits=0
    p=[0]*len(order)
    for x in order:
        p[x-1]=bits
        bits|=1<<(x-1)
    return p
def common(seq):return [reduce(and_,b) for b in zip(*(prec(o) for o in seq))]
def breaks(q,p):return sum((x&~y).bit_count() for x,y in zip(p,prec(q)))
def seq(x):return list(map(int,x['order'].split()))
new=load(a/'jump_runs.csv')
assert len(new)==231
rows=[]
for case in (0,1,143):
    tag='chains'+(str(case) if case else '')
    problem=Instance(r.parent/f'bench{case}-chains.in')
    ref=a/('ref2' if case else 'ref')
    old={(int(y['group']),int(y['budget']),int(y['restart'])):y for y in load(ref/'runs.csv') if y['case']==tag}
    orders={x['id']:seq(x) for x in load(ref/'orders.csv')}
    group={(int(x['cycle']),int(x['t']),int(x['i'])):x for x in new if int(x['case'])==case}
    assert group.keys()==old.keys() and len(group)==77
    prior=[orders[old[0,5,i]['id']] for i in range(60)]
    current=[seq(group[0,5,i]) for i in range(60)]
    short=common(prior)
    short131=common(current)
    directed=set().union(*(edges(o) for o in prior))
    rare=[(int(p['old_first']),int(p['old_second'])) for p in load(ref/'robust-pairs.csv') if p['case']==tag]
    for key,v in sorted(group.items()):
        baseline=old[key]
        assert v['seed']==baseline['seed']
        assert sha(d/'R16JumpRef'/(v['name']+'.out'))==v['hash']
        q=seq(v)
        x=orders[baseline['id']]
        pos={j:i for i,j in enumerate(q)}
        assert abs(problem.evaluate(q)[3]-float(v['points']))<1e-8
        row=dict(case=case,cycle=key[0],budget=key[1],i=key[2],v44=baseline['score'],v131=v['points'],
                 flip=breaks(q,short),flip131=breaks(q,short131),old_rare=len(rare),
                 transferred=sum(pos[u]>pos[w] for u,w in rare),unseen_edges=len(set(edges(q))-directed),
                 **{k:v[k] for k in ['jumps','jumpRecords','kept','records','blendRecords']},
                 **delta(problem,x,q))
        rows.append(row)
write_rows(a/'jump_compare.csv',rows)
summary=[]
for case in (0,1,143):
    for cycle,t in ((0,5),(0,25),(0,100),(0,300),(1,300)):
        g=[v for v in rows if v['cycle']==cycle and v['case']==case and v['budget']==t]
        best=max(g,key=lambda v:float(v['v131']))
        z=dict(case=case,cycle=cycle,budget=t,n=len(g),wins=sum(v['delta']>0 for v in g),
               mean44=st.mean(float(v['v44']) for v in g),mean131=st.mean(float(v['v131']) for v in g),
               best44=max(float(v['v44']) for v in g),best131=float(best['v131']),
               **{k:st.mean(float(v[k]) for v in g) for k in ['delta','quality','cost','risk','flip','flip131','transferred','unseen_edges']},
               **{k:sum(int(v[k]) for v in g) for k in ('jumps','jumpRecords','kept','records','blendRecords')})
        z.update(se=st.stdev(v['delta'] for v in g)/len(g)**.5 if len(g)>1 else '',
                 old_rare=best['old_rare'],best_transferred=best['transferred'])
        summary.append(z)
        print(case,cycle,t,*[round(z[k],4) for k in ('delta','best44','best131','transferred','flip131')])
write_rows(a/'jump_summary.csv',summary)
