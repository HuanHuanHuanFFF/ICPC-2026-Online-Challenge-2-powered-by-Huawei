#!/usr/bin/env python3
"""A pure ORIGINAL hard-budget path, and its explicit whole-window countercontrol.
The n=500 instance is constructed data. Checks every binary word for small sizes,
independently parses a full n=500 contest file, and counts every genuine completion by
a 2-state integer cost distribution. No timed solver, formal submission or external data."""
from pathlib import Path
from collections import Counter
from fractions import Fraction
from itertools import product
import random,json,math,hashlib,gzip,argparse,importlib.util
W=Path(__file__).resolve().parent
def make(m):
 n=2*m+2;O=[0]*n;p=[0]*n;U=[(i,i)for i in range(n)]
 for i in range(m):
  a=2*i;b=a+3;O[a]=4*(i+2);p[a]=4;O[b]=2*(i+2);p[b]=2;U[a]=U[b]=(a,b)
 O[1]=3;p[1]=3;O[n-2]=3*(m+2);p[n-2]=3;return n,O,p,U
def word(m,x,y):
 w=list(range(2*m+2))
 for i in range(m):
  if x>>i&1:w[2*i],w[2*i+3]=w[2*i+3],w[2*i]
 for i in range(1,m):
  if y>>(i-1)&1:w[2*i],w[2*i+1]=w[2*i+1],w[2*i]
 return w
def fee(O,p,w):
 L=1;C=0
 for i in w:C+=p[i]*L+O[i];L+=O[i]
 return C
def gap(m,x,y):
 g=0
 for i in range(1,m):
  h=x>>(i-1)&1;b=x>>i&1;t=y>>(i-1)&1;g+=2*(h!=b)-t*(4-2*b)*(2+2*h)
 return g
def dist(m):
 d={0:{0:1},1:{0:1}}
 for i in range(1,m):
  out={0:{},1:{}}
  for h,table in d.items():
   for b,rows in out.items():
    d0=2*(h!=b);v=(4-2*b)*(2+2*h)
    for k,c in table.items():
     t=k+d0;rows[t]=rows.get(t,0)+c;t-=v;rows[t]=rows.get(t,0)+c
  d=out
 return Counter(d[0])+Counter(d[1])
def literal(m):
 n,O,p,U=make(m);cat=[tuple(i for i,(l,r)in enumerate(U)if l<=t<=r)for t in range(n)];N=set()
 def rec(t,M,w):
  if t==n:N.add(tuple(w));return
  for i in cat[t]:
   if not M>>i&1:rec(t+1,M|1<<i,w+[i])
 rec(0,0,[]);K={tuple(word(m,x,y))for x in range(1<<m)for y in range(1<<(m-1))};assert N==K
 base=fee(O,p,range(n));hist=Counter(fee(O,p,w)-base for w in N);assert hist==dist(m)
 return len(N),sum(v for k,v in hist.items()if k<=0)
def verify(m=249,save=False):
 small={s:literal(s)for s in range(2,8)};binary=0
 for s in range(2,13):
  n,O,p,U=make(s);B=6*s**3+34*s**2+59*s+34;assert B==fee(O,p,range(n))
  for x in range(1<<s):
   w=word(s,x,0);z=fee(O,p,w);assert z-B==gap(s,x,0);binary+=1
 for s in range(2,8):
  n,O,p,U=make(s);B=fee(O,p,range(n))
  for x in range(1<<s):
   for y in range(1<<(s-1)):
    w=word(s,x,y);assert all(U[j][0]<=k<=U[j][1]for k,j in enumerate(w));assert fee(O,p,w)-B==gap(s,x,y)
 n,O,p,U=make(m);root=word(m,0,0);full=word(m,(1<<m)-1,0);B=fee(O,p,root);assert B==6*m**3+34*m**2+59*m+34==fee(O,p,full)
 rnd=random.Random(46137);T=[(1<<i,0)for i in range(m)]+[((1<<i)|(1<<(i+1)),0)for i in range(m-1)]+[(rnd.getrandbits(m),rnd.getrandbits(m-1))for i in range(160)]
 for x,y in T:
  w=word(m,x,y);assert sorted(w)==root and all(U[j][0]<=k<=U[j][1]for k,j in enumerate(w));assert fee(O,p,w)==B+gap(m,x,y)
 D=dist(m);N=sum(D.values());loss=sum(v for d,v in D.items()if d>0);mu=sum(d*v for d,v in D.items());assert N==2**(2*m-1) and Fraction(mu,N)==-7*Fraction(m-1,2)
 h=10*n+100*(n-1);A=set(zip(full,full[1:]));assert len(A)==n-1 and not A.intersection(zip(root,root[1:]))
 upper=16*(m-1);assert upper*h<100*B # a different complete word loses at least one directed true edge
 p0=100*10*n/h/math.e;p1=100/math.e
 out={'status':'new, complete whole-native mathematical example; no contest benchmark','m':m,'n':n,'DAG_edges':0,'B':B,'Q_each':10,'L0':1,'q_each':1,'risk':0,'root_plus3_chart':{'total':str(1<<m),'affordable':'2','proper_nonneutral_nonempty_schedules_all_over_budget':True,'moving_names_in_only_other_word':2*m,'C_root_eq_C_full':B},'entire_true_windows':{'total':str(N),'over_budget':str(loss),'affordable':str(N-loss),'fraction_over_budget':float(Fraction(loss,N)),'fee_relative_min':min(D),'fee_relative_max':max(D),'mean_fee_minus_B':str(Fraction(mu,N)),'cheap_adjacent_subcube_words':str(1<<(m-1)),'all_feasible_connected_via_single_window_legal_swaps':True},'whole_instance_unique_optimum':{'word':'all prescribed +3 swaps, interior-order bits all zero','Hopt':h,'every_other_H_at_most':h-100,'max_possible_fee_saving_simple_bound':upper,'strict_integer_certificate':str(upper*h)+' < '+str(100*B),'root_score':p0,'optimal_score':p1,'native_gain':p1-p0},'independent_tests':{'small_complete_physical_words_and_affordable':small,'total_small_plus3_words_checked':binary,'large_physical_formula_tests':len(T)}}
 if save:
  raw=(str(n)+' 1 '+str(B)+'\n'+''.join('10 '+str(O[i])+' '+str(p[i])+' 1\n'for i in range(n))+''.join(' '.join('100'if(i,j)in A else '0'for j in range(n))+'\n'for i in range(n))+(' '.join(['0.000']*n)+'\n')*n+'0\n'+''.join(str(l+1)+' '+str(r+1)+'\n'for l,r in U)).encode()
  z=gzip.compress(raw,mtime=0);(W/'budget-wall-500.in.gz').write_bytes(z);wf=(' '.join(str(i+1)for i in full)+'\n').encode();(W/'budget-wall-500.optimal.word').write_bytes(wf)
  # A separate native input reader and two native fee summation orders, not this constructor.
  spec=importlib.util.spec_from_file_location('white_native_audit',W.parent/'audit_native.py');oracle=importlib.util.module_from_spec(spec);spec.loader.exec_module(oracle);D0=oracle.parse(raw);m0=oracle.score(D0,root);m1=oracle.score(D0,full);assert m0['C']==m1['C']==B and abs(m0['points']-p0)<1e-12 and abs(m1['points']-p1)<1e-12
  out['input_raw_sha256']=hashlib.sha256(raw).hexdigest();out['optimum_full_word_sha256']=hashlib.sha256(wf).hexdigest();out['independent_native_rescores']=[m0,m1]
  (W/'budget-wall-evidence.json').write_text(json.dumps(out,indent=2)+'\n')
 return out
if __name__=='__main__':
 a=argparse.ArgumentParser();a.add_argument('--save',action='store_true');p=a.parse_args();print(json.dumps(verify(save=p.save),indent=2))
