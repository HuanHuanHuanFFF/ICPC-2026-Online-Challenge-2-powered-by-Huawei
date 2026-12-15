"""Synthetic exact-cost tiles with chain reachability, independent tuple-prefix DP."""
import os
os.environ['OPENBLAS_NUM_THREADS']='1'
from pathlib import Path
import numpy as np, functools,time
from hard import write
import bench as b
def generate(width,length,tiles,seed):
 n=width*length*tiles;assert n<=500
 path=Path(f'cases/lanes{width}x{length}-{n}-{seed}.in')
 if path.exists():return path
 rg=np.random.default_rng(seed+width*111+length*17)
 ids=rg.permutation(n).tolist()
 P=rg.integers(1,10001,n);O=rg.integers(0,50001,n);Q=rg.integers(1,10001,n)
 S=rg.integers(0,100001,(n,n));R=rg.integers(0,1001,(n,n));np.fill_diagonal(S,0);np.fill_diagonal(R,0)
 edges=set();win=np.zeros((n,2),np.int64);wit=[];num=0;cnt=[]
 step=width*length
 for start in range(0,n,step):
  group=ids[start:start+step]
  lane=rg.permutation(np.arange(step)%width).tolist();streams=[[] for _ in range(width)];pos={};pred={}
  for i,x in enumerate(group):
   a=streams[lane[i]];pos[x]=(lane[i],len(a));pred[x]=[]
   if a:edges.add((a[-1],x))
   a.append(x);win[x]=start,start+step-1
   if rg.random()<.38:win[x,0]+=int(rg.integers(i+1))
   if rg.random()<.38:win[x,1]=start+i+int(rg.integers(step-i))
   if i and rg.random()<.34:
    y=group[int(rg.integers(i))]
    if pos[y][0]!=pos[x][0]:edges.add((y,x));pred[x].append(pos[y])
  prefix=[[0]+np.cumsum(O[a]).tolist()for a in streams];back={};INF=10**28
  @functools.cache
  def solve(state):
   k=sum(state)
   if k==step:return 0
   mass=sum(e[r] for e,r in zip(prefix,state));best=INF
   for i,q in enumerate(state):
    if q==length:continue
    x=streams[i][q]
    if win[x,0]>start+k or win[x,1]<start+k:continue
    if any(state[l]<=j for l,j in pred[x]):continue
    child=state[:i]+(q+1,)+state[i+1:]
    result=solve(child)+mass*int(P[x])
    if result<best:best=result;back[state]=(x,child)
   return best
  state=(0,)*width
  assert solve(state)<INF
  cnt.append(solve.cache_info().currsize)
  for i in range(step):x,state=back[state];wit.append(x)
  solve.cache_clear()
 z=b.Instance(n,12345,10**15,n*50000,O,P,Q,S,R,np.array(sorted(edges)),win)
 z.B=b.score(z,wit)['cost'];write(z,path,wit)
 print(path,'states',sum(cnt),'max',max(cnt),'cost',z.B,flush=True)
 return path
if __name__=='__main__':
 for w,l,k in [(4,12,10),(5,9,11),(6,7,11),(7,6,11),(8,5,10),(4,16,7)]:
  generate(w,l,k,6913)
