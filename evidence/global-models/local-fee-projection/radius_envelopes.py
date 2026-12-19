"""Exact interval arithmetic for the geometry-only position-specific local
prediction error (any nonlinear contiguous windows up to radius r) on S_500.
No native test instances, rankings or competitors. The bisection-free bounds
come directly from the missing-position graph energy and spectral gap.
"""
from fractions import Fraction as F
from pathlib import Path
import json
from projection import lags

def lapobs(n,r,x):
 p=[0]
 for q in x:p.append(p[-1]+q)
 y=[]
 for i in range(n):
  lo=max(0,i-r);hi=min(n,i+r+1)
  y.append((hi-lo)*x[i]-(p[hi]-p[lo]))
 return y

def certify(n,r,iterations=40):
 assert n>4*r
 # h=2b is missing outdegree minus missing indegree.
 h=[max(0,n-1-i-r)-max(0,i-r)for i in range(n)]
 num_missing=(n-r-1)*(n-r)//2;den=2;x=[0]*n
 for k in range(iterations):
  y=lapobs(n,r,x);x=[v*(den//2)+yy for v,yy in zip(h,y)];den*=n
 assert sum(x)==0 and sum(h)==0
 z=[n*q-y for q,y in zip(x,lapobs(n,r,x))]
 loss=F(num_missing,4)-F(sum(a*b for a,b in zip(h,x)),den)+F(sum(a*b for a,b in zip(x,z)),den**2)
 grad=[p-v*(den//2)for p,v in zip(z,h)];cert=F(sum(q*q for q in grad),(n-4*r)*den**2)
 baseline=F((n-1)*(n-2),24)
 lo,hi=(loss-cert)/baseline,loss/baseline
 assert 0<lo<=hi<1
 def ep(t):return [str(t.numerator),str(t.denominator)]
 return dict(observed_pair_radius=r,normalized_MSE_lower=ep(lo),normalized_MSE_upper=ep(hi),unexplained_lower=float(lo),unexplained_upper=float(hi),explained_fraction_approx=float(1-(lo+hi)/2),enclosure_width_exact=ep(hi-lo),enclosure_width_approx=float(hi-lo))
if __name__=='__main__':
 n=500;d={str(r):certify(n,r)for r in(1,2,4,8,16,32,64)}
 Path('radius-envelopes.json').write_text(json.dumps(dict(n=n,iteration_count=40,normalized_by='native placement-only minimum MSE, ratio universal over non-affinely-collinear inputs under the uniform distribution on all permutations',data=d),indent=1)+'\n')
 print([(r,d[r]['explained_fraction_approx'],d[r]['enclosure_width_approx'])for r in d])
