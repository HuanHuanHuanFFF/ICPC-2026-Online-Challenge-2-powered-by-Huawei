"""Universal noncrossing criterion, canonical common type partition, and constructive obstruction."""
from collections import defaultdict
from itertools import combinations

class Dsu:
 def __init__(self,items):self.p={u:u for u in items}
 def get(self,u):
  while self.p[u]!=u:
   self.p[u]=self.p[self.p[u]];u=self.p[u]
  return u
 def union(self,u,v):
  a=self.get(u);b=self.get(v)
  if a!=b:self.p[b]=a

def normalize(seq):
 d={};return tuple(d.setdefault(x,len(d)) for x in seq)
def transitions(seq,A,B):
 ys=[(i,t) for i,t in enumerate(seq) if t in (A,B)]
 return [(i,j) for (i,s),(j,t) in zip(ys,ys[1:]) if s==A and t==B]
def crossing(seq):
 types=list(dict.fromkeys(seq))
 return [(A,B) for j,A in enumerate(types) for B in types[j+1:] if len(transitions(seq,A,B))>1 or len(transitions(seq,B,A))>1]
def common_type_partition(parents):
 if not parents:return ()
 first=tuple(parents[0]);n=len(first);univ=set(first)
 if len(univ)!=n or any(len(p)!=n or set(p)!=univ for p in parents):raise ValueError("parents need identical genuine label sets")
 D=Dsu(first)
 for p in parents[1:]:
  for a,b in zip(first,p):D.union(a,b)
 return normalize([D.get(v) for v in first])
def least_noncrossing(seq):
 ids=tuple(seq);D=Dsu(set(ids));last={};arcs=[]
 for i,t in enumerate(ids):
  if t in last:arcs.append((last[t],i,t))
  last[t]=i
 for a,b,t in arcs:
  for c,d,s in arcs:
   if a<c<b<d:D.union(t,s)
 return normalize([D.get(v) for v in ids])

def positions(blocks,ext):
 out=[];j=0;g=len(blocks)
 for i in range(len(ext)+1):
  while j<g and blocks[j][0]==i:out.append(blocks[j][1]);j+=1
  if i<len(ext):out.append(ext[i])
 return tuple(out)
def obstruction(seq,A,B):
 """Two singleton marks, native intra-type DAGs plus a single A-to-B arrow.
    Returns two valid schedules whose clock join is impossible, when A B A B exists."""
 zs=[(i,t) for i,t in enumerate(seq) if t in (A,B)]
 runs=[]
 for i,t in zs:
  if not runs or runs[-1][0]!=t:runs.append((t,[i]))
  else:runs[-1][1].append(i)
 at=next((z for z in range(len(runs)-3) if [k for k,_ in runs[z:z+4]]==[A,B,A,B]),None)
 if at is None:return None
 x,y,z,t=[ls for _,ls in runs[at:at+4]]
 a,b,c,d=x[-1],y[-1],z[0],t[0];k=len(seq);n=k+2
 native=[(0,n-1) for _ in range(n)];native[a]=(a+1,n-1);native[d]=(b+2,n-1)
 arcs=[]
 for T in set(seq):
  ranks=[i for i,s in enumerate(seq) if s==T];un=[]
  for r in ranks:
   if r in (c,d):continue
   un.append((r,c) if r==a else (r,d) if r==b else (r,))
  for l,r in zip(un,un[1:]):
   arcs.extend((v,w) for v in l for w in r)
 arcs.append((a,b))
 e=list(range(k));e2=e[:];e2[a],e2[c]=e2[c],e2[a];e2[b],e2[d]=e2[d],e2[b]
 m1=(a,c+1);m2=(a+1,a+1);bad=(a+1,c+1)
 make=lambda m,ext:positions(list(zip(m,(k,k+1))),ext)
 return dict(w=native,e=arcs,marks=[(k,),(k+1,)],typ=dict(enumerate(seq)),sequence=tuple(seq),
             boundary=(a,b,c,d),parent_words=(make(m1,e),make(m2,e2)),parent_ext_counts=(m1,m2),bad_ext_counts=bad,
             first_ext=e)
