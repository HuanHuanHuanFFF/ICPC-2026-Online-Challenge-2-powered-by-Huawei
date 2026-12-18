from envelope import calc,read
from itertools import permutations,combinations
from random import Random
import glob,heapq

def scoped(W,O,P,F,word,k):
 n=len(O);cross=sum(O[x] for x in word[:k])*sum(P[x] for x in word[k:])
 a=b=cross
 for ids,lo,hi in [(word[:k],0,k),(word[k:],k,n)]:
  mp={x:i for i,x in enumerate(ids)}
  w=[(max(1,W[x][0]-lo),min(hi-lo,W[x][1]-lo)) for x in ids]
  edge=[(mp[x],mp[y]) for x,y in F if x in mp and y in mp]
  j,h=calc(w,[O[x] for x in ids],[P[x] for x in ids],edge)
  a+=j;b+=max(j,h)
 return a,b

def strengthen(W,F):
 n=len(W); after=[0]*n;before=[0]*n
 for x,y in F:after[x]|=1<<y
 for k in range(n):
  for i in range(n):
   if after[i]>>k&1:after[i]|=after[k]
 for i in range(n):
  for j in range(n):
   if after[i]>>j&1:before[j]|=1<<i
 lo=[max(l,1+before[i].bit_count()) for i,(l,r) in enumerate(W)]
 hi=[min(r,n-after[i].bit_count()) for i,(l,r) in enumerate(W)]
 for _ in range(n):
  done=True
  for x,y in F:
   if lo[y]<lo[x]+1:lo[y]=lo[x]+1;done=False
   if hi[x]>hi[y]-1:hi[x]=hi[y]-1;done=False
  if done:break
 return list(zip(lo,hi))

def edf(W,F):
 n=len(W);l=[x for x,y in W];r=[y for x,y in W];succ=[[]for _ in W];deg=[0]*n
 for x,y in F:succ[x].append(y);deg[y]+=1
 q=[i for i in range(n)if not deg[i]]
 for x in q:
  for y in succ[x]:
   l[y]=max(l[y],l[x]+1);deg[y]-=1
   if not deg[y]:q.append(y)
 for x in q[::-1]:
  for y in succ[x]:r[x]=min(r[x],r[y]-1)
 h=[];todo=sorted(range(n),key=lambda x:l[x]);p=0;out=[]
 for t in range(1,n+1):
  while p<n and l[todo[p]]<=t:heapq.heappush(h,(r[todo[p]],todo[p]));p+=1
  if not h:return None
  v,x=heapq.heappop(h)
  if v<t:return None
  out.append(x)
 return out

def synth():
 R=Random(4827);hits=0
 for trial in range(2500):
  n=7;k=5;W=[(R.randrange(1,t+2),R.randrange(t+1,n+1)) for t in range(n)]
  O=[R.randrange(2,24) for _ in W];P=[R.randrange(2,24) for _ in W];F=[]
  q0=list(range(n))
  a,b=scoped(W,O,P,F,q0,k)
  if b<=a:continue
  vals=[]
  for q in permutations(q0):
   if all(W[x][0]<=i<=W[x][1] for i,x in enumerate(q,1)):
    vals.append((sum(O[x]*P[y] for x,y in combinations(q,2)),q))
  c,q=min(vals); B=max(a,c)
  if b<=B:continue
  ref=min(v for v,q in vals if set(q[:k])==set(q0[:k]))
  assert a<=B<b<=ref
  print('synthetic',O,P,W,'k',k,'CutSmith',a,'envelope',b,'scope optimum',ref,'B',B,'global feasible',q,c)
  hits+=1
  if hits==2:return
 raise RuntimeError('no witnesses')
if __name__=='__main__':
 synth()
 for f in sorted(glob.glob('../../inputs/frozen4/*.in'))[::3]:
  W,O,P,F,C,B=read(f); W=strengthen(W,F); z=edf(W,F); assert z
  n=len(z);rows=[]
  for k in [n//4,n//2,3*n//4]:
   a,b=scoped(W,O,P,F,z,k);rows.append((b-a, B>=a+C and B<b+C))
  print(f.split('/')[-1],rows)
