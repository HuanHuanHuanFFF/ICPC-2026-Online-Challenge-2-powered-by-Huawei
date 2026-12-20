"""Cut the first incorrect suffix at a change of price or at the linear winner."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from itertools import combinations
from json import dumps,loads
from math import comb
import gzip

from menu import HERE,K,menus,bits
from basis import truth,choose,curve
from verify import subset,inspect_truth


def direct(g,L):
    a,_,j=inspect_truth(g,L)
    if a==j:
        return None
    price=max(g.h[x] for x in L)
    i=max(x for x in L if g.h[x]==price)
    assert i!=j
    end=L.index(i) if i<j else L.index(j)-1
    distance=0
    for b in range(len(L)):
        a1,i1,j1=inspect_truth(g,L[b:])
        if j!=j1 or g.h[i1]!=price or a1==j1:
            break
        distance+=1
    assert distance==end+1
    x=L[end]
    if i<j:
        assert x==i and truth(g,(i,j))[2]==j
        kind='price_last'
    elif truth(g,(x,j))[2]==j:
        kind='adjacent_single'
    else:
        kind='adjacent_triple'
        assert truth(g,(x,j,i))[2]==j
        assert all(u==v for u,_,v in (truth(g,pair) for pair in combinations((x,j,i),2)))
    if i>j:
        assert inspect_truth(g,L[end+1:])[2]==j
    return distance,kind,x,j


def classify(result):
    d,kind,x,j=result
    stats=Counter(all=1,sum_length=d)
    stats['length_'+(str(d) if d<3 else '3plus')]+=1
    stats[kind]+=1
    if x+1==j:
        stats['full_neighbors']+=1
        stats[kind+'_full_neighbors']+=1
    return stats


def sharp(g):
    if g.n<6:
        return
    for a,i,j,w in g.buckets():
        if a==0 or i<=j or w.bit_count()<2 or truth(g,(a,j))[2]!=a:
            continue
        for x,y in combinations(list(bits(w))[:6],2):
            L=tuple(sorted((0,a,i,j,x,y)))
            failures=[]
            for k in range(1,7):
                errors=[]
                for choice in combinations(L,k):
                    z,_,winner=truth(g,choice)
                    if z!=winner:
                        errors.append([v+1 for v in choice])
                failures.append(errors)
                if len(errors)!=[0,0,1,2,1,0][k-1]:
                    break
            else:
                assert all(a+1 in t and i+1 in t and j+1 in t and 1 not in t for f in failures for t in f)
                return dict(name=g.name,rows=[dict(rank=v+1,sha=g.ids[v],h=g.h[v],d=g.d[v]) for v in L],
                            b=g.b,roles=[a+1,i+1,j+1],failures=failures)


def span(g):
    singles=g.low()
    count=0
    first=None
    for a,losses in enumerate(singles):
        for j in bits(losses):
            for x in range(a+1,j):
                if losses>>x&1 or singles[x]>>j&1:
                    continue
                assert g.h[a]>g.h[x]>g.h[j] and g.d[a]>g.d[x]>g.d[j]
                assert truth(g,(a,x,j))[2]==j
                assert truth(g,(a,x))[2]==a and truth(g,(x,j))[2]==x
                assert truth(g,(a,j))[2]==j
                count+=1
                if first is None:
                    first=dict(name=g.name,b=g.b,rows=[dict(rank=u+1,sha=g.ids[u],h=g.h[u],d=g.d[u])
                                                        for u in (a,x,j)])
    return count,first


def sequence(g,ks):
    period=Counter()
    terminal=defaultdict(Counter)
    low=g.low()
    for a,i,j,w in g.buckets(last=True):
        q=2+int(i!=a)
        t=w.bit_count()
        before=w&((1<<min(i,j))-1)
        m=before.bit_count()
        base=1+int(a<i<j)
        period[q,t,m,base]+=1

        def add(x,label,q,t):
            terminal[label][q,t]+=1
            if x==j-1:
                terminal['full_neighbors'][q,t]+=1
                terminal[label+'_full_neighbors'][q,t]+=1

        if i<j:
            add(i,'price_last',q,t)
        else:
            assert q==3
            def kind(x):
                return 'adjacent_single' if low[x]>>j&1 else 'adjacent_triple'
            add(a,kind(a),q,t-m)
            allowed=t-m
            for x in bits(before):
                add(x,kind(x),q+1,allowed)
                allowed+=1
    data={}
    for k in ks:
        tally=Counter()
        for (q,t,m,base),x in period.items():
            count=choose(t,k-q)
            tail=choose(t-1,k-q-1)
            tally['all']+=x*count
            tally['sum_length']+=x*(base*count+m*tail)
            for length in (1,2):
                s=length-base
                tally['length_'+str(length)]+=x*choose(m,s)*choose(t-m,k-q-s)
        tally['length_3plus']=tally['all']-tally['length_1']-tally['length_2']
        for label,terms in terminal.items():
            tally[label]+=sum(x*choose(t,k-q) for (q,t),x in terms.items())
        assert tally['all']==sum(tally[label] for label in ('price_last','adjacent_single','adjacent_triple'))
        assert min(tally.values())>=0
        data[str(k)]=dict(den=comb(g.n,k),counts=tally)
    return data


def run():
    history=loads((HERE/'basis.json').read_bytes())
    highlights=loads((HERE/'shape.json').read_bytes())['tables']
    witnesses=[]
    summaries={}
    spans={}
    first=None
    tallies=Counter()
    audited=Counter()
    for g in menus(edges=True):
        name=g.name
        amount,case=span(g)
        spans[name]=amount
        if first is None:
            first=case
        for a in range(g.n):
            trial=direct(g,tuple(range(a,g.n)))
            if trial:
                tallies.update(classify(trial))
        info=history[name]
        if not witnesses:
            witness=sharp(g)
            if witness:
                witnesses.append(witness)
        small=subset(g,highlights[name])
        results=sequence(small,range(1,small.n+1))
        for k in range(1,small.n+1):
            actual=Counter()
            for L in combinations(range(small.n),k):
                audited['subsets']+=1
                trial=direct(small,L)
                if trial:
                    actual.update(classify(trial))
                    audited['errors']+=1
            assert actual==results[str(k)]['counts']
        if g.n>=50:
            summaries[name]=sequence(g,K)
            c,_=curve(g.n,{(q,w):(v,t) for q,w,v,t in info['series']})
            for k in K:
                assert c[k]==summaries[name][str(k)]['counts']['all']
    assert tallies['all']==sum(y['vulnerable'] for y in history.values())
    large={}
    for k in map(str,K):
        totals=Counter()
        for item in summaries.values():
            totals.update({key:F(value,item[k]['den']) for key,value in item[k]['counts'].items()})
        large[k]={key:float(value/totals['all']) for key,value in totals.items()}
    pair_span=dict(total=sum(spans.values()),first=first,tables=spans)
    return dict(sharp=witnesses,full_suffix=tallies,pair_span=pair_span,verified=audited,conditional=large),summaries


if __name__=='__main__':
    summary,raw=run()
    (HERE/'consecutive.json.gz').write_bytes(gzip.compress(dumps(raw,separators=(',',':')).encode(),mtime=0))
    print(dumps(summary,indent=2))
