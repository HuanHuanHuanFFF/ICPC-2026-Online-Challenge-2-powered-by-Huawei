from itertools import combinations
from math import gcd

def closure(n,edges):
 out=[0]*n
 for i,j in edges:out[i]|=1<<j
 for k in range(n):
  for i in range(n):
   if out[i]>>k&1:out[i]|=out[k]
 assert all(not a>>i&1 for i,a in enumerate(out))
 pred=[sum(1<<i for i in range(n)if out[i]>>j&1)for j in range(n)]
 return pred,out
def intervals(n,edges):
 pred,succ=closure(n,edges);en={}
 for i,j in combinations(range(n),2):
  if pred[i]>>j&1 or succ[i]>>j&1:continue
  a=(pred[i]|pred[j]).bit_count();b=n-2-(succ[i]|succ[j]).bit_count();assert a<=b;en[i,j]=(a,b)
 return en

def exp_ideals(n,E):
 en=intervals(n,E);ed=list(en)
 idx={v:i for i,v in enumerate(ed)}
 def put(el):return 1<<idx[tuple(sorted(el))]
 base={}
 def reduce(x,add=False):
  while x:
   k=x.bit_length()-1
   if k not in base:
    if add:base[k]=x
    break
   x^=base[k]
  return x
 for i,j,k in combinations(range(n),3):
  if (i,j)in en and (i,k)in en and (j,k)in en:reduce(put((i,j))^put((i,k))^put((j,k)),True)
 for t in range(n-1):
  rank=[p for p,(lo,hi)in en.items()if lo<=t<=hi];par={i:i for i in range(n)};d={i:0 for i in range(n)};forest=[]
  def root(i):
   if i==par[i]:return i,0
   rr,z=root(par[i]);return rr,d[i]^z
  for i,j in rank:
   a,z=root(i);b,w=root(j);c=z^w^put((i,j))
   if a!=b:par[a]=b;d[a]=c;forest.append((i,j))
   elif reduce(c):
    cycle=[p for p,bit in idx.items()if c>>bit&1]
    return t,cycle,rank
 return None
if __name__=='__main__':
 from random import Random
 from collections import Counter
 import json
 from pathlib import Path
 r=Random(790013);c=Counter();bad=None
 for n in range(3,6):
  es=list(combinations(range(n),2))
  for mask in range(1<<len(es)):
   edges=[p for j,p in enumerate(es)if mask>>j&1];c['ordered_small_DAGs']+=1
   xx=exp_ideals(n,edges)
   if xx and not bad:bad=(n,edges,xx)
 for i in range(1700):
  n=r.randrange(6,15);p=r.uniform(.08,.95);edges=[(i,j)for i,j in combinations(range(n),2)if r.random()<p];xx=exp_ideals(n,edges);c['random_DAGs']+=1
  if xx and (not bad or n<bad[0]):bad=(n,edges,xx)
  if xx:c['nontrivial_homology_found']+=1
 Path('antichain-triangle-screen.json').write_text(json.dumps(dict(counts=dict(c),smallest_tested_counter=bad),indent=1)+'\n');print(c,bad)
