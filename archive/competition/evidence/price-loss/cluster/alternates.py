"""Exact multiplicities of substitute price setters and active low-penalty rows."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from math import comb
from json import dumps,loads
from bisect import bisect_left,bisect_right
import gzip

from menu import menus,bits,HERE,K
from basis import choose
from clusters import Geometry


def intersection_sizes(rows,coverage):
    """Coefficients of 'all selected rows share some recorded label', preserving overlaps."""
    sets=defaultdict(int)
    for x in rows:
        for group in coverage[x]:
            sets[group]|=1<<x
    cases=Counter()
    for current in sorted(set(sets.values()),key=lambda x:(-x.bit_count(),x)):
        if any(prior&current==current for prior,v in cases.items() if v>0):
            continue
        for prior,v in list(cases.items()):
            piece=prior&current
            if piece:
                cases[piece]-=v
                if not cases[piece]:
                    del cases[piece]
        cases[current]+=1
    out=Counter()
    for mask,v in cases.items():
        out[mask.bit_count()]+=v
    return out


class Degree:
    def __init__(self,g,geom):
        self.group=geom.group
        self.g=g
        self.hvals=sorted(-x for x in g.h)
        self.hrank=[bisect_left(self.hvals,-x) for x in g.h]
        self.memo={}
        self.p=defaultdict(lambda:defaultdict(Counter))

    def marginal(self,mask):
        if mask in self.memo:
            return self.memo[mask]
        ids=list(bits(mask))
        comp=Counter(Counter(self.group[i] for i in ids).values())
        coarse=intersection_sizes(ids,self.g.roles)
        fine=intersection_sizes(ids,self.g.groups)
        low=sum(2*i>=self.g.n for i in ids)
        top=sum(10*self.hrank[i]<self.g.n for i in ids)
        self.memo[mask]=comp,coarse,fine,low,top
        return self.memo[mask]

    def add(self,side,q,m,mask):
        p=self.p[side]
        d=mask.bit_count()
        if not d:
            return
        z=m-d
        assert z>=0
        p['any'][q,m]+=1
        p['any'][q,z]-=1
        for s in range(1,min(d+1,6)):
            p['exact_'+str(s)][q+s,z]+=comb(d,s)
        p['sum'][q+1,m-1]+=d
        comp,roles,sub,low,top=self.marginal(mask)
        for count,mult in comp.items():
            p['sum_components'][q,m]+=mult
            p['sum_components'][q,m-count]-=mult
        for name,counts in (('one_component',comp),('one_role',roles),('one_group',sub)):
            for count,weight in counts.items():
                p[name][q,z+count]+=weight
                p[name][q,z]-=weight
        for name,num in (('true_bottom_half',low),('gain_top_decile',top)):
            p['any_'+name][q,m]+=1
            p['any_'+name][q,m-num]-=1
            p['all_'+name][q,z+num]+=1
            p['all_'+name][q,z]-=1

    def results(self,k):
        data={}
        for label in ('donors','low','low_pair_only'):
            item=Counter(any=0,exact_1=0)
            for stat,terms in self.p[label].items():
                item[stat]=sum(mult*choose(m,k-q) for (q,m),mult in terms.items())
                assert item[stat]>=0
            item['six_or_more']=item['any']-sum(item['exact_'+str(s)] for s in range(1,6))
            assert item['six_or_more']>=0
            assert item['exact_1']<=item['one_component']<=item['any']
            assert item['exact_1']<=item['one_group']<=item['one_role']<=item['any']
            data[label]=dict(item)
        return data


def table(g,ref):
    geom=Geometry(g)
    stats=Degree(g,geom)
    h,t,n=g.h,g.d,g.n
    h_order=sorted(range(n),key=lambda i:(h[i],-i))
    heights=sorted(h)
    lower=[0]*(n+1)
    before=[0]*n
    for j,x in enumerate(h_order):
        before[x]=lower[j]
        lower[j+1]=before[x]|(1<<x)
    for a in range(n):
        weaker=lower[-1]&(-1<<(a+1))
        top=max(h[a:])
        pairs=sorted(((h[a]-h[b])*g.b//(t[a]-t[b]),b)
                     for b in range(a+1,n) if t[b]<t[a] and
                     (h[a]-h[b])*g.b<top*(t[a]-t[b]))
        if not pairs:
            continue
        ladder=[v for v,b in pairs]
        cut=[0]
        for price,b in pairs:
            cut.append(cut[-1]|(1<<b))
            if price>=h[a]:
                free=weaker&~cut[-1]
                donors=free&~lower[bisect_right(heights,price)]
                stats.add('donors',2,free.bit_count(),donors)
        alone=cut[bisect_left(ladder,h[a])]
        for i in bits(weaker&~lower[bisect_right(heights,h[a])]|1<<a):
            live=cut[bisect_left(ladder,h[i])]
            if not live:
                continue
            pool=before[i]&weaker
            assert live&pool==live
            q=1+int(i!=a)
            stats.add('low',q,pool.bit_count(),live)
            stats.add('low_pair_only',q,(pool&~alone).bit_count(),live&~alone)
    out={}
    for k in K:
        actual=stats.results(k)
        orig=ref[str(k)]['events']
        for side,name1,name2 in [('donors','no_single','high'),('low','error','low'),
                                 ('low_pair_only','no_single',None)]:
            assert actual[side]['any']==orig.get(name1,[0])[0]
            if name2:
                assert actual[side]['exact_1']==orig.get(name2,[0])[0]
        out[str(k)]=dict(den=comb(n,k),data=actual)
    return out


def aggregate(data):
    out={}
    for k in map(str,K):
        sides={}
        for side in ('low','low_pair_only','donors'):
            acc=Counter()
            for counts in data.values():
                row=counts[k]
                for name,value in row['data'][side].items():
                    acc[name]+=F(value,row['den'])
            if acc['any']:
                sides[side]=dict(prob=float(acc['any']/len(data)),
                                 share={name:float(value/acc['any']) for name,value in acc.items()})
        out[k]=sides
    return out


def run():
    ref=loads(gzip.decompress((HERE/'pivots.json.gz').read_bytes()))
    raw={g.name:table(g,ref[g.name]) for g in menus(edges=True) if g.n>=50}
    return aggregate(raw),raw


if __name__=='__main__':
    summary,raw=run()
    (HERE/'alternates.json.gz').write_bytes(gzip.compress(dumps(raw,separators=(',',':')).encode(),mtime=0))
    print(dumps(summary,indent=2))
