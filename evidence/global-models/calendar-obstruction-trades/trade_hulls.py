"""Pressure search, not proof. Instead of random native windows, form the *tightest*
DAG/date envelope containing each constructed balanced 2- or 3-parent trade.
Check whether its actual all-pair fee contrast is already spanned by genuine
three- and interlaced-four-task local exchanges detectable without enumeration.
"""
from robust_geometry import robust
from calendar_cores import rank2add
from itertools import combinations,permutations
from random import Random
from collections import Counter
from pathlib import Path
import json

def permtr(r,n,d):
 # Generate two decompositions of a bipartite regular multigraph into perfect
 # matchings using a small exact random-order DFS, not an external algorithm.
 A=[r.sample(range(n),n)for _ in range(d)];counts=[Counter(a[t]for a in A)for t in range(n)];B=[]
 for z in range(d):
  cand=[r.sample(list(row),len(row))for row in counts];path=[]
  def f(t,mask):
   if t==n:return True
   for v in cand[t]:
    if not mask>>v&1:
     path.append(v)
     if f(t+1,mask|1<<v):return True
     path.pop()
   return False
  assert f(0,0);B.append(path)
  for t,v in enumerate(path):
   counts[t][v]-=1
   if not counts[t][v]:del counts[t][v]
 return A,B
def envelope(orders):
 n=len(orders[0]);pp=[{v:t for t,v in enumerate(p)}for p in orders];W=[(min(p[i]for p in pp),max(p[i]for p in pp))for i in range(n)];E={(a,b)for a in range(n)for b in range(n)if a!=b and all(p[a]<p[b]for p in pp)}
 return E,W
def cores(n,E,W,target):
 es=list(combinations(range(n),2));ix={e:1<<j for j,e in enumerate(es)};b={};counter=Counter()
 def uv(i,j):return ix[tuple(sorted((i,j)))]
 def incom(S):return all((x,y)not in E and (y,x)not in E for x,y in combinations(S,2))
 for a,c,d in combinations(range(n),3):
  if not incom((a,c,d)):continue
  gen=uv(a,c)^uv(c,d)^uv(d,a)
  if not rank2add(b,gen,False):continue
  if min(W[x][1]for x in(a,c,d))-max(W[x][0]for x in(a,c,d))<2:continue
  P=list(permutations((a,c,d)));counter['triple_queries']+=1
  if robust(n,E,W,P) is not None:
   rank2add(b,gen)
   if not rank2add(b,target,False):return True,counter
 for Q in combinations(range(n),4):
  if not incom(Q):continue
  a,c,d,e=Q
  for x,y,u,v in ((a,c,d,e),(a,d,c,e),(a,e,c,d)):
   gen=uv(x,u)^uv(x,v)^uv(y,u)^uv(y,v)
   if not rank2add(b,gen,False):continue
   for i,j,k,l in [(x,y,u,v),(u,v,x,y)]:
    P=[(i,k,j,l),(j,k,i,l),(i,l,j,k),(j,l,i,k)];counter['quartet_queries']+=1
    if robust(n,E,W,P) is not None:
     rank2add(b,gen);break
   if not rank2add(b,target,False):return True,counter
 return not rank2add(b,target,False),counter
def main():
 r=Random(841233);agg=Counter();bad=[]
 for ii in range(360):
  n=r.randrange(5,11);d=r.choice((2,3,3,4))
  A,B=permtr(r,n,d);es=list(combinations(range(n),2));s=0;h=[];pp=[{v:j for j,v in enumerate(p)}for p in A+B]
  for j,(u,v)in enumerate(es):
   z=sum(p[u]<p[v]for p in pp[:d])-sum(p[u]<p[v]for p in pp[d:]);h.append(z)
   if z%2:s^=1<<j
  agg['balanced_ensembles']+=1
  if not s:continue
  E,W=envelope(A+B);ok,c=cores(n,E,W,s);agg.update(c);agg['nonzero_trade_mod_two']+=1
  if not ok:
   bad.append(dict(n=n,positive=A,negative=B,E=sorted(E),W=W,real_order_contrast=h));break
 Path('balanced-hull-screen.json').write_text(json.dumps(dict(counts=dict(agg),exceptions=bad),indent=1)+'\n');print(agg,bad)
if __name__=='__main__':main()
