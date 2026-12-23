"""Exact rank standardization at two sample sizes on the same menus."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from math import comb
from statistics import median
from json import loads,dumps

from menu import menus,HERE,K,UNIT
from basis import choose,curve

SEGMENTS=((2,20),(20,50),(2,50))


def weighted(g):
    n=g.n
    mass=defaultdict(lambda:defaultdict(lambda:[0,0]))
    for a,i,j,w in g.buckets():
        v=mass[a][2+int(i!=a),w.bit_count()]
        v[0]+=1
        v[1]+=g.l[a]-g.l[j]
    ranks={}
    for k in K:
        table=[]
        for a in range(n-k+1):
            occurrences=comb(n-a-1,k-1)
            count=loss=0
            for (q,w),(v,b) in mass[a].items():
                count+=v*choose(w,k-q)
                loss+=b*choose(w,k-q)
            assert 0<=count<=occurrences
            table.append((occurrences,count,loss))
        ranks[k]=table
        assert sum(t[0] for t in table)==comb(n,k)
    return ranks


def all_table(rows,k):
    tally=defaultdict(Counter)
    for name,(g,rank) in rows.items():
        den=comb(g.n,k)
        for a,(total,count,loss) in enumerate(rank[k]):
            band='first' if a==0 else '2-5' if a<5 else '6-10' if a<10 else '11-20' if a<20 else (
                  '21-50' if a<50 else 'tail')
            quantile='top10' if a*10<g.n else 'mid' if a*2<g.n else 'low'
            for key in ('all',band,quantile):
                tally[key]['weight']+=F(total,den)
                tally[key]['error']+=F(count,den)
                tally[key]['loss']+=F(loss,den*UNIT)
    return {label:dict(selection=float(r['weight']/len(rows)),prob=float(r['error']/len(rows)),
                       given_miss=float(r['error']/tally['all']['error']),
                       conditional_rate=float(r['error']/r['weight']),
                       mean_loss=float(r['loss']/len(rows))) for label,r in tally.items()}


def changes(rows,first,last,safe):
    panel={}
    for field,label in ((1,'error'),(2,'loss')):
        delta=Counter()
        details=[]
        units=1 if field==1 else UNIT
        for name,(g,r) in rows.items():
            n=g.n
            before=F(sum(v[field] for v in r[first]),comb(n,first)*units)
            after=F(sum(v[field] for v in r[last]),comb(n,last)*units)
            mixture=F(0)
            for a,b in enumerate(r[last]):
                initial=r[first][a]
                if field==1:
                    assert b[field]*initial[0]>=initial[field]*b[0]
                mixture+=F(b[0]*initial[field],initial[0]*comb(n,last)*units)
            amount=after-before
            delta.update(before=before,after=after,net=amount,mix=mixture-before,conditional=after-mixture)
            if amount:
                delta['positive' if amount>0 else 'negative']+=1
                delta['up' if amount>0 else 'down']+=amount
            if safe[name]==1:
                delta['safe1']+=amount
                delta['safe1_second']+=(F(r[last][1][field],comb(n,last)*units)-
                                        F(r[first][1][field],comb(n,first)*units))
            details.append((amount,name,mixture-before,after-mixture))
        panel[label]={
           'means':{z:float(delta[z]/len(rows)) for z in ('before','after','net','mix','conditional','up','down')},
           'increases':delta['positive'],'decreases':delta['negative'],
           'safe1_share':float(delta['safe1']/delta['net']),
           'safe1_second_share':float(delta['safe1_second']/delta['net']),
           'tables':[[tag,float(x/delta['net']),float(y),float(z)] for x,tag,y,z in sorted(details,reverse=True)]}
    return panel


def run():
    basis=loads((HERE/'basis.json').read_bytes())
    rows={g.name:(g,weighted(g)) for g in menus() if g.n>=50}
    safe={s:r['safe'] for s,r in basis.items()}
    profile={str(k):all_table(rows,k) for k in K}
    transitions={f'{x}-{y}':changes(rows,x,y,safe) for x,y in SEGMENTS}
    upto=min(g.n for g,_ in rows.values())
    raw=[]
    for s,(g,r) in rows.items():
        y=basis[s]
        a,b=curve(g.n,{(q,w):(c,v) for q,w,c,v in y['series']})
        raw.append((g.n,a,b))
        for k in K:
            assert a[k]==sum(z[1] for z in r[k]) and b[k]==sum(z[2] for z in r[k])
    data=[]
    exact=[]
    for k in range(1,upto+1):
        p=sum(F(a[k],comb(n,k)) for n,a,b in raw)/len(raw)
        points=sum(F(b[k],comb(n,k)*UNIT) for n,a,b in raw)/len(raw)
        exact.append((p,points))
        data.append([k,float(p),float(points)])
    peak=max(range(upto),key=lambda x:exact[x][0])
    harm=max(range(upto),key=lambda x:exact[x][1])
    assert all(exact[harm][1]-v[1]>F(2,UNIT) for x,v in enumerate(exact) if x!=harm)
    return dict(ranks=profile,changes=transitions,common=data,peak=data[peak],loss_peak=data[harm],
                median_peak=median(basis[x]['peak'] for x in rows if basis[x]['peak']))


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
