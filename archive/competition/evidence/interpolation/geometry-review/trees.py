"""Physical checks of the fixed ternary experiments. No path search."""
from collections import Counter
from fractions import Fraction as F
from itertools import product
from math import exp
from random import Random


def names(h):
    return list(product(range(3), repeat=h))


def show(v,h):
    yield v
    if len(v)<h:
        for i in range(3):
            yield from show(v+(i,),h)
    yield v


class Panel:
    """Fixed full input in memory. S measured in tenths, R in thousandths."""
    def __init__(self,h,signs):
        slots=list(show((),h))
        order=list(dict.fromkeys(slots))
        self.id={v:i for i,v in enumerate(order)}
        self.n=n=len(slots)
        self.h,self.signs=h,signs
        assert n<=500 and n==3**(h+1)-1
        self.groups={v:[] for v in order}
        self.out=[0]*n
        for i,v in enumerate(slots): self.groups[v].append(i)
        self.windows=[None]*n
        self.S,self.R={},{}
        self.base=[None]*n
        for v,pair in self.groups.items():
            a,b=pair
            first=2*self.id[v]
            self.base[a],self.base[b]=first,first+1
            self.windows[first]=self.windows[first+1]=(a,b)
            if v in signs:
                self.out[first+int(signs[v][2]<0)]=1
        def setarc(i,j,s,e):
            assert i!=j and (i,j) not in self.S and 0<=s<=1000 and 0<=e<=1000
            self.S[i,j],self.R[i,j]=s,e
        for i,(v,w) in enumerate(zip(slots,slots[1:])):
            a,b=self.base[i:i+2]
            if v==w:
                g,e,_=signs[v]
                setarc(a,b,500*(1-g),500*(1+e))
                setarc(b,a,500*(1+g),500*(1-e))
            else:
                for u in (0,1): setarc(a^u,b^u,1000,0)
        # Missing off-diagonal arcs have S=100(1-delta), R=delta.
        self.bounds=[self.invoice(self.base,0),self.invoice([x^1 for x in self.base],0)]
        self.budget=max(row[0] for row in self.bounds)
        assert 800000<=self.budget<=10**15

    def invoice(self,path,loss):
        assert len(path)==len(set(path))==self.n and min(path)==0 and max(path)<self.n
        cash,tokens,g,e=0,100000,0,0
        for k,x in enumerate(path):
            a,b=self.windows[x]
            assert a<=k<=b
            cash+=tokens+self.out[x]
            tokens+=self.out[x]
            if k:
                edge=path[k-1],x
                g+=self.S.get(edge,1000-loss)
                e+=self.R.get(edge,loss)
        return cash,g,e

    def score(self,row):
        c,g,e=row
        return 100*(self.n+g/10)/(self.n+100*(self.n-1))*exp(-c/self.budget-e/500000)

    def chord(self,row):
        low,high=0,1
        for i,sign in enumerate((-1,1,-1)):
            a,b=[z[i]*sign for z in self.bounds]
            y=row[i]*sign
            if a==b and y<a: return False
            if a<b: high=min(high,F(y-a,b-a))
            if a>b: low=max(low,F(y-a,b-a))
        return low<=high

    def verify(self,route,loss,promised,require_endpoint=True):
        assert set(route)==set(self.groups) and len(route)==len(self.groups)
        low=min(map(self.score,self.bounds))
        path=self.base.copy()
        floor=low
        hard,dominates=True,True
        for v in route:
            a,b=self.groups[v]
            path[a],path[b]=path[b],path[a]
            row=self.invoice(path,loss)
            hard &= row[0]<=self.budget
            witness=any(row[0]<=c and row[1]>=s and row[2]<=r
                        for c,s,r in self.bounds)
            dominates &= witness
            if promised and not witness: assert self.chord(row)
            floor=min(floor,self.score(row) if hard else 0)
        assert path==[x^1 for x in self.base]
        if promised:
            assert hard and (dominates or not require_endpoint) and floor>=low-1e-12
        return hard,dominates,floor>=low-1e-12

    def first_step(self):
        for i,endpoint in enumerate(self.bounds):
            path=[x^i for x in self.base]
            for a,b in self.groups.values():
                path[a],path[b]=path[b],path[a]
                row=self.invoice(path,501)
                assert self.score(row)<self.score(endpoint)
                path[a],path[b]=path[b],path[a]


def alignment(leaf):
    h=len(next(iter(leaf)))
    if h==0: return []
    fixed,free={},[]
    for v in names(h-1):
        a,c=leaf[v+(0,)],leaf[v+(2,)]
        if a==c: fixed[v]=a
        else: free.append(v)
    count=Counter(fixed.values())
    for v in free:
        fixed[v]=int(count[1]<count[0])
        count[fixed[v]]+=1
    return ([v for v in fixed if fixed[v]]+alignment(fixed)+
            [v for v in fixed if not fixed[v]])


def change(row):
    return sum(x!=y for x,y in zip(row,row[1:]))


def inner(leaf):
    h=len(next(iter(leaf)))
    def visit(v):
        if len(v)==h-1:
            bits=[leaf[v+(i,)] for i in range(3)]
            return change([0]+bits+[0]),change([1]+bits+[1]),[v]
        children=[visit(v+(i,)) for i in range(3)]
        after=sorted(range(3),key=lambda i: children[i][1]-children[i][0])
        a,b,c=(children[i][2] for i in after)
        path=a+[v]+b+c if abs(after[0]-after[1])==2 else a+b+[v]+c
        return sum(t[0] for t in children),sum(t[1] for t in children),path
    return visit(())


def side(groups,loss):
    own,others=[],[[],[],[]]
    for v,vector in groups.items():
        if min(vector)>0: own.append(v)
        else: others[vector.index(-1)].append(v)
    m=max(map(len,others))
    c=sum(len(x)==m for x in others)
    valid=(m==0 or ((1000-2*loss)*(len(own)+1)>=2000 and
                     (1000-2*loss)*(len(groups)-c+1)>=2000*m))
    order=own+[x[i] for i in range(m) for x in others if i<len(x)]
    return order,valid,len(groups)-2*m


def majority(signs,loss):
    bits={v:int(sum(t)>0) for v,t in signs.items()}
    u,s,v=side({x:t for x,t in signs.items() if bits[x]},loss)
    d,r,w=side({x:tuple(-y for y in t) for x,t in signs.items() if not bits[x]},loss)
    b0,b1,middle=inner(bits)
    h=len(next(iter(bits)))
    cap=loss*(max(b0,b1)+2*(h-1))
    return u+middle+d[::-1],s and r and 1000*min(v,w)>=cap


def anchor(signs,loss):
    groups={t:[] for t in product((-1,1),repeat=3)}
    for v,t in signs.items(): groups[t].append(v)
    p=groups.pop((1,1,1))
    q=groups.pop((-1,-1,-1))
    centers=sorted((F(2*i+1,len(row)),v) for row in groups.values() for i,v in enumerate(row))
    seq=p+[v for _,v in centers]+q
    k=len(seq)//2
    green=set(seq[:k])
    _,_,middle=inner({v:int(v in green) for v in seq})
    h=len(seq[0])
    condition=1000*(min(len(p),len(q))-3)>=loss*(len(seq)+4*(h-1)+1)
    return seq[:k]+middle+seq[k:],condition


def aligned(h,seq):
    leaf=dict(zip(names(h),seq))
    signs={v: ((1,1,1) if x else (-1,-1,-1)) for v,x in leaf.items()}
    panel=Panel(h,signs)
    left=[v for v in leaf if leaf[v]]
    right=[v for v in leaf if not leaf[v]]
    mid=alignment(leaf)
    state=leaf.copy()
    for v in list(panel.groups):
        if v not in leaf: state[v]=0
    slots=list(show((),h))
    for v in mid:
        state[v]=1
        assert change([state[v] for v in slots])<=2*max(len(left),len(right))
    panel.verify(left+mid+right,500,True)


def run():
    rng=Random(534981)
    for h in [1,2,3,4]:
        if h<3:
            cases=list(product((0,1),repeat=3**h))
        else:
            cases=[[rng.randrange(2) for _ in names(h)] for _ in range(12)]
            cases+=[list(row)*3**(h-1) for row in product((0,1),repeat=3)]
            cases+=[[i%2 for i in range(3**h)]]
        for row in cases: aligned(h,row)
        print(f"h={h} aligned verified={len(cases)} bad seam count and endpoint domination OK")
    stats=Counter()
    for sample in range(32):
        signs={v:tuple(rng.choice((-1,1)) for j in range(3)) for v in names(4)}
        panel=Panel(4,signs)
        if sample<3: panel.first_step()
        for fn,loss in [(anchor,20),(majority,20),(majority,100),(majority,200),(majority,500)]:
            route,ok=fn(signs,loss)
            hard,componentwise,score=panel.verify(route,loss,ok,fn!=anchor)
            for tag,passed in [("criterion",ok),("hard",hard),("componentwise",componentwise),("score",score)]:
                stats[fn.__name__,loss,tag]+=int(passed)
    for (name,loss,tag),value in sorted(stats.items()):
        print(f"h=4 {name} loss={loss}/1000 {tag}={value}/32")
    print("seed=534981, both endpoint one-step failures at loss=501/1000 verified on 3 panels")


if __name__=="__main__":
    run()
