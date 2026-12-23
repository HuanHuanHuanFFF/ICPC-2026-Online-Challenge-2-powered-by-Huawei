"""Seeded self-built raw geometry, exploratory adjacency/reconfiguration witnesses."""
from itertools import permutations,combinations
from collections import Counter,defaultdict,deque
from random import Random
import json
def sample(n,w,E):
 return [pi for pi in permutations(range(n)) if all(l<=pi.index(u)<=r for u,(l,r) in enumerate(w)) and all(pi.index(u)<pi.index(v) for u,v in E)]
def diff(a,b):
 p={v:k for k,v in enumerate(a)};return sum(p[u]>p[v] for i,u in enumerate(b) for v in b[i+1:])
def build(W,adj=True):
 n=len(W[0]);S=set(W);A={x:[] for x in W}
 for x in W:
  for i,j in combinations(range(n),2):
   if adj and i+1!=j:continue
   y=list(x);y[i],y[j]=y[j],y[i];y=tuple(y)
   if y in S:A[x].append((y,i,j))
 return A
def parts(W,A):
 unseen=set(W);C=[]
 while unseen:
  Q=[min(unseen)];unseen.remove(Q[0])
  for x in Q:
   for y,i,j in A[x]:
    if y in unseen:Q.append(y);unseen.remove(y)
  C.append(Q)
 return C
def codebooks(W,A,use):
 n=len(W[0]);from itertools import combinations
 pairs=set(combinations(range(n),2));vcut={(u,t) for u in range(n) for t in range(n-1)}
 changed=set();shift=set()
 for x in W:
  for y,i,j in A[x]:
   if y not in use:continue
   changed.add(tuple(sorted((x[i],x[j]))));shift.update([(x[i],i),(x[j],i)])
 const=sorted(pairs-changed);vcon=sorted(vcut-shift)
 return const,vcon
def sig(x,f):
 p=[x.index(v) for v in range(len(x))]
 return tuple(p[u]<p[v] for u,v in f[0])+tuple(p[u]<=t for u,t in f[1])
def run():
 rng=Random(1288339);res={};ct=Counter()
 for k in range(8500):
  n=3+k%5;pi=list(range(n));rng.shuffle(pi);p={v:i for i,v in enumerate(pi)}
  w=[(rng.randrange(p[v]+1),rng.randrange(p[v],n)) for v in range(n)]
  E=[(u,v) for u in range(n) for v in range(n) if p[u]<p[v] and rng.random()<(0 if k%3==0 else .1)]
  W=sample(n,w,E);A=build(W);cc=parts(W,A);ct['graphs']+=1;ct['geometry_words']+=len(W);ct['several_components']+=len(cc)>1
  if len(cc)>1:
   X=parts(W,build(W,False))
   if len(X)>1 and 'any_swap_disconnected' not in res:res['any_swap_disconnected']=dict(n=n,w=w,E=E,words=W,components=X)
   f=codebooks(W,A,set(W));classes=defaultdict(list)
   for i,c in enumerate(cc):
    k0=sig(c[0],f);assert all(sig(x,f)==k0 for x in c);classes[k0].append(i)
   if max(map(len,classes.values()))>1:
    ct['pair_and_seat_atoms_insufficient']+=1
    if 'adj_pair_seat_insuff' not in res:
     z=next(z for z in classes.values() if len(z)>1);res['adj_pair_seat_insuff']=dict(n=n,w=w,E=E,c1=cc[z[0]],c2=cc[z[1]],other_component_sizes=[len(c) for c in cc if c not in (cc[z[0]],cc[z[1]])],universally_nonswappable=[f[0],f[1]])
   # Re-refine each cell by recomputing swappable pairs AND seats within that cell.
   groups=[set(W)]
   for _ in range(n*n):
    gg=[]
    for c in groups:
     atoms=codebooks(sorted(c),A,c);D=defaultdict(set)
     for x in c:D[sig(x,atoms)].add(x)
     gg+=list(D.values())
    if len(groups)==len(gg):break
    groups=gg
   if len(groups)!=len(cc) and 'incomplete_refine' not in res:
    z=next(g for g in groups if len(parts(g,A))>1) if False else next(g for g in groups if sum(bool(set(u)&g) for u in cc)>1);res['incomplete_refine']=dict(n=n,w=w,E=E,cell=sorted(z),components=[u for u in cc if set(u)&z])
  if 'no_geodesic' not in res:
   for c in cc:
    if len(c)>130:continue
    for x in c:
     q=[x];dist={x:0}
     for y in q:
      for z,i,j in A[y]:
       if z not in dist:dist[z]=dist[y]+1;q.append(z)
     for y,d in dist.items():
      if d>diff(x,y):
       res['no_geodesic']=dict(n=n,w=w,E=E,from_word=x,to_word=y,adjacent_legal_distance=d,Kendall=diff(x,y),component_size=len(c));break
     if 'no_geodesic' in res:break
    if 'no_geodesic'in res:break
  if len(res)>=4:break
 return dict(counts=ct,results=res)
if __name__=='__main__':print(json.dumps(run(),indent=2))
