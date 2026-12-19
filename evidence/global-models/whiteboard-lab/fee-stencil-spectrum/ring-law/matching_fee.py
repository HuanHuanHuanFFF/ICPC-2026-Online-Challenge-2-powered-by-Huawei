#!/usr/bin/env python3
"""Exact native order fee through arbitrary compatible chord swaps: nested pairs cancel, crossings price a 2x2 determinant."""
import random,itertools,json,argparse
from pathlib import Path
W=Path(__file__).resolve().parent
class BIT:
 def __init__(self,n):self.a=[0]*(n+2)
 def add(self,i,v):
  i+=1
  while i<len(self.a):self.a[i]+=v;i+=i&(-i)
 def below(self,i):
  s=0
  while i:s+=self.a[i];i-=i&(-i)
  return s
def cfee(O,p,w):
 L=1;C=0
 for j in w:C+=L*p[j]+O[j];L+=O[j]
 return C
def diffs(O,p,es):
 P=[0];T=[0]
 for a,b in zip(p,O):P.append(P[-1]+a);T.append(T[-1]+b)
 out=[]
 for a,b in sorted(es):
  x=p[a]-p[b];y=O[a]-O[b];dc=O[b]*p[a]-O[a]*p[b]-y*(P[b]-P[a+1])+x*(T[b]-T[a+1]);out.append((a,b,x,y,dc))
 return out
def cross_quadratic(v):
 q=sum(z[4]for z in v)
 for t,(a,b,x,y,_)in enumerate(v):
  for c,d,s,u,_ in v[t+1:]:
   if a<c<b<d:q+=y*s-u*x
 return q
def sweep(n,v):
 A=BIT(n);B=BIT(n);q=0
 for a,b,x,y,dc in v:
  q+=dc + x*(B.below(b)-B.below(a+1))-y*(A.below(b)-A.below(a+1));A.add(b,x);B.add(b,y)
 return q
def run():
 rng=random.Random(369155);whole=moves=graph=0;arms={'disjoint':0,'nested':0,'crossing':0};nz=0
 for k in range(240):
  n=rng.randrange(4,16);O=[rng.randrange(0,80)for _ in range(n)];p=[rng.randrange(1,31)for _ in range(n)];ix=list(range(n));rng.shuffle(ix);m=rng.randrange(2,n//2+1);E=sorted(tuple(sorted((ix[i],ix[i+1])))for i in range(0,2*m,2));D=diffs(O,p,E);c=cfee(O,p,range(n));graph+=1
  for i,(a,b,x,y,_)in enumerate(D):
   for j,(u,v,s,t,_)in enumerate(D[i+1:],i+1):
    kind='disjoint'if b<u else 'nested'if v<b else 'crossing';arms[kind]+=1;nz+=int(kind=='crossing' and y*s!=t*x)
  for mask in range(1<<m):
   V=[e for i,e in enumerate(D)if mask>>i&1];w=list(range(n))
   for a,b,*_ in V:w[a],w[b]=w[b],w[a]
   assert cfee(O,p,w)-c==cross_quadratic(V)==sweep(n,V);whole+=1;moves+=len(V)
 return dict(native_graphs=graph,arbitrary_matchings_all_masks_physical_words=whole,applied_swaps=moves,two_chord_shape_counts=arms,nonzero_crossing_coefficients=nz,all_three_methods_identical=True)
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('--save',action='store_true');a=ap.parse_args();s=json.dumps(run(),indent=2)+'\n';print(s,end='')
 if a.save:(W/'matching-fee-checked.json').write_text(s)
