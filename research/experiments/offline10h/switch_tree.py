"""T44. A maximum-weight single-circle oracle on arbitrary star subsets.

The local subproblem values ordered seam contacts. All objectives here are
integer additive surrogates, never actual scores unless a separate scorer says so.
"""
from star import shape,successor,support,write
from itertools import product
from random import Random
from dataclasses import dataclass
NEG=-10**70
@dataclass
class Ring:
    n:int
    parts:list
    spans:list
    owners:list
    base:list
def system(fn):
    n=len(fn)-1
    parts=shape(fn);d=len(fn)-len(parts);N=n+1
    base=list(range(1,N))+[0]+[None]*d
    spans=[];owners=[]
    for p in parts:
        l=len(owners)
        for x in p[1:]:owners.append(x)
        r=len(owners);spans.append((l,r))
        if r>l:
            base[p[0]]=N+l
            for j in range(l,r):base[N+j]=N+j+1 if j+1<r else (p[0]+1)%N
    return Ring(n,parts,spans,owners,base)
def projected(s,bits):
    out=s.base[:]
    for i,x in enumerate(s.owners):
        if bits>>i&1:
            y=s.n+1+i;out[x],out[y]=out[y],out[x]
    return out
def compress(s,raw):
    v=[]
    for u in range(s.n+1):
        j=raw[u]
        while j>s.n:j=raw[j]
        v.append(j)
    return v
def score_bits(v,x):
    return sum(a for k,a in enumerate(v) if x>>k&1)
def mst(s,profit,on=0,off=0):
    assert not on&off
    initial=on|sum(1<<k for k,z in enumerate(profit) if z>0 and not(off>>k&1))
    base=projected(s,initial)
    p=list(range(len(base)));remaining=len(p)
    def root(x):
        while p[x]!=x:
            p[x]=p[p[x]];x=p[x]
        return x
    def join(x,y):
        nonlocal remaining
        a=root(x);b=root(y)
        if a==b:return False
        p[b]=a;remaining-=1;return True
    for a,b in enumerate(base):join(a,b)
    v=initial
    for j in sorted(range(len(profit)),key=lambda k:(abs(profit[k]),k)):
        if remaining==1:break
        if (on|off)>>j&1:continue
        if join(s.owners[j],s.n+1+j):v^=1<<j
    if remaining>1:return NEG,None
    return score_bits(profit,v),v
def gain(s,matrix,v):
    p=compress(s,projected(s,v));return sum(matrix[i][j] for i,j in enumerate(p))
def local(s,matrix,price,on=0,off=0):
    total=mask=0;N=s.n+1
    for seq,(l,r) in zip(s.parts,s.spans):
        k=r-l;seq=seq+[seq[0]]
        f=[NEG]*(k+2);a=[0]*(k+2);f[0]=0
        for j in range(1,k+2):
            if j<=k and off>>(l+j-1)&1:continue
            for i in range(j-1,-1,-1):
                if f[i]!=NEG:
                    z=f[i]+matrix[seq[i]][(seq[j]+1)%N]
                    if z>f[j]:f[j]=z;a[j]=a[i]
                if i and on>>(l+i-1)&1:break
            if j<=k and f[j]!=NEG:
                f[j]-=price[l+j-1];a[j]|=1<<(l+j-1)
        assert f[k+1]!=NEG
        total+=f[-1];mask|=a[-1]
    assert not off&mask and mask&on==on
    return total,mask
def finite_dual(s,matrix,scale=64,sweeps=2,cap=10000):
    # Exact upper bounds throughout; the iteration cap can leave branches open.
    w=[[scale*x for x in row] for row in matrix]
    d=len(s.owners);full=(1<<d)-1
    state=[0,0,0]
    if len(shape(compress(s,projected(s,full))))==1:
        state[0],state[1]=max((0,0),(gain(s,w,full),full))
    def solve(on,off,prices,prev):
        if state[2]>=cap:return prev
        state[2]+=1;prices=prices[:]
        def bound():
            a,x=mst(s,prices,on,off)
            if a==NEG:return NEG,None,None
            b,y=local(s,w,prices,on,off)
            for v in [x,y]:
                if v==x or len(shape(compress(s,projected(s,v))))==1:
                    val=gain(s,w,v)
                    if val>state[0]:state[:2]=[val,v]
            return a+b,x,y
        upper,x,y=bound()
        if upper<=state[0] or upper==NEG:return upper
        if x==y:return upper
        for step in range(sweeps):
            for i in range(d):
                k=1<<i
                if (on|off)&k:continue
                a,l0=mst(s,prices,on,off|k);b,l1=mst(s,prices,on|k,off)
                if l0 is None:on|=k;continue
                if l1 is None:off|=k;continue
                c,_=local(s,w,prices,on,off|k);e,_=local(s,w,prices,on|k,off)
                prices[i]+=(e-c-b+a)//2
            v,x,y=bound()
            assert v<=upper
            upper=v
            if upper<=state[0] or x==y:return upper
        diff=x^y
        assert diff and not diff&(on|off)
        k=diff&-diff
        a=solve(on|k,off,prices,upper);b=solve(on,off|k,prices,upper)
        return max(a,b)
    top=solve(0,0,[0]*d,10**65)
    return state[0]//scale,state[1],max(top,state[0])//scale,state[2]
def tests():
    rng=Random(72154789);rows=[]
    for n in range(2,11):
        for trial in range(16):
            f=list(range(n+1))
            if trial==1:f=f[1:]+f[:1]
            elif trial:rng.shuffle(f)
            s=system(f);d=len(s.owners);N=n+1
            wages=[rng.randint(-99,99) for _ in range(d)]
            m=[[rng.randint(-53,72) for j in range(N)] for i in range(N)]
            for i in range(N):m[i][(i+1)%N]=0
            yes=[];every=[]
            for mask in range(1<<d):
                a=projected(s,mask);b=compress(s,a)
                assert len(shape(a))==len(shape(b))
                assert b==successor(n,s.parts,s.spans,{i for i in range(d) if mask>>i&1})
                g=gain(s,m,mask);p=score_bits(wages,mask)
                every.append((g,p,mask))
                if len(shape(b))==1:yes.append((g,p,mask))
            for j in range(12):
                on=off=0
                for i in range(d):
                    r=rng.randrange(5)
                    if r==0:on|=1<<i
                    if r==1:off|=1<<i
                v,x=mst(s,wages,on,off);u,y=local(s,m,wages,on,off)
                assert v==max((p for g,p,h in yes if h&on==on and not h&off),default=NEG)
                if x is not None:assert x&on==on and not x&off and len(shape(projected(s,x)))==1
                assert u==max(g-p for g,p,h in every if h&on==on and not h&off)
                assert u==gain(s,m,y)-score_bits(wages,y)
            best,sol,top,nodes=finite_dual(s,m)
            assert best==top==max(g for g,_,h in yes)==gain(s,m,sol)
            rows.append(dict(n=n,d=d,trial=trial,assignments=len(every),single=len(yes),nodes=nodes,opt=best))
    write('tree-switch',rows)
    print(len(rows),sum(x['assignments'] for x in rows),sum(x['single'] for x in rows),max(x['nodes'] for x in rows))
if __name__=='__main__':tests()
