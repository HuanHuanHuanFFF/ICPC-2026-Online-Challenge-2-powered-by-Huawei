#!/usr/bin/env python3
"""Native order-fee lag projections; uniform permutation measure, skew label prices, not Pareto/score claims."""
from fractions import Fraction as F
from itertools import permutations, combinations
from pathlib import Path
import math, json, argparse
W=Path(__file__).resolve().parent
def dot(a,b):return sum(x*y for x,y in zip(a,b))
def grad_data(n,h):
 m=min(h,n-h);g=F(2*h*(n-h),n);b=F((n-h)*(n-2*h),n);gs=F(2*m,n);bs=n-h-gs
 return g,b,gs,bs
def explained(n,h):
 g,b,gs,bs=grad_data(n,h)
 return(g*g/(gs*F(n*n-1,3)),b*b/(bs*F((n-1)*(n-2),6))if bs else F(0))
def vecs(n,P,O):
 pair=list(combinations(range(n),2));D={(i,j):O[i]*P[j]-O[j]*P[i]for i in range(n)for j in range(n)}
 s=[sum(D[i,j]for j in range(n)) for i in range(n)]
 G={(i,j):F(s[i]-s[j],n)for i in range(n)for j in range(n)};B={ij:D[ij]-G[ij]for ij in D}
 norm=lambda v:sum(v[e]*v[e]for e in pair)
 return(s,D,G,B,norm(G),norm(B))
def exact_permutation_oracle(n,P,O,hs):
 s,D,G,B,GN,BN=vecs(n,P,O);pair=list(combinations(range(n),2))
 def evalA(A,jj,v):return sum(A[v[i],v[j]]for i,j in jj)
 def rows(h):return [(i,i+h)for i in range(n-h)]
 data=[]
 for v in permutations(range(n)):
  # 2*(C-E C) equals this true pair response.
  c=sum(O[v[i]]*P[v[j]]for i,j in pair);show=evalA(D,pair,v)
  assert 2*c-sum(O[i]*P[j]+O[j]*P[i]for i,j in pair)==show
  data.append([show]+[evalA(A,rows(h),v)for A in (G,B)for h in hs])
 z=math.factorial(n);col=list(zip(*data));J=len(hs)
 assert all(sum(v)==0 for v in col)
 V=F(dot(col[0],col[0]),z);V0=(F(n+1,3)*GN+BN/3)
 assert V==V0
 out=[]
 for k,h in enumerate(hs):
  g,b,_gg,_bb=grad_data(n,h);fg,fb=explained(n,h);XX=col[k+1];YY=col[J+k+1]
  vg=F(dot(XX,XX),z);vb=F(dot(YY,YY),z);cg=F(dot(col[0],XX),z);cb=F(dot(col[0],YY),z)
  assert cg==g*GN/(n-1) and cb==2*b*BN/((n-1)*(n-2)) and dot(XX,YY)==0
  frac=((cg*cg/vg if vg else 0)+(cb*cb/vb if vb else 0))/V
  r=(n+1)*GN/((n+1)*GN+BN)
  assert frac==r*fg+(1-r)*fb
  for l,k2 in enumerate(hs):
   mix=F(2*min(h,n-h,k2,n-k2),n)
   assert F(dot(XX,col[1+l]),z)==mix*GN/(n-1)
   assert F(dot(YY,col[1+J+l]),z)==2*((n-h)*int(h==k2)-mix)*BN/((n-1)*(n-2))
  out.append(str(frac))
 return dict(n=n,permutations=z,lags=hs,explained_fractions=out)
def run():
 n=500;M=10000;r=F(n+1)/(n+1+F((n-1)*(M-1)**2,(n+M-1)**2));assert r==F(18408243167,35038250000)
 P=[M]+[1]*(n-1);O=[M]+[0]*249+[2]*249+[1]
 x=[F(o)-F(sum(O),sum(P))*p for o,p in zip(O,P)];s=sum(P)
 gram=dot(x,x)*sum((p-F(s,n))**2 for p in P)-dot(x,[p-F(s,n)for p in P])**2
 G=F(s*s,n)*dot(x,x);assert G and (n+1)*G/((n+1)*G+gram)==r
 scored=[]
 for h in range(1,n):
  a,b=explained(n,h);p=r*a+(1-r)*b;scored.append((min(a,p),max(a,p),h, a,b))
 g,besth=max((lo,h)for lo,hi,h,a,b in scored);assert besth==166
 returns={h:(str(a),str(b),[float(lo),float(hi)])for lo,hi,h,a,b in scored if h in (1,166,167)}
 return {'method':'exact native pair-cost covariance over uniform physical permutations; no constraints or score improvement inferred','min_r_n500_M10000':str(r),'singlelag_bounds':returns,'minimax_single_h':besth,'worst_case_fraction_at_minimax':str(g),'wrapped_167_fraction_of_circulation_only':str(F(6*(n-2*167)**2,n*(n-1)*(n-2))),'tiny_literal_oracle':[exact_permutation_oracle(5,[1,4,2,7,5],[3,6,2,0,1],[1,2,3,4]),exact_permutation_oracle(6,[1,1,1,1,1,1],[4,1,2,0,3,7],[1,2,3])]}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');a=p.parse_args();o=run();t=json.dumps(o,indent=2)+'\n';print(t,end='')
 if a.save:(W/'lag-spectrum-rechecked.json').write_text(t)
