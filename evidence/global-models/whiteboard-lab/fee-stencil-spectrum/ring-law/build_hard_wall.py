#!/usr/bin/env python3
"""Two original-window domains with no DAG. This variant makes every detour MORE expensive.
The random dense score table is fixed in advance (seed 20261219), independent of the two endpoints.
Do not count operations here as a timed solver; the separate blind minimizer uses only native input."""
from pathlib import Path
from collections import Counter
from bisect import bisect_left
from fractions import Fraction
import random,math,json,gzip,hashlib,argparse
from pure_budget_path import word,fee,make
W=Path(__file__).resolve().parent
def build(m):
 n,O,p,U=make(m)
 for i in range(m):
  r=m+2-i;s=(-1)**i;a=2*i;c=a+3;p[a]=3+s;p[c]=3-s;O[a]=r*p[a];O[c]=r*p[c]
 O[1]=3*(m+3);O[n-2]=6;return n,O,p,U
def term(i,h,b,y):
 s=(-1)**i;return 2*(h!=b)+y*(3+s*(1-2*b))*(3+s*(1-2*h))
def gap(m,x,y):return sum(term(i,x>>(i-1)&1,x>>i&1,y>>(i-1)&1)for i in range(1,m))
def lowcount(m,slack=16):
 d={0:{0:1},1:{0:1}}
 for i in range(1,m):
  q={0:{},1:{}}
  for h,r in d.items():
   for b,v in q.items():
    for y in (0,1):
     t=term(i,h,b,y)
     for c,k in r.items():
      if c+t<=slack:v[c+t]=v.get(c+t,0)+k
  d=q
 z=Counter(d[0])+Counter(d[1]);return {s:sum(c for v,c in z.items()if v<=s)for s in range(slack+1)}
def literal(m):
 n,O,p,U=build(m);B=fee(O,p,range(n));cand=[tuple(i for i,(a,b)in enumerate(U)if a<=t<=b)for t in range(n)];N=Bcount=0;good=set()
 def rec(t,spent,l,C,q):
  nonlocal N,Bcount
  if t==n:
   N+=1
   if C<=B:Bcount+=1;good.add(tuple(q))
   return
  for i in cand[t]:
   if not spent>>i&1:rec(t+1,spent|1<<i,l+O[i],C+l*p[i]+O[i],q+[i])
 rec(0,0,1,0,[]);assert good=={tuple(range(n)),tuple(word(m,(1<<m)-1,0))}and Bcount==2 and N==2**(2*m-1)
 for x in range(1<<m):
  for y in range(1<<(m-1)):
   w=word(m,x,y);assert fee(O,p,w)==B+gap(m,x,y)
 return N,Bcount
def rng_tables(n):
 r=random.Random(20261219)
 S=[[0 if i==j else r.randrange(101) for j in range(n)]for i in range(n)]
 R=[[0 if i==j else r.randrange(1001) for j in range(n)]for i in range(n)]
 return S,R
def run(m=249,save=False):
 small={s:literal(s) for s in range(2,8)};n,O,p,U=build(m);root=list(range(n));end=word(m,(1<<m)-1,0);B=fee(O,p,root)
 assert fee(O,p,end)==B
 rng=random.Random(71991);T=[(1<<i,0)for i in range(m)]+[((1<<i)|(1<<(i+1)),0)for i in range(m-1)]+[(rng.getrandbits(m),rng.getrandbits(m-1))for _ in range(80)]
 for x,y in T:assert fee(O,p,word(m,x,y))==B+gap(m,x,y)
 L=[]
 for a in end:
  k=bisect_left(L,a)
  if k==len(L):L.append(a)
  else:L[k]=a
 assert len(L)==m and sum(i!=z for i,z in enumerate(end))==2*m
 S,R=rng_tables(n)
 def metrics(w):
  H=10*n+sum(S[i][j]for i,j in zip(w,w[1:]));rr=sum(R[i][j]for i,j in zip(w,w[1:]));C=fee(O,p,w)
  return dict(H_milli=1000*H,R_milli=rr,C=C,score=100*H/(10*n+100*(n-1))*math.exp(-C/B-rr/500000))
 o={'status':'NEW original, no DAG or hidden input. Whole native windows, not only a signed chart. The dense objective uses a preselected seed, not the target.','n':n,'m':m,'window_only_words':str(2**(2*m-1)),'original_DAG_edges':0,'B_equals_true_minimum_fee':B,'whole_original_budget_feasible_words':2,'Hamming_between_only_words':2*m,'LIS_between_only_words':m,'Ulam_between_only_words':n-m,'slack_curve_count_in_full_windows':lowcount(m),'tiny_independent_window_only_words_affordable':small,'n500_direct_fee_rechecks':len(T),'dense_unplanted_objective_seed':20261219,'endpoint_metrics':[metrics(root),metrics(end)]}
 if save:
  exact_ratio=[f'{i//1000}.{i%1000:03d}'for i in range(1001)]
  raw=(str(n)+' 1 '+str(B)+'\n'+''.join('10 '+str(O[i])+' '+str(p[i])+' 1\n'for i in root)+''.join(' '.join(map(str,row))+'\n'for row in S)+''.join(' '.join(exact_ratio[v]for v in row)+'\n'for row in R)+'0\n'+''.join(str(l+1)+' '+str(h+1)+'\n'for l,h in U)).encode()
  (W/'hard-wall-500.in.gz').write_bytes(gzip.compress(raw,mtime=0));o['input_uncompressed_sha256']=hashlib.sha256(raw).hexdigest()
  (W/'hard-wall-construction.json').write_text(json.dumps(o,indent=2)+'\n')
 return o
if __name__=='__main__':
 a=argparse.ArgumentParser();a.add_argument('--save',action='store_true');o=run(save=a.parse_args().save);print(json.dumps(o,indent=2))
