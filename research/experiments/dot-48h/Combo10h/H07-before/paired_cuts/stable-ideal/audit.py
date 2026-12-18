from itertools import product
from random import Random
from pathlib import Path

def stable(a,S):return [x for x in a if x in S]+[x for x in a if x not in S]
def valid(a,F,W):
 p={x:i for i,x in enumerate(a)}
 return all(p[x]<p[y] for x,y in F) and all(W[x][0]<=i<=W[x][1] for x,i in p.items())
def full(z,O,P):
 return sum(O[x]+P[x] for x in z)+sum(O[x]*P[y] for i,x in enumerate(z) for y in z[i+1:])
def edges(a):return set(zip(a,a[1:]))
def edit(a,L,d,e):
 # Evaluate both stable sides via explicit splice events, not whole-edge differences.
 gains={}
 def event(x,y,sgn):
  if x is not None and y is not None:gains[x,y]=gains.get((x,y),0)+sgn
 def remove(z,x):
  i=z.index(x);l=z[i-1] if i else None;r=z[i+1] if i+1<len(z) else None
  event(l,x,-1);event(x,r,-1);event(l,r,1);z.pop(i)
 def insert(z,x):
  k=next((i for i,v in enumerate(z) if v>x),len(z))
  l=z[k-1] if k else None;r=z[k] if k<len(z) else None
  event(l,r,-1);event(l,x,1);event(x,r,1);z.insert(k,x)
 x=[x for x in a if x in L];y=[x for x in a if x not in L]
 event(x[-1] if x else None,y[0] if y else None,-1)
 remove(x,e);remove(y,d);insert(x,d);insert(y,e)
 event(x[-1] if x else None,y[0] if y else None,1)
 return {k:v for k,v in gains.items() if v}

def check(nrng=200):
 r=Random(1629); runs=legal=0
 for _ in range(nrng):
  n=r.randrange(3,11); a=list(range(n)); k=r.randrange(1,n); L=set(a[:k])
  # Different reference vs old ideal: add legal inversions by gate construction.
  L=set(r.sample(a,k)); orig=stable(a,L);o={x:i for i,x in enumerate(orig)}
  F=[(x,y) for x in a for y in a if o[x]<o[y] and r.randrange(7)==0]
  W=[(r.randrange(o[x]+1),r.randrange(o[x],n)) for x in a]
  O=[r.randrange(10) for x in a];P=[r.randrange(1,10) for x in a]
  for e,d in product(sorted(L),sorted(set(a)-L)):
   S=(L|{d})-{e}; b=stable(a,S); p={x:i for i,x in enumerate(b)}
   ideal=all(y not in S or x in S for x,y in F)
   gate=not any(y==d and x not in L-{e} for x,y in F) and not any(x==e and y in L for x,y in F)
   if ideal!=gate:raise RuntimeError('ideal')
   for x in a:
    if x in (d,e):continue
    delta=(d<x)-(e<x)
    assert p[x]==o[x]+(delta if x in L else -delta)
   # Account each affected pair once.
   dc=0
   for u,v in product(a,a):
    if u>=v or not (u in (e,d) or v in (e,d)):continue
    dc+=((p[u]<p[v])-(o[u]<o[v]))*(O[u]*P[v]-O[v]*P[u])
   assert full(orig,O,P)+dc==full(b,O,P)
   sx,pxt=[0]*(n+1),[0]*(n+1)
   sy,pyt=[0]*(n+1),[0]*(n+1)
   for i in a:
    sx[i+1]=sx[i]+O[i]*(i in L);pxt[i+1]=pxt[i]+P[i]*(i in L)
    sy[i+1]=sy[i]+O[i]*(i not in L);pyt[i+1]=pyt[i]+P[i]*(i not in L)
   def group(t):
    return sx[n]-sx[t+1]+sy[t],pxt[n]-pxt[t+1]+pyt[t]
   ox,px=group(e);oy,py=group(d)
   if d<e:ox-=O[d];px-=P[d]
   if e>d:oy-=O[e];py-=P[e]
   fast=ox*P[e]-O[e]*px+O[d]*py-oy*P[d]+O[d]*P[e]-O[e]*P[d]
   assert fast==dc
   exp={x:int(x in edges(b))-int(x in edges(orig)) for x in edges(b)|edges(orig)}
   assert edit(a,L,d,e)=={x:v for x,v in exp.items() if v}
   runs+=1;legal+=valid(b,F,W)
 print('random exact moves checked',runs,'geometry legal',legal)

def example():
 a=list(range(4)); F=[(0,2),(1,2)]; W=[(0,3)]*4
 L={0,1};x=3
 for O in product(range(1,5),repeat=4):
  for P in product(range(1,5),repeat=4):
   latest,alt=(stable(a,(L|{x})-{e}) for e in (1,0))
   A,B,C=full(a,O,P),full(alt,O,P),full(latest,O,P)
   if A<=B<C:
    assert valid(latest,F,W) and valid(alt,F,W)
    print('0-based',O,P,'root',a,A,'latest',latest,C,'earlier',alt,B,'hard budget',B)
    return
if __name__=='__main__':check();example()
