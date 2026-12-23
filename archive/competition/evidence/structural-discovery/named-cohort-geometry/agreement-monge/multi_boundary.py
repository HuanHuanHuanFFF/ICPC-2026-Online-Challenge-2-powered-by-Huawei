from monge import *
from itertools import permutations
from random import Random
from pathlib import Path
from collections import Counter
import json
def open_multi(A,B,blocks):
 P=poset(A,B);flat=tuple(x for W in blocks for x in W);M=set(flat);ext=tuple(v for v in A if v not in M);idx={v:j for j,v in enumerate(flat)};const=sum(idx[u]>idx[v]for u,v in P if u in M and v in M);gap={};value=const
 for x in ext:
  tt=[]
  for i in range(len(blocks)+1):
   tt.append(sum((x,w)in P for W in blocks[:i]for w in W)+sum((w,x)in P for W in blocks[i:]for w in W))
  value+=min(tt);gap[x]=tt.index(min(tt))
 pi=tuple(v for j in range(len(blocks)+1)for v in ([x for x in A if x in gap and gap[x]==j]+(list(blocks[j])if j<len(blocks)else[])))
 assert debt(pi,P)==value and all(gap[u]<=gap[v]for u,v in P if u in gap and v in gap);return value,pi
def tiny_multi():
 r=Random(7135);cnt=Counter()
 for _ in range(110):
  n=r.randrange(4,8);A=tuple(r.sample(range(n),n));B=tuple(r.sample(range(n),n));d=r.randrange(2,n);q=r.randrange(1,min(4,d)+1);F=r.sample(range(n),d);cuts=sorted(r.sample(range(1,d),q-1));blocks=tuple(tuple(F[i:j])for i,j in zip([0]+cuts,cuts+[d]));val,pi=open_multi(A,B,blocks);P=poset(A,B);best=None
  for w in permutations(range(n)):
   pos={u:i for i,u in enumerate(w)}
   if any(pos[x]>=pos[y]for x,y in zip(F,F[1:]))or any(pos[b]!=pos[a]+1 for W in blocks for a,b in zip(W,W[1:])):continue
   z=debt(w,P);best=z if best is None else min(best,z);cnt['literal_legal_multiword_roots']+=1
  assert best==val;cnt['open_multiword_cases']+=1
 return dict(cnt)
def boundary(h,t):
 # h exterior X<Y, t real words W after Y, Z and F are free in P.
 n=h+t+3;X=tuple(range(h));Y=h;Z=h+1;F=h+2;W=tuple(range(h+3,n));A=(Z,)+X+(Y,)+W+(F,);B=(F,)+X[::-1]+(Y,)+W+(Z,);w=[(1,n-1)]*h+[(0,n-1)]*(n-h);D=set(zip(W,W[1:]));pins={v:i+1 for i,v in enumerate(W)};pins[F]=n-1;P=poset(A,B)
 hard_ok=native(A,w,D,{})and native(B,w,D,{});leftY=(Y,)+W+X+(Z,F);leftZ=(Z,)+W+X+(Y,F);assert hard_ok and native(leftZ,w,D,pins)and native(leftY,w,D,pins)
 M=set(pins);ld,clean,invoiceY=debt(leftY,P,M),debt(leftZ,P),debt(leftY,P);assert (ld,clean,invoiceY)==(h*t,(h+1)*t,h*t+h)
 if n<=12:
  L=fixed(A,B,D,w,pins,'native_marker_min');U=fixed(A,B,D,w,pins,'no_exterior_flips');assert L['price']==ld and U['price']==clean
 return dict(n=n,h=h,t=t,raw_DAG_edges=len(D),all_original_schedules_affordable_at_same_B=n,native_marker_floor=ld,true_full_min=min(clean,invoiceY),zero_exterior_min=clean,proof='every X has true release=1, so only Y or Z can precede all pinned W. Both displayed choices attain their respective marker-plus-exterior minima. O=0,p=q=L0=1 makes every raw invoice exactly n.')
if __name__=='__main__':
 ret=dict(tiny=tiny_multi(),sharp_family=[boundary(1,2),boundary(3,6),boundary(120,377)]);Path('multi-and-boundary.json').write_text(json.dumps(ret,indent=1)+'\n');print(ret)
