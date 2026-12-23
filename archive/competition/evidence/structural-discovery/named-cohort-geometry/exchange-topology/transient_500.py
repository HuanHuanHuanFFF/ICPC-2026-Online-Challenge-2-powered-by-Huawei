from liquidity import *
from pathlib import Path
from hashlib import sha256
from math import exp
import json,gzip
D=Path(__file__).resolve().parent
def make(k=166,base=200):
 n=3*k+2;w=[];O=[];p=[1]*n;q=[1]*n;rooms=[];L0=1;stL=L0;E=[]
 for j in range(k):
  d=int(j<k-1);z=[base+j+d,base-j,base];off=3*j;w.extend([(off,off+2)]*3);O+=z;rooms.append(native_room([(0,2)]*3,[(0,1)],z,[1]*3,[1]*3,stL));stL+=sum(z)
  E.append((off,off+1))
  if j:E.extend((x,y)for x in range(off-3,off)for y in range(off,off+3))
 tail=3*k;w.extend([(tail,tail),(tail+1,tail+1)]);E.extend((x,tail)for x in range(tail-3,tail));E.append((tail,tail+1));O +=[0,0];rooms.append(Room([2*stL],[[]],[(0,1)]))
 x=(0,)*k+(0,);y=(0,)*(k-1)+(2,0)
 def native(z):return tuple(3*j+v for j,(rr,l) in enumerate(zip(rooms,z)) for v in rr.word[l])
 a=native(x);b=native(y);edge=set(zip(b,b[1:]));F=invoice(rooms,x);assert F==invoice(rooms,y)
 return n,w,O,p,q,L0,E,rooms,x,y,native,a,b,edge,F
def run():
 k=166;n,w,O,p,q,L,E,G,x,y,native,pi,tar,edges,B=make(k)
 assert max(O)<=50000 and B<=10**15 and len(E)<=5000 and n==500
 c=0;root=0;diff=[]
 for i,rm in enumerate(G[:-1]):
  base,mid,below=rm.c
  assert tuple(rm.word)==((0,1,2),(0,2,1),(2,0,1)) and mid-base==i and base-below==(1 if i<k-1 else 0)
  diff.append([mid-base,below-base])
 # Explicit *shortest* 2-label path. The last room has equal-price wells; canonical-min routes
 # may through an equivalent well, so certify and compare both, without conflating path lengths.
 sequence=[(i,j) for i in range(k-1) for j in (1,2)]+[(k-1,1),(k-1,2)]+[(i,j) for i in range(k-2,-1,-1) for j in (1,0)]
 def replay(P):
  z=list(x);prev=pi;maxchange=0;peak=0;save=0;gate=None;sz=0
  for no,(i,j) in enumerate(P):
   assert j in G[i].adj[z[i]];z[i]=j;word=native(z);changed=sum(a!=b for a,b in zip(prev,word));assert changed==2;C=invoice(G,z);assert C<=B;save=max(save,B-C);peak=max(peak,C);Lx=L;c2=0
   for v in word:c2+=Lx*p[v]+O[v]*q[v];Lx+=O[v]
   assert c2==C;maxchange=max(maxchange,sum(a!=b for a,b in zip(word,pi)))
   if i==k-1 and j==1:assert z[:k-1]==[2]*(k-1);gate=no+1;sz=sum(a!=b for a,b in zip(word,pi))
   prev=word
  assert tuple(z)==y;return dict(length=len(P),peak_native_C=peak,actual_minimum_C_along_path=B-save,peak_hamming_from_start=maxchange,gate_middle_step=gate,gate_middle_hamming_from_start=sz)
 pp=replay(sequence);assert pp['length']==4*(k-1)+2 and pp['gate_middle_hamming_from_start']==3*(k-1)+2
 ok,other=connect(G,x,y,B,True);assert ok;q0=replay(other);assert barrier(G,x,y)==B
 floor=sum(min(g.c) for g in G);assert B-floor==k-1
 # H is full native quality + exact target G. All non-target words lose at least 99 gain.
 H=n+100*(n-1);upper_saving=B-floor;assert 99*B>H*upper_saving
 H0=n+sum(100 if (u,v)in edges else 1 for u,v in zip(pi,pi[1:]));factor=exp(-1-(n-1)*200/500000)
 return dict(scope='self-designed native order, true hard budget and unrestricted original score; mechanism specifically concerns reversible two-label swap paths',n=n,k=k,raw_DAG_arrows=len(E),all_full_geometric_words=str(3**k),B=B,Cmin=floor,every_coupon_min_fee_saving=1,target_only_changed_ranks=sum(a!=b for a,b in zip(pi,tar)),target_gate_original_pair_kendall=2,native_geometric_shortest_two_label_swaps=2,forced_simultaneous_purely_temporary_recruits=k-1,necessary_affected_other_labels=3*(k-1),shortest_affordable_swap_steps=4*(k-1)+2,explicit_shortest_path_stats=pp,independent_canonical_anchors_path_stats=q0,score_initial=100*H0/H*factor,score_unique_global_target=100*factor,
  whole_score_proof=dict(any_other_order_loses_at_least_native_gain=99,maximum_global_fee_saving_vs_target=upper_saving,multiplication_check_lhs=99*B,multiplication_check_rhs=H*upper_saving),endpoint_ids=[sha256(','.join(map(str,v)).encode()).hexdigest()for v in (pi,tar)],actual_native_start=pi,actual_native_target=tar,local_energy_offsets=diff,compact_shortest_witness_steps=sequence)
def emit():
 n,w,O,p,q,L,E,G,x,y,native,pi,tar,edge,B=make();lines=[f'{n} {L} {B}']+[f'1 {a} {b} {c}'for a,b,c in zip(O,p,q)]
 lines+=[' '.join('0' if v==u else '100' if (u,v)in edge else '1' for v in range(n)) for u in range(n)];lines+=[' '.join('0.000' if v==u else '0.200'for v in range(n))for u in range(n)];lines +=[str(len(E))]+[f'{u+1} {v+1}' for u,v in E]+[f'{a+1} {b+1}' for a,b in w];data=('\n'.join(lines)+'\n').encode();(D/'transient-500.in.gz').write_bytes(gzip.compress(data,mtime=0));return sha256(data).hexdigest()
if __name__=='__main__':z=run();z['raw_input_sha256']=emit();print(json.dumps(z,indent=2))
