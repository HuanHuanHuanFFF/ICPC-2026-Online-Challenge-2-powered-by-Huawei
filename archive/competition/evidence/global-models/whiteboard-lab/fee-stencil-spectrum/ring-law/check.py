#!/usr/bin/env python3
"""Tiny physical words and exact rational Sturm tests. No external data, no timed/paid solver."""
from collections import Counter
from fractions import Fraction as F
from itertools import combinations
from pathlib import Path
import argparse,math,random,json
W=Path(__file__).resolve().parent
def trim(a):
 a=list(a)
 while a and a[-1]==0:a.pop()
 return a
def dv(a,b):
 a=list(map(F,trim(a)));b=list(map(F,trim(b)));q=[F(0)]*max(0,(len(a)-len(b)+1));assert b
 while len(a)>=len(b):
  d=len(a)-len(b);c=a[-1]/b[-1];q[d]=c
  for j,x in enumerate(b):a[d+j]-=c*x
  a=trim(a)
 return trim(q),a
def sqfree(a):
 a=trim(list(map(F,a)));der=[i*a[i]for i in range(1,len(a))];g,h=a,der
 while h:g,h=h,dv(g,h)[1]
 return dv(a,g)[0]
def signs(a,at):
 arr=[]
 for p in a:
  t=p[0]if at==0 else p[-1]*((-1)**(len(p)-1))
  if t:arr.append(1 if t>0 else -1)
 return sum(x!=y for x,y in zip(arr,arr[1:]))
def negative_profile(a):
 a=trim(a);assert a
 z=0
 while a[0]==0:z+=1;a=a[1:]
 p=sqfree(a);d=len(p)-1
 if not d:return z,0,0
 h=[i*p[i]for i in range(1,len(p))];ss=[p,h]
 while ss[-1]:
  r=[-v for v in dv(ss[-2],ss[-1])[1]];ss.append(trim(r))
 ss=ss[:-1];return z,signs(ss,-1)-signs(ss,0),d
def charts(n,u,v,Wt=None):
 L=(u+v)//math.gcd(u,v);I=list(range(n));out=[]
 def dfs(i,mask,placed,weight):
  if i==n:
   S=tuple(t for t in I if placed[t]!=t);assert len(S)%L==0
   out.append((tuple(placed),set(S),len(S)//L,weight));return
  for j in (i,i+u,i-v):
   if 0<=j<n and not mask>>j&1:
    e=1 if Wt is None else Wt.get((i,j),0)
    if e:dfs(i+1,mask|1<<j,placed+[j],weight*e)
 dfs(0,0,[],1);return out
def poly(rows):
 q=Counter()
 for d,s,k,w in rows:q[k]+=w
 return [q[k] for k in range(max(q,default=-1)+1)]
def toys():
 r=random.Random(51602603);N=passed=skipped=actual=n_forced=0;polys=set()
 for j in range(540):
  n=r.randrange(3,13);u=r.randrange(1,n);v=r.choice([u,r.randrange(1,n),r.randrange(1,min(n,5))])
  forced=j%4==0;Wt={(i,k):r.randrange(1,5)if r.random()<.82 or (k==i and not forced) else 0 for i in range(n)for k in (i,i+u,i-v)if 0<=k<n}
  rows=charts(n,u,v,Wt);N+=1;actual+=len(rows);p=poly(rows)
  if not rows:skipped+=1;continue
  z,rminus,sq=negative_profile(p);assert rminus==sq;passed+=1;n_forced+=z>0;polys.add(tuple(p))
  d=len(p)-1;Z=sum(p);mu=F(sum(i*a for i,a in enumerate(p)),Z);var=F(sum(i*i*a for i,a in enumerate(p)),Z)-mu**2;assert 0<=var<=mu and (not d or var<=mu*(1-mu/d))
  nrm=[F(c,math.comb(d,i))for i,c in enumerate(p)];assert all(nrm[i]**2>=nrm[i-1]*nrm[i+1]for i in range(1,d))
 return dict(weighted_charts=N,nonempty=passed,empty=skipped,positive_families_with_forced_ring=n_forced,distinct_positive_weight_polynomials=len(polys),weighted_native_terms=actual,negative_real_roots_sturm_checked=passed)
def layer():
 n,u,v=9,1,3;T=charts(n,u,v);p=poly(T);assert p==[1,6,3]
 sets=[S for d,S,k,w in T];Z=len(sets);a=sum(0 in S for S in sets);b=sum(8 in S for S in sets);ab=sum(0 in S and 8 in S for S in sets)
 cov=F(ab,Z)-F(a*b,Z**2);assert (Z,a,b,ab,cov)==(10,3,3,1,F(1,100))
 first={}
 for m in range(2,10):
  found=[]
  for u0 in range(1,m):
   for v0 in range(u0,m):
    T=charts(m,u0,v0);S=[s for d,s,k,w in T];z=len(S)
    for i in range(m):
     for j in range(i+u0+v0,m,u0+v0):
      a0=sum(i in s for s in S);b0=sum(j in s for s in S);ab0=sum(i in s and j in s for s in S)
      if z*ab0>a0*b0:found.append([u0,v0,i,j,z,a0,b0,ab0])
  first[m]=found[:3]
 assert all(not first[k]for k in range(2,9)) and first[9]
 return dict(n=n,u=u,v=v,mark_layer=[0,4,8],Z=Z,coefficients_by_ring_count=p,selected_counts={'0':a,'8':b,'both':ab},covariance=str(cov),minimal_unweighted_same_marked_layer_search=first)
def star():
 n=15;u=2;v=3
 prescribed=[(4,6,7,8,10),(0,1,2,3,4),(5,6,7,8,9),(10,11,12,13,14)];S=[set(s)for s in prescribed]
 actual={tuple(sorted(s))for d,s,k,w in charts(n,u,v)if k==1}
 assert all(tuple(sorted(x))in actual for x in S)
 for i,j in combinations(range(4),2):assert bool(S[i]&S[j])==(i==0)
 p=[]
 for k in range(5):
  p.append(sum(all(not S[i]&S[j]for i,j in combinations(J,2))for J in combinations(range(4),k)))
 assert trim(p)==[1,4,3,1] and negative_profile(p)==(0,1,3)
 return dict(n=n,steps=[2,-3],allowed_cycle_menu=prescribed,induced_claw_poly=trim(p),negative_distinct_real_roots=1,squarefree_degree=3,native_unrestricted_window_poly=poly(charts(n,u,v)))
def fees(n,d,xy,O,p):
 a,b=xy;ws=[];out=[]
 for bits in range(4):
  w=list(range(n))
  for k,j in enumerate((a,b)):
   if bits>>k&1:w[j],w[j+d]=w[j+d],w[j]
  L=1;C=0
  for i in w:C+=p[i]*L+O[i];L+=O[i]
  C2=sum(p)+sum(O)+sum(O[i]*p[j]for z,i in enumerate(w)for j in w[z+1:]);assert C==C2
  out.append(C);ws.append(w)
 return ws,out
def cutoffs():
 # Jobs have dates equal to the hull of identity and their prescribed swap, and any others are anchored.
 wa,ca=fees(4,1,(0,2),(2,0,0,1),(1,1,1,1));assert ca==[13,11,14,12]
 wb,cb=fees(6,3,(0,2),(6,6,1,1,0,2),(3,1,1,1,1,2));assert cb==[98,99,99,97]
 dc,unused=fees(4,2,(0,1),(0,0,0,0),(1,1,1,1));good=[]
 for i,w in enumerate(dc):
  good.append(bool(w.index(0)<w.index(1)and w.index(2)<w.index(3)))
 assert good==[True,False,False,True]
 for n,d,ab,O,p,B,ap in [(4,1,(0,2),(2,0,0,1),(1,1,1,1),13,[1,1,1]),(6,3,(0,2),(6,6,1,1,0,2),(3,1,1,1,1,2),98,[1,0,1])]:
  ws,ds=fees(n,d,ab,O,p);p0=Counter(i.bit_count()for i,z in enumerate(ds)if z<=B);assert [p0[i]for i in range(3)]==ap and negative_profile(ap)==(0,0,2)
 return dict(DAG_only={'n':4,'d':2,'starts':[0,1],'arcs':[[0,1],[2,3]],'ok':good,'P':[1,0,1]},budget_only_n4={'n':4,'d':1,'starts':[0,2],'C':ca,'B':13,'P':[1,1,1]},both_singletons_rejected={'n':6,'d':3,'starts':[0,2],'O':[6,6,1,1,0,2],'p':[3,1,1,1,1,2],'C':cb,'B':98,'P':[1,0,1]})
def adj_swap_identity():
 r=random.Random(937);checks=0
 for n in range(4,12):
  for d in range(2,n-1):
   for start in range(n-1-d):
    for _ in range(9):
     O=[r.randrange(30)for i in range(n)];p=[r.randrange(1,15)for i in range(n)];_,z=fees(n,d,(start,start+1),O,p);A,B,C,D=[p[i]for i in (start,start+1,start+d,start+d+1)];w=sum(p[start+2:start+d]);dx,dy,dz=[q-z[0]for q in z[1:]]
     assert (w+B+C)*dz==(w+C+D)*dx+(w+A+B)*dy
     assert min(z[1:3])<=max(z[0],z[3]) and max(z[1:3])>=min(z[0],z[3]);checks+=1
 return checks
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');a=p.parse_args();o={'status':'new original small verification after recovery; not a replay of any vanished native panel','weighted_tiny':toys(),'positive_correlation':layer(),'arbitrary_cycle_menu_not_real_rooted':star(),'native_hard_filters_break_real_rootedness':cutoffs(),'adjacent_start_native_fee_identity_rounds':adj_swap_identity()};z=json.dumps(o,indent=2)+'\n';print(z,end='')
 if a.save:(W/'checked.json').write_text(z)
