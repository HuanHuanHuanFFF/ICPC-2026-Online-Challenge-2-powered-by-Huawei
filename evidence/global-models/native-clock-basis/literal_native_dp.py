"""Independent true-money dynamic program for this particular native input family.
Reads an ordinal sequence of antichain bands from original arcs; within one band all
non-command jobs have equal O,p and agreeable dates, so sorting these labels cannot
lose a schedule. A named contiguous word is a separate single append action.
No clock ledger, quotes, Hall, numerical fitting, network flow or scientific libraries."""
from itertools import accumulate
def bands_derive(n,E,marked):
 S=set(range(n))-set(marked);ee=[(a,b)for a,b in E if a in S and b in S];out=[]
 while S:
  h=sorted(S-{b for a,b in ee if a in S});assert h;out.append(h);S-=set(h)
 assert {(a,b)for s,t in zip(out,out[1:])for a in s for b in t}==set(ee);return out
class DP:
 def __init__(self,V,E,W,H,c0):
  self.V=V;self.W=W;self.H=H;self.c0=c0;self.n=n=len(V);self.pre=[0]*n
  for u,v in E:self.pre[v]|=1<<u
  self.bands=bands_derive(n,E,H);self.X=[]
  for t in self.bands:
   if len(t)>1:assert len({V[u]for u in t})==1;assert all((v in self.H)==False for v in t)
   p=sorted(t,key=lambda u:(W[u][0],W[u][1],u));assert all(W[a][1]<=W[b][1]for a,b in zip(p,p[1:]));self.X+=p
  # All members of the same nonsingleton band have identical DAG comparabilities to
  # each chain marker (here none), needed for the canonical-order swap proof.
  for t in self.bands:
   for h in H:
    assert len({((u,h)in E,(h,u)in E)for u in t})==1
 def prepare(self,word,required_gap=None):
  V=self.V;pre=self.pre;W=self.W;H=self.H;Q=list(word);S=set(Q);X=[u for u in self.X if u not in S];A=[u for u in H if u not in S];nx=len(X);na=len(A);lq=len(Q)
  assert len(S)==lq and(not(lq)or required_gap is None or not set(Q)&set(H))
  xo=[0]+list(accumulate(V[u][0]for u in X));ao=[0]+list(accumulate(V[u][0]for u in A));qo=sum(V[u][0]for u in Q);XB=[0];AB=[0];qb=0
  for u in X:XB.append(XB[-1]|(1<<u))
  for u in A:AB.append(AB[-1]|(1<<u))
  for u in Q:qb|=1<<u
  # Precompute legal edges with their actual incremental prefix money.
  nodes=(nx+1)*(na+1)*2;ds=[[]for i in range(nodes)]
  def idx(i,j,b):return ((i*(na+1))+j)*2+b
  for i in range(nx+1):
   for j in range(na+1):
    for b in range(2):
     if not lq and not b:continue
     seat=i+j+b*lq;mask=XB[i]|AB[j]|(qb if b else 0);so=xo[i]+ao[j]+qo*b;r=idx(i,j,b)
     if i<nx:
      u=X[i]
      if not(pre[u]&~mask)and W[u][0]<=seat<=W[u][1]:ds[r].append((idx(i+1,j,b),so*V[u][1],(u,),None))
     if j<na:
      u=A[j]
      if not(pre[u]&~mask)and W[u][0]<=seat<=W[u][1]:ds[r].append((idx(i,j+1,b),so*V[u][1],(u,),None))
     if lq and not b and(required_gap is None or j==required_gap):
      pr=0;ins=mask;O=so
      for h,u in enumerate(Q):
       if pre[u]&~ins or not W[u][0]<=seat+h<=W[u][1]:break
       pr+=O*V[u][1];O+=V[u][0];ins|=1<<u
      else:ds[r].append((idx(i,j,1),pr,tuple(Q),seat))
  return ds,idx(0,0,0 if lq else 1),idx(nx,na,1)
 def run(self,graph,clock=None,witness=False):
  ds,src,tar=graph;d=[None]*len(ds);d[src]=self.c0;pred={}
  for r,edges in enumerate(ds):
   k=d[r]
   if k is None:continue
   for v,c,labels,t in edges:
    if t is not None and clock is not None and (t!=clock if isinstance(clock,int)else t not in clock):continue
    z=k+c
    if d[v]is None or z<d[v]:
     d[v]=z
     if witness:pred[v]=(r,labels)
  if not witness:return d[tar]
  if d[tar]is None:return None
  pieces=[];v=tar
  while v!=src:v,chunk=pred[v];pieces+=list(reversed(chunk))
  return d[tar],pieces[::-1]
