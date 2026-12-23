"""All-rank weighted exchange scans for a native DAG. No linear-extension enumeration.
No fixed/moving external windows may remove extensions when necessity is claimed.
"""
from rank_graph import intervals,closure
from math import gcd
from itertools import combinations
def det(a,b):return a[0]*b[1]-a[1]*b[0]
def arrowsFromV(V):
 return {(i,j):det(V[i],V[j])for i,j in combinations(range(len(V)),2)}
class Rollback:
 def __init__(self,n):
  self.par=list(range(n));self.sz=[1]*n;self.z=[0]*n;self.g=0;self.hist=[];self.ops=0
 def find(self,i):
  u=0
  while i!=self.par[i]:u+=self.z[i];i=self.par[i]
  return i,u
 def add(self,i,j,c):
  self.ops+=1;a,di=self.find(i);b,dj=self.find(j);v=c-di+dj;old=self.g
  if a==b:
   self.g=gcd(self.g,abs(v));self.hist.append((None,None,None,old));return
  if self.sz[a]>self.sz[b]:a,b=b,a;v=-v
  self.hist.append((a,b,self.sz[b],old));self.par[a]=b;self.sz[b]+=self.sz[a];self.z[a]=v
 def rollback(self,len0):
  while len(self.hist)>len0:
   a,b,sz,self.g=self.hist.pop()
   if a is not None:self.par[a]=a;self.sz[b]=sz;self.z[a]=0
class RankTariff:
 def __init__(self,n,edges,D):
  self.n=n;self.E=blocks=intervals(n,edges);self.D=D
  m=1
  while m<n-1:m*=2
  tree=[[]for _ in range(2*m)]
  for (i,j),(a,b) in blocks.items():
   a+=m;b+=m+1
   while a<b:
    if a&1:tree[a].append((i,j,D[i,j]));a+=1
    if b&1:b-=1;tree[b].append((i,j,D[i,j]))
    a//=2;b//=2
  R=Rollback(n);self.g=0;self.rankg=[];self.z=[]
  def dfs(i):
   old=len(R.hist)
   for row in tree[i]:R.add(*row)
   if i>=m:
    if i-m<n-1:
     self.g=gcd(self.g,R.g);self.rankg.append(R.g);self.z.append([R.find(j)[1] for j in range(n)])
   else:dfs(2*i);dfs(2*i+1)
   R.rollback(old)
  dfs(1);self.pulls=R.ops;self.table=[[0]*n for i in range(n)]
  for j in range(n-2,-1,-1):
   for i in range(n):self.table[i][j]=self.table[i][j+1]+self.z[j][i]
 def val(self,pi):return sum(self.table[i][t]for t,i in enumerate(pi))
def triangle_gcd(n,edges,D):
 adj=[0]*n
 for i,j in intervals(n,edges):adj[i]|=1<<j;adj[j]|=1<<i
 g=cnt=0;w=None
 for i in range(n):
  for j in range(i+1,n):
   if not adj[i]>>j&1:continue
   mask=adj[i]&adj[j]&~((1<<(j+1))-1)
   while mask:
    low=mask&-mask;k=low.bit_length()-1;v=D[i,j]+D[j,k]-D[i,k];g=gcd(g,abs(v));cnt+=1;mask-=low
    if v and w is None:w=(i,j,k,v)
 return g,cnt,w
def truepair(pi,V):
 l=C=0
 for i in pi:C+=l*V[i][1];l+=V[i][0]
 return C
def alltop(n,ed):
 p,_=closure(n,ed);pi=[]
 def f(use):
  if len(pi)==n:yield tuple(pi);return
  for i in range(n):
   if not(use>>i&1)and use&p[i]==p[i]:pi.append(i);yield from f(use|1<<i);pi.pop()
 yield from f(0)
