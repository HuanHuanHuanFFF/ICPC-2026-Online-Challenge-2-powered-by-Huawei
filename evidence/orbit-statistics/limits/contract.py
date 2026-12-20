"""Finite cap contractions for the given records. No candidate routes are produced."""

from collections import Counter,defaultdict
from functools import lru_cache
from fractions import Fraction as F
from itertools import combinations,product
from math import lcm,factorial

from ports import sector,split_at,kernel,scan
from response import one_color
from pieces import model,split


@lru_cache(maxsize=None)
def integer_kernel(r):
    entries=kernel(r)
    scale=lcm(*(x.denominator for x in entries.values()))
    return scale,{key:int(value*scale) for key,value in entries.items()}


def features(p,color,groups):
    # Counts are always on the original position circle. A fixed point of B
    # has the same marginal as a nontrivial partner for an odd color.
    same=defaultdict(list)
    arcs=defaultdict(list)
    for u,v in p.items():
        i,j=color[u],color[v]
        if i==j:
            same[i].append((u,v))
        else:
            arcs[i,j].append((u,v))
    marks=defaultdict(set)
    events=Counter()
    for i,j in combinations(range(len(groups)),2):
        for (u,v),(w,z) in product(arcs[i,j],arcs[j,i]):
            pair=[]
            for a,x,y in ((i,u,z),(j,v,w)):
                if len(groups[a])%2:
                    key=(a,-1,-1)
                elif x==y:
                    break
                else:
                    key=(a,min(x,y),max(x,y))
                pair.append(key)
            if len(pair)==2:
                events[tuple(pair)]+=1
                for key in pair:
                    marks[key[0]].add(key)
    return same,marks,events


class Probe:
    def __init__(self,color,same,marks,events):
        self.color,self.same,self.marks,self.events=color,same,marks,events
        self.memo={}

    def count(self,p):
        key=tuple(sorted(p.items()))
        if key not in self.memo:
            self.memo[key]=self.raw(p)
        return self.memo[key]

    def raw(self,p):
        color=self.color
        a,r=sector(p,color)
        if a is None:
            i=color[next(iter(p))]
            return one_color(p,self.same[i],self.marks[i])
        if not r:
            return (0,0,0,0),{}
        _,aa,bb=split_at(p,color,a)
        if r>5:
            from higher import terminal
            return terminal(self,p,a,r,aa,bb)
        left={cap:self.count(row) for cap,row in aa}
        right={cap:self.count(row) for cap,row in bb}
        left={x:y for x,y in left.items() if y[0][0]}
        right={x:y for x,y in right.items() if y[0][0]}
        if not left or not right:
            return (0,0,0,0),{}
        b={color[x] for x in p}-a
        links=[]
        for (x,y),weight in self.events.items():
            if x[0] in a and y[0] in b:
                links.append((x,y,weight))
            elif x[0] in b and y[0] in a:
                links.append((y,x,weight))
        scale,K=integer_kernel(r)
        total=[0]*4
        L,R=Counter(),Counter()
        for u,(x,s) in left.items():
            for v,(y,t) in right.items():
                w=K[u,v]
                total[0]+=w*x[0]*y[0]
                L[u]+=w*y[0]
                R[v]+=w*x[0]
                if links:
                    total[3]+=w*sum(z*s[i]*t[j] for i,j,z in links)
        tok=Counter()
        for table,coeff in ((left,L),(right,R)):
            for key,(x,s) in table.items():
                w=coeff[key]
                for k in (1,2,3):
                    total[k]+=w*x[k]
                for token,value in s.items():
                    tok[token]+=w*value
        assert all(x%scale==0 and x>=0 for x in (*total,*tok.values()))
        return tuple(x//scale for x in total),{i:x//scale for i,x in tok.items()}


def assess(row,cuts=5,budget=350,max_len=71,permit=None):
    p,s,c,g=model(row)
    pieces,links=split(p,s,c)
    same,marks,events=features(p,c,g)
    owner={}
    known={}
    unknown=set()
    counts=[F(0) for _ in range(3)]
    upper=[F(0) for _ in range(3)]
    prob=F(1)
    parts=[]
    for serial,(ids,block) in enumerate(pieces):
        for i in ids:
            owner[i]=serial
        leaves=set()
        seen={}
        complete=scan(block,c,cuts,seen,leaves,budget)
        if complete and max(map(len,leaves))>max_len:
            complete=False
        if not complete and permit:
            complete=permit(block,c)
        if complete:
            test=Probe(c,same,marks,events)
            (mass,one,two,cross),tok=test.count(block)
            den=1
            for i in ids:
                den*=factorial(len(g[i]))
            assert 0<mass<=den
            prob*=F(mass,den)
            counts[0]+=F(one,mass)
            counts[1]+=F(two,mass)
            counts[2]+=F(cross,mass)
            known.update({key:F(x,mass) for key,x in tok.items()})
            parts.append(dict(ids=ids,mass=str(mass),den=str(den),single=str(one),same=str(two),
                              cross=str(cross),leaves=len(leaves),nodes=len(seen)))
        else:
            unknown.update(ids)
            parts.append(dict(ids=ids,unresolved=True))
            for i in ids:
                m=len(g[i])
                e=len(same[i])
                if m%2:
                    counts[0]+=F(e,m)
                    for key in marks[i]:
                        known[key]=F(1,m)
                elif m==2:
                    for key in marks[i]:
                        known[key]=F(1)
                    assert not e
                else:
                    upper[0]+=F(2*e,m)
                if m==3:
                    counts[1]+=F(e*(e-1),6)
                else:
                    overlap=sum(c[p[y]]==i for x,y in same[i]) if not m%2 else 0
                    upper[1]+=F((e*(e-1)//2-overlap)*(1+(m%2==0)),m)
    for (x,y),w in events.items():
        if owner[x[0]]==owner[y[0]] and x[0] not in unknown:
            continue
        if x in known and y in known:
            counts[2]+=w*known[x]*known[y]
        else:
            upper[2]+=w*known.get(x,F(2,len(g[x[0]])))*known.get(y,F(2,len(g[y[0]])))
    return dict(parts=parts,cuts=links,mass_ratio=None if unknown else str(prob),
                certain=list(map(str,counts)),uncertainty=list(map(str,upper)),
                unresolved=sorted(unknown))
