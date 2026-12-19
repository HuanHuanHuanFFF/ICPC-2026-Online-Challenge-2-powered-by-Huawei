"""Certified mixed native-label / physical-time landmarks for CF2291A. Dates zero based.
All procedures are scheduling-specific. Virtual markers are never original vertices or reward seams.
"""
from collections import Counter
from functools import lru_cache
from heapq import heappush,heappop

def bits(m):
 while m:
  b=m&-m;yield b.bit_length()-1;m-=b

def dag(n,edges):
 ins=[0]*n;out=[0]*n
 for u,v in edges:ins[v]|=1<<u;out[u]|=1<<v
 todo=[v for v in range(n) if not ins[v]];deg=[p.bit_count() for p in ins]
 for u in todo:
  for v in bits(out[u]):
   deg[v]-=1
   if deg[v]==0:todo.append(v)
 return todo,ins,out

def prop(dates,E):
 n=len(dates);t,I,A=dag(n,E)
 if len(t)!=n:return None
 l=[x for x,y in dates];r=[y for x,y in dates]
 for u in t:
  for v in bits(A[u]):l[v]=max(l[v],l[u]+1)
 for u in t[::-1]:
  for v in bits(A[u]):r[u]=min(r[u],r[v]-1)
 if any(i<0 or j>=n or i>j for i,j in zip(l,r)):return None
 return tuple(zip(l,r))

def schedule(w,E):
 W=prop(w,E)
 if W is None:return None
 n=len(w);s=sorted(range(n),key=lambda u:W[u][0]);k=0;h=[];pi=[]
 for t in range(n):
  while k<n and W[s[k]][0]<=t:
   u=s[k];heappush(h,(W[u][1],u));k+=1
  if not h:return None
  r,u=heappop(h)
  if t>r:return None
  pi.append(u)
 return tuple(pi)

class Events:
 def __init__(self,n,edges):
  self.n=n;self.N=2*n+1;N=self.N;self.full=(1<<n)-1
  self.top,_,out=dag(N,edges)
  if len(self.top)!=N:raise ValueError('supposedly certified event arrows have cycle')
  up=[1<<x for x in range(N)];down=up[:]
  for u in reversed(self.top):
   for v in bits(out[u]):up[u]|=up[v]
  for u in self.top:
   for v in bits(out[u]):down[v]|=down[u]
  self.up,self.down=up,down
  self.D=[v&self.full for v in down];self.U=[v&self.full for v in up];self.szD=[v.bit_count() for v in self.D];self.szU=[v.bit_count() for v in self.U]
  assert (self.top[0],self.top[-1])==(n,2*n) and down[2*n].bit_count()==N
 def live(self,x,y):
  if x==y or not ((self.up[x]>>y)&1):raise ValueError('incomparable gap endpoints')
  return self.full&~(self.D[x]|self.U[y])
 def chain(self,kind='all'):
  """Minimum bottleneck, then exact minimum sum 2^width under that bottleneck, then fewest markers."""
  n=self.n;N=self.N;S=[v for v in self.top if kind=='all' or (v>=n if kind=='clock' else v<n or v in (n,2*n))];inc=[[] for _ in range(N)];dp=[n+1]*N;dp[n]=0
  for j,v in enumerate(S):
   if v==n:continue
   for x in S[:j]:
    if self.up[x]>>v&1:
     w=n-self.szD[x]-self.szU[v];inc[v].append((x,w));dp[v]=min(dp[v],max(dp[x],w))
  W=dp[-1];pred={};d={n:(0,0)}
  for v in S[1:]:
   cands=[((d[x][0]+(1<<w),d[x][1]+1),x) for x,w in inc[v] if x in d and w<=W]
   if cands:d[v],pred[v]=min(cands)
  y=2*n;C=[y]
  while y!=n:y=pred[y];C.append(y)
  C=C[::-1];widths=[self.live(x,y).bit_count() for x,y in zip(C,C[1:])];assert max(widths)==W and sum(1<<w for w in widths)==d[2*n][0]
  return dict(kind=kind,width=W,subset_upper_sum=d[2*n][0],gaps=len(widths),width_hist=dict(sorted(Counter(widths).items())),real_internal=sum(x<n for x in C[1:-1]),clock_internal=sum(x>=n for x in C[1:-1]),chain=C)

def event_model(dates,edges,semantic=False):
 n=len(dates);E=tuple(edges);W=prop(dates,E);base=schedule(dates,E)
 if not base:raise ValueError('geometry infeasible')
 if semantic:
  # Each finite set of attainable dates has a min and max even if its support has holes.
  p={v:i for i,v in enumerate(base)};L=[];R=[]
  for v,(l0,r0) in enumerate(W):
   l,r=l0,p[v]
   while l<r:
    mid=(l+r)//2;w=list(W);w[v]=(l0,mid)
    if schedule(w,E) is not None:r=mid
    else:l=mid+1
   L.append(l);l,r=p[v],r0
   while l<r:
    mid=(l+r+1)//2;w=list(W);w[v]=(mid,r0)
    if schedule(w,E) is not None:l=mid
    else:r=mid-1
   R.append(l)
  W=tuple(zip(L,R))
 F=list(E)+[(n+t,n+t+1) for t in range(n)]+[(n+l,v) for v,(l,r) in enumerate(W)]+[(v,n+r+1) for v,(l,r) in enumerate(W)];P=Events(n,F)
 if semantic:
  for i,u in enumerate(base):
   for v in base[i+1:]:
    if not (P.up[u]>>v&1) and schedule(W,E+((v,u),)) is None:F.append((u,v))
  P=Events(n,F)
 return P

def augmented(pi):
 n=len(pi);return (n,)+tuple(v for t,u in enumerate(pi) for v in (u,n+t+1))

def semantic_brute(n,words):
 full=(1<<(2*n+1))-1;succ=[full]*(2*n+1)
 for pi in words:
  f=full
  for v in augmented(pi):succ[v]&=f;f^=1<<v
 return Events(n,[(x,v) for x in range(2*n+1) for v in bits(succ[x]&~(1<<x))])

class FrontierLimit(Exception):pass
class Frontier:
 def __init__(self,w,E,O,p,q,L0,Sm,Rm,P,chain,max_states=100000,max_transitions=400000):
  n=len(w);assert n==P.n;self.n=n;self.full=P.full
  H=len(chain)-1;self.chain=chain;self.rows=[];self.order=[];states={};self.key=[];self.Osum={0:0};full=P.full;pred=[0]*n
  for u,v in E:pred[v]|=1<<u
  def ensure(h,S,last,bucket,layer):
   k=h,S,last
   if k not in states:
    if len(states)>=max_states:raise FrontierLimit('state cap')
    idx=len(states);states[k]=idx;self.key.append(k);self.rows.append([])
    bucket[layer].append(idx)
   return states[k]
  prior=[[] for _ in range(n+1)];self.start=ensure(0,0,-1,prior,0);self.num_transitions=0;self.peak_layer=0
  for h,(x,y) in enumerate(zip(chain,chain[1:])):
   future=[[] for _ in range(n+1)];live=P.live(x,y);isreal=y<n
   ybit=(1<<y) if isreal else 0;must=P.D[y]&~ybit
   for t,BK in enumerate(prior):
    self.peak_layer=max(self.peak_layer,len(BK))
    for node in BK:
     _,S,last=self.key[node];self.order.append(node)
     assert not (P.D[x]&~S or S&P.U[y]);z=self.Osum[S]
     def step(v,advance):
      if v<0:
       H2=h+1;j=ensure(H2,S,-2 if H2==H else last,future,t);c=g=r=0
      else:
       if S>>v&1 or pred[v]&~S or not w[v][0]<=t<=w[v][1]:return
       T=S|1<<v;self.Osum[T]=z+O[v];H2=h+int(advance);j=ensure(H2,T,-2 if H2==H else v,future if advance else prior,t+1);c=(L0+z)*p[v]+q[v]*O[v]
       g=Sm[last][v] if last>=0 else 0;r=Rm[last][v] if last>=0 else 0
      if self.num_transitions>=max_transitions:raise FrontierLimit('transition cap')
      self.rows[node].append((j,last,v,c,g,r));self.num_transitions+=1
     if not(must&~S):
      if isreal:step(y,True)
      elif t==y-n:step(-1,True)
     if not isreal and t>=y-n:continue
     for v in bits(live&~S):step(v,False)
   prior=future
  self.finish=states.get((H,full,-2));assert self.finish is not None,'geometry has no complete native word'
  self.order.append(self.finish);assert len(self.order)==len(self.rows)
  self.num_states=len(states)
 def count(self):
  dp=[0]*self.num_states;dp[self.start]=1
  for s in self.order:
   for j,*_ in self.rows[s]:dp[j]+=dp[s]
  return dp[self.finish]
 def price(self,W,arcs=True):
  a,b,d=W;wt=lambda c,g,r:a*c+b*g+d*r;F=[None]*self.num_states;T=F[:];F[self.start]=0;T[self.finish]=0;back={}
  for s in self.order:
   if F[s] is None:continue
   for j,old,new,c,g,r in self.rows[s]:
    z=F[s]+wt(c,g,r)
    if F[j] is None or z<F[j]:F[j]=z;back[j]=(s,new)
  word=[];j=self.finish
  while j!=self.start:
   j,v=back[j]
   if v>=0:word.append(v)
  res=dict(value=F[self.finish],word=tuple(reversed(word)));assert len(word)==self.n
  if not arcs:return res
  ans={}
  for s in reversed(self.order[:-1]):
   for j,old,new,c,g,r in self.rows[s]:
    if T[j] is None:continue
    z=wt(c,g,r)+T[j]
    if T[s] is None or z<T[s]:T[s]=z
    if min(old,new)>=0 and F[s] is not None:
     k=old,new;v=F[s]+z
     if k not in ans or v<ans[k]:ans[k]=v
  assert F[self.finish]==T[self.start]
  res['arc']=ans;return res

def physical(pi,w,E,O,p,q,L0,Sm,Rm):
 n=len(w)
 if len(pi)!=n or set(pi)!=set(range(n)):return None
 ns=[0]*n
 for t,v in enumerate(pi):ns[v]=t
 if any(not l<=ns[v]<=r for v,(l,r) in enumerate(w)) or any(ns[x]>=ns[y] for x,y in E):return None
 L=L0;c=g=r=0
 for t,v in enumerate(pi):
  c+=L*p[v]+O[v]*q[v];L+=O[v]
  if t:g+=Sm[pi[t-1]][v];r+=Rm[pi[t-1]][v]
 return c,g,r
