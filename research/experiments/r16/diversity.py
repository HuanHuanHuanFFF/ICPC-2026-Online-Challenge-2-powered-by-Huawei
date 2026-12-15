"""Paired reference reachability test. All held-out inputs remain sealed."""
import sys,statistics as st,collections as co,csv
from functools import reduce
from operator import and_
from prepare import a,r,d,source,sha
sys.path.insert(0,str(a.parent/'reference15'))
from analyze import Instance,edges,delta,write_rows
def load(path):return list(csv.DictReader(path.open(encoding='utf8')))
def parse(s):return tuple(map(int,s.split()))
def masks(seq):
    p=[0]*len(seq)
    b=0
    for i in seq:p[i-1]=b;b|=1<<(i-1)
    return p
def common(seq):return [reduce(and_,b) for b in zip(*(masks(z) for z in seq))]
def reverse(earlier,later):
    x,y=common(earlier),common(later)
    return {(v,u) for u,p in enumerate(x) for v in range(len(y)) if p>>v&1 and y[v]>>u&1}
def counts(group):return co.Counter(edge for order in group for edge in edges(order))
def rate(a,b):return a/b if b else ''
new=load(a/'R16Diversity.csv')
assert len(new)==96 and len(set((x['solver'],x['rep'],x['case']) for x in new))==len(new)
summary=[]
for case in (0,1,143):
    inp=f'bench{case}-chains.in'
    f=r.parent/inp
    assert sha(f)==sha(d/'R16Diversity'/inp)
    inst=Instance(f)
    name='chains'+(str(case) if case else '')
    root=a/('ref2' if case else 'ref')
    orders=load(root/'orders.csv')
    jump=[x for x in load(a/'jump_runs.csv') if int(x['case'])==case]
    for parent in ('V44.3','V131'):
        if parent=='V44.3':
            short=[parse(x['order']) for x in orders if x['id'].startswith(name+'-') and x['id'].endswith('-5')]
            long=[parse(x['order']) for x in orders if x['id'].startswith(name+'-') and x['id'].endswith(('-100','-300'))]
        else:
            short=[parse(x['order']) for x in jump if x['t']=='5']
            long=[parse(x['order']) for x in jump if int(x['t'])>=100]
        assert len(short)==60 and len(long)==5
        flips=reverse(short,long)
        base=counts(short)
        target=counts(long)
        rare={e for e in target if target[e]>=4 and base[e]==0}
        once={e for e in target if target[e]==1 and base[e]==0}
        general={e for e in base if base[e]>=30}
        top=max(short,key=lambda x:inst.evaluate(x)[3])
        print(parent,case,len(rare),len(once),len(general),len(flips))
        for x in new:
            if x['case']!=inp:continue
            assert sha(source(x['solver'][1:]))==x['sha']
            seq=parse((d/'R16Diversity'/x['output']).read_text())
            assert abs(inst.evaluate(seq)[3]-float(x['points']))<1e-7
            p=masks(seq)
            edge=edges(seq)
            hits=sum((p[u]>>v)&1 for u,v in flips)
            summary.append(dict(parent=parent,case=case,solver=x['solver'],rep=x['rep'],points=x['points'],
                rare=len(rare),hit4=len(edge&rare),rate4=rate(len(edge&rare),len(rare)),
                single=len(once),hit1=len(edge&once),rate1=rate(len(edge&once),len(once)),
                common=len(general),frequent=len(edge&general),flips=len(flips),adopted=hits,
                adoption=rate(hits,len(flips)),**delta(inst,top,seq)))
write_rows(a/'transfer_detail.csv',summary)
results=[]
for name in ('V44.3','V131'):
    for tag in sorted(set(x['solver'] for x in summary)):
        g=[x for x in summary if x['parent']==name and x['solver']==tag]
        assert len(g)==6
        row=dict(parent=name,solver=tag)
        for k in ('hit4','rare','hit1','single','frequent','common','adopted','flips'):
            row[k]=sum(z[k] for z in g)
        for k in ('delta','cost','quality','risk'):
            row[k]=st.mean(z[k] for z in g)
        results.append(row)
write_rows(a/'transfer.csv',results)
