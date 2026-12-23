"""Closed-form one arbitrary conditional bit vs k scalar static quotes on the
SAME observed physical coordinates, under a hard budget that removes full orders.
The n=500 audit reprices 2+2k short witnesses, not a solver trial."""
from itertools import combinations
from collections import Counter
import json
from pathlib import Path
def native(v,pi):
 n=len(v);s=0;c=sum(p+o for o,p in v)
 for u in pi:c+=s*v[u][1];s+=v[u][0]
 return c
def evaluate(k,literal=True):
 assert k%2==0
 H=list(range(k));a=k;b=k+1;suf=[0 if i%2==0 else (2 if i%4==1 else 1)for i in range(k+1)];assert suf[k]==0
 d=[x-y for x,y in zip(suf,suf[1:])];V=[(3-e,3)for e in d]+[(1,1),(2,2)];ref=H+[a,b];base=native(V,ref);B=base+4;g=Counter(suf)
 def w(i,j,a_first):
  A,B0=(a,b)if a_first else(b,a)
  return H[:i]+[A]+H[i:j]+[B0]+H[j:]
 def rates(i,j):
  return base+suf[i]+2*suf[j],base+2*suf[i]+suf[j]
 for i in range(k):
  pa,pb=w(i,i+1,True),w(i,i+1,False);ca,cb=native(V,pa),native(V,pb)
  assert (ca,cb)==rates(i,i+1)and max(ca,cb)<=B and ca!=cb
  assert pa[:i]==pb[:i]and pa[i+1]==pb[i+1]==i and pa[i+3:]==pb[i+3:]
 assert native(V,ref)==native(V,H+[b,a])<=B
 forbidden=g[2]*(g[2]+1)+g[1]*g[2];hybrid=g[1]*g[2];both_no=g[2]*(g[2]+1)//2;total=(k+1)*(k+2);bycounts={}
 for i in range(k+1):
  for j in range(i,k+1):
   c,e=rates(i,j);u=tuple(sorted((c<=B,e<=B)));bycounts[u]=bycounts.get(u,0)+1
   if literal:
    aa=w(i,j,True);bb=w(i,j,False);assert c==native(V,aa)and e==native(V,bb)
    for pi,val in [(aa,c),(bb,e)]:
     pos={v:t for t,v in enumerate(pi)};direct=base+sum(d[u]*(pos[u]-u)+d[u]*(pos[b]<pos[u])for u in H);assert direct==val
 assert bycounts.get((False,True),0)==hybrid and bycounts.get((False,False),0)==both_no and forbidden==hybrid+2*both_no
 return dict(n=k+2,k=k,baseline_invoice=base,hard_B=B,generated_two_or_three_slot_native_witnesses=2+2*k,all_geometric_orders=total,hard_legal_orders=total-forbidden,both_orders_affordable_observed_clock_vectors=bycounts.get((True,True),0),exactly_one_affordable_observed_clock_vectors=hybrid,neither_order_affordable_observed_clock_vectors=both_no,min_static_scalar_quotes_for_full_fee_on_hard_domain=k,min_nonlinear_order_bits_on_hard_domain=1,minimum_bits_to_know_affordability_on_geometry=int(hybrid>0),all_clock_vectors=(k+1)*(k+2)//2)
if __name__=='__main__':
 out={'native_500':evaluate(498,False),'all_full_word_small_oracles':[evaluate(k)for k in range(4,14,2)]}
 Path('one-bit-book.json').write_text(json.dumps(out,indent=1)+'\n');print(out['native_500'])
if __name__=='__main__':
 import gzip,hashlib
 k=498;n=k+2;v=out['native_500'];q=[0 if i%2==0 else (2 if i%4==1 else 1)for i in range(k+1)]
 V=[(3-q[i]+q[i+1],3)for i in range(k)]+[(1,1),(2,2)]
 rows=[f"{n} 1 {v['hard_B']}"]+[f'1 {o} {p} 1'for o,p in V]+[' '.join(['0']*n)]*(2*n)+[str(k-1)]+[f'{i+1} {i+2}'for i in range(k-1)]+[f'1 {n}']*n
 data=('\n'.join(rows)+'\n').encode();Path('joint-one-bit-native-500.in.gz').write_bytes(gzip.compress(data,mtime=0));v['uncompressed_input_sha256']=hashlib.sha256(data).hexdigest();Path('one-bit-book.json').write_text(json.dumps(out,indent=1)+'\n')
