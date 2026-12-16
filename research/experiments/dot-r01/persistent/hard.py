"""Budget-stress cases with independent exact witnesses; no submission or outside data."""
import bench as e
import numpy as np
import sys, pathlib, random
from pathlib import Path
def write(z,path,wit):
 with open(path,'w') as f:
  n=z.n
  print(n,z.L,z.B,file=f)
  def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
  for i in range(n):print(fp(z.Q//n),z.o[i],z.p[i],z.q[i],file=f)
  for mat in z.s,z.r:
   for row in mat:print(' '.join(map(fp,row.tolist())),file=f)
  print(len(z.edges),file=f)
  for x,y in z.edges:print(x+1,y+1,file=f)
  for x,y in z.windows:print(x+1,y+1,file=f)
 assert e.score(e.parse(path),wit)['status']=='ok'
 Path(str(path)+'.witness').write_text(' '.join(str(x+1) for x in wit)+'\n')
def exact(start,order,p,o,w,pr):
 # Exact precedence-constrained dynamic program with arbitrary intervals.
 n=len(order);K=1<<n
 C=[10**30]*K;C[0]=0;back=[0]*K;F=[0]*K
 a=[int(p[x]) for x in order];b=[int(o[x]) for x in order]
 allow=[sum(1<<j for j,x in enumerate(order) if w[x][0]<=i+start<=w[x][1]) for i in range(n)]
 for m in range(K-1):
  if C[m]==10**30:continue
  mask=allow[m.bit_count()]&~m
  while mask:
   r=mask&-mask;mask^=r;j=r.bit_length()-1
   if pr[j]&~m:continue
   h=m|r;F[h]=F[m]+b[j]
   v=C[m]+F[m]*a[j]
   if v<C[h]:C[h]=v;back[h]=j
 assert C[-1]<10**30
 i=K-1;res=[]
 while i:
  j=back[i];res.append(order[j]);i^=1<<j
 return res[::-1]
def make(kind,n,seed):
 path=Path(f'cases/{kind}-{n}-{seed}.in')
 if path.exists():return
 rng=np.random.default_rng(seed+n+147)
 o=rng.integers(0,50001,n);p=rng.integers(1,10001,n);q=rng.integers(1,10001,n)
 s=rng.integers(0,100001,(n,n));r=rng.integers(0,1001,(n,n));np.fill_diagonal(s,0);np.fill_diagonal(r,0)
 L=int(rng.integers(1,200001))
 edges=set()
 ids=rng.permutation(n).tolist()
 w=np.zeros((n,2),dtype=np.int64);w[:,1]=n-1
 wit=[]
 if kind.startswith('tile'):
  k=int(kind[4:])
  for start in range(0,n,k):
   order=ids[start:start+k]
   size=len(order);pr=[0]*size
   for i,x in enumerate(order):
    w[x,0]=start;w[x,1]=start+size-1
    if rng.random()<.7:w[x,0]=rng.integers(start,start+i+1)
    if rng.random()<.7:w[x,1]=rng.integers(start+i,start+size)
    for j,y in enumerate(order[:i]):
     if rng.random()<.12:edges.add((y,x));pr[i]|=1<<j
   wit+=exact(start,order,p,o,w,pr)
 elif kind.startswith('chainsopt'):
  # No release limits, disjoint chains. Exact by merging increasing-density (O/p) prefix bundles.
  nc=int(kind[9:]); chains=[[] for _ in range(nc)]
  for x in ids:chains[int(rng.integers(nc))].append(x)
  groups=[]
  for chain in chains:
   edges.update(zip(chain,chain[1:]))
   st=[]
   for x in chain:
    st.append([int(o[x]),int(p[x]),[x]])
    while len(st)>1 and st[-2][0]*st[-1][1]>=st[-1][0]*st[-2][1]:
     a,b,U=st.pop();st[-1][0]+=a;st[-1][1]+=b;st[-1][2]+=U
   groups+=st
  groups.sort(key=lambda x:x[0]/x[1])
  wit=[x for _,_,U in groups for x in U]
 elif kind.startswith('perturb'):
  noise=int(kind[7:])/100
  rank=o/(o+5*p)+rng.normal(size=n)*noise
  wit=np.argsort(rank).tolist()
  for i,x in enumerate(wit):
   w[x,0]=max(0,i-int(rng.integers(0,n//3+1)));w[x,1]=min(n-1,i+int(rng.integers(0,n//3+1)))
   if i>0:
    for _ in range(int(rng.integers(0,5))):edges.add((wit[int(rng.integers(i))],x))
 else:raise ValueError(kind)
 E=np.array(sorted(edges),np.int64).reshape(-1,2)
 z=e.Instance(n,L,10**15,n*50000,o,p,q,s,r,E,w)
 cost=e.score(z,wit)['cost'];z.B=cost
 write(z,path,wit)
if __name__=='__main__':
 import concurrent.futures
 kinds='tile8:480 tile13:494 tile16:400 tile18:126 chainsopt3:480 chainsopt10:500 chainsopt22:500 chainsopt80:400 perturb2:500 perturb5:500 perturb7:380'
 if len(sys.argv)>=2:kinds=sys.argv[1]
 seed=int(sys.argv[2]) if len(sys.argv)>=3 else 103
 with concurrent.futures.ProcessPoolExecutor(5) as pool:
  fs=[pool.submit(make,j.split(':')[0],int(j.split(':')[1]),seed) for j in kinds.split()]
  for f in fs:f.result()
 print(kinds)
