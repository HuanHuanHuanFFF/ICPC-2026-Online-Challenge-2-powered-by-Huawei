from itertools import combinations,permutations
import heapq, glob, statistics
from random import Random

def envelope(W,O):
 n=len(O); lo=[0]*(n+1);low=min(O)
 for k in range(1,n+1):
  must=[O[i] for i,(l,r) in enumerate(W) if r<=k]
  pick=heapq.nsmallest(k-len(must),(O[i] for i,(l,r) in enumerate(W) if l<=k<r))
  assert len(must)+len(pick)==k
  lo[k]=max(lo[k-1]+low,sum(must)+sum(pick))
 return lo

def oneway(W,O,P):
 lo=envelope(W,O); n=len(O)
 mx=[0]*(n+1); head=[[] for _ in mx]
 for i,(l,r) in enumerate(W):head[l].append(i)
 # Relax deadlines: maximum p among jobs already released on monotonically increasing prices.
 # This is exact by exchange, though deadline-free.
 pq=[]; forward=0
 for i in range(1,n+1):
  for x in head[i]:heapq.heappush(pq,-P[x])
  forward+=-heapq.heappop(pq)*lo[i-1]
 # Relax releases, retain deadlines. In reverse, assign minimum p among allowed.
 pq=[]; tail=[[] for _ in mx]; backward=0
 for i,(l,r) in enumerate(W):tail[r].append(i)
 for i in range(n,0,-1):
  for x in tail[i]:heapq.heappush(pq,P[x])
  backward+=heapq.heappop(pq)*lo[i-1]
 return max(forward,backward)

def calc(W,O,P,F):
 n=len(O);reach=[0]*n
 for x,y in F:reach[x]|=1<<y
 for k in range(n):
  for i in range(n):
   if reach[i]>>k&1:reach[i]|=reach[k]
 a=sorted(range(n),key=lambda x:O[x]/P[x])
 prior=0
 for x,y in combinations(a,2):
  u=O[x]*P[y];v=O[y]*P[x]
  prior+=v if reach[y]>>x&1 or W[y][1]<W[x][0] else u
 top=oneway(W,O,P)
 back=oneway([(n+1-r,n+1-l) for l,r in W],P,O)
 return prior,max(top,back)

def small():
 rng=Random(571);count=0;win=0;best=None
 for trial in range(350):
  n=rng.randrange(3,8);O=[rng.randrange(15) for _ in range(n)];P=[rng.randrange(1,16) for _ in range(n)]
  W=[(rng.randrange(1,x+2),rng.randrange(x+1,n+1)) for x in range(n)]
  F={(x,y) for x,y in combinations(range(n),2) if rng.randrange(8)==0}
  a,b=calc(W,O,P,F);v=10**9
  for s in permutations(range(n)):
   h={x:i+1 for i,x in enumerate(s)}
   if all(l<=h[x]<=r for x,(l,r) in enumerate(W)) and all(h[x]<h[y] for x,y in F):
    v=min(v,sum(O[x]*P[y] for x,y in combinations(s,2)));count+=1
  assert max(a,b)<=v
  if b>a:
   win+=1
   if best is None or b-a>best[0]:best=(b-a,O,P,W,F,a,b,v)
 print('tiny legal words',count,'wins over Smith mandatory',win,'best',best,flush=True)
def read(f):
 a=iter(open(f).read().split());n=int(next(a));L=int(next(a));B=int(next(a));O=[];P=[];const=0
 for i in range(n):
  next(a);o,p,q=[int(next(a)) for _ in range(3)];O.append(o);P.append(p);const+=L*p+q*o
 for i in range(2*n*n):next(a)
 F=[(int(next(a))-1,int(next(a))-1) for _ in range(int(next(a)))]
 W=[(int(next(a)),int(next(a))) for _ in range(n)]
 return W,O,P,F,const,B
if __name__=='__main__':
 small()
 for f in sorted(glob.glob('../../inputs/frozen4/*.in'))[::3]:
  W,O,P,F,c,B=read(f)
  a,b=calc(W,O,P,F)
  print(f.split('/')[-1],len(O),'smith_gap',B-c-a,'env_gap',B-c-b,'gain',b-a,flush=True)
