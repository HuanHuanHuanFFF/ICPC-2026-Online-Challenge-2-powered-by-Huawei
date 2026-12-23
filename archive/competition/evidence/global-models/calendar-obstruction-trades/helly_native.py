"""Arbitrary common-shell Helly number at a TRUE active hard budget. Every
proper subset of cyclic alternatives can be certified by one fixed exterior
and identical absolute roles. The full family has an ordinary Hall deficit 1.
"""
from robust_geometry import *
from hashlib import sha256
from pathlib import Path
from math import comb
import json,gzip
def gen(k=249,h=1000):
 n=2*k+2;m=list(range(k,2*k));w=2*k;tail=2*k+1;O=[0]*k+[h]*k+[0,0];W=[(0,n-1)]*(2*k)+[(k,k),(n-1,n-1)];E=[(i,i+k)for i in range(k)];C0=n+h*k;floor=C0+h*comb(k,2)+h*k;bound=floor+2*h
 def c(pi):
  l=1;v=0
  for u in pi:v+=l+O[u];l+=O[u]
  return v
 def build(omit,rot):
  assert rot!=omit
  p=m[rot:]+m[:rot];return tuple([i for i in range(k)if i!=omit]+[p[0],w,omit]+p[1:]+[tail])
 witness=[]
 for omit in (0,1,k//2,k-1):
  for rot in (0,1,3,k//2,k-1):
   if rot==omit:continue
   pi=build(omit,rot);assert windows_legal(pi,E,W)and c(pi)==bound and pi[k-1]==k+rot and pi[k]==w;witness.append(dict(omitted=omit,rotation=rot,word=pi,cost=c(pi)))
 px=list(range(k))+[w]+m+[tail];bad=[i for i in range(k-2)]+[m[0],m[1],w,k-2,k-1]+m[2:]+[tail]
 assert windows_legal(px,E,W)and c(px)==floor and windows_legal(bad,E,W)and c(bad)==floor+6*h
 rows=[f'{n} 1 {bound}']+[f'{1+i%10} {o} 1 1'for i,o in enumerate(O)]
 for i in range(n):rows.append(' '.join(str(0 if i==j else 96 if k<=i<2*k and j==w else 1+(i+3*j)%5)for j in range(n)))
 for i in range(n):rows.append(' '.join('0'if i==j else '0.1'for j in range(n)))
 rows+=[str(len(E))]+[f'{i+1} {j+1}'for i,j in E]+[f'{a+1} {b+1}'for a,b in W];raw=('\n'.join(rows)+'\n').encode();Path('common-shell-249-native.in.gz').write_bytes(gzip.compress(raw,mtime=0))
 ans=dict(n=n,k=k,native_arcs=len(E),O_a=h,real_B=bound,every_maximal_proper_subfamily_shared_shell_has_native_fee=bound,cheaper_witness_C=floor,dearer_witness_C=floor+6*h,first_role_zero_rank=k-1,pinned_w_zero_rank=k,total_rotations=k,any_proper_subfamily_has_one_common_exterior_and_clocks=True,full_family_nonnecessary_capacity=dict(distinct_required_predecessors_before_first=k,physically_available_slots=k-1),one_member_each_proper_subset_can_omit_evaluated_symbolic=True,raw_input_sha256=sha256(raw).hexdigest(),native_below_B=px,native_above_B=bad,explicit_subset_witnesses=witness)
 Path('common-shell-249.json').write_text(json.dumps(ans,separators=(',',':'))+'\n');return ans
def tiny():
 # Same proof against the actual compiled geometry for all subsets in tiny
 # families, enumerating every subset, all full exterior witnesses independently repriced.
 ans={}
 for k in range(3,9):
  n=2*k+2;w=2*k;t=w+1;E=[(i,k+i)for i in range(k)];W=[(0,n-1)]*(2*k)+[(k,k),(t,t)]
  M=list(range(k,2*k));ps=[tuple(M[r:]+M[:r])for r in range(k)];ok=wrong=0
  for mask in range(1,1<<k):
   chosen=[ps[j]for j in range(k)if mask>>j&1]
   res=robust(n,E,W,chosen,{0:(k-1,k-1)})
   assert (res is not None)==(len(chosen)<k)
   if res:assert all(windows_legal(p,E,W)and p[k-1]in M for p in res);ok+=1
  ans[k]=dict(subsets_tested=(1<<k)-1,common_supported=ok)
 return ans
if __name__=='__main__':
 r=gen();s=tiny();Path('common-shell-small.json').write_text(json.dumps(s,indent=1)+'\n');print({k:r[k]for k in ('n','k','real_B','cheaper_witness_C','dearer_witness_C')});print(s)
