"""Exact attribution under uniformly sampled distinct historical words."""

from bisect import bisect_left
from collections import defaultdict
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
from json import loads,dumps
from math import comb
import gzip

from basis import choose
from menu import HERE,K,UNIT,menus
from clusters import Geometry


def band(rank,n):
    return 'top' if 10*rank<n else 'mid' if 2*rank<n else 'low'


def ordinal(rank):
    for r in (1,5,10,20,50):
        if rank<r:
            return str(r)
    return 'tail'


def collect(g,ref):
    n=g.n
    geometry=Geometry(g)
    h_sorted=sorted(-x for x in g.h)
    quality=[bisect_left(h_sorted,-x) for x in g.h]
    low=g.low()
    ranks=sorted(range(n),key=lambda x:(g.h[x],-x))
    higher=[0]*n
    used=0
    for x in reversed(ranks):
        higher[x]=used
        used|=1<<x
    table=defaultdict(lambda:defaultdict(lambda:[0,0]))
    ptr=sha256()
    for a,i,j,free in g.buckets():
        ptr.update(f'{a} {i} {j} {free:x}\n'.encode())
        q=2+(i!=a)
        w=free.bit_count()
        r=n-w-q
        gap=g.l[a]-g.l[j]
        assert gap>0 and r>=a
        h_lift=not low[a]>>j&1
        if h_lift:
            assert i!=a
        price_set= (higher[i]&(-1<<(a+1))).bit_count()
        linear=r-a-price_set
        assert linear>=0
        labels=['all',f'q{q}','without_lift' if not h_lift else 'returned_requires_lift',
                'a_'+ordinal(a),'a_band_'+band(a,n),'i_band_'+band(i,n),
                'j_band_'+band(j,n),'iq_'+band(quality[i],n),'jq_'+band(quality[j],n),
                'j_after_'+ordinal(j-a-1),
                'veto_'+ordinal(r-1)]
        if a+1 <=5 and r<=5:
            labels.append('small_veto_head')
        if 10*quality[i]<n and 10*quality[j]<n:
            labels.append('high_gain_i_and_j')
        if 10*quality[i]<n and 2*quality[j]<n:
            labels.append('high_gain_i_upper_j')
        if len({a,i,j})==3 and j<i and h_lift:
            labels.append('clean_triple')
        if i!=a and i<j:
            labels.append('price_beats_j_true_only')
        if i!=a and j<i:
            labels.append('price_weaker_than_j')
        if 10*a<n and 10*i<n and 10*j<n:
            labels.append('all_top_decile')
        if 2*a<n and 2*i<n and 2*j<n:
            labels.append('all_top_half')
        if len(g.roles[a]&g.roles[i]&g.roles[j]):
            labels.append('role_shared')
        if len(g.groups[a]&g.groups[i]&g.groups[j]):
            labels.append('family_shared')
        if len(g.roles[a]&g.roles[j]):
            labels.append('role_aj')
        if len(g.roles[i]&g.roles[j]):
            labels.append('role_ij')
        tied_roles=(a,i,j) if q==3 else (a,j)
        distances=[geometry.d[x][y] for x,y in combinations(tied_roles,2)]
        cnt=geometry.group
        cuts=geometry.cut
        if min(distances)<=cuts['5pct']:
            labels.append('near_any')
        if max(distances)<=cuts['5pct']:
            labels.append('near_all')
        if min(distances)<=cuts['10pct']:
            labels.append('near10_any')
        if geometry.d[a][j]<=cuts['5pct']:
            labels.append('near_aj')
        if len({cnt[x] for x in tied_roles})<q:
            labels.append('shared_component')
        if cnt[a]==cnt[i]==cnt[j]:
            labels.append('all_one_component')
        if all(g.frequency[x]==1 for x in tied_roles):
            labels.append('unrepeated')
        if 2<=(q*(n+1))//(q+r)<=20:
            labels.append('mode_to_20')
        if (q*(n+1))//(q+r)>50:
            labels.append('mode_after_50')
        for key in labels:
            val=table[key][q,w]
            val[0]+=1
            val[1]+=gap
        for key,v in (('true_veto_total',a),('price_veto_total',price_set),('linear_veto_total',linear),
                      ('rank_i_total',i+1),('rank_j_total',j+1),('rank_a_total',a+1)):
            item=table[key][q,w]
            item[0]+=v
            item[1]+=v*gap
        if h_lift:
            fresh=w-(low[a]&free).bit_count()
            val=table['lift_necessary'][q,fresh]
            val[0]+=1
            val[1]+=gap
            if i>j:
                val=table['lift_necessary_clean'][q,fresh]
                val[0]+=1
                val[1]+=gap
    assert ptr.hexdigest()==ref['bucket_sha']
    out={}
    for k in K:
        if k>n:
            continue
        vals={}
        for label,t in table.items():
            hit=total=0
            for (q,w),(x,y) in t.items():
                c=choose(w,k-q)
                hit+=x*c
                total+=y*c
            if hit:
                vals[label]=[hit,total]
        verify=[sum(choose(w,k-q)*arr[i] for q,w,*arr in ref['series']) for i in (0,1)]
        assert vals.get('all',[0,0])==verify
        out[str(k)]=vals
    return dict(n=n,zero=g.zero,kind=g.kind,geometry=geometry.describe(),values=out)


def panel(data,names):
    output={}
    for k in K:
        totals=defaultdict(lambda:[F(0),F(0)])
        for name in names:
            d=data[name]
            div=comb(d['n'],k)
            for key,(a,b) in d['values'][str(k)].items():
                totals[key][0]+=F(a,div)
                totals[key][1]+=F(b,div*UNIT)
        output[str(k)]={t:[float(x/len(names)),float(y/len(names))] for t,(x,y) in totals.items()}
    return output


def report():
    prior=loads((HERE/'basis.json').read_bytes())
    data={g.name:collect(g,prior[g.name]) for g in menus(edges=True) if g.n>=50}
    names=list(data)
    groups={'all':names,'zero':[x for x in names if data[x]['zero']]}
    groups.update({s:[x for x in names if data[x]['kind']==s] for s in sorted({r['kind'] for r in data.values()})})
    groups.update({f'safe_{k}': [x for x in names if prior[x]['safe'] is not None
                   and lo<=prior[x]['safe']<=hi] for k,lo,hi in [('1',1,1),('2_5',2,5),('6_10',6,10),('11+',11,10**6)]})
    groups['without_safe1']=[x for x in names if prior[x]['safe']!=1]
    summary={k:dict(n=len(v),members=v,means=panel(data,v)) for k,v in groups.items() if v}
    return summary,data


if __name__=='__main__':
    summary,data=report()
    (HERE/'profiles.json.gz').write_bytes(gzip.compress(dumps(data,separators=(',',':')).encode(),mtime=0))
    print(dumps(summary,separators=(',',':')))
