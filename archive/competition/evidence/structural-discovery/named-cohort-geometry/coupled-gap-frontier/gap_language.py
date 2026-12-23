"""Exact fixed backbone / adjacent-gap finite language on ORIGINAL DAG, arbitrary raw
position windows, dense directed gains/risks, all-before fee and long fixed named words.
Every moving item may itself be an indivisible named word; inside each gap enumerate all orders
of incoming items from the two adjacent cohorts. Dummy layers are internal, not fake native jobs.
"""
from fractions import Fraction
from itertools import permutations
from dataclasses import dataclass
from collections import Counter
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from type_cactus import cmp_score
def source_seed(w,E,O,p):
 n=len(w);out=[[] for _ in w];inc=[[]for _ in w]
 for u,v in E:out[u].append(v);inc[v].append(u)
 deg=list(map(len,inc));T=[i for i in range(n) if not deg[i]]
 for u in T:
  for v in out[u]:
   deg[v]-=1
   if not deg[v]:T.append(v)
 if len(T)!=n:raise ValueError('DAG')
 l=[x for x,y in w];r=[y for x,y in w]
 for u in T:
  for v in out[u]:l[v]=max(l[v],l[u]+1)
 for u in reversed(T):
  for v in out[u]:r[u]=min(r[u],r[v]-1)
 rem=set(range(n));deg=list(map(len,inc));rs=[Fraction(a,b) for a,b in zip(O,p)];pi=[];hist=Counter(r)
 for t in range(n):
  cnt=0;D=None
  for d in range(t,n):
   cnt+=hist[d]
   if cnt>d-t+1:raise ValueError('remaining deadlines exceed calendar')
   if cnt==d-t+1:D=d;break
  cand=[v for v in rem if not deg[v] and l[v]<=t<=r[v]<=D]
  if not cand:raise ValueError('no safe released native source')
  v=min(cand,key=lambda u:(rs[u],r[u],u));pi.append(v);rem.remove(v);hist[r[v]]-=1
  for u in out[v]:deg[u]-=1
 return tuple(pi)
def make_tiles(pi,step=10):
 out=[]
 for i in range(0,len(pi),step):
  w=tuple(pi[i:i+step])
  out.append((((w[0],),(w[-1],)),w[1:-1]) if len(w)>=3 else ((),w))
 return tuple(out)
@dataclass(frozen=True)
class Item:
 c:int
 g:int
 r:int
 word:tuple
 arcs:tuple
 @property
 def tr(self):return self.c,self.g,self.r
def dominates(a,b):return a.c<=b.c and a.g>=b.g and a.r<=b.r
class Language:
 def __init__(self,w,E,O,p,q,L0,Sm,Rm,tiles):
  self.w=tuple(w);self.E=tuple(E);self.O=tuple(O);self.p=tuple(p);self.q=tuple(q);self.L0=L0;self.S=Sm;self.R=Rm;self.n=len(w)
  self.M=tuple(tuple(tuple(x) for x in a) for a,z in tiles);self.Z=tuple(tuple(z) for a,z in tiles);self.H=H=len(tiles)
  self.pred=[0]*len(w)
  for u,v in E:self.pred[v]|=1<<u
  if not H or any(not z for z in self.Z) or any(not w for a in self.M for w in a):raise ValueError('each divider / mobile word must be nonempty')
  flat=[x for a,z in zip(self.M,self.Z) for p in (*a,z) for x in p]
  if len(flat)!=self.n or set(flat)!=set(range(self.n)):raise ValueError('labels are partitioned exactly once')
  prefix=[(0,0,0)];self.late=[];self.early=[];self.lmask=[];self.lO=[];self.llen=[]
  for a,z in zip(self.M,self.Z):
   p0,c0,o0=prefix[-1];vs=tuple(u for t in (*a,z) for u in t);prefix.append((p0|sum(1<<u for u in vs),c0+len(vs),o0+sum(O[u] for u in vs)))
   L=[];U=[];BM=[];CO=[];LE=[]
   for mask in range(1<<len(a)):
    late=tuple(pk for k,pk in enumerate(a) if mask>>k&1);early=tuple(pk for k,pk in enumerate(a) if not(mask>>k&1));lv=tuple(u for pk in late for u in pk)
    L.append(late);U.append(early);BM.append(sum(1<<u for u in lv));CO.append(sum(O[u] for u in lv));LE.append(len(lv))
   self.late.append(L);self.early.append(U);self.lmask.append(BM);self.lO.append(CO);self.llen.append(LE)
  self.raw=[];self.small=[];self.count=Counter()
  for h in range(H+1):
   A=len(self.late[h-1]) if h else 1;B=len(self.early[h]) if h<H else 1;allrow={};pruned={}
   for a in range(A):
    prev=self.late[h-1][a] if h else ();pref,ns,old=prefix[h]
    if h:pref^=self.lmask[h-1][a];ns-=self.llen[h-1][a];old-=self.lO[h-1][a]
    for b in range(B):
     curr=self.early[h][b] if h<H else ();z=self.Z[h] if h<H else ();ls=[];self.count['mask_transitions_tested']+=1
     for seq in permutations(prev+curr):
      self.count['local_order_trials']+=1;word=tuple(v for pk in seq for v in pk)+z;v0=self.Z[h-1][-1] if h else None;pos=ns;S=pref;plen=L0+old;C=G=R=0;arcs=[]
      for v in word:
       if self.pred[v]&~S or not w[v][0]<=pos<=w[v][1]:break
       C+=plen*p[v]+q[v]*O[v];plen+=O[v];pos+=1;S|=1<<v
       if v0 is not None:G+=Sm[v0][v];R+=Rm[v0][v];arcs.append((v0,v))
       v0=v
      else:ls.append(Item(C,G,R,word,tuple(arcs)));self.count['raw_legal_local_orders']+=1
     if ls:
      allrow[a,b]=tuple(ls);q0=[]
      for it in ls:
       if any(dominates(j,it) for j in q0):continue
       q0=[j for j in q0 if not dominates(it,j)];q0.append(it)
      pruned[a,b]=tuple(q0);self.count['local_unconditioned_Pareto_labels']+=len(q0)
   self.raw.append(allrow);self.small.append(pruned)
 def original(self,pi):
  if len(pi)!=self.n or set(pi)!=set(range(self.n)):return None
  po={u:i for i,u in enumerate(pi)}
  if any(not l<=po[u]<=r for u,(l,r) in enumerate(self.w)) or any(po[u]>=po[v] for u,v in self.E):return None
  z=self.L0;c=0
  for u in pi:c+=z*self.p[u]+self.q[u]*self.O[u];z+=self.O[u]
  return c,sum(self.S[u][v] for u,v in zip(pi,pi[1:])),sum(self.R[u][v] for u,v in zip(pi,pi[1:]))
 def decompose(self,pi):
  tr=self.original(pi)
  if tr is None:return None
  pos={v:i for i,v in enumerate(pi)};mask=[]
  for M,Z in zip(self.M,self.Z):
   z=pos[Z[0]];s=0
   if tuple(pi[z:z+len(Z)])!=Z:return None
   for j,p in enumerate(M):
    lo=pos[p[0]]
    if tuple(pi[lo:lo+len(p)])!=p:return None
    if lo>z:s|=1<<j
   mask.append(s)
  ms=[0]+mask+[0];p0=0;it=[]
  for h in range(self.H+1):
   items=self.raw[h].get((ms[h],ms[h+1]),())
   i=next((q for q in items if tuple(pi[p0:p0+len(q.word)])==q.word),None)
   if i is None:return None
   it.append(i);p0+=len(i.word)
  assert p0==self.n and tuple(map(sum,zip(*(a.tr for a in it))))==tr
  return tuple(mask),tuple(it)
 def all_paths(self,cap=100000):
  stack=[(0,0,(),())];num=0
  while stack:
   h,a,pi,trace=stack.pop()
   if h==self.H+1:
    if num>=cap:raise RuntimeError('enumeration cap')
    num+=1;yield pi,trace;continue
   for (u,b),ls in self.raw[h].items():
    if a==u:stack.extend((h+1,b,pi+j.word,trace+(j,)) for j in ls)
 def counts(self):
  h={0:1};m={0:1}
  for layer in self.raw:
   nxt={};nmask={}
   for (a,b),ls in layer.items():
    if a in h:nxt[b]=nxt.get(b,0)+h[a]*len(ls);nmask[b]=nmask.get(b,0)+m[a]
   h,m=nxt,nmask
  return h.get(0,0),m.get(0,0)
 def price(self,ac,bg,rr,restrict=None,arc=False,raw_arc=True):
  if ac<0 or bg>0 or rr<0:raise ValueError('sign outside safe local Pareto range')
  score=lambda q:ac*q.c+bg*q.g+rr*q.r
  local=[];forward=[{0:(0,0,0,0)}];backs=[]
  for h,layer in enumerate(self.small):
   lo={};nxt={};pred={}
   for (a,b),ls in layer.items():
    if restrict is not None and not restrict(h,a,b):continue
    it=min(ls,key=lambda v:(score(v),v.c,-v.g,v.r));v=score(it);lo[a,b]=(v,it)
    if a not in forward[-1]:continue
    z,c,g,r=forward[-1][a];key=z+v,c+it.c,g-it.g,r+it.r
    if b not in nxt or key<nxt[b]:nxt[b]=key;pred[b]=(a,it)
   local.append(lo);forward.append(nxt);backs.append(pred)
  if 0 not in forward[-1]:return None
  z,c,g,r=forward[-1][0];mask=[];parts=[];cur=0
  for h in reversed(range(self.H+1)):
   a,it=backs[h][cur];parts.append(it);mask.append(a);cur=a
  parts.reverse();mask.reverse();pi=tuple(v for it in parts for v in it.word);tr=(c,-g,r);assert tr==self.original(pi)
  res=dict(value=z,word=pi,tr=tr,mask=tuple(mask[1:]),items=tuple(parts))
  if arc:
   tail=[None]*(self.H+2);tail[-1]={0:0}
   for h in reversed(range(self.H+1)):
    prev={}
    for (a,b),(v,it) in local[h].items():
     if b in tail[h+1]:prev[a]=min(prev.get(a,v+tail[h+1][b]),v+tail[h+1][b])
    tail[h]=prev
   ans={};rows=self.raw if raw_arc else self.small
   for h,layer in enumerate(rows):
    for (a,b),ls in layer.items():
     if (a,b) not in local[h] or a not in forward[h] or b not in tail[h+1]:continue
     out=forward[h][a][0]+tail[h+1][b]
     for it in ls:
      x=out+score(it)
      for e in it.arcs:
       if e not in ans or x<ans[e]:ans[e]=x
   res['arc']=ans
  return res
