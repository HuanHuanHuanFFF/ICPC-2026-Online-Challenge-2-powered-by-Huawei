"""Explicit 500-agent fixtures for the seam-count statements."""
from fractions import Fraction as F
from pathlib import Path
import argparse
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from fixtures import stream

M = 10**15
N = 500000


class Instance:
    def __init__(self):
        self.agents = {i: [0,0,1,1] for i in range(1,501)}
        self.windows = {i: (i-(i%2==0),i+i%2) for i in range(1,501)}
        self.budget = M
        self.edges = {}
        self.pad = []

    def set_edge(self,a,b,g,r):
        assert (a,b) not in self.edges
        self.edges[a,b] = [g,r]

    def block(self,i,old,new,pad=False):
        a,b = 2*i+1,2*i+2
        self.set_edge(a,b,*old)
        self.set_edge(b,a,*new)
        if pad:
            self.pad.append([(a,b),(b,a)])

    def contact(self,i,fn,pad=False):
        keys = []
        for left in (0,1):
            for right in (0,1):
                a,b = 2*i+2-left,2*i+3+right
                self.set_edge(a,b,*fn(left,right))
                keys.append((a,b))
        if pad:
            self.pad.append(keys)

    def common_gain(self,amount):
        for keys in self.pad:
            v = min(amount,100000-max(self.edges[key][0] for key in keys))
            for key in keys:
                self.edges[key][0] += v
            amount -= v
        assert amount == 0

    def data(self):
        return 500,self.budget,self.agents,self.edges,self.windows


def one(s):
    assert 1<=s<=247
    ins = Instance()
    ins.budget = 18224735
    for a,o,p in [(495,895,10000),(497,50000,179)]:
        ins.agents[a][1], ins.agents[a+1][2] = o,p
    for i in range(250):
        if i in (247,248):
            ins.block(i,(100000,1000),(0,0))
        else:
            ins.block(i,(0,0),(905,755),True)
    ins.contact(246,lambda a,b:(100000*(1-b),1000*(1-b)))
    ins.contact(247,lambda a,b:(100000*((a+b)==0),1000*(a*b==0)))
    ins.contact(248,lambda a,b:(100000*(1-a),1000*(1-a)))
    for i in range(246):
        ins.contact(i,lambda a,b:(0,int(i<s-1 and a!=b)))
    ins.common_gain(98887)
    return ins.data()


def concentrated(s):
    """One contiguous run of negative changes, all other changes positive."""
    t = s+1
    assert 22 <= t <= 125
    m = 250-t
    X = 46500 if t<=31 else 43500 if t<=52 else 35000
    if t == 125:
        r,D,H,bias = 1640,33000,910,29
    elif t<=31:
        r = 975*t//m
        v = F(1950*t-(m-1)*r,N)
        J = (N*sum(v**j/j for j in range(2,7))).__floor__()
        H = 950+2*((J+2*t-1)//(2*t))
        D,bias = 1950*(X//500)-100000, (H-950)*t-J
    else:
        r = (1850*t-29500)//m
        delta = F(1850*t-m*r,N)
        J = (N*sum(delta**j/j for j in range(2,6))+F(19,20)*delta*r).__floor__()
        D,H = 1850*(X//500)-100000,850+2*((530+t-1)//t)
        bias = (H-850)*t-J
    ins = Instance()
    L,R = m//2,m//2+t
    for i in range(L,R):
        ins.block(i,(D,1000-bias*(i==L)),(0,0),True)
    for i in range(L,R-1):
        ins.contact(i,lambda a,b:(100000*(a+b==0),H if a+b==0 else 1000*(a!=b)))
    ins.contact(L-1,lambda a,b:(50000*(1-b),(H//2)*(1-b)))
    ins.contact(R-1,lambda a,b:(50000*(1-a),(H//2)*(1-a)))
    # The positive blocks occupy two groups. Overflow above an internal
    # edge's capacity is split between same-group contacts additively.
    for start,stop in [(0,L),(R,250)]:
        left,right = {},{}
        for i in range(start,stop):
            g0,r0 = min(100000,(X//500)*r),min(1000,r)
            ins.block(i,(0,0),(g0,r0),True)
            extra = (X//500)*r-g0,r-r0
            left[i] = tuple(0 if i==start else v if i==stop-1 else v//2 for v in extra)
            right[i] = tuple(v-w for v,w in zip(extra,left[i]))
        for i in range(start,stop-1):
            ins.contact(i,lambda a,b:tuple(a*x+b*y for x,y in zip(right[i],left[i+1])),True)
    ins.common_gain(1000*X-t*(D+100000))
    return ins.data()


def balanced(s):
    """Equal total contribution of positive groups of possibly unequal lengths."""
    p = 249-s
    assert 2<=p<=124
    length = [125//p+int(i<125%p) for i in range(p)]
    ins = Instance()
    unit = min(180000//p,2000*(125//p))
    a = 2*(p*unit//250)+172
    d = F(125*a-p*unit,N)
    J = (N*sum(d**j/j for j in range(2,6))+min(F(11,250)*unit,760)).__floor__()
    H = a+10-1000
    g2 = min(100000,70*a)
    g1 = 70*a-g2
    L,R = length[0],length[0]+125
    for i in range(L,R):
        ins.block(i,(g1,1000-(1250-J)*(i==L)),(0,0),True)
    for i in range(L,R-1):
        ins.contact(i,lambda x,y:(g2*(x+y==0),H if x+y==0 else 1000*(x!=y)))
    ins.contact(L-1,lambda x,y:(g2//2*(1-y),H//2*(1-y)))
    start = 0
    for j,size in enumerate(length):
        if j==1:
            start=R
        # Each internal contact consumes 1000 units when both endpoints flip.
        remain = unit-1000*(size-1)
        for i in range(start,start+size):
            amount = min(1000,remain)
            ins.block(i,(0,0),(70*amount,amount),True)
            remain -= amount
        assert remain>=0
        if j==0:
            assert remain==0
        elif j==1:
            ins.contact(start-1,lambda x,y:(g2//2*(1-x)+70*remain*y,
                                             H//2*(1-x)+remain*y))
        else:
            ins.contact(start-1,lambda x,y:(70*remain*y,remain*y),True)
        for i in range(start,start+size-1):
            ins.contact(i,lambda x,y:(70000*x*y,1000*int(x or y)),True)
        start += size
    ins.common_gain(35000000-125*(g1+g2))
    return ins.data()


def ends(s):
    # Positive length, interior positive/negative gains and risk magnitudes
    # in milli-units. The last segment is the negative segment.
    p = 249-s
    k,g,h,r,b = {
        1:(125,43555,47723,515,525),
        2:(55,72540,70611,950,844),
        3:(38,69292,79512,950,950),
        4:(28,66228,80488,950,950),
        5:(23,63337,81326,950,950),
        6:(19,59614,81746,950,950),
        7:(17,56691,82260,950,950),
        8:(15,53126,82605,950,950),
        9:(13,48556,82875,950,950),
        10:(12,45264,83239,950,950),
        11:(11,41386,83552,950,950),
        12:(10,36622,83806,950,950),
    }[p]
    ins = Instance()
    start=0
    for i,length in enumerate([k]*p+[250-k*p]):
        for j in range(start,start+length):
            if j in (start,start+length-1):
                ins.block(j,(0,999),(100000,0))
            elif i<p:
                ins.block(j,(100000-g,0),(100000,r))
            else:
                ins.block(j,(100000,b),(100000-h,0))
        if start:
            ins.contact(start-1,lambda a,b:(100000,0))
        for j in range(start,start+length-1):
            ins.contact(j,lambda a,b:(100000*(a==b),1000*(a!=b)))
        start+=length
    return ins.data()


if __name__=="__main__":
    families = {"one":one,"concentrated":concentrated,
                "balanced":balanced,"ends":ends}
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("family",choices=families)
    parser.add_argument("s",type=int)
    parser.add_argument("file",type=Path)
    args=parser.parse_args()
    raw = stream(families[args.family](args.s))
    with args.file.open("xb") as out:
        out.write(raw)
