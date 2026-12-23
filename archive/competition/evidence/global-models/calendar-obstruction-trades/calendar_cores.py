from itertools import combinations,permutations
from collections import Counter
from random import Random
from pathlib import Path
import json
def rank2add(basis,x,add=True):
 while x:
  j=(x&-x).bit_length()-1
  if j not in basis:
   if add:basis[j]=x
   break
  x^=basis[j]
 return x
def generate(n,ed,W):
 p=[0]*n
 for i,j in ed:p[j]|=1<<i
 word=[]
 def dfs(mask):
  if len(word)==n:yield tuple(word);return
  rank=len(word)
  for i,(a,b)in enumerate(W):
   if a<=rank<=b and not(mask>>i&1) and mask&p[i]==p[i]:word.append(i);yield from dfs(mask|1<<i);word.pop()
 return list(dfs(0))
def info(n,orders):
 E={e:i for i,e in enumerate(combinations(range(n),2))};ne=len(E);ns=n*n;S=set(orders);pows={e:1<<t for e,t in E.items()};B={};T={};category=Counter();examples={}
 site4=list(combinations(range(n),4));site3=list(combinations(range(n),3));sw=[]
 for i,j,k,l in site4:sw.append((i,k,j,l))
 def inv(p,i,j):
  if i>j:i,j=j,i
  return p[:i]+(p[j],)+p[i+1:j]+(p[i],)+p[j+1:]
 for pi in orders:
  cells=sum(1<<(u*n+t)for t,u in enumerate(pi))
  order=sum(pows[i,j]for t,i in enumerate(pi)for j in pi[t+1:]if i<j)
  rank2add(B,cells+(order<<ns))
  for i,j,k in site3:
   a,b,c=pi[i],pi[j],pi[k]
   if not(a<b<c):continue
   ids=(a,b,c);ok=True
   for vals in permutations(ids):
    q=list(pi)
    for t,u in zip((i,j,k),vals):q[t]=u
    if tuple(q)not in S:ok=False;break
   if ok:
    z=pows[a,b]^pows[a,c]^pows[b,c];rank2add(T,z);category['triple']+=1;examples.setdefault(z,('triangle',(a,b,c)))
  for i,k,j,l in sw:
   a,c,b,d=pi[i],pi[k],pi[j],pi[l]
   if a>c or b>d:continue
   p0=inv(pi,i,k);p1=inv(pi,j,l);p2=inv(p0,j,l)
   if p0 in S and p1 in S and p2 in S:
    z=0
    for u in(a,c):
     for v in (b,d):z^=pows[tuple(sorted((u,v)))]
    rank2add(T,z);category['square']+=1;examples.setdefault(z,('square',(a,c,b,d)))
 obs=[v>>ns for j,v in B.items()if j>=ns];mismatch=next((v for v in obs if rank2add(T,v,False)),None)
 return dict(actual_rank=len(obs),local_rank=len(T),mismatch=mismatch,category=dict(category),obstructions=obs,types=list(examples.values()))
def search():
 r=Random(239042);count=Counter();best=None
 for it in range(2000):
  n=r.choices([4,5,6,7,8],[4,10,11,6,3])[0];wide=r.uniform(.12,.7);pr=r.uniform(0,.35)if it%3 else 0
  E=[(i,j)for i,j in combinations(range(n),2)if r.random()<pr];W=[(r.randint(0,i)if r.random()>wide else 0,r.randint(i,n-1)if r.random()>wide else n-1)for i in range(n)]
  oo=generate(n,E,W)
  if len(oo)>720:continue
  s=info(n,oo);count['instances']+=1;count['orders']+=len(oo);count['any_obstruction']+=s['actual_rank']>0
  if s['mismatch']:
   count['symbolic_mismatch']+=1;key=(n,len(oo),len(E))
   if best is None or key<best[0]:best=(key,dict(n=n,E=E,W=W,orders=oo,summary=s))
 freq=dict(counts=dict(count),smallest_mismatch=best[1]if best else None)
 Path('screen.json').write_text(json.dumps(freq,indent=1)+'\n');print(count, None if best is None else(best[0],best[1]['E'],best[1]['W'],best[1]['summary']))
if __name__=='__main__':search()
