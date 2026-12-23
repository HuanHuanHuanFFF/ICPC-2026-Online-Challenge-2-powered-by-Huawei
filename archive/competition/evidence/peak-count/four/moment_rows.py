"""Only rows for the two four-apex direction types ++++ and ++--."""
from collections import Counter
from itertools import product,combinations_with_replacement
from math import prod


# H_0,H_1,H_2,E_0,E_1,E_2,D,L.
rays=((-1,-1,-1,-1,-1,-1,0,0),(0,-1,-1,-1,0,0,0,1),
      (-1,0,0,0,0,0,0,1),(0,0,0,1,0,0,0,1))
level=(0,0,0,1,1,1,1,2)
group=(0,0,0,1,1,1,2,3)
point=(0,1,1,2,3,3,4,5)
marked=((0,3),(0,4),(1,2),(1,3),(1,4),(2,5),(3,5))
unmarked=((0,1),(0,2),(1,3))
arrows=((0,4),(0,6),(0,7),(3,7))


def rotate(x,r):
    return x if x>=6 else 3*(x//3)+(x-r)%3


def central(positive):
    options=list(product((0,3,6,7),repeat=2))+[(0,1),(0,4),(3,1),(3,4)]
    others=combinations_with_replacement(options,2)
    env=list(combinations_with_replacement(options,3)) if positive==4 else [
        (a,b,c) for b,c in others for a in options]
    for arc,tail in product(arrows,env):
        pair=tuple(zip(arc,*tail))
        if positive==4:
            if all(sum(level[x] for x in row)==3 for row in pair):
                yield pair
        elif all(level[z[0]]+level[z[1]]==level[z[2]]+level[z[3]] for z in pair):
            yield pair


class Four:
    def __init__(self,positive):
        assert positive in (2,4)
        self.positive=positive
        self.keys={}
        self.weights=Counter()
        self.arcs=set()
        for row in product(range(6),range(4),range(4),range(4)):
            a=self.index(row)
            self.weights[a]+=(1,2,1,2,1,1)[row[0]]*prod((3,3,1,1)[j] for j in row[1:])
            for pos in range(4):
                for i,j in (unmarked if pos else marked):
                    if row[pos]!=i:continue
                    b=self.index(row[:pos]+(j,)+row[pos+1:])
                    self.arcs.add((a,b) if pos<positive else (b,a))
        self.n=len(self.keys)
        self.m=8*self.n+4
        assert sum(self.weights.values())==4096

    def index(self,row):
        head=1 if self.positive==4 else 2
        key=tuple(row[:head])+tuple(sorted(row[head:]))
        return self.keys.setdefault(key,len(self.keys))

    def project(self,state,j,r):
        return self.index((point[rotate(state[j],r)],group[state[j^1]],
                           group[state[j^2]],group[state[j^3]]))

    def constant(self,t):
        return 8*self.n+t

    def ordinary(self,target):
        n=self.n
        for t in range(4):
            a=t*n
            c=self.constant(t)
            for i in range(n):
                yield {a+i:1,a+i+4*n:1,c:-1}
            for i,j in sorted(self.arcs):
                yield {a+i:1,a+i+4*n:1,a+j+4*n:-1}
            yield {c:target,**{a+i:-w for i,w in self.weights.items()}}

    def terms(self,pair):
        u,v=pair
        assert (u[0],v[0]) in arrows
        assert all(len(row)==4 and all(0<=a<=7 for a in row) for row in pair)
        for j in range(1,4):
            for r in range(3):
                for t,values in enumerate(rays):
                    delta=values[rotate(v[j],r)]-values[rotate(u[j],r)]
                    if j>=self.positive: delta=-delta
                    if delta:
                        yield (delta,t*self.n+self.project(u,j,r),t*self.n+self.project(v,j,r),self.constant(t))

    def moment(self,pair,flags):
        row=Counter()
        terms=list(self.terms(pair))
        assert len(terms)==len(flags)
        for (s,i,j,c),use in zip(terms,flags):
            assert use in "01"
            if s>0:
                if use=="1":
                    row[i]+=s
                    row[j]+=s
                    row[c]-=s
            else:
                row[i if use=="1" else j]+=s
        return row
