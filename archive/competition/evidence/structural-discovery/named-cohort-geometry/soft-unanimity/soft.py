"""Original-DAG, original-dates exact physical frontier under a bounded number of violated parent agreements."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'unanimity-staircase'))
from staircase import Stair,bits,Frontier,FrontierLimit
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'certified-landmarks'))
from landmarks import prop,physical
from collections import Counter
from functools import lru_cache
def violations(pi,P):
 s=0;z=[]
 for v in pi:
  for u in bits(P.pred[v]&~s):z.append((u,v))
  s|=1<<v
 return tuple(z)
def deletion_boundaries(P,w):
 z=0;M=0;T=0;gone=[];i=0
 for blk in P.blocks[:-1]:
  for v in blk:M|=1<<v
  for v in w[i:i+len(blk)]:T|=1<<v
  i+=len(blk)
  if T!=M:gone.append(i)
 return gone
def cross_count(S,H):return sum((H.pred[u]&~S).bit_count()for u in bits(S))
def single_extra(H):
 """Compute cut-one prefix families without generating the prefix sets. Each
 cover contributes one rank-2 induced ideal count with a forced downset/upset."""
 N=H.n;out={};total=0
 for v in H.pi:
  for u in bits(H.pred[v]):
   if H.succ[u]&H.pred[v]:continue
   down=H.pred[v]^(1<<u);up=H.succ[u]|1<<u;assert not(down&up)
   n,_=H.stats(H.full&~(down|up));out[u,v]=n;total+=n
 return total,out
class SoftHull:
 count=Frontier.count
 price=Frontier.price
 def __init__(self,H,w,E,O,p,q,L,G,R,K,statecap=160000,edgecap=500000):
  n=self.n=H.n;full=self.full=H.full;self.K=K;self.key=[];self.rows=[];self.order=[];self.stats=stats=Counter();self.os={0:0};self.num_transitions=0
  self.H=H;WW=prop(w,E);assert WW;rp=[0]*n
  for u,v in E:rp[v]|=1<<u;assert H.pred[v]>>u&1
  allowed=[sum(1<<v for v,(l,r) in enumerate(WW)if l<=t<=r)for t in range(n)]
  due=[sum(1<<v for v,(l,r)in enumerate(WW)if r<=t)for t in range(n)]
  @lru_cache(None)
  def opts(S,b):
   pos=S.bit_count()
   if pos==n:return ()
   xy=allowed[pos]&~S;must=due[pos]&~S
   if must:
    if must&(must-1):return ()
    xy&=must
   z=[]
   for v in bits(xy):
    if rp[v]&~S:continue
    dh=(H.pred[v]&~S).bit_count()
    if dh<=b:z.append((v,dh))
   return z
  def node(S,last,d):
   if len(self.key)>=statecap:raise FrontierLimit('soft state cap')
   idx=len(self.rows);self.key.append((S,last,d));self.rows.append([]);return idx
  self.start=node(0,-1,0);cur={(0,-1,0):0};self.peak_layer=0
  for i in range(n):
   nxt={};self.peak_layer=max(self.peak_layer,len(cur))
   for (S,last,spent),idx in cur.items():
    self.order.append(idx);pref=self.os[S]
    for v,dh in opts(S,K-spent):
     T=S|1<<v;jkey=T,v,spent+dh
     if jkey not in nxt: nxt[jkey]=node(*jkey);self.os.setdefault(T,pref+O[v])
     j=nxt[jkey];self.rows[idx].append((j,last,v,(L+pref)*p[v]+q[v]*O[v],0 if last<0 else G[last][v],0 if last<0 else R[last][v]));self.num_transitions+=1
     if self.num_transitions>edgecap:raise FrontierLimit('soft edge cap')
   cur=nxt
  self.endstates=dict(cur);self.native_edges=self.num_transitions;self.finish=node(full,-2,-1);self.order.extend(cur.values());self.order.append(self.finish);self.num_states=len(self.rows);self.num_masks=len(self.os)
  for (S,last,d),idx in cur.items():assert S==full;self.rows[idx].append((self.finish,last,-1,0,0,0));self.num_transitions+=1
 def histogram(self):
  f=[0]*self.num_states;f[0]=1
  for u in self.order:
   for v,*_ in self.rows[u]:f[v]+=f[u]
  h=Counter()
  for (S,u,d),i in self.endstates.items():h[d]+=f[i]
  return dict(sorted(h.items()))
def nearest(P,word,e,w=None):
 """Return the inclusive t-interval of exact minimum consensus-Kendall repairs and their underlying span.
 Word is assumed to have exactly this one reversed consensus cover and to satisfy the given raw dates.
 """
 u,v=e;pi=tuple(word);a=pi.index(v);b=pi.index(u);assert a<b;m=b-a-1;inr=pi[a+1:b]
 assert not(any(P.pred[x]&((1<<u)|(1<<v))or P.succ[x]&((1<<u)|(1<<v))for x in inr))
 if w is None:return a,b,0,m
 lo=max(0,w[u][0]-a,w[v][0]-a-1);hi=min(m,w[u][1]-a,w[v][1]-a-1)
 for j,x in enumerate(inr,1):
  p=a+j
  if w[x][1]==p:lo=max(lo,j)
  if w[x][0]==p:hi=min(hi,j-1)
 return a,b,lo,hi
def repair(pi,a,b,t):
 word=tuple(pi);return word[:a]+word[a+1:a+1+t]+(word[b],word[a])+word[a+1+t:b]+word[b+1:]
