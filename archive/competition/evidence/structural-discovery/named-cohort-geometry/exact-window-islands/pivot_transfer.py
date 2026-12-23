"""Exact native middle-cut transfer law for freely mobile singleton labels between
independent fixed-side precedence regions. All fees are original physical ledger charges.
Physical separator window(s) then impose exact side cardinality (not dropped).
"""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'global-contact-rent'))
from island_spectra import Spectrum,Physical,paircost
from fractions import Fraction
from itertools import combinations
class Pivot:
 def __init__(self,D,L,R,mobiles,hinge,tail=()):
  # L and R are internally optimized fixed-side DAG spectra. Hinge/tail are indivisible words.
  self.D=D;self.L=tuple(L);self.R=tuple(R);self.hinge=tuple(hinge);self.tail=tuple(tail);self.OH,self.PH=D.attrs(hinge)
  self.x=tuple(sorted(mobiles,key=lambda v:(Fraction(D.O[v],D.p[v]),v)));M=self.x;self.k=len(M);self.attrs=[(D.O[v],D.p[v]) for v in M]
  self.lp=[a for S in L for a in S.profile];self.rp=[a for S in R for a in S.profile]
  self.d=[o*self.PH-self.OH*p+
          sum(paircost((o,p),b)-b[0]*p for b in self.lp)+
          sum(o*b[1]-paircost((o,p),b) for b in self.rp) for o,p in self.attrs]
  self.w={(i,j):self.attrs[j][0]*self.attrs[i][1]-self.attrs[i][0]*self.attrs[j][1] for i,j in combinations(range(self.k),2)}
  self.base,self.pi0=self.physical(set())
 def physical(self,left):
  def side(bg,ids):
   groups=[]
   for i,S in enumerate(bg):
    if S.rawblocks is None:raise ValueError("need a real attaining order to report an absolute C")
    for j,(a,word) in enumerate(zip(S.profile,S.rawblocks)):groups.append((Fraction(a[0],a[1]),i,j,word))
   for i in ids:
    u=self.x[i];groups.append((Fraction(self.D.O[u],self.D.p[u]),len(bg)+i,0,(u,)))
   return tuple(v for k,i,j,w in sorted(groups) for v in w)
  pi=side(self.L,left)+self.hinge+side(self.R,(i for i in range(self.k) if i not in left))+self.tail
  assert len(pi)==self.D.n==len(set(pi));return self.D.native(pi),pi
 def fee(self,left):
  return self.base+sum(self.d[i] for i in left)+sum(a for (i,j),a in self.w.items() if i not in left and j in left)
 def marginal(self,j):return self.d[j]+sum(self.w[i,j] for i in range(j))
 def affine_upper(self,left):return self.base+sum(self.marginal(i) for i in left)
def three_job():
 D=Physical([0,3,2],[1,3,1]);z=Pivot(D,[],[],[1,2],[0]);a=[]
 for t in range(3):
  vals=[]
  for I in combinations(range(2),t):
   C,pi=z.physical(set(I));assert C==z.fee(set(I));vals.append((C,pi))
  a.append(min(vals))
 assert 2*a[1][0]>a[0][0]+a[2][0]
 return dict(native_DAG_empty=True,only_required_original_date='pivot 0 at slot y, varying y',O=D.O,p=D.p,L0=1,q=D.q,complete_profile=a,twice_middle_minus_endpoints=2*a[1][0]-a[0][0]-a[2][0],no_linear_side_price_can_support_middle=True)
