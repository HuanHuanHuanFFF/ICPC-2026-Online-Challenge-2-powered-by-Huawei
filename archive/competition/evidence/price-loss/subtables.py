"""Exact fixed-size counterfactuals on the 130 recorded menus, using rank counts."""
from collections import Counter,defaultdict
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
import json
from math import comb
from pathlib import Path
import gzip

from bounds import nexp,scale,show
from parents import FILE,SHA,BASE

widths=[2,3,5,10,20,50]
unit=10**30


def replay(table):
    entries=table['readings']
    names=sorted(entries)
    n=len(names)
    U=table['Q']+100000*(table['n']-1)
    h=[table['Q']+entries[z]['g'] for z in names]
    B=table['B']*500000
    t=[entries[z]['C']*500000+entries[z]['r']*table['B'] for z in names]
    values=[scale(F(100*x,U),nexp(F(y,B))) for x,y in zip(h,t)]
    lo=[a*unit//1 for a,b in values]
    hi=[-(-b*unit//1) for a,b in values]
    perm=sorted(range(n),key=lambda i:(lo[i],i))
    for i,j in zip(perm,perm[1:]):
        assert (h[i],t[i])==(h[j],t[j]) or hi[i]<lo[j]
    # Resolve true ties by named index, and linear ties by true score first.
    rank={v:i for i,v in enumerate(perm)}
    low=[0]*n
    high=[0]*n
    agree=[0]*n
    law=[0]*n
    for i,u in enumerate(perm):
        low[i]+=lo[u]
        high[i]+=hi[u]
    initial=[x*B for x in h]
    total=0
    for p in sorted(set(h)):
        smaller=[]
        tied=[]
        for i,u in enumerate(h):
            if u>p:continue
            key=(initial[i]-p*t[i],rank[i],i)
            if u<p:smaller.append(key)
            else:tied.append(key)
        total+=len(smaller)+len(tied)
        # Order all eligible rows. Subtract menus whose max was below p.
        for signs,items in ((1,tied+smaller),(-1,smaller)):
            mask=0
            for j,(v,r,i) in enumerate(sorted(items)):
                low[j]-=signs*hi[i]
                high[j]-=signs*lo[i]
                law[j]+=signs
                both=(mask & ((1<<r)-1)).bit_count()
                agree[both]+=signs
                mask|=1<<r
    assert law==[1]*n
    order=sorted(set([1,n,max(1,n-1)]+[k for k in widths if k<=n]))
    if n<=10:
        order=list(range(1,n+1))
    stats={}
    for k in order:
        count=comb(n,k)
        rows=[comb(i,k-1) for i in range(n)]
        ok=sum(a*b for a,b in zip(agree,rows))
        loss=count-ok
        a=sum(a*b for a,b in zip(low,rows))
        b=sum(a*b for a,b in zip(high,rows))
        assert 0<=loss<=count
        assert a>=-2*count and b-a<=4*count
        if not loss:
            assert a<=0<=b
            a=b=0
        if n<=10 or k==n-1:
            direct=[0,0,0]
            for z in combinations(range(n),k):
                p=max(h[i] for i in z)
                real=max(z,key=rank.get)
                w=max(z,key=lambda i:(initial[i]-p*t[i],rank[i]))
                direct[0]+=int(real!=w)
                if real!=w:
                    assert h[real]>h[w] and t[real]>t[w]
                direct[1]+=lo[real]-hi[w]
                direct[2]+=hi[real]-lo[w]
            assert direct[0]==loss and direct[1]<=a<=b<=direct[2]
        stats[k]=(count,loss,F(max(0,a),unit*count),F(b,unit*count))
    assert stats[1][1]==0 and stats[n][1]==0
    certificate=sha256(json.dumps([low,high,agree]).encode()).hexdigest()
    return n,stats,certificate


def result():
    groups=json.loads(gzip.decompress(FILE.read_bytes()))['graphs']
    cross={}
    cases={}
    for name,v in sorted(groups.items()):
        n,record,tag=replay(v)
        cross[name]=(n,record)
        cases[name]={'n':n,'rank_hash':tag,'fixed_size':{str(k):[p,q,*show(a,b,18)] for k,(p,q,a,b) in record.items()}}
    def joint(k,minimum):
        items={}
        for name,(n,record) in cross.items():
            count=n-1 if k=='drop' else n if k=='full' else k
            if n<minimum or count not in record:continue
            items[name]=record[count]
        size=len(items)
        p=sum(F(l,c) for c,l,_,_ in items.values())/size
        a=sum(u for _,_,u,_ in items.values())/size
        b=sum(u for _,_,_,u in items.values())/size
        peak=max(items,key=lambda key:items[key][2])
        c,l,u,v=items[peak]
        return {'menus':size,'any_loss':sum(l>0 for _,l,_,_ in items.values()),
                'mean_prob':show(p,p,14),'mean_loss':show(a,b,17),
                'max_mean':[peak,*show(u,v,17)]}
    return {'source':SHA,'overall':{str(k):joint(k,2) for k in widths+['drop','full']},
            'at_least_50':{str(k):joint(k,50) for k in widths+['drop','full']},'proofs':cases}


if __name__=='__main__':
    print(json.dumps(result(),indent=2))
