# H48 source-preserving CHECKS 4 | private R/self-made references only

## verify_T670_conditional_pin_fibers.py

<!-- EXACT_SOURCE {"name":"verify_T670_conditional_pin_fibers.py","bytes":4789,"sha256":"799a05b39c751b0c91dd1a86f76d038b2efb409c84501758a658ae2e658c251d"} -->
~~~~python
"""Conditioned, 2x2 fixed-fiber comparison for exactly three already known R/mix500 historical endpoint pairs.
New cells only: original P skeleton with old side membership, and each specified H skeleton with both memberships. Prior T669's two P/changed cells are cited but not recomputed here.
No contest solver, no broad search, no other instance."""
from pathlib import Path
from decimal import Decimal as D
import math,sys,itertools,hashlib,collections
from verify_T662_real_strict_dominance_mix import get,wordsha,BASE,TARGETS,GH
from verify_T669_two_actual_pin_transfers_only import sign
def raw(f):
 b=Path(f).read_bytes();assert hashlib.sha256(b).hexdigest()==GH;it=iter(b.splitlines());n,L,B=map(int,next(it).split())
 def milli(b):
  a,_,v=b.partition(b'.');return int(a)*1000+int((v+b'000')[:3])
 jobs=[None]
 for i in range(n):
  s,o,p,q=next(it).split();jobs.append((milli(s),int(o),int(p),int(q)))
 G=[[0]*(n+1)]+[[0]+[milli(x)for x in next(it).split()]for i in range(n)];R=[[0]*(n+1)]+[[0]+[milli(x)for x in next(it).split()]for i in range(n)]
 dag=[tuple(map(int,next(it).split()))for _ in range(int(next(it)))];W=[None]+[tuple(map(int,next(it).split()))for i in range(n)];assert list(it)==[];return jobs,G,R,dag,W,L,B
def bill(g,ev,bg,u,v,jleft,jright):
 jobs,G,R,dag,W,L,B=g;n=len(bg);I=361;pin=bg[I];assert pin==60 and W[pin]==(362,362)and len({u,v,jleft,jright})==2 and jleft!=jright
 lp=[x for x in bg[:I]if x not in (u,v)];rp=[x for x in bg[I+1:]if x not in(u,v)];assert(len(lp),len(rp))==(360,137)
 lv=set(lp)|{jleft};rank={x:0 if x in lv else 1 if x==pin else 2 for x in bg};assert all(rank[a]<=rank[b]for a,b in dag)
 Q=sum(x[0]for x in jobs[1:]);cR=L+sum(jobs[x][1]for x in lv)+jobs[pin][1]
 def side(side,left=True):
  tab={};grp=0 if left else 2;edges=[(a,b)for a,b in dag if rank[a]==rank[b]==grp]
  for j in range(len(side)+1):
   z=side[:j]+[jleft if left else jright]+side[j:]
   if left:z=z+[pin]
   pos={x:i for i,x in enumerate(z,1 if left else 363)}
   if any(not W[x][0]<=i<=W[x][1]for x,i in pos.items())or any(pos[a]>=pos[b]for a,b in edges):continue
   c=t=e=0;last=0 if left else pin;length=L if left else cR
   for x in z:
    _,o,p,q=jobs[x];c+=length*p+o*q;length+=o;t+=G[last][x];e+=R[last][x];last=x
   tab[j]=c,t,e
  return tab
 l=side(lp);r=side(rp,False);pool=[]
 for i,(a,b,c)in l.items():
  for j,(d,e,f)in r.items():
   val=(a+d,b+e+Q,c+f)
   if val[0]<=B:pool.append((math.log(val[1])-val[0]/B-val[2]/500000,i,j,val))
 if not pool:return None
 _,i,j,top=max(pool)
 assert all(sign(t,top,B)<=0 for _,aa,bb,t in pool)and sum(sign(t,top,B)==0 for _,aa,bb,t in pool)==1
 # Direct full native sequential accounting for every physically retained word across this fixed fiber, independent of the split invoices.
 for _,ik,jk,tv in pool:
  z=lp[:ik]+[jleft]+lp[ik:]+[pin]+rp[:jk]+[jright]+rp[jk:];ps={x:j for j,x in enumerate(z,1)};assert len(ps)==n and all(W[x][0]<=j<=W[x][1]for x,j in ps.items())and all(ps[a]<ps[b]for a,b in dag)
  cc=ee=0;tt=Q;len0=L;prev=0
  for x in z:
   _,o,p,q=jobs[x];cc+=len0*p+o*q;len0+=o;tt+=G[prev][x];ee+=R[prev][x];prev=x
  assert (cc,tt,ee)==tv and cc<=B
 w=tuple(lp[:i]+[jleft]+lp[i:]+[pin]+rp[:j]+[jright]+rp[j:]);o=ev(w);assert o[:3]==top
 return (len(l),len(r),len(pool),i+1,j+363,wordsha(w),o)
def run(f,ff):
 Z,ev,B=get(f,ff);g=raw(f);P=Z[BASE];p=ev(P);# these two preset, byte-locked old-skeleton changed-side maxima are the two previous T669 fees/adjacencies
 oldchanged={(198,431):((int(p[0])+2906311085,int(p[1])-62403,int(p[2])+752),'da6b5c468cb1fa09c05a4d1777c845eac858fc9043c7518ee317e30ed04d42e9'),
             (76,428):((int(p[0])+6151579100,int(p[1])-108719,int(p[2])+829),'2432fa5e3cd53c57986a9bdac51ea9bcd79f1152ee9126157c33e8270fa12a60')}
 pc={};res=[]
 for h,k in TARGETS:
  H=Z[h];hh=ev(H);u,=set(P[:361])-set(H[:361]);v,=set(H[:361])-set(P[:361]);pair=u,v;assert pair in oldchanged
  if pair not in pc:pc[pair]=bill(g,ev,P,u,v,u,v)
  a=pc[pair];b=bill(g,ev,H,u,v,u,v);c=bill(g,ev,H,u,v,v,u);assert a and b and c
  # Evaluate the two known old-changed maximizers directly from their recorded slots (not a re-enumeration).
  ls,rs=(360,409)if pair==(198,431)else(328,393);lp=[x for x in P[:361]if x not in pair];rp=[x for x in P[362:]if x not in pair];i,j=ls-1,rs-363
  w=tuple(lp[:i]+[v]+lp[i:]+[60]+rp[:j]+[u]+rp[j:]);z=ev(w);assert (z[:3],wordsha(w))==oldchanged[pair]
  cv=(a[-1],z,b[-1],c[-1]);idx=tuple(format(x[3]-p[3],'.12f')for x in cv)
  data=(h[:8],pair,a[:6],b[:6],c[:6],idx,format(z[3]-a[-1][3],'.12f'),format(c[-1][3]-b[-1][3],'.12f'),format(c[-1][3]-hh[3],'.12f'));print(data)
  assert a[5]==BASE and c[5]==h and all(sign(xx[:3],p[:3],B)<0 for xx in(z,b[-1]))and sign(c[-1][:3],p[:3],B)>0
  res.append((pair,a,b,c,z))
 return res
if __name__=='__main__':run(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T671_pinned_fee_vs_actual_joins.py

<!-- EXACT_SOURCE {"name":"verify_T671_pinned_fee_vs_actual_joins.py","bytes":2404,"sha256":"767974a0a04c34d3ec5bd31bba67d64485212718d55b947b7eb45a5c79968784"} -->
~~~~python
"""Fixed 10 named cells from T669/T670; re-evaluate the unique recorded optima by full original native input and account for their two true pin arcs and long-range fee. No optimization or enumeration here."""
from verify_T662_real_strict_dominance_mix import get,BASE,TARGETS,wordsha
from verify_T670_conditional_pin_fibers import raw
from verify_T669_two_actual_pin_transfers_only import sign
from fractions import Fraction as F
import sys,math
def run(gf,rf):
 Z,ev,B=get(gf,rf);P=Z[BASE];J,S,R,DAG,W,L,B=raw(gf);I=361;pin=60
 def cross(w):
  o=sum(J[x][1]for x in w[:I]);p=sum(J[x][2]for x in w[I+1:]);return o*(J[pin][2]+p)+J[pin][1]*p
 def crosspairs(w):
  pos={x:i for i,x in enumerate(w)};group={i:0 if t<I else 1 if t==I else 2 for i,t in pos.items()};return sum(J[x][1]*J[y][2] for x in w for y in w if group[x]<group[y])
 def place(bg,uv,loc,sw):
  u,v=uv;ll=[x for x in bg[:I]if x not in uv];rr=[x for x in bg[I+1:]if x not in uv];a,b=(v,u)if sw else(u,v);i,j=loc[0]-1,loc[1]-363;return tuple(ll[:i]+[a]+ll[i:]+[pin]+rr[:j]+[b]+rr[j:])
 cases=(((198,431),(356,415),(352,452),33304621662),((76,428),(340,415),(328,386),21258963406),((198,431),(356,386),(352,453),33304621662))
 for (h,cut),(uv,oldpos,newpos,K)in zip(TARGETS,cases):
  H=Z[h];assert place(H,uv,newpos,True)==H;P1=place(P,uv,(360,409)if uv[0]==198 else(328,393),True);H0=place(H,uv,oldpos,False)
  for name,a,b in (('P',P,P1),('H',H0,H)):
   ap=ev(a);bp=ev(b);D=tuple(bp[i]-ap[i]for i in range(3));C,T,E=D;X=cross(b)-cross(a);assert X==K and crosspairs(b)-crosspairs(a)==K;assert C>0 and C<K
   pe=a[I-1:I+2];assert pe==b[I-1:I+2]and pe[1]==pin
   ar=lambda z:set(zip(z,z[1:]));o,n=ar(a)-ar(b),ar(b)-ar(a);assert len(o)==len(n)==(5 if name=='P'else 6)and not any(pin in e for e in o|n)
   assert sum(S[u][v]for u,v in n)-sum(S[u][v]for u,v in o)==T and sum(R[u][v]for u,v in n)-sum(R[u][v]for u,v in o)==E
   allscore=sign(bp[:3],ap[:3],B);noR=sign((bp[0],bp[1],ap[2]),ap[:3],B);noG=sign((bp[0],ap[1],bp[2]),ap[:3],B)
   if name=='P':assert allscore==noR==noG==-1 and T<0 and E>0
   else:assert allscore==noG==1 and noR==(-1 if uv[0]==76 else 1) and T>0 and E<0
   print(h[:8],name,'true pin neighbors',pe,'changed arcs',len(o),'ΔC, fixed-cross-term, within-sides, ΔTm/Em',C,X,C-X,T,E,'pure G/C/E log terms',math.log(bp[1]/ap[1]),-C/B,-E/500000,'sign(all,noR,noG)',allscore,noR,noG)
if __name__=='__main__':run(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T672_named_budget_rank_switch.py

<!-- EXACT_SOURCE {"name":"verify_T672_named_budget_rank_switch.py","bytes":2228,"sha256":"8f1710930fda07de7287736279ec33b48e13899b2eea1defee834971b5e38eee"} -->
~~~~python
"""T672: original four fixed complete word representatives from each T670 table, true-valued counterfactual changing only the integer budget.
No re-optimizing at the altered B; all integer threshold signs checked by independent rational bounds."""
from verify_T669_two_actual_pin_transfers_only import sign
from verify_T662_real_strict_dominance_mix import get,BASE,TARGETS
from decimal import Decimal as D,localcontext
from fractions import Fraction as F
import sys
def strict(xx,yy,B):
 c,t,e=xx;d,u,r=yy;z=F(t-u,t+u);m=sum(2*z**i/i for i in (1,3,5,7,9))-F(c-d,B)-F(e-r,500000);err=2*abs(z)**11/(11*(1-z*z));assert m>err or m<-err;return 1 if m>err else -1
def run(gfn,rf):
 Z,ev,B=get(gfn,rf);P=Z[BASE];p=ev(P)
 def place(bg,uv,ls,rs,sw):
  l=[x for x in bg[:361]if x not in uv];r=[x for x in bg[362:]if x not in uv];left,right=uv[::-1]if sw else uv;i,j=ls-1,rs-363;return tuple(l[:i]+[left]+l[i:]+[60]+r[:j]+[right]+r[j:])
 with localcontext()as ctx:
  ctx.prec=58
  for (h,k),(u,v,ls,rs,expected)in zip(TARGETS,[(198,431,356,415,12582306595322),(76,428,340,415,14129728493236),(198,431,356,386,10194030398992)]):
   H=Z[h];q=ev(H);theta=q[0];P1=ev(place(P,(u,v),*((360,409)if u==198 else(328,393)),True));H0=ev(place(H,(u,v),ls,rs,False));assert all(t[0]<theta for t in (p,P1,H0))
   assert all(t[0]>p[0]and t[1]<p[1]and t[2]>p[2]for t in(P1,H0))
   thresholds=[]
   for name,t in [('P',p),('P1',P1),('H0',H0)]:
    dc=q[0]-t[0];a=(D(q[1])/t[1]).ln()-D(q[2]-t[2])/500000;assert dc>0 and a>0
    b=int(D(dc)/a)+1
    assert strict(q[:3],t[:3],b-1)<0<strict(q[:3],t[:3],b)
    if name!='P':assert b<theta and strict(q[:3],t[:3],theta)>0
    else:assert b==expected
    thresholds.append(b)
   den=D(100*p[1])*(-D(p[0])/B-D(p[2])/500000).exp()/p[3]
   def sc(x,b):return D(100*x[1])/den*(-D(x[0])/b-D(x[2])/500000).exp()
   dd=sc(q,theta)-sc(p,theta);assert (dd>0)==(theta>=expected)
   print(h[:8],'all-four-feasible min B',theta,'first integer B scoring H above P,P1,H0',thresholds,'Bcrit relative to feasible minimum',thresholds[0]-theta,'raw H-P at exact B',format(dd,'.15f'),'vs actual',format(q[3]-p[3],'.15f'),'H0-P primitive differences',tuple(H0[i]-p[i]for i in range(3)))
if __name__=='__main__':run(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T673_full_domain_two_point_frontier.py

<!-- EXACT_SOURCE {"name":"verify_T673_full_domain_two_point_frontier.py","bytes":3376,"sha256":"1a30ef8a59f7fba6583e8b62a034cdda41f72797b80a992f58204bcf983e08e0"} -->
~~~~python
"""Explicit synthetic counterexample only: the input is the named bidirected-line construction with unique increasing/decreasing orders. No unknown input, no general solver or contest code."""
from itertools import permutations,product
from decimal import Decimal as D,localcontext
from fractions import Fraction as F
from math import factorial
def invblock(m):return (m**3-m)//6
def fixture(n):
 out=[0]+list(range(50001-n,50001));L=200000;c0=n*L+10000*sum(out);p=c0+sum(out[i]*(n-i)for i in range(1,n+1));B=p+invblock(n)
 def native(z):
  assert sorted(z)==list(range(1,n+1));length=L;c=t=r=0
  for x in z:c+=length+10000*out[x];length+=out[x]
  for x,y in zip(z,z[1:]):
   if y==x+1:t+=99800
   elif y==x-1:t+=100000
   else:r+=1000
  assert p<=c<=B;return c,t,r
 return native,p,B,c0
def cert(a,b,B):
 c,t,r=a;C,T,R=b
 if t==0:return -1 if T else 0
 if T==0:return 1
 x=F(t-T,t+T);v=sum(2*x**i/i for i in(1,3,5,7,9))-F(c-C,B)-F(r-R,500000);e=2*abs(x)**11/(11*(1-x*x))
 if (c,t,r)==(C,T,R):return 0
 assert v>e or v<-e;return 1 if v>e else -1
def two(i,n,d1,d2,reverseblocks):
 a=tuple(range(1,i+1));b=tuple(range(i+1,n+1))
 if d1:a=a[::-1]
 if d2:b=b[::-1]
 return b+a if reverseblocks else a+b
def run():
 for n in range(3,9):
  ev,p,B,c0=fixture(n);P=tuple(range(1,n+1));H=P[::-1];pa=ev(P);ha=ev(H);assert cert(ha,pa,B)>0
  xs=[(w,ev(w))for w in permutations(P)if w!=P and w!=H]
  assert len(xs)==factorial(n)-2 and all(z[0]>p and z[1]<pa[1]and z[2]>0 for w,z in xs)
  mx=ev(two(n//2,n,1,1,0));assert all(cert(z,mx,B)<=0 for w,z in xs)
  best={w for w,z in xs if z==mx};assert best=={two(n//2,n,1,1,0),two((n+1)//2,n,1,1,0)}
 n=500;ev,p,B,c0=fixture(n);P=tuple(range(1,n+1));H=P[::-1];pa=ev(P);ha=ev(H);K=two(250,n,1,1,0);ka=ev(K)
 assert (c0,p,B,ka[0])==(248852500000,255048458250,255069291500,255053666500)
 assert pa[1:]==(49800200,0)and ha[1:]==(49900000,0)and ka[1:]==(49800000,1000)and cert(ha,pa,B)>0>cert(ka,pa,B)
 # For s>=2, all such actual words have C>=p, quality <=49700 and risk >=2.
 assert cert(ka,(p,49700000,2000),B)>0
 # enumerate every length split and directions of both physical runs (<=3992), counting actual distinct words only
 seen=set();eq=[]
 for i in range(1,n):
  for l,r,rev in product((0,1),repeat=3):
   w=two(i,n,l,r,rev)
   if w==P or w==H or w in seen:continue
   seen.add(w);z=ev(w);assert z[2]==1000
   assert z[0]==p+invblock(i)*l+invblock(n-i)*r+((i*(n-i)*n)//2)*rev
   assert cert(ka,z,B)>=0
   if z==ka:eq.append(w)
 assert eq==[K]and len(seen)==(6*(n-3)+4)
 assert all(b!=d for b,d in zip(dict(zip((0,*P),(*P,0))).values(),[dict(zip((0,*H),(*H,0)))[j]for j in (0,*P)]))
 with localcontext()as ctx:
  ctx.prec=55
  def sc(z):c,t,r=z;return D(t)/D(1000*(n-1))*(-D(c)/B-D(r)/500000).exp()
  before=D('99.8')*(-D(p)/(B-1)).exp();assert pa[0]<=B-1<ha[0]and sc(ha)-before>D('.0705770528667');print('best original raw one budget unit earlier',format(before,'.15f'),'optimum jump over +1 budget',format(sc(ha)-before,'.15f'))
  print('n',n,'all n! feasible; n!-2 strictly dominated by P; only two Pareto-frontier words, original raw bills P/H/third',pa,ha,ka)
  print('real single-case raw P',format(sc(pa),'.15f'),'H',format(sc(ha),'.15f'),'third',format(sc(ka),'.15f'),'H-P',format(sc(ha)-sc(pa),'.15f'),'best non-endpoint-P',format(sc(ka)-sc(pa),'.15f'),'distinct single-jump words checked',len(seen))
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T674_known_line_true_score_pass.py

<!-- EXACT_SOURCE {"name":"verify_T674_known_line_true_score_pass.py","bytes":1977,"sha256":"244f4eb294ba7e2940299cda4839692d312ec89d5786750cbac54a33abbee1a5"} -->
~~~~python
"""Only the explicit synthetic bidirected line of T673. Verify the exact first-step and path valley for the pre-specified output-difference metric. No unknown instance solver."""
from verify_T673_full_domain_two_point_frontier import fixture,invblock,cert,two
from itertools import permutations,product
from decimal import Decimal as D,localcontext
def degs(a,b):
 f=dict(zip((0,*a),(*a,0)));g=dict(zip((0,*b),(*b,0)));return sum(f[u]!=g[u]for u in f)
def run():
 for n in range(3,9):
  P=tuple(range(1,n+1));ev,c,B,_=fixture(n);allwords=[(degs(P,w),ev(w),w)for w in permutations(P) if w!=P]
  for h in range(3,n+1):
   m=h-1;z=P[:m][::-1]+P[m:];pivot=ev(z);assert degs(P,z)==h
   for d,e,w in allwords:
    if d<=h:assert cert(pivot,e,B)>=0
   pos=[P]+[P[:j][::-1]+P[j:]for j in range(m,n+1)];assert all(degs(a,b)<=h for a,b in zip(pos,pos[1:]))and all(cert(ev(b),pivot,B)>=0 for b in pos[1:])
 n=500;P=tuple(range(1,n+1));ev,c,B,_=fixture(n);H=P[::-1];p=ev(P)
 frontier={h:ev(P[:h-1][::-1]+P[h-1:])for h in range(3,n+1)}
 assert all(b[0]>=a[0]and cert(b,a,B)>0 for a,b in zip(frontier.values(),list(frontier.values())[1:]))
 assert cert(frontier[3],(p[0],49700000,2000),B)>0
 seen=set()
 for k in range(1,n):
  for l,r,t in product((0,1),repeat=3):
   w=two(k,n,l,r,t)
   if w in seen or w==P or w==H:continue
   seen.add(w);d=degs(P,w);e=ev(w);assert e[2]==1000
   if d<=n:assert cert(frontier[d],e,B)>=0
 assert len(seen)==2986
 for m in range(2,n):
  z=P[:m][::-1]+P[m:];zz=P[:m+1][::-1]+P[m+1:];assert degs(z,zz)==3
 with localcontext()as ctx:
  ctx.prec=50
  def sc(z):c,t,r=z;return D(t)/(1000*(n-1))*(-D(c)/B-D(r)/500000).exp()
  print('actual whole scoring, best floor vs P by capped changed successor count h')
  for h in (3,4,8,32,128,250,499,500):
   print(h,format(sc(frontier[h])-sc(p),'.15f'),'winner first reverses',h-1)
  print('h=501 direct H; including P in path yields zero necessary dip. No generic score/complexity bound.')
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T675_frontier_count_without_new_top.py

<!-- EXACT_SOURCE {"name":"verify_T675_frontier_count_without_new_top.py","bytes":2734,"sha256":"5a47023e89086f942a183e75e1839af0947691f028307e1acc55aaabad3faa4a"} -->
~~~~python
"""Only the explicit fixed 500-label bidirected line of T673. Vary one specified edge reward on its .001 native grid.
Checks exact native nondomination for the complete one-jump material list and the exceptional balanced two-jump controls. No unknown input or contest solver."""
from itertools import product,groupby
from decimal import Decimal as D,localcontext
from verify_T673_full_domain_two_point_frontier import fixture,invblock,cert,two
def nativeparts(ev,w):
 c,t,r=ev(w);fw=sum(y==x+1 for x,y in zip(w,w[1:]));rev=sum(y==x-1 for x,y in zip(w,w[1:]));assert t==99800*fw+100000*rev
 return c,fw,rev,r
def run():
 n=500;P=tuple(range(1,n+1));H=P[::-1];K=two(250,n,1,1,0);ev,C,B,_=fixture(n);seen=set();levels={}
 for k in range(1,n):
  for d,e,r in product((0,1),repeat=3):
   w=two(k,n,d,e,r)
   if w==P or w==H or w in seen:continue
   seen.add(w);c,fw,rev,rr=nativeparts(ev,w);assert rr==1000;levels.setdefault(c,[]).append((fw,rev,w))
 assert len(seen)==2986;ordered=sorted(levels);expected_counts={99800:2,99799:3,99682:3,99681:5,99680:7,99650:61,99600:131,99599:136}
 for f in range(99599,99801):
  p=f*(n-1);bestg=p;found=set()
  for c in ordered:
   row=levels[c];scores=[fw*f+rv*100000 for fw,rv,w in row];mx=max(scores)
   if mx>bestg:found.update(w for (fw,rv,w),v in zip(row,scores)if v==mx);bestg=mx
  want=set()
  if 49800000>p:want.add(K)
  for m in range(2,315):
   if (m-1)*(100000-f)>f:want.update((P[:m][::-1]+P[m:],P[:-m]+P[-m:][::-1]))
  assert found==want
  if f>=99600:assert 49700000<p
  count=2+len(found)
  if f==99599:
   assert 49700000-(100000-f)<p<49700000
   V=min((invblock(a)+invblock(b)+invblock(n-a-b))for a in range(1,n-1)for b in range(1,n-a))
   tabs=[(a,b,n-a-b)for a in range(1,n-1)for b in range(1,n-a)if invblock(a)+invblock(b)+invblock(n-a-b)==V]
   assert sorted(tabs)==[(166,167,167),(167,166,167),(167,167,166)] and V==2314787
   for a,b,c in tabs:
    w=P[:a][::-1]+P[a:a+b][::-1]+P[a+b:][::-1];cl,fw,rev,rr=nativeparts(ev,w);assert cl==C+V and fw==0 and rev==497 and rr==2000
   assert all(fw*f+rev*100000<49700000 for c,row in levels.items()if c<=C+V for fw,rev,w in row);count+=3
  pp=(C,p,0);kk=(C+2*invblock(250),49800000,1000);assert cert(kk,pp,B)<0 and cert(ev(H),pp,B)>0
  if f in expected_counts:assert count==expected_counts[f];print('F-milli',f,'full Pareto words / native triples',count,2+len({(C+2*invblock(250),49800000,1000)} if K in found else set())+sum((m-1)*(100000-f)>f for m in range(2,315))+(f==99599),'K vs P',cert(kk,pp,B))
 with localcontext()as ctx:
  ctx.prec=53;fc=D(49800)/499*(-D(2*invblock(250))/B-D('.002')).exp();print('true scalar threshold F',fc)
  assert cert((C+2*invblock(250),49800000,1000),(C,99598*499,0),B)>0
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T676_two_crossings_to_record.py

<!-- EXACT_SOURCE {"name":"verify_T676_two_crossings_to_record.py","bytes":3596,"sha256":"2b9ab091acbf6ccc55f8f15c0cf77f48c7b4f18fc3cf6a35f0ee826eb0c5be40"} -->
~~~~python
"""Four fixed word-to-word certificates on the original R mix500 instance. Args mix500.in, T59 jsonl, T43-final csv, T61 csv.
Every visited state is explicitly rescored. This is archival verification of given endpoints, not a contest solver."""
import csv,struct,math,hashlib,io,json,sys
from pathlib import Path
from verify_T662_real_strict_dominance_mix import get,wordsha,BASE,TARGETS,GH
from verify_T670_conditional_pin_fibers import raw
def blob(path,oid):
 b=Path(path).read_bytes();assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()==oid;return b
def run(gf,tf,lf,sf):
 zz,ev,B=get(gf,sf);J,S,R,E,W,L,B0=raw(gf);assert B==B0 and W[60]==(362,362);T0=sum(j[0]for j in J[1:]);den=T0+49900000
 t=blob(tf,'256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6');l=blob(lf,'bc608acaf970f35923a55493f46266d0842ba636')
 rd=lambda b:csv.DictReader(io.StringIO(b.decode('utf-8-sig')))
 P=tuple(next(x['root']for x in map(json.loads,t.splitlines())if(x['case'],x['tag'],x['input'])==('dev3-mix500','T43_2',GH)))
 F=tuple(map(int,next(x['order']for x in rd(l)if(x['case'],x['version'],x['input_sha'])==('dev3-mix500','T43_2',GH)).split()))
 D=tuple(map(int,next(x['order']for x in rd(Path(sf).read_bytes())if(x['case'],x['source'],x['mode'],x['seed'])==('dev3-mix500','T43_2','2','76319577803')).split()))
 H=zz[BASE];V=zz[TARGETS[2][0]];assert(wordsha(P),wordsha(F),wordsha(D))==('2ca43d14ccb9a0de7081e864c099c205fcacd8069ac538c27084ac35f8d650ab','1883681bb28d6d9c1a4fdbf8284bf49abe3bf04c85e8d7a29870125d85252b68','0f48c22b0f3323a158c91a10c5aa7957dd08677d9e67d492cbf8d8e92223cd1e')
 assert F==V[:319]+D[319:415]+V[415:]
 side=lambda x:set(x[:361]);swap=lambda z,a,b:tuple(b if x==a else a if x==b else x for x in z)
 for a,b,leave,enter in [(P,H,{287},{363}),(H,V,{198},{431}),(V,F,{431},{239}),(P,F,{198,287},{239,363}),(H,F,{198},{239})]:assert a[361]==b[361]==60 and(side(a)-side(b),side(b)-side(a))==(leave,enter)
 def physical(z):
  pos={x:i+1 for i,x in enumerate(z)};assert len(pos)==len(z)==500 and all(W[x][0]<=p<=W[x][1]for x,p in pos.items())and all(pos[a]<pos[b]for a,b in E)
  c=0;t=T0;e=0;p=0;length=L
  for v in z:
   _,o,pr,q=J[v];c+=length*pr+o*q;length+=o;t+=S[p][v];e+=R[p][v];p=v
  assert c<=B;return c,t,e,100*t/den*math.exp(-c/B-e/500000)
 def replay(A,Z,count,peak,digest):
  z=list(A);rank={u:i for i,u in enumerate(Z)};c,t,e,low=physical(z);hi=c;ops=[];rnd=stale=0
  while stale<2:
   used=0
   for i in range(rnd%2,499,2):
    a,b=z[i:i+2]
    if rank[a]<=rank[b]or not(W[a][0]<=i+2<=W[a][1]and W[b][0]<=i+1<=W[b][1]):continue
    z[i],z[i+1]=b,a;used+=1;ops.append(i);c,t,e,s=physical(z);low=min(low,s);hi=max(hi,c);assert z[361]==60
   stale=0 if used else stale+1;rnd+=1
  assert tuple(z)==Z and (c,t,e)==ev(Z)[:3]and(len(ops),hi,hashlib.sha256(struct.pack('<'+'H'*len(ops),*ops)).hexdigest())==(count,peak,digest)
  print('physical adjacent steps, floor, peak true C, encoded path SHA',len(ops),round(low,12),hi,digest)
 U=swap(H,287,363);X=swap(H,198,239);Y=swap(H,198,431);Z=swap(V,431,239)
 for name,v in [('P',P),('U',U),('H',H),('V',V),('D',D),('F',F),('X',X),('Y',Y),('Z',Z)]:print(name,wordsha(v),format(ev(v)[3],'.12f'))
 replay(P,U,623,13951926179922,'118975beade8410518c7c5f65ab4d063fee35e45dd4acf2c457b8773fd529e87')
 replay(X,F,344,13970187718359,'ee25c15a3c43eef84117829d7fd2e9157ad9348e79b78d35746db047a37cf523')
 replay(Y,V,370,13958540298786,'e43ddc5ce1fb6707b539daddcda55676d6c1f384bb6e7fb0502ce04776201632')
 replay(Z,F,109,13964959101714,'39fb931a4208d7c37e3043414d70c6a7233240435f83202353b93ac0e00a9d79')
if __name__=='__main__':run(*sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T677_archive_budget_response.py

<!-- EXACT_SOURCE {"name":"verify_T677_archive_budget_response.py","bytes":4619,"sha256":"19dd428a7d83256f55afb62a96554fd4f319e9a0db56588b57f36991a9e763d2"} -->
~~~~python
"""Retrospective pass on exactly the 56 prespecified complete archived words in 8 fixed synthetic R inputs.
Only the original positive integer B is varied; no new sequence generated and no contest solver runs."""
import itertools,functools,hashlib,sys
from pathlib import Path
from fractions import Fraction as F
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T662_real_strict_dominance_mix import wordsha
def one(k,root,W,g):
 B=g[2];T0=evaluate(g,root)[1];ee={w:evaluate(g,w)for w in W};assert all(v[3:6]==(0,0,0)for v in ee.values())
 seq=sorted(W,key=lambda w:ee[w][-1],reverse=True);A=[ee[w][:3]for w in seq];n=len(A);c=[a[0]for a in A];lo0=min(c);mx=10**15
 Z={};D={lo0,mx+1,B,*c};sgn=lambda v:(v>0)-(v<0)
 for i,j in itertools.combinations(range(n),2):
  _,t,e=A[i];_,v,f=A[j];al,au=sign_bounds(t,e,0,v,f,0,1,7);p=F(t-v,T0)-F(e-f,500000);dc=c[i]-c[j]
  Z[i,j]=(al,au,p,dc);Z[j,i]=(-au,-al,-p,-dc)
  if p:
   v=dc/p;assert v.denominator!=1 or not max(c[i],c[j])<=v<=mx
  else:assert dc!=0
  for l,u in [(al,au),(p,p)]:
   if l==u==0:continue
   assert l*u>0;a,b=sorted((dc/l,dc/u));assert a//1==b//1;first=int(a//1)
   for h in(first,first+1):
    if lo0<=h<=mx:D.add(h)
 def order(live,B1,linear):
  def compare(i,j):
   if i==j:return 0
   al,au,p,dc=Z[i,j];F0=F(dc,B1)
   if linear:return -sgn(p-F0)or sgn(i-j)
   assert sgn(al-F0)==sgn(au-F0)!=0;return -sgn(al-F0)
  return sorted(live,key=functools.cmp_to_key(compare))
 def closest(z):
  if not z:return None
  p=min(z,key=lambda x:min(abs(x[0]-B),abs(x[1]-B)));h=min(max(B,p[0]),p[1]);return(h,F(h-B,B),*p[2:])
 def merge(x,l,r,key):
  if x and x[-1][1]+1==l and x[-1][2:]==key:x[-1]=(x[-1][0],r,*key)
  else:x.append((l,r,*key))
 def clipped(s):return max(0,min(s,mx))
 aff=[];bad=[];badtop=[];worst=[];obs=[];ties=0;Zr=sorted(D);dT=[]
 for l,r0 in zip(Zr,Zr[1:]):
  r=r0-1;live=[i for i in range(n)if c[i]<=l];assert live==[i for i in range(n)if c[i]<=r]and r>=l
  tru=order(live,l,False);tan=order(live,l,True);assert tru==order(live,r,False)and tan==order(live,r,True)
  i,j=tru[0],tan[0];merge(obs,l,r,(i,));assert B<l or B>r or(tru==tan==list(range(n)))
  if tru!=tan:merge(bad,l,r,())
  if i!=0:merge(aff,l,r,(i,int(c[0]<=l)))
  # On an exact linear tie this file would have to be extended to check every tied winner.
  for bc in(l,r):
   if len(tan)>1:
    _,_,pr,dc=Z[tan[0],tan[1]];ties+=int(pr==F(dc,bc))
  if i!=j:
   merge(badtop,l,r,(i,j));al,au,pr,dc=Z[i,j]
   for b in(l,r):worst.append((al-F(dc,b),au-F(dc,b),b,i,j))
 assert ties==0 and badtop
 # The difference in true log score, with fixed winners, is affine in 1/B. Endpoint checks cover all integer budgets.
 best=max(worst,key=lambda v:v[0]);assert all(u[:2]==best[:2]or u[1]<best[0]for u in worst)
 for a in A:
  x=F(a[1],T0);al,au=sign_bounds(a[1],0,0,T0,0,0,1,7)
  dT.append((x-1-au,x-1-al))
 err=max(v[1]for v in dT);assert best[1]<=err
 print(k,'N,distinct original score ranks ever first',n,[i+1 for l,r,i in obs], 'nearest new true winner (B,drift,rank0,old still feasible)',closest(aff),'nearest rank/tangent-winner mismatch B',closest(bad)[0],closest(badtop),'largest certified log regret',float(best[0]),float(best[1]),'at B',best[2],'ranks1',best[3]+1,best[4]+1,'curvature bound',float(err));return {'B':B,'n':n,'badrank':closest(bad),'badtop':closest(badtop),'top':closest(aff),'worst':best,'err':err,'ranks':[i+1 for l,r,i in obs]}
def run(fs):
 for f,h in zip(fs,['256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92']):
  b=Path(f).read_bytes();assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()==h
 T,D=original(fs);out={}
 for k in sorted(D):
  r=next(z for z in T if z['case']==k);n=len(r['root']);g=graph(k[5:-len(str(n))],n);assert r['input']==g[-1]
  out[k]=one(k,tuple(r['root']),D[k],g)
 assert (len(out),sum(v['n']for v in out.values()))==(8,56)
 for fld in ['top','badrank','badtop']:
  k=min(out,key=lambda q:abs(out[q][fld][1]));s=out[k];print('nearest',fld,k,s['B'],s[fld][0],float(100*s[fld][1]))
 k=max(out,key=lambda q:out[q]['worst'][0]);v=out[k]['worst'];assert all(a==k or z['worst'][1]<v[0]for a,z in out.items());print('uniform observed loss worst case',k,v[2:],float(v[0]),float(v[1]),'universal raw point bound',100*float(v[1]),'uniform elementary curvature upper',max(float(z['err'])for z in out.values()))
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T678_two_scattered_switches.py

<!-- EXACT_SOURCE {"name":"verify_T678_two_scattered_switches.py","bytes":2860,"sha256":"f186b0d48a119568cff3f53519661427c8844bb41ddbb365c9efbb0395ffa469"} -->
~~~~python
"""Two explicit two-switch counterexamples; fixed synthetic data only (no input solver or official run).
Each of the two macros synchronously flips alternating two-task fixed-member pairs.
All four true bills plus an alternative monotone physical route are checked from individual tasks/edges."""
from decimal import Decimal as D,localcontext
import itertools
def build(m,bank,extra):
 assert m>=4 and m%2==0 and 0<=bank<m-1 and(0<=extra<=1)
 n=2*m;B=10**15;edge={}
 def endpoints(k,d):return (2*k+1,2*k+2)if not d else(2*k+2,2*k+1)
 for k in range(m):
  a,b=endpoints(k,0);edge[a,b]=(0,1000);edge[b,a]=(100000,0)
 for k in range(m-1):
  for x,y in itertools.product(range(2),repeat=2):
   a=endpoints(k,x)[1];b=endpoints(k+1,y)[0]
   if x==y==1:g,v=100000,1000
   elif x==y==0:g,v=(100000,1000)if k<bank else (extra,extra)if k==bank else (0,0)
   else:g,v=0,0
   assert(a,b)not in edge;edge[a,b]=(g,1000-v)
 def physical(bits):
  w=tuple(u for k,d in enumerate(bits)for u in endpoints(k,d));assert len(w)==n and set(w)==set(range(1,n+1))
  assert all(2*((x-1)//2)+1<=i<=2*((x-1)//2)+2 for i,x in enumerate(w,1));c=0;l=1
  for x in w:
   o=int(x in(2,4));c+=l+o;l+=o
  se=[edge[a,b]for a,b in zip(w,w[1:])];g=sum(u for u,_ in se);r=sum(v for _,v in se);assert c<=B
  with localcontext()as ctx:
   ctx.prec=50;q=D(100*g)/(100000*(n-1))*(-D(c)/B-D(r)/500000).exp()
  return c,g,r,q
 return physical
def test(m,bank,extra):
 ev=build(m,bank,extra);a=[k%2==0 for k in range(m)];b=[not x for x in a]
 p,x,y,h=map(ev,[[0]*m,a,b,[1]*m]);assert x==y and x[0]==p[0]+1 and x[1]<p[1]and x[2]>p[2]and h[0]==p[0]+2 and h[3]>p[3]>x[3]
 if bank==m//2 and extra==1:
  assert h[1]-p[1]==100000*(m-1+m//2)-1 and p[2]-h[2]==1000*(m-1+m//2)-1 and (p[1]-x[1],x[2]-p[2])==(1,1)
 ss=[ev([int(k>=i)for k in range(m)])for i in range(m,-1,-1)]
 assert ss[0]==p and ss[-1]==h and all(v[1]-u[1]>=99999 and v[2]-u[2]<=-999 and v[3]>u[3]for u,v in zip(ss,ss[1:]))
 if m<=10:
  full=[ev(s)for s in itertools.product(range(2),repeat=m)];assert sum(v[3]>=h[3]for v in full)==1
 print('m/bank/residual',m,bank,extra,'P/X/Y/H C,quality_milli,risk_milli,raw',[(z[:3],format(z[3],'.12f'))for z in (p,x,y,h)],'macro losses,full gain',format(x[3]-p[3],'.12f'),format(h[3]-p[3],'.12f'),'legitimate strictly increasing primitive steps',m)
def finite_scalar():
 # Exhaustive compressed two-switch edge tables with units=1, max=2, t crossed edges and a,b independent unary-edge counts.
 for t,a,b in itertools.product(range(1,3),range(4),range(4)):
  u0=2*t;best=-10**3
  for ug,vg in itertools.product(range(-2*a,2*a+1),range(-2*b,2*b+1)):
   for p,x,y,z in itertools.product(range(u0+1),repeat=4):
    if ug+x>=p or vg+y>=p:continue
    best=max(best,ug+vg+z-p)
  assert best==min(4*t-2,2*(t+min(a,b))-1)
if __name__=='__main__':
 finite_scalar()
 for m in(4,6,10,250):test(m,m//2,1)
 test(250,200,0)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T679_singletons_complements.py

<!-- EXACT_SOURCE {"name":"verify_T679_singletons_complements.py","bytes":3140,"sha256":"c481081cdb4a848edcd36c0b945046c25bb87f1645895fb5a551283e01e47922"} -->
~~~~python
"""Degree-two audit on explicitly prescribed cubes only; no unknown-instance optimizer.
Without args checks two 8-job synthetic instances and T658's named 250-switch input. Optional mix500.in,t61-out.csv for two fixed real R triples."""
from decimal import Decimal as D,localcontext
from fractions import Fraction as F
import sys,itertools
def native(Y,k):
 H=(1<<k)-1;I=[1<<j for j in range(k)];J=[H^m for m in I]
 assert all((k-2)*(Y[H][a]-Y[0][a])==sum(Y[j][a]-Y[i][a]for i,j in zip(I,J)) for a in range(3))
 with localcontext()as ctx:
  ctx.prec=44;p=Y[0];lg=lambda x:(x[3]/p[3]).ln();defect=lambda x:D(x[1])/p[1]-1-(D(x[1])/p[1]).ln()
  full=lg(Y[H]);w=sum(lg(Y[j])-lg(Y[i])for i,j in zip(I,J))/(k-2)
  term=-defect(Y[H])+sum(defect(Y[j])-defect(Y[i])for i,j in zip(I,J))/(k-2)
  assert abs(full-w-term)<D('1e-40')
  d=max(-lg(Y[i])for i in I);delta=max(defect(Y[j])for j in J);bound=D(k)/(k-2)*(d+delta)
  if all(Y[j][3]<=p[3]for j in J):assert full<=bound+D('1e-40')
  return full,w,term,Y[H][3]-p[3]*w.exp()
def tiny(r11):
 with localcontext()as ctx:
  ctx.prec=50;n=8;J=[(1,2),(3,4),(5,6),(7,8)];lab=[0,1,2,0];R={}
  for j in range(3):
   for u,v in itertools.product(range(2),repeat=2):
    x=J[j][1-u];y=J[j+1][v];R[x,y]=r11 if(u,v)==(1,1)else 300 if(u,v)==(0,0)else 450
  Y={}
  for z in range(8):
   w=[]
   for j,k in enumerate(lab):w.extend(J[j][::-1]if z>>k&1 else J[j])
   assert sorted(w)==list(range(1,9))and all((i-1)//2==(x-1)//2 for i,x in enumerate(w,1))
   c,t,r=8,700000,sum(R.get((x,y),0)for x,y in zip(w,w[1:]));v=D(100)*(-D(c)/1000-D(r)/500000).exp();Y[z]=(c,t,r,v)
  f,w,err,raw=native(Y,3);assert abs(f-D(900-3*r11)/500000)<D('1e-42')and abs(err)<D('1e-42')
  assert all(Y[m][2]-Y[0][2]==300 for m in(1,2,4))and all(Y[m][2]-Y[0][2]==r11 for m in(3,5,6))
  print('8 jobs, R11_milli',r11,'all single/pair deficits in log and real combined gain',D(300)/500000,D(r11)/500000,f)
def two_fifty():
 k=250;full=2**k-1;I=[1<<j for j in range(k)];J=[full^j for j in I];Y={}
 for z in[0,full,*I,*J]:
  bits=[int(z>>i&1)for i in range(k)];a=sum(bits);e=bits[0]+bits[-1];m=sum(u!=v for u,v in zip(bits,bits[1:]))
  Y[z]=(100062500+a,24900000+99999*e-100000*m,1998+1000*m-999*e)
 for v in range(3):assert(k-2)*(Y[full][v]-Y[0][v])==sum(Y[j][v]-Y[i][v]for i,j in zip(I,J))
 print('T658 absolute total native singleton losses vs all-but-one losses, quality then risk milli:',[sum(Y[0][1]-Y[a][1]for a in l)for l in [I,J]],[sum(Y[a][2]-Y[0][2]for a in l)for l in[I,J]])
def actual(gf,rf):
 from verify_T662_real_strict_dominance_mix import get,BASE,TARGETS
 Z,ev,B=get(gf,rf);P=Z[BASE]
 for (h,_),intervals in zip(TARGETS[:2],[[(197,256),(317,327),(327,485)],[(317,327),(327,415),(415,478)]]):
  H=Z[h];Y={}
  for m in range(8):
   o=list(P)
   for i,(a,b)in enumerate(intervals):
    if m>>i&1:o[a:b]=H[a:b]
   Y[m]=ev(tuple(o))
  f,w,q,d=native(Y,3);print('R',h[:8],'exact reconstructed native delta',tuple(Y[7][a]-Y[0][a]for a in range(3)),'full log / naive six / correction / raw excess',*(format(x,'.15g')for x in(f,w,q,d)))
if __name__=='__main__':
 tiny(0);tiny(1);two_fifty()
 if len(sys.argv)>1:actual(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T680_archived_244_literal_components.py

<!-- EXACT_SOURCE {"name":"verify_T680_archived_244_literal_components.py","bytes":5615,"sha256":"cab4dfe230e79b2f41a094460712b0ba7bdd96f620b86cbb34e11afe0ec67d95"} -->
~~~~python
"""Exactly the 244 archived pairs of the R/8 self-made panel. Enumerate only literal same-member blocks of named words.
Maximum 9 flags / 512 entries by direct count. No contest search, arbitrary input functionality, or submissions.
Standard finite-graph reachability certifies which of those given word faces really requires a score drop."""
import itertools,sys,hashlib,heapq,collections
from pathlib import Path
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T662_real_strict_dominance_mix import wordsha
def calc(name,T,D):
 src=next(v for v in T if v['case']==name);n=len(src['root']);g=graph(name[5:-len(str(n))],n);B=g[2];assert src['input']==g[-1]
 e={};Z={};words=sorted(D[name]);known=set(words)
 def one(w):
  if w not in e:e[w]=evaluate(g,w)
  return e[w]
 def sign(a,b):
  c,t,r=a[:3];d,v,s=b[:3]
  if t==v and 500000*(c-d)+B*(r-s)==0:return 0
  lo,hi=sign_bounds(t,r,c,v,s,d,B,7);assert lo>0 or hi<0;return 1 if lo>0 else -1
 old=max(words,key=lambda w:one(w)[-1]);hist=collections.Counter();S=collections.Counter();ms=[];maxUp=[];paths=[];bases=set()
 for f,h in itertools.combinations(words,2):
  p,q=sorted((f,h),key=lambda w:one(w)[-1]);assert sign(one(q),one(p))>0;s=0;a=b=0;bl=[]
  for i,(x,y)in enumerate(zip(p,q),1):
   a|=1<<x;b|=1<<y
   if a==b:
    if p[s:i]!=q[s:i]:bl.append((s,i))
    s=i
  k=len(bl);N=1<<k;full=N-1;hist[k]+=1;assert 1<=k<=9;Y=[];W=[];inv=0
  for m in range(N):
   o=list(p)
   for i,(l,r)in enumerate(bl):
    if m>>i&1:o[l:r]=q[l:r]
   w=tuple(o);v=one(w);assert v[3]==v[4]==0;inv+=v[5];S['literalMask']+=1;Y.append(v);W.append(w)
  assert W[0]==p and W[-1]==q and len(set(W))==N
  S['invalidMask']+=inv
  val=[-1]*N;z=sorted((i for i in range(N)if not Y[i][5]),key=lambda i:Y[i][-1]);last=None;rr=0
  for idx in z:
   if last is not None:
    sgn=sign(Y[idx],last);assert sgn>=0;rr+=int(sgn>0)
   val[idx]=rr;last=Y[idx]
  win=z[-1];bestWord=W[win]
  if bestWord not in known and sign(Y[win],one(old))>0:bases.add(bestWord)
  if k==1:continue
  S['nontrivial']+=1;t0=val[0];canon=[min(val[(1<<j)-1]for j in range(k+1)),min(val[full^((1<<j)-1)]for j in range(k+1))]
  up=[-1]*N;up[0]=t0;upPath=[False]*N;upPath[0]=True
  for m in range(1,N):
   pars=[m^(1<<j)for j in range(k)if m>>j&1]
   up[m]=min(val[m],max(up[i]for i in pars));upPath[m]=val[m]>=0 and any(upPath[i]and val[i]<=val[m]for i in pars)
  # widest path in this explicit <=512 vertex graph. Tags are exact score ranks.
  allv=[-1]*N;allv[0]=t0;Q=[(-t0,0)]
  while Q:
   z0,m=heapq.heappop(Q);cur=-z0
   if cur<allv[m]:continue
   for j in range(k):
    a=m^(1<<j);new=min(cur,val[a])
    if new>allv[a]:allv[a]=new;heapq.heappush(Q,(-new,a))
  reachable={0};Q=[0]
  while Q:
   m=Q.pop()
   for j in range(k):
    a=m^(1<<j)
    if val[a]>=val[m] and a not in reachable:reachable.add(a);Q.append(a)
  floor=allv[full];assert floor>=up[full]>=max(canon) and floor<=t0 and(allv[full]>=0)==(up[full]>=0)
  # Independent lower/upper certificate by components at floor and just above; no widest-path score comparison required.
  for thresh,expect in [(floor,True),(floor+1,False)]:
   touched={0}if val[0]>=thresh else set();Q=list(touched)
   while Q:
    m=Q.pop()
    for j in range(k):
     a=m^(1<<j)
     if val[a]>=thresh and a not in touched:touched.add(a);Q.append(a)
   assert (full in touched)==expect
  fr=next(i for i in z if val[i]==floor);low=Y[fr][-1]-Y[0][-1];paths.append((low,name,k,wordsha(p),wordsha(q),wordsha(W[fr]),one(p)[-1],Y[fr][-1]))
  S['canonical_safe']+=int(max(canon)>=t0);S['directed_safe']+=int(up[full]>=t0);S['arbitrary_safe']+=int(floor>=t0)
  S['nonmonotone_order_helps_floor']+=int(floor>up[full]);S['directed_improving']+=int(upPath[-1]);S['arbitrary_improving']+=int(full in reachable)
  S['initial_all_lower']+=int(all(val[1<<j]<t0 for j in range(k)))
  S['proper_all3_dom']+=int(all(vv[0]>Y[0][0]and vv[1]<Y[0][1]and vv[2]>Y[0][2] for vv in Y[1:-1]))
  if max(canon)<t0 and up[full]>=t0:ms.append((k,wordsha(p)[:12],wordsha(q)[:12],upPath[-1]))
 S['unique']=len(e);S['unique_outside_archive']=len(set(e)-known);S['unique_above_archived']=sum(sign(v,one(old))>0 for v in e.values()if not v[5]);S['above_archived_pair_maxes']=len(bases)
 win=max(e,key=lambda w:e[w][-1]);print(name,'k',sorted(hist.items()),'counts',dict(S),'old,full words max Δ',round(one(old)[-1],12),round(one(win)[-1],12),round(one(win)[-1]-one(old)[-1],12),wordsha(win),'first sweep counterexamples',ms[:2]);return hist,S,paths
def run(fs):
 for f,h in zip(fs,['256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92']):
  b=Path(f).read_bytes();assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()==h
 T,D=original(fs);H=collections.Counter();C=collections.Counter();P=[]
 for key in sorted(D):
  h,c,p=calc(key,T,D);H+=h;C+=c;P.extend(p)
 assert H=={1:139,2:55,3:23,4:11,5:5,6:6,7:1,8:3,9:1}and C['literalMask']==2810 and C['nontrivial']==105 and C['canonical_safe']==37
 assert tuple(C[k]for k in('unique','unique_outside_archive','unique_above_archived','directed_safe','arbitrary_safe','directed_improving','arbitrary_improving','initial_all_lower','proper_all3_dom','invalidMask','nonmonotone_order_helps_floor'))==(1687,1631,1,43,43,18,18,40,1,0,0)
 print('whole fixed panel',dict(C),'floor min and >0.1 deficits',sorted(P)[:3],sum(x[0]<-.1 for x in P))
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T681_fixed_triples_vs_pairs.py

<!-- EXACT_SOURCE {"name":"verify_T681_fixed_triples_vs_pairs.py","bytes":3975,"sha256":"ca1d3caa8827edb39c867e85bc1e915bd185016b33f041d7b8399da49db0ebd1"} -->
~~~~python
"""Archival check only on the locked original R/8 panel. All 783 actual triples and their 12,504
literal same-member choices; compare to the 244 fixed two-source domains of T680. Does not run contest solvers."""
import sys,math,itertools,collections,hashlib
from pathlib import Path
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T662_real_strict_dominance_mix import wordsha
from verify_T676_two_crossings_to_record import blob
def check(T,D,k):
 src=next(t for t in T if t['case']==k);n=len(src['root']);g=graph(k[5:-len(str(n))],n);B=g[2];assert src['input']==g[-1];words=sorted(D[k]);N=len(words);pref=[]
 for w in words:
  cum=0;v=[0]
  for x in w:cum|=1<<x;v.append(cum)
  pref.append(v)
 score={};triples={};pairs={};P=set();A=set();hs=collections.Counter();C=collections.Counter();records={}
 def evaluate1(w):
  if w not in score:score[w]=evaluate(g,w)
  return score[w]
 def data(ids):
  I=ids[0];a=0;banks=[]
  for i in range(1,n+1):
   if all(pref[j][i]==pref[I][i]for j in ids[1:]):
    options=sorted({words[j][a:i]for j in ids})
    if len(options)>1:banks.append((a,i,options))
    a=i
  assert a==n;sz=math.prod(len(opts)for _,_,opts in banks);assert sz<=1296
  out=set();base=words[I]
  for chunks in itertools.product(*(opts for _,_,opts in banks)):
   z=list(base)
   for (l,r,_),p in zip(banks,chunks):z[l:r]=p
   out.add(tuple(z))
  assert len(out)==sz and all(words[i]in out for i in ids)
  return out
 for ids in itertools.combinations(range(N),2):
  p=data(ids);pairs[ids]=p;P.update(p)
 if N<3:assert N==2
 for ids in itertools.combinations(range(N),3):
  v=data(ids);A.update(v);C['triples']+=1;C['masks']+=len(v)
  peers=set().union(*(pairs[p]for p in itertools.combinations(ids,2)))
  key=('incomparable'if v-peers and peers-v else 'superset'if v-peers else 'subset'if peers-v else 'equal')
  hs[key]+=1
  for w in v-P:
   if w not in records:records[w]=ids
   assert w not in peers
 def raw(w):return evaluate1(w)[-1]
 old=max(words,key=raw);p2=max(P,key=raw)
 for w in P|A:
  t=evaluate1(w);assert t[3]==t[4]==0;C['invalid']+=t[5]
 live={w for w in P|A if not evaluate1(w)[5]};win=max(live,key=raw)
 newwin=max(A-P,key=raw)if A-P else None
 def sign(x,y):
  a,b=map(evaluate1,(x,y));c,t,r=a[:3];d,v,s=b[:3]
  if t==v and 500000*(c-d)+B*(r-s)==0:return 0
  lo,hi=sign_bounds(t,r,c,v,s,d,B,8);assert lo>0 or hi<0;return 1 if lo>0 else -1
 for w in live:assert sign(win,w)>=0
 C['pair_unique']+=len(P);C['triple_unique']+=len(A);C['new_vs_any_two']+=len(A-P);C['pair_not_in_any_three']+=len(P-A);C['union']+=len(P|A)
 C['new3_above_old']+=sum(sign(w,old)>0 for w in A-P if w in live);C['new3_above_pairbest']+=sum(sign(w,p2)>0 for w in A-P if w in live)
 if newwin:C['new3_graphs']+=1;ss=[wordsha(words[i])[:12]for i in records[newwin]];z=(raw(newwin),wordsha(newwin),ss)
 else:z=None
 print(k,'counts',dict(C),'within 3 vs union of its subpairs',dict(hs),'original/pairbest/union',round(raw(old),12),round(raw(p2),12),round(raw(win),12),'best specifically beyond any two',z)
 return C,hs
def run(fs):
 for p,h in zip(fs,['256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92']):blob(p,h)
 T,D=original(fs);C=collections.Counter();H=collections.Counter()
 for k in sorted(D):
  c,h=check(T,D,k);C.update(c);H.update(h)
 assert(C['triples'],C['masks'],C['pair_unique'])==(783,12504,1687)
 assert tuple(C[k]for k in ('triple_unique','new_vs_any_two','pair_not_in_any_three','union','new3_above_old','new3_above_pairbest','invalid'))==(3660,2035,62,3722,0,0,0)and dict(H)=={'equal':314,'subset':434,'incomparable':17,'superset':18}
 print('8 named original input totals',dict(C),'all triple vs its three pair domains',dict(H))
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->
