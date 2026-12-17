# CHECKS 07 | source-preserving private CF2291A research record


## verify_T612_budget_only_250_gate.py

<!-- EXACT_SOURCE {"name":"verify_T612_budget_only_250_gate.py","bytes":1849,"sha256":"9d1a801d124d68692d4d807138f216df85f0dc86830105e980bea3b191179e0b"} -->
~~~~python
"""Extremal accounting on an explicit family of two given schedules only; no graph solving or batch jobs."""
from collections import Counter
from math import exp
from verify_T610_two_lap_dag_gate import succ,word,zword
def tasks(k):
 m=2*k;n=2*m-1;O=[0]*(n+1);p=[1]*(n+1)
 for i in range(k):
  r=2*i+1;d=2*k-1-i;O[r]=2;p[r]=2*d+1
 for r in range(2,m,2):p[r]=m+1
 O[m]=k;p[m]=(k-1)*(k-2)//2
 assert min(p[1:])>=1 and max(p)<=10000 and max(O)<=50000
 return m,n,O,p
def orig(w,O,p):
 L=1;C=0
 for x in w:C+=p[x]*L+O[x];L+=O[x]
 return C
def once(k,allmask=True):
 m,n,O,p=tasks(k);P=word(succ(m,0));H=word(succ(m,(1<<m)-1));B=orig(P,O,p);delta=2*(k*k//4)
 assert orig(H,O,p)==B==(34*k**3+27*k*k+5*k-6)//6
 med=2*(k//2)+1;flip=(1<<(med-1))|(1<<med);W=word(succ(m,flip));assert orig(W,O,p)==B+delta
 if not allmask:
  G=set(zip(H,H[1:]));score=lambda w:100*(n+100*len(set(zip(w,w[1:]))&G))/(n+100*(n-1))*exp(-orig(w,O,p)/B)
  print('n,m,B,nearest non-endpoint fee,highest B still exactly two,peak O/peak p:',n,m,B,B+delta,B+delta-1,max(O),max(p),'P,H raw scores',score(P),score(H))
  assert (B,B+delta,B+delta-1)==(11138124,11145936,11145935)
  return
 hist=Counter();sawEven=0
 for mask in range(1<<m):
  w=word(succ(m,mask));assert w==zword(m,mask)
  if w is None:continue
  z=[False]+[v>m for v in w[:m-1]]
  chi=[z[2*i+1]for i in range(k)];pair=2*sum(j-i for i in range(k)for j in range(i+1,k)if chi[i]!=chi[j])
  evs=[r for r in range(2,m,2)if z[r]];ew=sum(m*sum(O[v]for v in w[r:r+m-1])for r in evs)
  if evs:assert ew>=2*k*k*len(evs);sawEven+=1
  D=orig(w,O,p)-B;assert D==pair+ew;hist[D]+=1
 assert sum(hist.values())==1<<(m-1)and hist[0]==2 and min(x for x in hist if x>0)==delta and sawEven>0
 print('k,total routes,minima,nearest gap',k,sum(hist.values()),hist[0],delta)
if __name__=='__main__':
 for k in range(3,8):once(k)
 once(125,False)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T613_exact_two_switch_barrier.py

<!-- EXACT_SOURCE {"name":"verify_T613_exact_two_switch_barrier.py","bytes":2264,"sha256":"910a739fb68cd295ba83ac65a4901f2d3a7ad6ecdc354dc9a60bc3aa538144a3"} -->
~~~~python
"""Fixed family from T612 only. Exhaust named small state graphs; verify one explicit m=250 path in the original bill, not a general optimizer."""
from verify_T610_two_lap_dag_gate import succ,word
from verify_T612_budget_only_250_gate import tasks,orig
from itertools import combinations
from math import comb
def layers(k):
 D=k*k//4;u=k//2;h=lambda v:v*D-(v**3-v)//3
 return u,D,h
def build(k):
 u,D,h=layers(k);S=[];T=[];x=2*u
 for j in range(1,u+1):
  c=2*j-1
  if j%2:S.append(c-1);T.append(c)
  else:S.append(c);T.append(c-1)
 def shrink(L):
  a=L[:];out=[set(a)];lo=True
  while a:
   a.pop(0 if lo else -1);out.append(set(a));lo=not lo
  return out
 U=set(range(k));one=list(reversed(shrink(S)));two=[U-y for y in shrink(T)]
 assert S and (one[-1]|{x})==two[0]and len(one+two)==k+1
 masks=[]
 for X in one+two:
  s=0
  for i in X:s^=(1<<(2*i))|(1<<(2*i+1))
  masks.append(s)
 assert masks[0]==0 and masks[-1]==(1<<(2*k))-1 and all((s^t).bit_count()==2 for s,t in zip(masks,masks[1:]))
 return masks
def direct(k):
 u,D,h=layers(k);m,n,O,p=tasks(k);W=build(k);C=[orig(word(succ(m,s)),O,p)for s in W];B=C[0];bar=2*(h(u)+(u+1)//2)
 assert C[-1]==B and max(C)-B==bar
 print('k; min midpoint gap; exact overall barrier; peak index; E0; upper cap',k,2*h(u),bar,[i for i,d in enumerate(C)if d==max(C)],B,B+bar)
 if k==125:assert (B,bar,B+bar)==(11138124,325562,11463686)
 return B,bar
def allsmall(k):
 u,D,h=layers(k);m,n,O,p=tasks(k);B,bar=direct(k);Z=(1<<m)-1;E={};L={}
 for s in range(1<<m):
  w=word(succ(m,s))
  if w is None:continue
  d=orig(w,O,p)-B;E[s]=d
  t=sum(w[r-1]>m for r in range(1,m,2));L[t]=min(d,L.get(t,d))
 assert all(L[t]==2*h(min(t,k-t))for t in range(k+1))
 first=2*D;N0=sum(v<=first for v in E.values());assert N0==4
 steps=[(1<<a)|(1<<b)for a,b in combinations(range(m),2)]
 def can(t):
  queue=[0];seen={0}
  for s in queue:
   if s==Z:return True
   for x in steps:
    v=s^x
    if v not in seen and E[v]<=t:seen.add(v);queue.append(v)
  return False
 assert not can(bar-1)and can(bar)
 print(' enumerated',len(E),'complete routes; layer lower bills',sorted(L.items()),'under first secondary bill',N0,'threshold minus one/threshold connected',can(bar-1),can(bar))
if __name__=='__main__':
 for k in (3,5,7):allsmall(k)
 direct(125)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T614_independent_escape.py

<!-- EXACT_SOURCE {"name":"verify_T614_independent_escape.py","bytes":2109,"sha256":"874dd0f66477055e1957e096dd24323141b172bd9b052b3dd4fc050d24bbd15c"} -->
~~~~python
"""Independent literal P/H and true-fee check of the fixed 499-task witness. Reads no user data and calls no other verifier."""
from fractions import Fraction
from math import exp
def check(k=125):
 m=2*k;n=2*m-1;P=tuple(range(1,n+1));H=tuple((j*(m+1))%(2*m)for j in range(1,2*m));assert set(P)==set(H)
 def att(i):
  if i==m:return (k,(k-1)*(k-2)//2)
  if i>m:return (0,1)
  if not i%2:return (0,m+1)
  j=(i-1)//2;return (2,2*(2*k-1-j)+1)
 OP={i:att(i)for i in P};constant=sum(o+p for o,p in OP.values())
 def accum(w):
  L=1;C=0
  for i in w:
   o,p=OP[i];C+=p*L+o;L+=o
  return C
 # Independently decompose true fee as Smith-sorted pair minimum plus all inversions' integer penalties.
 SM=sorted(P,key=lambda i:(Fraction(OP[i][0],OP[i][1]),i));mins=constant+sum(OP[x][0]*OP[y][1]for a,x in enumerate(SM)for y in SM[a+1:])
 def inverse(w):
  rank={x:i for i,x in enumerate(w)};return mins+sum(OP[y][0]*OP[x][1]-OP[x][0]*OP[y][1]for a,x in enumerate(SM)for y in SM[a+1:]if rank[x]>rank[y])
 def arcs(w):return set(zip((0,)+w,w+(0,)))
 B=accum(P);assert inverse(P)==inverse(H)==accum(H)==B==11138124
 H0=arcs(H);P0=arcs(P);allarc=H0|P0;good=set(zip(H,H[1:]));s0=100*n/(n+100*(n-1))*exp(-1);V=set();newexact=bothreal=0;one=None
 for a in range(1,m-1):
  b=a+m+1;w=P[:a]+(b,)+P[a:b-1]+P[b:];links=arcs(w);V.add(w);assert sorted(w)==list(P)and len(links)==n+1
  new=links-allarc;fresh=links-P0;expected={(b,a+1),(b-1,(b+1)%(2*m))}
  assert new==expected and fresh==new|{(a,b)} and (a,b)in good and len(set(zip(w,w[1:]))&good)==1
  # Every new arc in the edge case: the wrap is a genuine off-domain arc to the dummy.
  newexact+=len(new)==2;bothreal+=all(x and y for x,y in new)
  C=accum(w);assert C==B-sum(OP[i][0]for i in list(range(a+1,b)))<B
  if a in (1,m//2,m-2):assert inverse(w)==C
  score=100*(n+100)/(n+100*(n-1))*exp(-C/B);assert score>s0
  if a==1:one=(sorted(new),B-C,s0,score)
 assert len(V)==newexact==248 and bothreal==247
 print('endpoints verified by weighted inversions and all 248 literal improvements; with two real non-dummy new arcs:',bothreal,'first',one)
if __name__=='__main__':check()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T615_named_two_group_exits.py

<!-- EXACT_SOURCE {"name":"verify_T615_named_two_group_exits.py","bytes":4811,"sha256":"9e698d35557a57e19a476caf9a9f326a902cb6dc0796468131312d60cf70cc2a"} -->
~~~~python
"""Only count physical cycles on the fixed changed tail labels of the pre-existing R endpoint words; no candidate scores or solver runs."""
from itertools import combinations
from collections import Counter
from statistics import median
import sys
from verify_T591_protected_consensus import cached,succ
from verify_T608_sharp_pair_route_counts import cycles
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def two_end(w,h):
 P,H=succ(w),succ(h);I={x:i for i,x in enumerate(P)};f={t:I[v]for t,v in enumerate(H)};C=[u for u in cycles([f[i]for i in range(len(f))])if len(u)>1]
 def inspect(w,f):
  seq=(0,)+tuple(w);rank={x:i for i,x in enumerate(seq)};one=[];two=[];stuck=set(range(len(C)));par=[0,0]
  for d in (1,2):
   for B in combinations(range(len(C)),d):
    L=sum(len(C[i])for i in B)
    if (L-d)%2:continue
    par[d-1]+=1;sel=sorted((x for i in B for x in C[i]),key=rank.get);step=dict(zip(sel,sel[1:]+sel[:1]));v=sel[0];l=0
    while True:
     v=step[f[v]];l+=1
     if v==sel[0]:break
    if l!=L:continue
    if d==1:one.append(B)
    else:two.append(B)
    stuck.difference_update(B)
  lam=tuple(map(len,C))
  return (len(one),len(two),len(stuck),tuple(sorted(lam[i]for i in stuck)),tuple(par))
 fp={v:k for k,v in f.items()};a,b=inspect(w,f),inspect(h,fp);assert a[-1]==b[-1]
 return tuple(map(len,C)),a,b
def stats(T,D):
 memo={};PANEL=[]
 for K,W in sorted(D.items()):
  u=next(t for t in T if t['case']==K);n=len(u['root']);g=graph(K[5:-len(str(n))],n);assert g[-1]==u['input'];ev={tuple(w):evaluate(g,w)for w in W};W=sorted(ev,key=lambda w:ev[w][-1])
  for x,y in zip(W,W[1:]):
   a,b=ev[x],ev[y];assert sign_bounds(b[1],b[2],b[0],a[1],a[2],a[0],g[2],3)[0]>0
  for lo,hi in combinations(W,2):memo[(K,lo,hi)]=two_end(lo,hi)
 for t in T:PANEL.append((t['case'],t['tag'],*memo[t['case'],tuple(t['root']),tuple(t['target'])]))
 def printset(r):
  print('N,group incidences',len(r),sum(len(L)for L,p,q in r))
  for a in [1,2]:
   A=[x[a]for x in r]
   print('lower/higher direction',a,'total 1,2 and stranded groups',*[sum(x[i]for x in A)for i in (0,1,2)],'no one nor two, any stranded, all stranded',sum(p[0]+p[1]==0 for p in A),sum(p[2]>0 for p in A),sum(p[2]==len(info[0])for p,info in zip(A,r)), 'med viable, max stranded',median(x[0]+x[1]for x in A),max(x[2]for x in A))
  print('higher has fewer/equal/more viable 1/2 physical departures',Counter((q[0]+q[1]>p[0]+p[1])-(q[0]+q[1]<p[0]+p[1])for L,p,q in r))
  print('two directions jointly shut',sum(p[0]+p[1]+q[0]+q[1]==0 for _,p,q in r))
 printset(list(memo.values())); printset([x[2:]for x in PANEL])
 for k,t,L,a,b in PANEL:print(k,t,'m',len(L),'lower',a,'higher',b)
 from verify_T607_two_parent_bridge_probability import q
 from fractions import Fraction as F
 from functools import lru_cache
 @lru_cache(None)
 def pred(L):
  Q=q(L);a=[F(),F()]
  for b in (1,2):
   if b==len(L):continue
   for ids in combinations(range(len(L)),b):
    A=tuple(L[i]for i in ids)
    if (sum(A)-b)%2:continue
    rem=tuple(x for i,x in enumerate(L)if i not in ids);a[b-1]+=q(A)*q(rem)/Q
  return a
 def proper(row):
  L,p,q0=row;m=len(L)
  def cut(A):
   if m==1:return(0,0,1)
   if m==2:return A[0],A[1]-1,2-A[0]
   return A[:3]
  return L,cut(p),cut(q0)
 def summaries(sets):
  L=[proper(r)for r in sets];v=[sum(pred(tuple(sorted(x[0])))[i]for x in L)for i in range(2)]
  obs=[[sum(p[j][i]for p in L)for i in range(3)]for j in (1,2)];return obs,[float(a)for a in v]
 ALL,N=summaries(list(memo.values()));rs,n=summaries([x[2:]for x in PANEL]);print('proper exits/stranded, endpoints and conditional expectation',ALL,N,'predeclared panel',rs,n)
 assert ALL==[[441,885,1228],[463,957,1253]]and rs==[[16,25,70],[16,22,72]]
 assert 317.1093<N[0]<317.1094 and 1663.3341<N[1]<1663.3343 and 71.2695<sum(n)<71.2696
 for case in sorted(D):
  x,n0=summaries([r for (g,_,__),r in memo.items()if g==case]);print('graph',case,x,n0)
 # Direct successor walk for the same fixed 8 small domains from T570, without contracting unselected names.
 for t in T:
  w,h=t['root'],t['target'];row=memo[t['case'],tuple(w),tuple(h)];L,lo,hi=row
  if len(L)>7:continue
  P,H=succ(w),succ(h);I={a:i for i,a in enumerate(P)};groups=[c for c in cycles([I[y]for y in H])if len(c)>1]
  for initial,goal,expect in ((P,H,lo),(H,P,hi)):
   ct=[0,0]
   for b in (1,2):
    for ids in combinations(range(len(L)),b):
     v=list(initial)
     for i in ids:
      for tail in groups[i]:v[tail]=goal[tail]
     if len(cycles(v))==1:ct[b-1]+=1
   assert ct==list(expect[:2])
 assert len(memo)==244 and len(PANEL)==12
 return memo,PANEL
if __name__=='__main__':stats(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T616_true_adjacent_reach.py

<!-- EXACT_SOURCE {"name":"verify_T616_true_adjacent_reach.py","bytes":1350,"sha256":"0e78465139b6a6dd200dcd871dbf3136c6abcf0c91ed439a1affb5f5e4a0c587"} -->
~~~~python
"""Check literal small and explicit n=499 safe-cost paths, not official submissions or optimizing arbitrary instances."""
from itertools import permutations
from fractions import Fraction
from verify_T612_budget_only_250_gate import tasks,orig
from verify_T610_two_lap_dag_gate import succ,word
def three():
 O=(0,1,2,3);p=(0,1,1,1);cost=lambda w:orig(w,O,p)
 V=[w for w in permutations((1,2,3))if w.index(3)<w.index(1)];assert {w:cost(w)for w in V}=={(2,3,1):16,(3,2,1):17,(3,1,2):16}
 path=[(2,3,1),(2,1,3),(1,2,3),(1,3,2),(3,1,2)];assert max(map(cost,path))==16
 print('3-task ordinary-detour cost list',list(map(cost,path)))
def run():
 k=125;m,n,O,p=tasks(k);P=word(succ(m,0));H=word(succ(m,(1<<m)-1));key=lambda x:(Fraction(O[x],p[x]),x);S=sorted(P,key=key);rank={x:i for i,x in enumerate(S)}
 def sort(w):
  q=list(w);C=peak=orig(q,O,p);moved=eq=0
  for i in range(1,len(q)):
   j=i
   while j and rank[q[j-1]]>rank[q[j]]:
    a,b=q[j-1],q[j];d=O[b]*p[a]-O[a]*p[b];assert d<=0;C+=d;eq+=d==0;q[j-1:j+1]=b,a;j-=1;moved+=1
   assert C<=peak
  assert q==S and C==orig(q,O,p);return moved,eq,C
 a=sort(P);b=sort(H);assert a[2]==b[2]and orig(P,O,p)==orig(H,O,p)==11138124
 print('P/H actual adjacent swaps to same cheaper order, including neutral swaps',a,b,'full concatenated arithmetic step count',a[0]+b[0])
if __name__=='__main__':three();run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T617_full_dimer_phase.py

<!-- EXACT_SOURCE {"name":"verify_T617_full_dimer_phase.py","bytes":1366,"sha256":"e40426dc75567a4a111c85167110f23cb23cc35564db06206111766448cf65df"} -->
~~~~python
"""Finite exact checks for 3,5,6,7-task named independent-precedence pairs and free tasks; no competition search."""
from itertools import permutations
from math import factorial
def check(r,s):
 n=2*r+s;g=3;h=5;D=g*h;B=n*(g+h)+D*(n*(n-1)//2+r);O=[(2*g if i%2==0 else 0)if i<2*r else g for i in range(n)];data={}
 for w in permutations(range(n)):
  pos={x:i for i,x in enumerate(w)}
  if any(pos[2*i]>=pos[2*i+1]for i in range(r)):continue
  gaps=sum(pos[2*i+1]-pos[2*i]-1 for i in range(r));C=0;L=1
  for x in w:C+=h*L+O[x];L+=O[x]
  assert C==B+D*gaps;data[w]=C
 seen_counts=[]
 for t in (0,D-1,D,2*D-1,2*D,4*D):
  V={w for w,c in data.items()if c<=B+t};N=len(V);groups=0
  while V:
   todo=[V.pop()];groups+=1
   for w in todo:
    for j in range(n-1):
     u=w[:j]+(w[j+1],w[j])+w[j+2:]
     if u in V:V.remove(u);todo.append(u)
  expect=factorial(r)*(r+1)**s if t<D else(factorial(r)if t<2*D else 1);assert groups==expect;seen_counts.append((N,groups))
 print('r,s, true feasible words / components in the six tested budgets',r,s,seen_counts)
if __name__=='__main__':
 for a,b in [(1,1),(1,4),(2,2),(3,0),(3,1)]:check(a,b)
 for r,s,g,h in ((250,0,1,1),(250,0,25000,10000),(1,498,1,1)):
  n=2*r+s;D=g*h;B=n*(g+h)+D*(n*(n-1)//2+r);assert B+2*D<10**15
  print('n,r,s,B*,single gap cost, #digits of first component count',n,r,s,B,D,len(str(factorial(r)*(r+1)**s)))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T618_more_budget_more_components.py

<!-- EXACT_SOURCE {"name":"verify_T618_more_budget_more_components.py","bytes":1856,"sha256":"ab2ae79db110e4cb5d78dd2a5c71ec8913fae9f5b48dab34b95c683d1cc0742a"} -->
~~~~python
"""Explicit unequal pair-cost geometric families only. Exhaust small true feasible permutations, no contest solver."""
from itertools import permutations
from math import factorial,comb
def setup(r,s,K):
 n=2*(r+s);O=[K+(K if i<2*r else 1)*(1 if i%2==0 else -1) for i in range(n)];E=[(i,i+1)for i in range(0,n,2)];base=n+n*K+K*n*(n-1)//2+r*K+s
 return n,O,E,base
def small(r,s,K):
 n,O,E,B=setup(r,s,K);D={}
 for w in permutations(range(n)):
  z={x:i for i,x in enumerate(w)}
  if any(z[a]>=z[b]for a,b in E):continue
  C=0;L=1
  for x in w:C+=L+O[x];L+=O[x]
  G=sum((z[b]-z[a]-1)*(K if a<2*r else 1)for a,b in E);assert C==B+G;D[w]=G
 def components(T):
  left={w for w,g in D.items()if g<=T};N=len(left);size=[];bas=[];has=sum(D[w]==0 for w in left)
  while left:
   w=left.pop();queue=[w];base=int(not D[w])
   for v in queue:
    for i in range(n-1):
     h=v[:i]+(v[i+1],v[i])+v[i+2:]
     if h in left:left.remove(h);queue.append(h);base+=not D[h]
   size.append(len(queue));bas.append(base)
  return N,len(size),sum(x==0 for x in bas)
 T=s*(n-2);assert T<K
 xs=[components(t)for t in (0,T,(r*K+s)*(n-2))]
 assert xs[0][1]==factorial(r+s)and xs[1][1]==factorial(r)*comb(r+2,2)**s and xs[2][1]==1
 print('r,s,K,B, feasible_count/component_count/components_without_original_minimum',r,s,K,B,xs)
 if (r,s,K)==(1,1,3):assert [components(t)[1]for t in(0,2,4,6)]==[2,3,1,1]
def large():
 r,s,K=200,50,25000;n,O,E,B=setup(r,s,K);T=s*(n-2);old=factorial(r+s);big=factorial(r)*comb(r+2,2)**s
 assert (n,B,T)==(500,3136250550,24900)and T<K and max(O)<=50000 and min(O)>=0 and B+(r*K+s)*(n-2)<=10**15
 assert big>10**97*old and big<10**98*old
 print('n,B,safer middle B, old and new count digits, ratio between 10^97 and 10^98',n,B,B+T,len(str(old)),len(str(big)))
if __name__=='__main__':
 for args in ((1,1,3),(2,1,5),(1,2,10),(2,2,14)):small(*args)
 large()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T619_true_kendall_envelopes.py

<!-- EXACT_SOURCE {"name":"verify_T619_true_kendall_envelopes.py","bytes":4813,"sha256":"7157c2ce58dde7be87046a2be007880e7887ae5f4a342ae7be5c737c2cfbfec7"} -->
~~~~python
"""Known endpoint pairs only: no scoring intermediate candidates, no solver. Exact window envelopes for Kendall geodesics and two deterministic orderings of the signed fee invoices."""
import sys,collections,itertools,statistics
import numpy as np
from verify_T591_protected_consensus import cached
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def audit(w,h,g,v0,v1):
 n=len(w);ix,L,B,O,p,qq,Q,S,R,win,dag,sha=g;pi={v:i for i,v in enumerate(w)};tar={v:i for i,v in enumerate(h)};r=np.array([tar[v]for v in w]);old=np.array([ix[v-1]for v in w]);aO=O[old];aP=p[old]
 fee0=v0[0];fee1=v1[0];lo=fee0;hi=fee0;inv=0;under=[];over=[];leftMax=(0,fee0);rightMax=(0,fee0);numInv=0;c=fee0;everL=-1;everR=-1
 def runDel(c,de,peak):
  if not len(de):return c,peak
  ss=de.cumsum()+c;return int(ss[-1]),max(peak,int(ss.max()))
 lp=fee0
 for j,v in enumerate(h):
  i=pi[v];left=np.nonzero(r[:i]>j)[0][::-1];right=np.nonzero(r[i+1:]<j)[0]+i+1
  mn=i-len(left);mx=i+len(right);vl,vr=win[old[i]];under.append(max(0,int(vl)-mn));over.append(max(0,mx-int(vr)))
  de=aO[i]*aP[left]-aP[i]*aO[left];numInv+=len(de);c,lp=runDel(c,de,lp);hi+=int(np.maximum(de,0).sum());lo+=int(np.minimum(de,0).sum())
 assert c==fee1;cr=fee0;rp=fee0;numR=0
 for j in reversed(range(n)):
  i=pi[h[j]];R1=np.nonzero(r[i+1:]<j)[0]+i+1;de=aP[i]*aO[R1]-aO[i]*aP[R1];cr,rp=runDel(cr,de,rp);numR+=len(de)
 assert cr==fee1 and numR==numInv and lo<=min(fee0,fee1)<=max(lp,rp)<=hi
 vl=sum(x>0 for x in over);vr=sum(x>0 for x in under);exactW=(not vl and not vr);lvalid=not vl and lp<=B;rvalid=not vr and rp<=B
 return dict(kendall=numInv,wL=vl,wR=vr,marginL=max(over),marginR=max(under),left=bool(lvalid),right=bool(rvalid),allW=bool(exactW),allFeeCert=hi<=B,allCert=exactW and hi<=B,leftFee=lp-B,rightFee=rp-B,anyFeeUB=hi-B,cp=fee0,ch=fee1,B=B)
def small():
 # Direct all short intervals on a named 4-task pair: extremal ranks match the two analytic endpoints per item.
 import itertools
 P=(1,2,3,4);H=(3,1,4,2);d=lambda a,b:sum((a.index(i)<a.index(j))!=(b.index(i)<b.index(j))for i,j in itertools.combinations(P,2))
 V=[w for w in itertools.permutations(P)if d(P,w)+d(w,H)==d(P,H)]
 for x in P:
  p,h=P.index(x),H.index(x);a=sum(P.index(y)<p and H.index(y)>h for y in P);b=sum(P.index(y)>p and H.index(y)<h for y in P)
  assert min(w.index(x)for w in V)==p-a and max(w.index(x)for w in V)==p+b
def run(T,D):
 small();memo={};panel=[]
 for k,words in sorted(D.items()):
  t=next(w for w in T if w['case']==k);n=len(t['root']);g=graph(k[5:-len(str(n))],n);assert g[-1]==t['input'];ev={tuple(w):evaluate(g,w)for w in words};words=sorted(ev,key=lambda w:ev[w][-1])
  for a,b in zip(words,words[1:]):
   x,y=ev[a],ev[b];assert not any(x[3:6])and not any(y[3:6])and sign_bounds(y[1],y[2],y[0],x[1],x[2],x[0],g[2],3)[0]>0
  iu,iv=np.triu_indices(n,1);o=g[3][g[0]];p=g[4][g[0]];raw=np.abs(o[iu]*p[iv]-o[iv]*p[iu]);sgn={}
  for a in words:
   co=np.empty(n,dtype=np.int64);co[np.array(a)-1]=np.arange(n);sgn[a]=co[iu]<co[iv]
  for a,b in itertools.combinations(words,2):
   r=audit(a,b,g,ev[a],ev[b]);mask=sgn[a]^sgn[b];rv=int(raw[mask].sum());assert mask.sum()==r['kendall']and 2*(r['B']+r['anyFeeUB'])==ev[a][0]+ev[b][0]+rv;memo[(k,a,b)]=r
 for t in T:panel.append((t['case'],t['tag'],memo[t['case'],tuple(t['root']),tuple(t['target'])]))
 def stat(A):
  return (len(A),sum(z['allW']for z in A),sum(z['allFeeCert']for z in A),sum(z['allCert']for z in A),sum(z['left']or z['right']for z in A),sum(z['left'] and z['right']for z in A),sum(z['leftFee']>0 for z in A),sum(z['rightFee']>0 for z in A),sum(z['wL']>0 for z in A),sum(z['wR']>0 for z in A))
 print('fields N all-W safe/fee-upper-safe/joint-certified/either-genuine/both-genuine/left or right actual budget overshoots/left or right ever window-bad')
 print('all',stat(list(memo.values())),'panel',stat([x for _,__,x in panel]))
 for g in sorted(D):print('graph',g,stat([v for (h,_,__),v in memo.items()if h==g]))
 for g,t,z in panel:print(g,t,'d/window-bad-count L/R; extreme window deviation; true cost excess of each canonical route; additive upper−B',z['kendall'],z['wL'],z['wR'],z['marginL'],z['marginR'],z['leftFee'],z['rightFee'],z['anyFeeUB'])
 assert stat(list(memo.values()))==(244,39,244,39,49,39,0,0,195,205)and stat([x for _,__,x in panel])==(12,2,12,2,3,2,0,0,9,10)
 margin=min(((-x['anyFeeUB']/x['B'], -x['anyFeeUB'],x['B'])for x in memo.values()));assert margin[1:]==(167739900572,14931723421773);print('smallest all-route fee certificate slack (fraction, raw, budget)',margin)
 assert len(memo)==244 and len(panel)==12
 return memo,panel
if __name__=='__main__':run(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T620_true_path_scores.py

<!-- EXACT_SOURCE {"name":"verify_T620_true_path_scores.py","bytes":3722,"sha256":"7b8baf0daf82a5d98ebb6714687c9451ece82715bb43eb25ae1ab3380e0dbe61"} -->
~~~~python
"""Five already selected fully legal canonical trajectories; pointwise endpoint first-step certificates. Fixed archive diagnostics only, no solver search."""
import sys,math,collections,json
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T591_protected_consensus import cached
from verify_T619_true_kendall_envelopes import audit
def makes(g):
 ix,L,B,O,p,q,Q,S,R,W,D,sha=g;n=len(ix);ato={j+1:int(ix[j])for j in range(n)};den=int(sum(Q))+100000*(n-1)
 def raw(v):
  c,t,e=v;return 100*t/den*math.exp(-c/B-e/500000)
 def upd(a,i,ev):
  x,y=a[i],a[i+1];C,T,E=ev
  def delta(M):
   d=int(M[y,x])-int(M[x,y])
   if i:
    l=a[i-1];d+=int(M[l,y])-int(M[l,x])
   if i+2<n:
    r=a[i+2];d+=int(M[x,r])-int(M[y,r])
   return d
  return (C+int(O[y])*int(p[x])-int(O[x])*int(p[y]),T+delta(S),E+delta(R))
 def safe(a,i,ee):
  x,y=a[i],a[i+1];return ee[0]<=B and W[x][0]<=i+1<=W[x][1]and W[y][0]<=i<=W[y][1]and(x,y)not in D
 return ato,raw,upd,safe
def first(g,w,h,ev):
 ato,raw,upd,safe=makes(g);a=[ato[v]for v in w];tar={ato[v]:i for i,v in enumerate(h)};out=[]
 for i in range(len(w)-1):
  v=upd(a,i,ev)
  if not safe(a,i,v):continue
  lo,hi=sign_bounds(v[1],v[2],v[0],ev[1],ev[2],ev[0],g[2],2);sg=1 if lo>0 else(-1 if hi<0 else 0);assert sg or v==ev
  out.append((tar[a[i]]>tar[a[i+1]],sg,v,raw(v)-raw(ev)))
 def group(vals):
  if not vals:return 0,0,None
  best=max(vals,key=lambda z:z[-1]);e=best[2]
  for z in vals:
   v=z[2]
   if v!=e:assert sign_bounds(e[1],e[2],e[0],v[1],v[2],v[0],g[2],3)[0]>0
  return len(vals),sum(z[1]>0 for z in vals),best[-1]
 return group(out),group([v for v in out if v[0]])
def path(g,w,h,start,goal,direct):
 n=len(w);ato,raw,upd,safe=makes(g);back={int(y):x for x,y in ato.items()};a=[ato[x]for x in w];T=[ato[x]for x in h];pos={x:i for i,x in enumerate(a)};s=start;rs=raw(start);rh=raw(goal);low=high=rs;at=0;steps=0;above=0;up=down=0;prev=rs
 for j in (range(n)if direct=='L'else range(n-1,-1,-1)):
  x=T[j]
  while pos[x]!=j:
   i=pos[x]-1 if direct=='L'else pos[x];v=upd(a,i,s);assert safe(a,i,v);s=v;a[i],a[i+1]=a[i+1],a[i];pos[a[i]]=i;pos[a[i+1]]=i+1;steps+=1;r=raw(s)
   if r<low:low=r;at=steps
   high=max(high,r);up+=r>prev;down+=r<prev;prev=r;above+=r>rh+1e-12
   if steps in (1,13,50)or not steps%1000:
    zz=evaluate(g,tuple(back[y]for y in a));assert zz[:3]==s and zz[3:6]==(0,0,0)
 assert a==T and s==goal
 return (direct,steps,rs,rh,low,at,high,up,down,above)
def run(T):
 graphs={};unique={};allrows=[];paths=[]
 for t in T:
  w=tuple(t['root']);h=tuple(t['target']);n=len(w);k=t['case'];g=graphs.get(k)
  if g is None:g=graphs[k]=graph(k[5:-len(str(n))],n)
  assert g[-1]==t['input'];e0=evaluate(g,w);e1=evaluate(g,h);z=audit(w,h,g,e0,e1);fst=first(g,w,h,e0[:3]);unique[k,w]=fst[0];allrows.append(fst[1]);print('root physical/true valid adjacent, #strict improvements, best signed raw delta; target geodesic restriction',k,t['tag'],fst)
  for d in ('L','R'):
   if z['left'if d=='L'else'right']:
    r=path(g,w,h,e0[:3],e1[:3],d);paths.append(r);print('fixed legal path direction, length, root/goal/min/at/peak, up/down, above H',k,t['tag'],r)
 print('N distinct roots / goal-directed counts, strict local maxima / no directed first step / no directed first improvement',len(unique),len(allrows),sum(z[1]==0 for z in unique.values()),sum(z[0]==0 for z in allrows),sum(z[1]==0 for z in allrows));assert len(unique)==8 and len(paths)==5 and len(allrows)==12
 return unique,allrows,paths
if __name__=='__main__':
 if sys.argv[1]=='--cache':T,_=cached(sys.argv[2])
 else:
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(x)for x in f if x.strip()]
 run(T)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T621_true_pinned_components.py

<!-- EXACT_SOURCE {"name":"verify_T621_true_pinned_components.py","bytes":3350,"sha256":"9d8d59e182a16f2d3b95fa6e54579f0ec1b7c062bc8b41d8dfeed22d39ccfc34"} -->
~~~~python
"""Existing eight inputs; only definite interior interval walls and explicitly named three-or-fewer crossers. No solver/proposal generation."""
import sys,itertools,collections
import numpy as np
from verify_T591_protected_consensus import cached
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T619_true_kendall_envelopes import audit
def walls(W,windows):
 n=len(windows);f=np.zeros((n,n),dtype=np.int64)
 for a,b in windows:f[a,b]+=1
 inc=f[::-1].cumsum(axis=0)[::-1].cumsum(axis=1);T=[(a,b)for a in range(1,n-1)for b in range(a,n-1)if inc[a,b]==b-a+1];cuts=sorted({a for a,b in T});sig=lambda w:tuple(frozenset(w[:a])for a in cuts);C=collections.Counter(sig(w)for w in W)
 bad=sum(x*y for i,x in enumerate(C.values())for y in list(C.values())[i+1:])
 return T,bad,sorted(C.values(),reverse=True)
def three(t,g):
 P,H=t['root'],t['target'];q=361;assert P[q]==H[q]==60
 for a,b in ((P,H),(H,P)):
  side=sorted(set(a[:q])-set(b[:q]));to=sorted(set(b[:q])-set(a[:q]));N=len(side);whole=(1<<N)-1;valid=good=0;val=[];st=collections.Counter()
  for pm in itertools.permutations(to):
   ev={}
   for s in range(1<<N):
    v=list(a)
    for j,(x,y)in enumerate(zip(side,pm)):
     if s>>j&1:
      u,h=a.index(x),a.index(y);v[u],v[h]=v[h],v[u]
    ev[s]=evaluate(g,v)
    assert v[q]==60
    if s==whole:
     assert set(v[:q])==set(b[:q]);x=ev[s];st[x[3:6]]+=1
     if not any(x[3:6]):
      good+=1;val.append(x[-1]);z=audit(v,b,g,x,evaluate(g,b));assert not z['left']and not z['right']and z['allFeeCert']
   for order in itertools.permutations(range(N)):
    s=0;legal=True
    for j in order:s|=1<<j;legal&=not any(ev[s][3:6])
    valid+=legal
  forward=a is P;expected= {(1,True):(1,1),(1,False):(0,0),(3,True):(4,24),(3,False):(0,0)}
  assert(good,valid)==expected[N,forward]
  print(t['tag'],'forward',forward,'cross labels',side,to,'end statuses',st,'count legal endpoints/plans',good,valid,'best ending original score',max(val,default=None))
def run(T,D):
 total=0
 for k,ws in sorted(D.items()):
  t=next(v for v in T if v['case']==k);n=len(t['root']);g=graph(k[5:-len(str(n))],n);assert g[-1]==t['input'];wc=g[9].copy();adj=[[]for _ in range(n)];pr=[[]for _ in range(n)]
  for a,b in g[10]:adj[a].append(b);pr[b].append(a)
  raw=walls(ws,wc);topo=[int(g[0][v-1])for v in ws[0]];anc=[0]*n;des=[0]*n
  for a in topo:
   for b in adj[a]:anc[b]|=anc[a]|(1<<a)
  for a in reversed(topo):
   for b in adj[a]:des[a]|=des[b]|(1<<b)
  for a in topo:wc[a,0]=max(wc[a,0],anc[a].bit_count(),max((wc[x,0]+1 for x in pr[a]),default=0))
  for a in reversed(topo):wc[a,1]=min(wc[a,1],n-1-des[a].bit_count(),min((wc[x,1]-1 for x in adj[a]),default=n-1))
  tight=walls(ws,wc);assert tight[1]==raw[1];total+=tight[1];print(k,len(raw[0]),len(tight[0]),tight[1],tight[2])
  if k=='dev3-mix500':
   pins=sorted((int(g[9][g[0][j-1],0])+1,j)for j in range(1,n+1)if g[9][g[0][j-1],0]==g[9][g[0][j-1],1]);assert pins==[(258,235),(265,495),(362,60)]and tight[2]==[3,2,2,2,2,1,1]and tight[1]==71
   assert all(set(w[:257])==set(ws[0][:257])and set(w[:264])==set(ws[0][:264])for w in ws)
   for ti in T:
    if ti['case']==k:three(ti,g)
 assert total==71
if __name__=='__main__':run(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T622_true_pin_cut_invoice.py

<!-- EXACT_SOURCE {"name":"verify_T622_true_pin_cut_invoice.py","bytes":2624,"sha256":"ac0cd9976cff1cd560409600ed58a09ce104fcd092eb2ad9252337895ff27fba"} -->
~~~~python
"""Exact single-separator lost-arc relaxation on existing mix500 words, and two named full-legality witnesses, not a solver."""
import sys,itertools,collections
from verify_T591_protected_consensus import cached,succ
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def exact(P,H,k):
 P,H=tuple(P),tuple(H);v=H[k];assert 0<k<len(P)-1 and P[k]==v;L=set(H[:k]);C=[0]+[2 if x==v else 1 if x in L else 3 for x in P]+[0]
 yes={(0,1),(1,1),(1,2),(2,3),(3,3),(3,0)};b=sum((a,z)not in yes for a,z in zip(C,C[1:]));nodes=(0,)+P+(0,);als={(a,z)for i,(a,z)in enumerate(zip(nodes,nodes[1:]))if(C[i],C[i+1])in yes};chunks={1:[],3:[]}
 for i,x in enumerate(P):
  h=C[i+1]
  if h==2:continue
  if C[i]!=h:chunks[h].append([])
  chunks[h][-1].append(x)
 def gather(h,lead,trail):
  ch=chunks[h];first=next((i for i,g in enumerate(ch)if(lead,g[0])in als),None);last=next((i for i,g in enumerate(ch)if(g[-1],trail)in als),None)
  if first==last and first is not None:assert len(ch)==1;return ch[0]
  ids=([first]if first is not None else [])+[i for i in range(len(ch))if i not in(first,last)]+([last]if last is not None else [])
  return [x for i in ids for x in ch[i]]
 W=gather(1,0,v)+[v]+gather(3,v,0);sp,sw=succ(P),succ(W);assert len(set(W))==len(P)and set(W[:k])==L and W[k]==v and sum(a!=z for a,z in zip(sp,sw))==b;return b
def run(T,D):
 K='dev3-mix500';W=D[K];k=361;hist=collections.Counter()
 for a,b in itertools.combinations(W,2):
  n=len(set(a[:k])-set(b[:k]));hist[(n,*sorted((exact(a,b,k),exact(b,a,k))))]+=1
 print('all78 pairs: crossed / two directed minima',hist)
 assert hist=={(0,0,0):7,(1,4,4):40,(2,8,8):23,(2,6,8):4,(3,12,12):4}
 g=graph('mix',500)
 for t in T:
  if t['case']!=K:continue
  p,h=t['root'],t['target'];base=succ(p);req=exact(p,h,k);left=sorted(set(p[:k])-set(h[:k]));right=sorted(set(h[:k])-set(p[:k]));good=[]
  for z in itertools.permutations(right):
   a=list(p)
   for x,y in zip(left,z):i,j=p.index(x),p.index(y);a[i],a[j]=a[j],a[i]
   if any(evaluate(g,a)[3:6]):continue
   cost=sum(v!=w for v,w in zip(base,succ(a)));public=sum(1 for x,y in zip(p,p[1:]) if (x,y)not in set(zip(a,a[1:])))
   assert cost==public==req;good.append(cost)
  dist=sum(v!=w for v,w in zip(base,succ(h)));print(t['tag'],'true full-instance min changed arcs to just align side',req,'named attained',len(good),'compared to exact teacher',dist)
  assert (req,len(good),dist)==((4,1,50)if t['tag']=='T43_2'else(12,4,55))
if __name__=='__main__':run(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T623_true_minimum_cut_face.py

<!-- EXACT_SOURCE {"name":"verify_T623_true_minimum_cut_face.py","bytes":3815,"sha256":"3d7071a20eeaaecafa983349c4a880de9ed5929593865cbf5283a164b2c8afcf"} -->
~~~~python
"""One fixed true window of dev3-mix500, the two predeclared T43 teachers. Count the exact minimum-cut face and bound it without materializing candidate joins."""
import sys,math,itertools,json,collections
import numpy as np
from verify_T591_protected_consensus import cached
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def case(t,g):
 a,h=t['root'],t['target'];ix,L,B,O,p,q,Q,S,R,win,arcs,_=g;k=361;u=h[k];m=int(ix[u-1]);Ls=set(h[:k]);C=[2 if x==u else(1 if x in Ls else 3)for x in a];runs=[(c,[a[i]for i in v])for c,v in itertools.groupby(range(len(a)),key=lambda i:C[i])];data=[];stats=[]
 def vol(v):return int(O[v].sum()),int(p[v].sum()),int((O[v].cumsum()-O[v])@p[v])
 def edges(v,A):return int(A[v[:-1],v[1:]].sum()) if len(v)>1 else 0
 for color,st,en in((1,0,k-1),(3,k+1,len(a)-1)):
  rr=[v for c,v in runs if c==color];first=next((i for i,r in enumerate(rr)if r[0]==a[st]),None);last=next((i for i,r in enumerate(rr)if r[-1]==a[en]),None)
  free=[i for i in range(len(rr))if i not in(first,last)];data1=[];nW=nD=0;segs=[np.array([ix[z-1]for z in vv])for vv in rr];pieces=[(*vol(vv),edges(vv,S),edges(vv,R))for vv in segs]
  for mid in itertools.permutations(free):
   ids=([first]if first is not None else[])+list(mid)+([last]if last is not None and first!=last else[]);v=np.concatenate([segs[i]for i in ids]);pos={x:st+j for j,x in enumerate(v)}
   okW=all(win[x,0]<=j<=win[x,1]for x,j in pos.items());okD=all(pos[x]<pos[y]for x,y in arcs if x in pos and y in pos);nW+=okW;nD+=okD
   if not(okW and okD):continue
   stitched=np.append(v,m)if color==1 else np.insert(v,0,m);C0=vol(v)[2];S0=edges(stitched,S);R0=edges(stitched,R)
   # Independent inventory/junction reconstruction inside the exact original monochrome runs.
   cross=sum(pieces[i][0]*pieces[j][1]for u0,i in enumerate(ids)for j in ids[u0+1:]);assert C0==sum(x[2]for x in pieces)+cross
   pts=[(segs[i][0],segs[i][-1])for i in ids];pts=pts+[(m,m)]if color==1 else [(m,m)]+pts
   assert S0==sum(v0[3]for v0 in pieces)+sum(int(S[x[1],y[0]])for x,y in zip(pts,pts[1:]))
   assert R0==sum(v0[4]for v0 in pieces)+sum(int(R[x[1],y[0]])for x,y in zip(pts,pts[1:]))
   data1.append((C0,S0,R0))
  data.append(data1);stats.append((len(rr),len(free),math.factorial(len(free)),nW,nD,len(data1)))
 x,y=data
 OL=sum(int(O[ix[z-1]])for z in Ls);PR=sum(int(p[ix[z-1]])for z in h[k+1:]);Cfix=L*int(p.sum())+int(O@q)+OL*(int(p[m])+PR)+int(O[m])*PR
 # Cross-side DAG arcs depend only on the fixed target labels; the supplied H proves all of them.
 assert not any(evaluate(g,h)[3:6])
 loC=Cfix+min(v[0]for v in x)+min(v[0]for v in y);hiC=Cfix+max(v[0]for v in x)+max(v[0]for v in y);mxT=int(Q.sum())+max(v[1]for v in x)+max(v[1]for v in y);mnE=min(v[2]for v in x)+min(v[2]for v in y)
 root=evaluate(g,a);qty=(loC,mxT,mnE);assert hiC<=B and loC>root[0] and mxT<root[1]and mnE>root[2]
 lo,hi=sign_bounds(mxT,mnE,loC,root[1],root[2],root[0],B,3);assert hi<0
 raw=100*mxT/(int(Q.sum())+100000*(len(a)-1))*math.exp(-loC/B-mnE/500000)
 print(t['tag'],'run/free/possible/window/DAG/both each side',stats,'true joined count',len(x)*len(y),'optimistically chosen componentwise tuple',qty,'budget above worst',B-hiC,'root gap components',(loC-root[0],mxT-root[1],mnE-root[2]),'raw bound and deficit',raw,root[-1]-raw)
 expect={'T43_2':((13950043362582,69198641,44046),1),'T43_8':((13953073867408,69037358,45643),504)}[t['tag']];assert qty==expect[0]and len(x)*len(y)==expect[1]
def run(T):
 g=graph('mix',500)
 for t in T:
  if t['case']=='dev3-mix500':assert g[-1]==t['input'];case(t,g)
if __name__=='__main__':
 if sys.argv[1]=='--cache':T,_=cached(sys.argv[2])
 else:
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(x)for x in f if x.strip()]
 run(T)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T624_true_boundary_invoice_range.py

<!-- EXACT_SOURCE {"name":"verify_T624_true_boundary_invoice_range.py","bytes":3013,"sha256":"ea1b1651d043404e756b3f2c15fe4bbaa14053fbf66a580f6d595eb31f100329"} -->
~~~~python
"""Attribution audit on the 13 known R/mix500 words; no new candidate constructions."""
from fractions import Fraction as F
from itertools import combinations
import sys,collections
from verify_T591_protected_consensus import cached,succ
from verify_T596_fixed_exchange_debt import original
from verify_T608_sharp_pair_route_counts import cycles
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def calc(a,h,g,ca,cb):
 ix,_,B,_,__,___,Q,S,R,W,dag,sha=g;P,H=succ(a),succ(h);iv={v:i for i,v in enumerate(H)};f=[iv[v]for v in P];L=set(h[:361]);col=lambda v:0 if not v else(2 if v==60 else 1 if v in L else 3)
 allowed={(0,1),(1,1),(1,2),(2,3),(3,3),(3,0)};F0={i for i,v in enumerate(P)if(col(i),col(v))not in allowed}
 delta=cb[1]-ca[1]
 if delta:
  qa,qb=sign_bounds(cb[1],0,0,ca[1],0,0,B,5);lb,ub=sorted([qa/delta,qb/delta])
 else:lb=ub=F(1,ca[1])
 def vals(z):
  s=r=0
  for x,y in z:
   if x and y:s+=int(S[ix[x-1],ix[y-1]]);r+=int(R[ix[x-1],ix[y-1]])
  return s,r
 def credit(ds,de):
  a,b=sorted((ds*lb,ds*ub));return a-F(de,500000),b-F(de,500000)
 seg=[];oldS=oldE=0
 for comp in cycles(f):
  fs=F0.intersection(comp)
  if not fs:continue
  os,oe=vals([(i,P[i])for i in fs]);oldS+=os;oldE+=oe;cc=[]
  for edge in ([(i,H[i])for i in fs],[(f[i],P[i])for i in fs]):
   s,e=vals(edge);t,r=s-os,e-oe;cc.append((t,r,*credit(t,r)))
  seg.append(cc)
 if not seg:return None
 # Segments independent; opposite ends never double-charge new arcs.
 S0=sum(min(v[2]for v in cc)for cc in seg);S1=sum(min(v[3]for v in cc)for cc in seg);H0=sum(max(v[2]for v in cc)for cc in seg);H1=sum(max(v[3]for v in cc)for cc in seg)
 assert S1<0 or S0>0;assert H1<0 or H0>0;assert max(S1-S0,H1-H0)<F(1,10**25)
 u=[(sum(cc[j][0]for cc in seg),sum(cc[j][1]for cc in seg))for j in (0,1)]
 return (len(F0),len(seg),S0,S1,H0,H1,u,(oldS,oldE),[credit(v,z)for v,z in u])
def run(T,D):
 g=graph('mix',500);W=[tuple(w)for w in D['dev3-mix500']];ev={w:evaluate(g,w)for w in W};W=sorted(W,key=lambda w:ev[w][-1]);dat={}
 for a,h in combinations(W,2):
  x=calc(a,h,g,ev[a],ev[h])
  if x:dat[a,h]=x
 assert len(dat)==71 and sum(z[0]for z in dat.values())==420
 lo=sum(z[2]>0 for z in dat.values());hi=sum(z[5]<0 for z in dat.values());n0=sum(z[8][0][1]<0 for z in dat.values());n1=sum(z[8][1][1]<0 for z in dat.values())
 assert (hi,lo,len(dat)-hi-lo,n0,n1)==(29,8,34,58,33);print('all componentwise matchings negative/positive/mixed; tail negative/head negative',hi,lo,len(dat)-hi-lo,n0,n1)
 for t in T:
  if t['case']!='dev3-mix500':continue
  assert g[-1]==t['input'];key=tuple(t['root']),tuple(t['target']);d=dat[key];print(t['tag'],'forced tails/groups, old S/E, tail/head replacement delta, outer log band',d[0],d[1],d[7],d[6],float(d[2]),float(d[5]))
  if t['tag']=='T43_2':assert d[0:2]==(4,2)and d[2]>0
  else:assert d[0:2]==(12,1)and d[5]<0
if __name__=='__main__':run(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T625_real_pin_trajectories.py

<!-- EXACT_SOURCE {"name":"verify_T625_real_pin_trajectories.py","bytes":3314,"sha256":"f7153c1f70447595ae15f1423c32a688309809618cd9e422cf4fb7e3b7ad5e8b"} -->
~~~~python
"""Endpoint audit of the same two true old R trajectories and all 68 existing short outputs; no solver runs.
Usage: python3 -B verify_T625_real_pin_trajectories.py t59-proof.jsonl t43-final.csv t61-out.csv
"""
import sys,csv,json,itertools,collections
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
K='dev3-mix500'
def check(T,F,S):
 T=[x for x in T if x['case']==K];F=[r for r in F if r['case']==K];S=[r for r in S if r['case']==K]
 assert len(T)==len(F)==2 and len(S)==68
 g=graph('mix',500);assert all(x['input']==g[-1]for x in T)and all(r['input_sha']==g[-1]for r in F+S)
 words={};ev={}
 def word(w):
  w=tuple(w)if isinstance(w,(tuple,list))else tuple(map(int,w.split()))
  if w not in ev:
   assert sorted(w)==list(range(1,501))and w[361]==60;ev[w]=evaluate(g,w);assert ev[w][3:6]==(0,0,0)
  return w
 side=lambda w:frozenset(w[:361])
 T={t['tag']:(word(t['root']),word(t['target']))for t in T};F={r['version']:r for r in F};assert set(T)==set(F)=={'T43_2','T43_8'}and len({u for u,v in T.values()})==1
 tagends={}
 for tg,(P,H)in T.items():
  r=F[tg];Z=word(r['order']);assert len({side(P),side(H),side(Z)})==3 and int(r['events'])==5 and float(r['seconds'])==120 and abs(ev[Z][-1]-float(r['score']))<1e-9
  ds=lambda a,b:(sorted(side(a)-side(b)),sorted(side(b)-side(a)))
  expected={'T43_2':(([287],[363]),([198],[239]),3.263,5.464),'T43_8':(([85,198,287],[81,285,363]),([285],[85]),2.440,3.062)}
  assert(ds(P,H),ds(H,Z),float(r['first']),float(r['last']))==expected[tg];tagends[tg]=side(Z)
  print(tg,ds(P,H),ds(H,Z),'first/last event',r['first'],r['last'],'distinct recorded classes',3)
 cells=collections.Counter();distinct=collections.defaultdict(set);seen=set()
 for r in S:
  tg=r['source'];mode=int(r['mode']);seed=int(r['seed']);key=tg,mode,seed;assert key not in seen;seen.add(key)
  P,H=T[tg];X=word(r['order']);xx,pp,hh=ev[X],ev[P],ev[H]
  assert all(abs(v-float(r[k]))<1e-9 for k,v in (('root',pp[-1]),('target',hh[-1]),('score',xx[-1]),('gain',xx[-1]-pp[-1])))
  same=side(X)==side(P);th=side(X)==side(H);assert not(same and th)and same==(X==P)
  if not same:
   assert sign_bounds(xx[1],xx[2],xx[0],pp[1],pp[2],pp[0],g[2],5)[0]>0
   if X!=H:assert sign_bounds(xx[1],xx[2],xx[0],hh[1],hh[2],hh[0],g[2],5)[0]>0
  assert bool(int(r['hit']))==(not same)and bool(int(r['won']))==(not same)
  if mode==0:assert X==P
  cell='root'if same else'teacher'if th else'other';cells[cell]+=1;distinct[cell].add(X)
  if tg=='T43_2'and(mode,seed)==(1,1917389231):assert side(X)not in(side(P),side(H),tagends[tg])
  if tg=='T43_2'and(mode,seed)==(2,76319577803):assert side(X)==tagends[tg]and X!=word(F[tg]['order'])
 assert seen==set(itertools.product(T,range(17),(1917389231,76319577803)))
 assert cells=={'root':35,'teacher':24,'other':9}and len(set.union(*distinct.values()))==12
 print('root/exact-teacher/other-side rows',cells,'distinct whole words',len(set.union(*distinct.values())),'strictly beat root',len(set.union(*distinct.values()))-1)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(v)for v in f if v.strip()]
 inputs=[]
 for p in sys.argv[2:4]:
  with open(p,encoding='utf-8-sig',newline='')as f:inputs.append(list(csv.DictReader(f)))
 check(T,*inputs)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T626_named_pair_context.py

<!-- EXACT_SOURCE {"name":"verify_T626_named_pair_context.py","bytes":3204,"sha256":"f4d5c8ec9fe3fa3568e336e774e46cdd01d7b36049e9a075decb7aa09b9ab349"} -->
~~~~python
"""Static reversal of the SAME two named labels in each of 13 fixed archived words. No optimizer or new search.
Four R files (T59,T43-final,T100-wins,T61-out), or --cache privately reconstructed/checked 56-word archive."""
import sys,math,collections,numpy as np
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T591_protected_consensus import cached
from verify_T596_fixed_exchange_debt import original
def run(T,D):
 K='dev3-mix500';g=graph('mix',500);p=next(t['root']for t in T if t['case']==K);dt=next(t['input']for t in T if t['case']==K);assert dt==g[-1];all0=[tuple(w)for w in D[K]];p=tuple(p);assert len(set(all0))==13
 ix,L,B,O,price,q,Q,S,R,win,E,_=g;P=evaluate(g,p);sw=lambda w:tuple(287 if a==363 else 363 if a==287 else a for a in w);px=sw(p);A=evaluate(g,px);a,b=ix[286],ix[362];assert tuple(map(int,(O[a],price[a],O[b],price[b])))==(23075,5171,23558,3093)
 inv=np.argsort(ix)+1;dag={(int(inv[i]),int(inv[j]))for i,j in E};side=lambda w:set(w[:361]);hi=[w for w in all0 if w!=p];m0=side(p);out=[m0-side(w)for w in hi];into=[side(w)-m0 for w in hi];assert set.intersection(*out)=={287}and set.intersection(*into)=={363}and(len(set.union(*out)),len(set.union(*into)))==(4,6)
 def gap(z,h):
  u,v=z.index(287),z.index(363);assert u<v and h==sw(z);qq=[ix[x-1]for x in z[u+1:v]];cost=50447443+483*sum(int(price[x])for x in qq)+2078*sum(int(O[x])for x in qq);ez,eh=evaluate(g,z),evaluate(g,h);assert eh[0]-ez[0]==cost
  cut={i for x in (u,v)for i in (x-1,x)if 0<=i<len(z)-1}
  for mat,t in ((S,1),(R,2)):
   edges=lambda w:sum(int(mat[ix[w[i]-1],ix[w[i+1]-1]])for i in cut);assert eh[t]-ez[t]==edges(h)-edges(z)
  return cost
 def positive(x,y):return sign_bounds(x[1],x[2],x[0],y[1],y[2],y[0],B,5)[0]>0
 assert P[3:6]==A[3:6]==(0,0,0)and positive(P,A)and gap(p,px)==1526211775
 cnt=collections.Counter();clean=[];bill=[]
 for h in hi:
  H=evaluate(g,h);u=sw(h);U=evaluate(g,u);bill.append(gap(u,h));assert H[3:6]==(0,0,0)and positive(H,P)and U[4:6]==(0,0)
  pos={z:i for i,z in enumerate(u)};bad=tuple(sorted(e for e in dag if pos[e[0]]>=pos[e[1]]));assert len(bad)==U[3];cnt[bad]+=1
  if bad:continue
  assert positive(P,U)and positive(H,A)and positive(H,U)
  slot=[p.index(z)for z in u];assert tuple(px[i]for i in slot)==h
  terms=(math.log(H[1]*P[1]/(U[1]*A[1])),-(H[2]+P[2]-U[2]-A[2])/500000,-(H[0]+P[0]-U[0]-A[0])/B)
  assert min(terms[:2])>0>terms[2];clean.append((H[-1],U[-1],H[-1]+P[-1]-U[-1]-A[-1],terms))
 assert cnt=={((183,287),):10,():2}and(min(bill),max(bill))==(2123017296,3587487202)
 for got,want in zip(sorted(clean),((34.657141912,34.431179138,.311025498),(34.658660773,34.434213906,.309509590))):assert all(abs(x-y)<1e-9 for x,y in zip(got[:3],want))
 print('common/union cross labels',set.intersection(*out),set.intersection(*into),set.union(*out),set.union(*into));print('reverse-swap unique DAG failures',cnt,'cost-penalty range',min(bill),max(bill));print('two legal contexts (H,background,raw interaction,[quality,risk,cost] log interaction)',sorted(clean))
if __name__=='__main__':run(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T627_all_true_pin_fourcuts.py

<!-- EXACT_SOURCE {"name":"verify_T627_all_true_pin_fourcuts.py","bytes":4954,"sha256":"4bd66ae0a02c372f41ca5da82a0553760e15a9fbcde6b467ed22683f4d36287b"} -->
~~~~python
"""Frozen audit of ONE predeclared R/mix500 root and actual input hash, never a contest solver.
All exactly four-cut, physically single, pin-side-changing neighbors; no iterative moves or run batches.
Usage: python3 -B verify_T627_all_true_pin_fourcuts.py t59-proof.jsonl | --cache PRIVATE_R56_JSON.
"""
import sys,json,math,collections
import numpy as np
from verify_T591_protected_consensus import cached
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def audit(T,companions=None):
 k,n=361,500;g=graph('mix',n);ix,L,B,O,p,q,Q,S,R,W,E,sha=g;assert sha=='436b27b0323a506b5252631a7b810b1e34d32e6767540791e3cb62e248c659a1';tt=[t for t in T if t['case']=='dev3-mix500'];assert len(tt)==2 and all(t['input']==sha for t in tt)
 w=tuple(tt[0]['root']);assert tuple(tt[1]['root'])==w and w[k]==60 and tuple(W[ix[59]])==(k,k);ev=evaluate(g,w);assert ev[3:6]==(0,0,0);C0,T0,E0=ev[:3]
 A=np.array([ix[x-1]for x in w]);rank=np.argsort(A);nn=n+1;qq=np.zeros((nn,nn),dtype=np.int64)
 for x,y in E:qq[rank[x]+1,rank[y]+1]+=1
 qq=qq.cumsum(0).cumsum(1)
 I=lambda x,y,z,v:qq[y,v]-qq[x,v]-qq[y,z]+qq[x,z]
 Opr=np.r_[0,np.cumsum(O[A])];ppr=np.r_[0,np.cumsum(p[A])]
 Rsl=W[A,1]-np.arange(n);Lsl=np.arange(n)-W[A,0];extw=[]
 for a in (S,R):
  z=np.zeros((nn,nn),dtype=np.int64);z[1:,1:]=a[A[:,None],A[None,:]];extw.append(z)
 rows=[];stats=[];maxC=-1;named=None;nexact=0
 for t in range(1,n-1-k+1):
  # move blocks i..i+t-1 and j..j+t-1, 0-based start indices.
  i=np.arange(k-t+1)[:,None];j=np.arange(k+1,n-t+1)[None,:];N=i.shape[0]*j.shape[1]
  lrn=np.lib.stride_tricks.sliding_window_view(Rsl,t).min(axis=1);rrn=np.lib.stride_tricks.sliding_window_view(Lsl,t).min(axis=1)
  win=(lrn[i]>=j-i)&(rrn[j]>=j-i)
  # Every DAG violation must touch a moved block and reverse original position order.
  dag=(I(i,i+t,i+t,j+t)==0)&(I(i,j,j,j+t)==0);wd=win&dag
  a,b=ppr[i+t]-ppr[i],ppr[j+t]-ppr[j];u,v=Opr[i+t]-Opr[i],Opr[j+t]-Opr[j]
  C=C0+v*a-u*b+(v-u)*(ppr[j]-ppr[i+t])+(a-b)*(Opr[j]-Opr[i+t])
  ok=wd&(C<=B);stats.append([N,int(win.sum()),int(dag.sum()),int(wd.sum()),int(ok.sum())])
  ii,jj=np.nonzero(ok);ii=ii.astype(int);jj=(jj+k+1).astype(int);cc=C[np.nonzero(ok)]
  def d(S0):
   # Matrix has leading dummy zero, position u is matrix index u+1.
   a,b,c,d,e,f,h,v=ii,ii+1,ii+t,ii+t+1,jj,jj+1,jj+t,(jj+t+1)%(n+1)
   return S0[a,f]+S0[h,d]+S0[e,b]+S0[c,v]-S0[a,b]-S0[c,d]-S0[e,f]-S0[h,v]
  quality=T0+d(extw[0]);risk=E0+d(extw[1])
  for i0,j0,c0,s0,r0 in zip(ii,jj,cc,quality,risk):
   a,b,c,s,r=map(int,(i0,j0,c0,s0,r0));z=w[:a]+w[b:b+t]+w[a+t:b]+w[a:a+t]+w[b+t:]
   # Full slow truth recomputation on ALL surviving neighbors, including physical raw-score bookkeeping.
   u=evaluate(g,z);assert u[:6]==(c,s,r,0,0,0)and z[k]==w[k]and set(z[:k])!=set(w[:k])
   A0,H0=sign_bounds(s,r,c,T0,E0,C0,B,4);assert H0<0 or A0>0
   rows.append((u[-1],u[:3],(a+1,b+1,t,w[a],w[b]),1 if A0>0 else -1));maxC=max(maxC,c)
   if t==1 and (w[a],w[b])==(287,363):named=rows[-1]
  nexact+=len(ii)
 rows.sort(reverse=True);totals=list(map(sum,zip(*stats)));types=collections.Counter(z[2][2]for z in rows)
 print('all geometric / window / DAG / both / full true neighbors',totals,'nonzero lengths:',sorted(types.items()),'max fee',maxC,'margin',B-maxC)
 print('all/drop-positive counts',len(rows),sum(z[3]>0 for z in rows),'best (raw,tuple,(i,j,len,firsts),sign)',rows[:3],'best loss',ev[-1]-rows[0][0]);si=[z for z in rows if z[2][2]==1];print('one-labels',stats[0],'named rank within singles',si.index(named)+1,'among all',rows.index(named)+1)
 # Check exact ordering of nearest records without trusting float.
 if len(rows)>1:
  c,s,r=rows[0][1];cc,ss,rr=rows[1][1];assert sign_bounds(s,r,c,ss,rr,cc,B,5)[0]>0
 assert len(rows)==nexact==totals[-1]
 assert totals==[3024362,13343,1554,736,736]and totals[0]==sum(min(k-i,n-j) for i in range(k) for j in range(k+1,n))
 assert dict(types)=={1:519,2:101,3:46,4:30,5:20,6:12,7:6,8:2}
 assert maxC==14040726423721 and all(z[3]==-1 for z in rows)and si.index(named)==rows.index(named)==4
 # Independent completeness check: expand fixed start pairs one unit at a time until their first raw window failure.
 slow=set(); nw=0;tested=0;xp=np.array([rank[a]for a,b in E]);yp=np.array([rank[b]for a,b in E])
 for i in range(k):
  for j in range(k+1,n):
   h=j-i
   for s in range(min(k-i,n-j)):
    if W[A[i+s],1]<j+s or W[A[j+s],0]>i+s:break
    nw+=1;t=s+1
    f=lambda x:x+h*((x>=i)&(x<i+t))-h*((x>=j)&(x<j+t))
    if (f(xp)>=f(yp)).any():continue
    slow.add((i+1,j+1,t));tested+=1
 assert nw==13343 and slow=={z[2][:3]for z in rows}and tested==736
 print('independent start-pair expansion + complete DAG endpoint reposition agrees',nw,tested)
 return totals,rows,stats
if __name__=='__main__':
 if sys.argv[1]=='--cache':T,_=cached(sys.argv[2])
 else:
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(v)for v in f if v.strip()]
 audit(T)

~~~~
<!-- END_EXACT_SOURCE -->
