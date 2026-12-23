from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'global-contact-rent'))
from global_rent import Physical,fee_set_cover
from itertools import permutations,product
from math import comb,factorial
import json
def setup(k,L0=1):
 # Every pair starts with job 2i and ends with job 2i+1. The first is two equal highs.
 n=2*k;D=Physical([1,1]+[0,1]*(k-1),[1]*n,L0=L0);w=[(i,i+1) for i in range(0,n,2)]
 return D,w
def explicit(D,words,active,ban):
 tokens=D.tokens([w for i,w in enumerate(words) if i in active]);top=D.sorted(tokens);bad=1
 if ban and top[-1][-1]==bad:
  # Try each allowable last actual token, others kept in proven Smith order, evaluating raw ledger via a prefix formula.
  O,P=D.attrs(tuple(z for t in top for z in t));prefO=prefP=0;old=D.inner(tuple(z for t in top for z in t));best=None;bestI=None
  for i,t in enumerate(top):
   o,p=D.attrs(t);prefO+=o;prefP+=p
   if t[-1]==bad:continue
   debt=(O-prefO)*p-o*(P-prefP)
   if best is None or debt<best:best=debt;bestI=i
  assert bestI is not None
  top.append(top.pop(bestI))
 pi=tuple(v for w in top for v in w);assert not ban or pi[-1]!=bad
 pos={v:i for i,v in enumerate(pi)};assert all(pos[words[i][1]]==1+pos[words[i][0]] for i in active)
 return D.native(pi),pi
def micro():
 out=[]
 for k in range(2,5):
  D,w=setup(k);P=list(permutations(range(2*k)));v,_=fee_set_cover(D,w,P);z,_=fee_set_cover(D,w,[p for p in P if p[-1]!=1]);base=v[0]
  for m in range(1<<k):
   ss={i for i in range(k) if m>>i&1};s=len(ss-{0});ft=base+comb(s,2);added=2*int(len(ss)==k)
   assert v[m]==ft==explicit(D,w,ss,False)[0] and z[m]==ft+added==explicit(D,w,ss,True)[0]
  delta=sum((z[m]-v[m])*(-1)**(k-m.bit_count()) for m in range(1<<k));assert delta==2
  out.append(dict(pairs=k,n=2*k,raw_permutations=factorial(2*k),all_original_subset_minima_each_calendar=1<<k,all_lower_order_differences_between_calendars=0,top_mixed_difference_of_original_minima=delta))
 return out
def full():
 k=250;D,w=setup(k,200000);allS=set(range(k));base=D.optimum([])[0];B=base+comb(k-1,2)
 free,pi0=explicit(D,w,allS,False);ban,pi=explicit(D,w,allS,True);assert free==B and ban==B+2
 v=[]
 for i in range(k):
  val,p=explicit(D,w,allS-{i},True);assert val==B if i==0 else val==B-(k-2);assert len(p)==500;v.append(val)
 sample=[]
 for m in (0,1,2,5,17,248,249):
  S=set(range(m));f,a=explicit(D,w,S,False);b,p=explicit(D,w,S,True);assert f==b;sample.append([m,f])
 return dict(n=D.n,total_disjoint_original_demands=k,L0=D.L0,p_q=1,O='(1,1), followed by 249 copies of (0,1)',only_nondefault_window='label 1 in [0,498] instead of [0,499]',DAG_empty=True,B=B,unrestricted_minimum_no_demands=base,all_demands_raw_true_min_without_one_forbidden_seat=free,all_demands_raw_true_min_with_ban=ban,min_after_deleting_distinguished_demand=v[0],min_after_deleting_any_ordinary_demand=v[1],all_250_single_deletions_have_raw_passing_word=True,proper_subset_fee_differences_between_calendars='identically zero by formula, not 2^250 enumeration',highest_mobius_changed_by=2,actual_free_witness=pi0,actual_restricted_all_demand_witness=pi,additional_checked_subset_sizes=sample)
if __name__=='__main__':print(json.dumps(dict(micro=micro(),one_date_native_500=full()),indent=2))
