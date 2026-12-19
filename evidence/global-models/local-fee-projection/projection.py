"""Native O/p projection math for arbitrary tables on prespecified physical pair sites."""
from fractions import Fraction as F
from itertools import combinations
from collections import defaultdict
def grade(n,missing):
 a=[[]for _ in range(n)]
 for i,j in missing:
  assert i<j;a[i].append((j,-1));a[j].append((i,1))
 phi={}
 for u in range(n):
  if u in phi:continue
  phi[u]=0;q=[u]
  for v in q:
   for w,d in a[v]:
    if w not in phi:phi[w]=phi[v]+d;q.append(w)
    elif phi[w]!=phi[v]+d:return None
 return phi
def solve(M,b):
 """Rational Gaussian elimination on a consistent, possibly singular Gram/Laplacian system,
 treating unpivoted variables as zero. Small proof evaluator, not a CF implementation."""
 n=len(M);a=[[F(z)for z in row]+[F(y)]for row,y in zip(M,b)];p=[];i=0
 for j in range(n):
  k=next((v for v in range(i,n)if a[v][j]),None)
  if k is None:continue
  a[i],a[k]=a[k],a[i];z=a[i][j];a[i]=[v/z for v in a[i]]
  for k in range(n):
   if k==i or not a[k][j]:continue
   z=a[k][j];a[k]=[v-z*w for v,w in zip(a[k],a[i])]
  p.append(j);i+=1
 assert all(not any(row)for row in a[i:]);x=[F(0)]*n
 for i,j in enumerate(p):x[j]=a[i][-1]
 assert all(sum(y*z for y,z in zip(row,x))==v for row,v in zip(M,b));return x
def inner(a,b):return sum(x*y for x,y in zip(a,b))
def residual(target,columns):
 G=[[inner(a,b)for b in columns]for a in columns];v=[inner(a,target)for a in columns];alpha=solve(G,v);rest=[x-sum(z*c[i]for z,c in zip(alpha,columns))for i,x in enumerate(target)];assert all(inner(rest,c)==0 for c in columns);return inner(rest,rest),alpha
def cycle(n,v):
 e=list(combinations(range(n),2));r=[F(0)]*n
 for (i,j),z in zip(e,v):r[i]+=z;r[j]-=z
 return [z-(r[i]-r[j])/n for z,(i,j)in zip(v,e)]
def skewmodel(n,patterns):
 e=list(combinations(range(n),2));target=cycle(n,[F(1,2)]*len(e));cols=[cycle(n,[F((i,j)in pat) for i,j in e])for pat in patterns]
 return residual(target,cols)
def missing_ls(n,missing):
 L=[[0]*n for _ in range(n)];b=[F(0)]*n
 for i,j in missing:
  L[i][i]+=1;L[j][j]+=1;L[i][j]-=1;L[j][i]-=1;b[i]+=F(1,2);b[j]-=F(1,2)
 p=solve(L,b);return sum((F(1,2)-p[i]+p[j])**2 for i,j in missing),p
def lags(n,ds):
 assert n>=3 and all(0<d<n for d in ds);ds=tuple(ds);G=[[(n-d if d==k else 0)-F(2*min(d,n-d,k,n-k),n)for k in ds]for d in ds];b=[F((n-d)*(n-2*d),2*n)for d in ds];a=solve(G,b);norm=F((n-1)*(n-2),24);remain=norm-sum(z*t for z,t in zip(b,a));return remain/norm,a
def rect(a):
 n,m=len(a),len(a[0]);row=[sum(v,F(0))/m for v in a];col=[sum((a[i][j]for i in range(n)),F(0))/n for j in range(m)];mean=sum(row,F(0))/n
 return [F(a[i][j])-row[i]-col[j]+mean for i in range(n)for j in range(m)]
def two_types(A,B):
 K=[[int(i<j)for j in B]for i in A];P=[[int(i+1==j)for j in B]for i in A];Q=[[int(j+1==i)for j in B]for i in A];K,P,Q=map(rect,(K,P,Q));err,a=residual(K,[P,Q]);return err,a,inner(K,K)
