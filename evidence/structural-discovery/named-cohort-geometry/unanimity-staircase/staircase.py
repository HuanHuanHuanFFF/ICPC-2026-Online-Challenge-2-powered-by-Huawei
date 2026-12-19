"""Unanimity order of TWO physical parent schedules. Antichain geometry in a permutation diagram."""
from functools import lru_cache
from math import comb,isqrt
from collections import Counter
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'certified-landmarks'))
from landmarks import bits,Frontier,FrontierLimit,physical
class Stair:
 def __init__(self,pi,tau):
  n=len(pi);assert set(pi)==set(tau)==set(range(n)) and len(tau)==n
  self.n=n;self.pi=tuple(pi);self.tau=tuple(tau);self.full=(1<<n)-1;self.x={a:k for k,a in enumerate(pi)};self.y={a:k for k,a in enumerate(tau)}
  self.pred=[0]*n;self.succ=[0]*n;self.K=0
  for i,a in enumerate(pi):
   for b in pi[i+1:]:
    if self.y[a]<self.y[b]:self.pred[b]|=1<<a;self.succ[a]|=1<<b
    else:self.K+=1
  blocks=[];s=0;v=-1
  for i,a in enumerate(pi):
   v=max(v,self.y[a])
   if v==i:blocks.append(tuple(pi[s:i+1]));s=i+1
  self.blocks=blocks;self.orderbits=tuple(1<<v for v in pi);self._seen={}
 def stats(self,M):
  if M in self._seen:return self._seen[M]
  n=self.n;fc=[0]*(n+1);fs=fc[:];count=1;size=0
  for u in self.pi:
   if not(M>>u&1):continue
   pos=n-self.y[u];i=pos-1;c=su=0
   while i:
    c+=fc[i];su+=fs[i];i-=i&-i
   c+=1;su+=c;count+=c;size+=su;i=pos
   while i<=n:fc[i]+=c;fs[i]+=su;i+=i&-i
  self._seen[M]=count,size;return count,size
 def event(self,a,b):
  if a==b:return None
  d=self.pred[a]|(1<<a)|self.pred[b];u=self.succ[a]|self.succ[b]|(1<<b)
  if d&u:return None
  return d,self.full&~(d|u)
 def predicted(self):
  n=self.n;ni,ss=self.stats(self.full);rows={};first=sum(not p for p in self.pred)
  for a in range(n):
   for b in range(n):
    e=self.event(a,b)
    if e is not None:rows[a,b]=self.stats(e[1])[0]
  return ni,1+ss,first+sum(rows.values()),rows
 def size_stats(self,M,wt):
  """For every attainable |I| in the induced poset: #ideals, min and max true modular weight."""
  R=[u for u in self.pi if M>>u&1];m=len(R);dp=[{} for _ in R];zero={0:(1,0,0)}
  def put(dest,k,C,lo,hi):
   a,b,c=dest.get(k,(0,lo,hi));dest[k]=a+C,min(b,lo),max(c,hi)
  out=dict(zero)
  for j,u in enumerate(R):
   z=self.y[u];t=v=0;co=[];W=[]
   for a in R[:j+1]:
    if self.y[a]<=z:t+=1;v+=wt[a]
    co.append(t);W.append(v)
   for i in range(-1,j):
    if i>=0 and self.y[R[i]]<=z:continue
    dd=t-(co[i] if i>=0 else 0);w=v-(W[i] if i>=0 else 0)
    for k,(num,l,h) in (zero if i<0 else dp[i]).items():put(dp[j],k+dd,num,l+w,h+w)
   for k,x in dp[j].items():put(out,k,*x)
  return out

def extremal(n,K):
 if not 0<=K<=n*(n-1)//2 or n<1:raise ValueError
 r=(1+isqrt(1+8*K))//2;s=K-r*(r-1)//2
 h=n-r+(1<<r)+(1<<s)-1
 sizes=n-r+r*(1<<(r-1))+(1<<s)-1+(s*(1<<(s-1)) if s else 0)
 return r,s,h,sizes+1

class NativeHull:
 count=Frontier.count
 price=Frontier.price
 def __init__(self,H,w,O,p,q,L0,G,R,bound=180000,earlier_test=True):
  pi=H.pi;n=H.n;self.n=n;self.full=full=H.full;t=H.tau
  l=[a for a,b in w];r=[b for a,b in w]
  for u in pi:
   if H.pred[u]:l[u]=max(l[u],1+max(l[a]for a in bits(H.pred[u])))
  for u in reversed(pi):
   if H.succ[u]:r[u]=min(r[u],min(r[a] for a in bits(H.succ[u]))-1)
  assert all(l[u]<=r[u] and 0<=l[u]<=r[u]<n for u in pi)
  L=[sum(1<<u for u in pi if l[u]>=a) for a in range(n+1)]
  D=[sum(1<<u for u in pi if r[u]<b) for b in range(n+1)]
  aval=[sum(1<<u for u in pi if l[u]<=a<=r[u])for a in range(n)];stats=Counter()
  @lru_cache(None)
  def complete(S):
   stats['candidate_ideals_checked']+=1
   if not earlier_test:return True
   k=S.bit_count();U=full^S
   for a in range(k+1):
    if (S&L[a]).bit_count()>k-a:stats['prefix_suffix_release_reject']+=1;return False
   for b in range(k,n+1):
    if (U&D[b]).bit_count()>b-k:stats['prefix_suffix_deadline_reject']+=1;return False
   return True
  @lru_cache(None)
  def eligible(S):
   k=S.bit_count()
   if k==n:return 0
   C=aval[k]&~S;out=0
   for u in bits(C):
    if not(H.pred[u]&~S) and complete(S|1<<u):out|=1<<u
   return out
  self.rows=[];self.key=[];self.order=[];self.start=0;self.num_transitions=0;self.peak_layer=0;self.os={0:0}
  def node(S,prev):
   j=len(self.key)
   if j>=bound:raise FrontierLimit('unanimity raw state cap')
   self.key.append((0,S,prev));self.rows.append([]);return j
  cur={(0,-1):node(0,-1)}
  for k in range(n):
   nxt={};self.peak_layer=max(self.peak_layer,len(cur))
   for (S,last),i in cur.items():
    self.order.append(i);prefix=self.os[S]
    for v in bits(eligible(S)):
     T=S|1<<v;self.os[T]=prefix+O[v];t=T,v
     if t not in nxt:nxt[t]=node(T,v)
     j=nxt[t];dc=(L0+prefix)*p[v]+q[v]*O[v];self.rows[i].append((j,last,v,dc,0 if last<0 else G[last][v],0 if last<0 else R[last][v]));self.num_transitions+=1
   cur=nxt
  self.finish=node(full,-2);self.order.extend(cur.values());self.order.append(self.finish);self.native_terminal_last_count=len(cur);self.num_states=len(self.rows);self.num_physical_transitions=self.num_transitions
  for (S,last),i in cur.items():assert S==full;self.rows[i].append((self.finish,last,-1,0,0,0));self.num_transitions+=1
  self.stats=dict(stats);assert cur and len(self.key)==len(self.order)
