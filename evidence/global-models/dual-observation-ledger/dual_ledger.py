from fractions import Fraction as F
from itertools import combinations
from math import gcd,comb
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'local-fee-projection'))
from projection import solve

def det(v,w):return v[0]*w[1]-v[1]*w[0]
def pair(V,pi):
 cash=exposure=0
 for i in pi:
  x,y=V[i];cash+=exposure*y;exposure+=x
 return cash
def shadow(windows):
 return {e for S in windows for e in combinations(sorted(S),2)}
def fromedge(z,i,j):return z.get((i,j),0)if i<j else -z.get((j,i),0)
def fit(n,coef,obs):
 E=list(combinations(range(n),2));L=[[0]*n for _ in range(n)];b=[F(0)]*n
 for i,j in E:
  if (i,j)in obs:continue
  L[i][i]+=1;L[j][j]+=1;L[i][j]-=1;L[j][i]-=1;b[i]+=coef[i,j];b[j]-=coef[i,j]
 p=solve(L,b);r={e:coef[e]-p[e[0]]+p[e[1]] for e in E if e not in obs};c={e:coef[e]-p[e[0]]+p[e[1]] for e in E if e in obs}
 assert all(sum(fromedge(r,i,j) for j in range(n))==0 for i in range(n))
 return p,c,r,sum(v*v for v in r.values())
class Dual:
 def __init__(self,V,wp,wi):
  self.V=V;self.n=n=len(V);self.gp=gp=shadow(wp);self.gi=gi=shadow(wi);E=list(combinations(range(n),2));D={ij:det(V[ij[0]],V[ij[1]])for ij in E};self.sym=F(sum(x for x,y in V)*sum(y for x,y in V)-sum(x*y for x,y in V),2)
  self.u,self.P,self.A,p=fit(n,{e:F(1,2)for e in E},gp);self.z,self.B,self.K,i=fit(n,D,gi);self.gp2=p;self.gi2=i;self.MSE=p*i/comb(n-1,2) if n>=3 else F(0)
 def predict(self,pi):
  n=self.n;ix={x:i for i,x in enumerate(pi)}
  return self.sym+F(sum((n-1-2*t)*self.z[x] for t,x in enumerate(pi)),2)+sum(b*(int(ix[i]<ix[j])-F(1,2))for (i,j),b in self.B.items())+sum(p*fromedge(self.K,pi[i],pi[j])for (i,j),p in self.P.items())
 def residual(self,pi):
  return sum(v*fromedge(self.K,pi[i],pi[j])for(i,j),v in self.A.items())

def modular(V,observed):
 n=len(V);edges={e:det(V[e[0]],V[e[1]])for e in combinations(range(n),2)if e not in observed}
 adj=[[]for _ in range(n)]
 for (i,j),c in edges.items():adj[i].append((j,c));adj[j].append((i,-c))
 z={};prev={};g=0;res={}
 for a in range(n):
  if a in z:continue
  z[a]=0;prev[a]=None;todo=[a]
  for i in todo:
   for j,c in adj[i]:
    if j not in z:
     z[j]=z[i]-c;prev[j]=i;todo.append(j)
 for (i,j),c in edges.items():
  r=c-z[i]+z[j];res[i,j]=r;g=gcd(g,abs(r))
 return g,z,res,prev
def integer_surrogate(V,obs,z,pi):
 n=len(V);ref=tuple(range(n));p={x:t for t,x in enumerate(pi)}
 # Integer anchoring: subtract cost change of each reversed pair in the
 # reference -> requested word. Native C(ref) establishes the intercept.
 return pair(V,ref)+sum((i-p[i])*z[i]for i in range(n))-sum((det(V[i],V[j])-z[i]+z[j]) for i,j in obs if p[i]>p[j])

def primitive(V,obs,cycle):
 n=len(V);k=len(cycle);plus=[];minus=[]
 for x,y in zip(cycle,cycle[1:]+cycle[:1]):
  assert tuple(sorted((x,y)))not in obs
  rest=[i for i in range(n)if i!=x and i!=y];a=(n-2)//2
  plus.append(tuple(rest[:a]+[x,y]+rest[a:]));minus.append(tuple(rest[:a]+[y,x]+rest[a:]))
 return plus,minus
