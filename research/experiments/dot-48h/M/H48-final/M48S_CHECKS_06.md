# H48 source-preserving CHECKS 6 | private R/self-made references only

## verify_T694_one_raw_cell_flip.py

<!-- EXACT_SOURCE {"name":"verify_T694_one_raw_cell_flip.py","bytes":3003,"sha256":"17e0ebe99cc842eb2d17277d3ae8f220648ce1cf7aeb57738e95fa22e070bb81"} -->
~~~~python
"""Only one named R/cluster470 pair. Read the actual raw file(s) with the separate no-NumPy suffix loader.
Edit at most two named matrix CELLS in memory and restore; structural constraints, parent and both controls fixed.
Signs are rationally certified, not inferred from rounded decimal scores."""
import sys,itertools
from fractions import Fraction as F
from decimal import localcontext
from verify_T686_independent_cluster_suffix import read,note,ws
PHS='ef5576193a346d8dddef7c5f5d9f6701989e829229a057fd48e2c099444faf8c';HHS='c535bba1478104b4f81e93708f380bcef40c2242c8ab6da906ad1df01a56623d'
def sign(a,b,B):
 c,t,r=a[:3];d,u,s=b[:3];x=F(t-u,t+u);v=x*x;term=x;z=F(0)
 for j in range(6):z+=term/(2*j+1);term*=v
 rem=2*abs(term)/((2*6+1)*(1-v));cen=2*z-F(c-d,B)-F(r-s,500000)
 if cen>rem:return 1
 if -cen>rem:return -1
 assert t==u and F(c-d,B)+F(r-s,500000)==0;return 0
def go(gf,fs):
 g,O,q,h0=read(gf,fs);B=g[2];P=next(w for w in O if ws(w)==PHS);H=next(w for w in O if ws(w)==HHS)
 sta=set();stb=set();a=0;bl=[]
 for i,(x,y)in enumerate(zip(P,H),1):
  sta.add(x);stb.add(y)
  if sta==stb:
   if P[a:i]!=H[a:i]:bl.append((a,i))
   a=i
 assert len(bl)==9;W=[]
 for mask in(0,431,80,511):
  w=list(P)
  for j,(a,b)in enumerate(bl):
   if mask>>j&1:w[a:b]=H[a:b]
  W.append(tuple(w))
 orig=[note(g,w)for w in W];exp=['ef557619','30ce2318','737c40f0','c535bba1'];assert all(ws(w).startswith(v)for w,v in zip(W,exp));pp=orig[0];hh=orig[-1];ps,rs=g[4:6];arcs=[(64,448),(460,17)];old=[(ps[a][b],rs[a][b])for a,b in arcs];assert old==[(85548,202),(38108,570)]
 def rerun(changes):
  for (a,b),(s,r)in changes.items():assert 0<=s<=100000 and 0<=r<=1000;ps[a][b]=s;rs[a][b]=r
  try:
   vs=[note(g,w)for w in W];assert vs[:3]==orig[:3]and vs[-1][0]==hh[0]
   return vs[-1]
  finally:
   for (a,b),(s,r)in zip(arcs,old):ps[a][b]=s;rs[a][b]=r
 with localcontext()as ctx:
  ctx.prec=50
  for mode in('G','R'):
   assert sign(hh,pp,B)==1
   def new(d):return hh[0],hh[1]-(d if mode=='G'else 0),hh[2]+(d if mode=='R'else 0)
   low,high=0,min((s if mode=='G'else 1000-r)for s,r in old);assert sign(new(high),pp,B)<0
   while high-low>1:
    mid=(high+low)//2
    if sign(new(mid),pp,B)<0:high=mid
    else:low=mid
   assert sign(new(low),pp,B)>0 and sign(new(high),pp,B)<0
   for (a,b),(s,r)in zip(arcs,old):
    pair=[]
    for d in(low,high):
     v=rerun({(a,b):(s-d if mode=='G'else s,r+d if mode=='R'else r)});assert v[:3]==new(d);pair.append(format(v[3]-pp[3],'.15f'))
    print(mode,'one true matrix entry at',a,b,'last positive / FIRST negative native milli change',low,high,'original single-graph margins',*pair)
  for name,states in [('all-worst',[(0,1000),(0,1000)]),('all-best',[(100000,0),(100000,0)]),('423-only-additive',[(59447,526),old[1]]),('461-nearest-additive',[old[0],(0,1000)])]:
   v=rerun(dict(zip(arcs,states)));print(name,'fourth real full-word H raw vs identical P/X/Y',format(v[3]-pp[3],'.15f'))
 assert [note(g,w)for w in W]==orig
if __name__=='__main__':go(sys.argv[1],sys.argv[2:6])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T695_before_the_120s_end.py

<!-- EXACT_SOURCE {"name":"verify_T695_before_the_120s_end.py","bytes":4101,"sha256":"ee5d65b9adb9807c6f9f58d14bc933842859293b0fd29944a0df079898da0d66"} -->
~~~~python
"""Temporal fixed-R audit: root+first improvement versus same-arm 120s endpoint, on the twelve existing positive arms.
The certificate/independent enumeration take only source words and graph SHA, never the later full endpoint or T61 hints."""
import sys,csv,collections,json,hashlib
from pathlib import Path
from verify_T684_existing_prefix_nodes_different_edges import prepare,tally,compare,OIDS
from verify_T685_fixed_state_score_ceiling import fixed_linear
from verify_T687_whole_winner_holdout import miss
from verify_T537_sibling_components import evaluate
from verify_T662_real_strict_dominance_mix import wordsha
def small(g,W):
 n=len(W[0]);ix,L,B,O,p,q,Q,S,R,w,dag,gh=g;idx={j+1:int(x)for j,x in enumerate(ix)};A=[set()for i in range(n+1)];A[0].add(frozenset())
 for z in W:
  fr=frozenset()
  for i,v in enumerate(z,1):fr=fr|{v};A[i].add(fr)
 step=[{f:[(next(iter(t-f)),t)for t in A[i+1]if f<t]for f in A[i]}for i in range(n)]
 count=0;best=None;winner=None;ties=0;word=[]
 def rec(i,f,last,ln,c,t,r):
  nonlocal count,best,winner,ties
  if i==n:
   count+=1;assert c<=B;wo=tuple(word);vv=evaluate(g,wo);assert (c,t,r)==vv[:3] and vv[3:6]==(0,0,0)
   sg=1 if best is None else compare(vv,best,B)
   if sg>0:best,winner,ties=vv,wo,1
   elif sg==0:ties+=1
   return
  for v,y in step[i][f]:
   j=idx[v];o,pv,qv=int(O[j]),int(p[j]),int(q[j]);gain=int(S[last,j])if last is not None else 0;err=int(R[last,j])if last is not None else 0
   word.append(v);rec(i+1,y,j,ln+o,c+ln*pv+qv*o,t+gain,r+err);word.pop()
 rec(0,frozenset(),None,int(L),0,int(Q.sum()),0);return count,winner,best,ties
def audit_pool(k,sha,src):
 meta=[{'case':k,'root':src[0],'input':sha}];g,W,P,A,ne=prepare(k,meta,{k:set(src)});B=g[2];q=max(W,key=lambda w:evaluate(g,w)[-1]);base=evaluate(g,q);H,_,mx=tally(g,P,A);one,v,n,_,_=fixed_linear(k,g,P,A,base[1]);two,v2,n2,_,u=fixed_linear(k,g,P,A,v[1]);t=v[1];gap=u-(v[1]*500000*B-v[2]*t*B-v[0]*500000*t);assert gap==0 and n2==1 and one==two
 count,literal,b0,ties=small(g,W);assert (count,literal,b0,ties)==(sum(H),one,v,1)
 return g,W,P,one,v,base,sum(H),gap,n2
def go(fs):
 assert len(fs)==3;rr={}
 for f,oid in zip(fs,OIDS[:3]):
  raw=Path(f).read_bytes();assert hashlib.sha1(('blob %d\0'%len(raw)).encode()+raw).hexdigest()==oid
 with open(fs[0],encoding='utf-8-sig')as fp:T=[json.loads(v)for v in fp if v.strip()]
 for j in(1,2):
  with open(fs[j],encoding='utf-8-sig')as fp:rr[j]=list(csv.DictReader(fp))
 final={(x['case'],x['version']):x for x in rr[1]if int(x['events'])>0};higher={(x['case'],x['key']):x for x in rr[2]if x['width']=='4'};assert len(final)==len(T)==12
 rows=[]
 for x in sorted(T,key=lambda x:(x['case'],x['tag'])):
  k=x['case'];tag=x['tag'];f=final[k,tag];P=tuple(x['root']);first=tuple(x['target']);q=higher.get((k,tag));teacher=tuple(map(int,q['order'].split()))if q else first;assert x['input']==f['input_sha'] and f['seconds']=='120'and(not q or q['input_sha']==x['input'])
  for kind,src in (('only-root+first',[P,first]),('same-plus-T105w4',[P,first,teacher])):
   g,W,N,w,v,base,num,gap,nW=audit_pool(k,x['input'],src)
   F=tuple(map(int,f['order'].split()));ef=evaluate(g,F);B=g[2];absent=len(miss(F,N));vsF=compare(v,ef,B);vsBase=compare(v,base,B);vr=evaluate(g,P);ff=evaluate(g,first);assert abs(ef[-1]-float(f['score']))<1e-8
   row=(k,tag,kind,num,absent,gap,nW,vsF,vsBase,w==F,w in W,format(v[-1]-base[-1],'.12f'),format(v[-1]-ef[-1],'.12f'),wordsha(w),vr[-1],ff[-1],evaluate(g,teacher)[-1],v[-1],ef[-1]);rows.append(row);print(*row[:14])
 for kind in ('only-root+first','same-plus-T105w4'):
  z=[q for q in rows if q[2]==kind];print(kind,'known end/genuine out-of-source improvement/out-of-source but NOT F',sum(q[9]for q in z),sum(q[8]>0 for q in z),sum(q[8]>0 and not q[9]for q in z),'sum from old root (first,teacher,pool-max,final)',*(round(sum(q[i]-q[14]for q in z),12)for i in(15,16,17,18)))
 assert len(rows)==24 and all(q[5]==0 and q[6]==1 and q[7]<=0 for q in rows)and sum(q[8]>0 for q in rows)==2 and(sum(q[3]for q in rows[::2]),sum(q[3]for q in rows[1::2]))==(2787,2935)
 return rows
if __name__=='__main__':go(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T696_timed_cross_arm_pooling.py

<!-- EXACT_SOURCE {"name":"verify_T696_timed_cross_arm_pooling.py","bytes":4118,"sha256":"14cdaae283a7bf19bf003bb97531d9f4dbeb587afde834e6e75cead14eb58637"} -->
~~~~python
"""Replay dated existing R first/last receipts only. Pure archive/8 source charts, other 8 read only as zero-event rows.
No hidden intermediate scores assumed, no contest solver or new long runs. Compare source sharing fairly to best separate source-graph ceiling."""
import sys,csv,json,hashlib,collections
from pathlib import Path
from decimal import Decimal as D
from verify_T684_existing_prefix_nodes_different_edges import prepare,tally,compare,OIDS
from verify_T685_fixed_state_score_ceiling import fixed_linear
from verify_T662_real_strict_dominance_mix import wordsha
from verify_T537_sibling_components import evaluate
def run(fs):
 for f,h in zip(fs,OIDS[:2]):
  b=Path(f).read_bytes();assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()==h
 with open(fs[0],encoding='utf-8-sig')as h:T=[json.loads(z)for z in h if z.strip()]
 with open(fs[1],encoding='utf-8-sig')as h:F=list(csv.DictReader(h))
 groups=collections.defaultdict(list);pos={(x['case'],x['tag']):x for x in T};good={x['case']for x in T}
 for q in F:
  c=q['case'];groups[c].append(q);assert D(q['seconds'])==120
  if not int(q['events']):assert q['first']==''and D(q['gain'])==0 and D(q['root'])==D(q['score'])
  else:assert(c,q['version'])in pos
 assert len(F)==32 and len(groups)==16 and len(good)==8 and all(len(a)==2 for a in groups.values())
 data={};pool_cache={}
 def value(c,sha,root,src):
  sig=(c,frozenset(src))
  if sig not in pool_cache:
   meta=[{'case':c,'root':root,'input':sha}];g,W,P,A,ne=prepare(c,meta,{c:set(src)});B=g[2];base=max((evaluate(g,w)for w in W),key=lambda z:z[-1]);co,_,C=tally(g,P,A)
   w,v,_,_,_=fixed_linear(c,g,P,A,base[1]);w2,z,num,_,x=fixed_linear(c,g,P,A,v[1]);assert w==w2 and num==1 and x==v[1]*500000*B-v[2]*v[1]*B-v[0]*500000*v[1]
   pool_cache[sig]=(g,B,len(W),sum(co),w,v,base)
  return pool_cache[sig]
 epochs=['first_only',5,25,100,120]
 for t in epochs:
  seen=ends=partial=0;stage=[];betterBoth=[]
  for name in sorted(good):
   rows=groups[name];roots={tuple(z['root'])for (case,tag),z in pos.items()if case==name};assert len(roots)==1;root,=roots;sha=rows[0]['input_sha'];assert all(z['input_sha']==sha for z in rows)
   solo=[];srcs=[];trueF=[]
   for q in rows:
    src={root};active=int(q['events']);final=tuple(map(int,q['order'].split()));trueF.append(final)
    if active:
     rec=pos[name,q['version']];assert rec['input']==sha;fr=D(q['first']);last=D(q['last']);assert fr<=last
     if t=='first_only' or fr<=t:src.add(tuple(rec['target']));seen+=1
     if t!='first_only'and last<=t:src.add(final);ends+=1
     elif t!='first_only'and fr<=t<last:partial+=1
    else:assert root==final
    srcs.append(src);solo.append(value(name,sha,root,src))
   z=value(name,sha,root,srcs[0]|srcs[1]);g,B,ns,N,ww,v,old=z;rootv=evaluate(g,root);fv=max((evaluate(g,w)for w in trueF),key=lambda a:a[-1]);base=max((a[5]for a in solo),key=lambda a:a[-1])
   sg=compare(v,base,B);assert sg>=0
   zz=(v[-1]-rootv[-1],base[-1]-rootv[-1],old[-1]-rootv[-1],fv[-1]-rootv[-1])
   stage.append(zz)
   if sg:betterBoth.append((name,N,wordsha(ww),format(v[-1]-base[-1],'.12f'),format(v[-1]-fv[-1],'.12f'),ww in trueF))
   print('epoch',t,name,'named remaining source / fixed full words',ns,N,'pool-vs-separate, pool-vs-later true reference',round(v[-1]-base[-1],12),round(v[-1]-fv[-1],12))
  su=tuple(sum(a[i]for a in stage)for i in range(4));data[t]=(seen,ends,partial,su,betterBoth)
  print('summary',t,'out of all 32 arms first seen / positive last seen / incomplete between',seen,ends,partial,'8 unique charts sum from common roots (pooled, best separate, best recorded given source, actual best two-arm terminal)',*(format(s,'.12f')for s in su),'strict sharing gains',betterBoth)
 assert all(not data[t][4] for t in epochs)and [data[t][:3]for t in epochs[1:]]==[(2,1,1),(6,3,3),(12,11,1),(12,12,0)]
 arm={a:sum(D(q['gain'])for q in F if q['version']==a)for a in ('T43_2','T43_8')};portfolio=sum(max(D(q['gain'])for q in qs)for qs in groups.values());print('fixed named 16-chart two-arm portfolio',arm,portfolio,portfolio-max(arm.values()))
 return data
if __name__=='__main__':run(sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T697_equal_rounded_controls_opposite_endpoint.py

<!-- EXACT_SOURCE {"name":"verify_T697_equal_rounded_controls_opposite_endpoint.py","bytes":2551,"sha256":"b87cab4cbcb52f7ea0fdedd9b9f3f54d32049adf7e3e7fe9933df6e963953708"} -->
~~~~python
"""Three-switch finite score identifiability counterexample at ordinary three decimal digits.
Two explicitly instantiated 8-job integer/rational CF graphs. For 7 prescribed observations all printed scores equal across worlds,
all six proper controls strictly worse in each native coordinate, but the two full words' signs differ.
Offline standard library. No arbitrary data, search, guessing, or formal submission."""
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
from verify_T691_hard_budget_score_brackets import exp_neg
def physical(s,t):
 n=8;k=3;B=10**15;colors=[0,1,2,0];G={};R={};O=[0]*9
 def fill(x,y,g,r):
  assert x!=y and(x,y)not in G and 0<=g<=100000 and 0<=r<=1000;G[x,y]=g;R[x,y]=r
 for i,col in enumerate(colors):
  a,b=2*i+1,2*i+2;special=i>0;O[b]=int(special);fill(a,b,100000,500);fill(b,a,100000-int(special),500+s*int(special))
  if i+1<4:
   fill(b,a+2,99999,500);fill(a,b+2,100000,500+t-2*s);fill(a,a+2,99999,500);fill(b,b+2,99999,500)
 out=[]
 for mask in range(8):
  z=[(mask>>i)&1 for i in colors];w=tuple(v for j,x in enumerate(z)for v in((2*j+2,2*j+1)if x else(2*j+1,2*j+2)));assert sorted(w)==list(range(1,9))and all(2*((x-1)//2)+1<=i<=2*((x-1)//2)+2 for i,x in enumerate(w,1))
  c=8+sum(O)+sum(O[a]for j,a in enumerate(w)for b in w[j+1:]);g=sum(G[a,b]for a,b in zip(w,w[1:]));r=sum(R[a,b]for a,b in zip(w,w[1:]));h=mask.bit_count();links=h*(h-1)//2
  assert (c,g,r)==(17+h,699997-h+links,3500+s*h+(t-2*s)*links)and c<B
  aa,bb=exp_neg(F(c,B)+F(r,500000));a,b=[F(100*g,700000)*x for x in(aa,bb)]
  nearest=lambda u:(u*1000+F(1,2)).numerator//(u*1000+F(1,2)).denominator
  assert nearest(a)==nearest(b)
  with localcontext()as ctx:ctx.prec=55;v=(D(100*g)/700000)*(-D(c)/B-D(r)/500000).exp()
  out.append((c,g,r,v,nearest(a),a,b))
 p=out[0];assert all(x[0]>p[0]and x[1]<p[1]and x[2]>p[2]and x[6]<p[5] for x in out[1:7]);return out
def run():
 a=physical(6,4);b=physical(4,6);assert [q[4]for q in a[:7]]==[q[4]for q in b[:7]]==[99302,99301,99301,99301,99301,99301,99301];assert a[-1][5]>a[0][6]and b[-1][6]<b[0][5];assert (a[-1][4],b[-1][4])==(99303,99301)
 for k in(0,1,3,7):
  for name,x in [('A',a),('B',b)]:print(name,'mask',k,'native',x[k][:3],'unrounded',format(x[k][3],'.15f'),'3 decimals certified by exact rational bracket',f'{x[k][4]//1000}.{x[k][4]%1000:03d}')
 print('H-P original splits',*(format(x[-1][3]-x[0][3],'.15f')for x in(a,b)),'all seven displayed parent and proper observations identical; six strict native controls in each real input.')
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T698_twelve_decimals_four_point_gap.py

<!-- EXACT_SOURCE {"name":"verify_T698_twelve_decimals_four_point_gap.py","bytes":3342,"sha256":"85751b5a9ce4d4074cb98b9c2c9bcb68a3770180909a8f82f9fd1d9c29bc6c05"} -->
~~~~python
"""Two explicit 500-job truth-table fixtures, not a solver. The seven given scalar controls coincide through
12 genuine decimal places, all six proper words strictly worse in 3 native metrics, and full response signs differ by >4 points.
All numbers assigned within public input field bounds and scored on physical arcs. Standard library."""
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
from verify_T691_hard_budget_score_brackets import exp_neg
def spread(v,L):
 q,r=divmod(v,83);assert 0<=v<=83*L;z=[q+int(i<r)for i in range(83)];assert sum(z)==v and min(z)>=0 and max(z)<=L;return z
def table(world):
 n=500;M=10**15;col=[i%3 for i in range(250)];t0,lo,hi=21900000,14445983,15759264
 q1,q2,e1,e2,ui=(hi,lo,313506,270000,3000000)if world=='A'else(lo,hi,270000,313506,3000001)
 # Assign aggregate unary OFF/ON and link OFF-OFF, MIXED, ON-ON separately per color/pair. One physically extra internal slot has zero fixed features.
 U0=3400000;E0=3900000;E2=(t0+3*(q2-q1))//3-ui;assert (q1-t0-(ui-U0))%2==0;E1=E0+(q1-t0-(ui-U0))//2
 v0,b0=40000,40000;vi=(32000 if world=='A'else 60000);B2=(240000+3*(e2-e1))//3-vi;assert(e1-240000-(vi-v0))%2==0;B1=b0+(e1-240000-(vi-v0))//2
 vals=[(spread(z,100000),spread(r,1000))for z,r in [(U0,v0),(ui,vi),(E0,b0),(E1,B1),(E2,B2)]]
 G={};R={};O=[0]*(n+1)
 def eg(a,b,v,j):
  assert a!=b and(a,b)not in G;G[a,b],R[a,b]=(0,0)if v is None else(vals[v][0][j],vals[v][1][j]);assert 0<=G[a,b]<=100000 and 0<=R[a,b]<=1000
 for i in range(250):
  a,b=2*i+1,2*i+2;j=i//3
  if i==249:eg(a,b,None,None);eg(b,a,None,None)
  else:eg(a,b,0,j);eg(b,a,1,j)
  O[b]=int(i>=247)
  if i+1<250:
   eg(b,a+2,2,j);eg(a,b+2,4,j);eg(a,a+2,3,j);eg(b,b+2,3,j)
 out=[]
 for m in range(8):
  d=m.bit_count();w=[u for i,z in enumerate(col)for u in((2*i+2,2*i+1)if m>>z&1 else(2*i+1,2*i+2))];assert sorted(w)==list(range(1,n+1))and all(2*((u-1)//2)+1<=i<=2*((u-1)//2)+2 for i,u in enumerate(w,1))
  ln=1;c=0
  for u in w:c+=ln+O[u];ln+=O[u]
  t=sum(G[a,b]for a,b in zip(w,w[1:]));e=sum(R[a,b]for a,b in zip(w,w[1:]));assert (c,t,e)==(509+d,(t0,q1,q2,t0+3*(q2-q1))[d],(240000,e1,e2,240000+3*(e2-e1))[d])
  lb,hb=(F(100*t,49900000)*x for x in exp_neg(F(c,M)+F(e,500000)))
  def rounded(x,dig=12):v=x*10**dig+F(1,2);return v.numerator//v.denominator
  assert rounded(lb)==rounded(hb)
  with localcontext()as k:
   k.prec=65;v=D(100*t)/49900000*(-D(c)/M-D(e)/500000).exp()
  out.append((c,t,e,v,rounded(lb),lb,hb))
 p=out[0];assert all(z[0]>p[0] and z[1]<p[1]and z[2]>p[2]and z[6]<p[5]for z in out[1:7]);return out,[(U0,v0),(ui,vi),(E0,b0),(E1,B1),(E2,B2)]
def go():
 a,A=table('A');b,B=table('B');assert [z[4]for z in a[:7]]==[z[4]for z in b[:7]]==[27157026614324]+[16870483661463]*6
 assert a[-1][5]-a[0][6]>F(1757,1000)and b[0][5]-b[-1][6]>F(2476,1000)and a[-1][5]-b[-1][6]>F(4233,1000)
 for name,X,t in[('A',a,A),('B',b,B)]:
  print('world',name,'integer aggregate unary0,unary1,00,mixed,11 quality+milliRisk',t)
  for h in (0,1,3,7):print('mask',h,'native',X[h][:3],'true approximation',format(X[h][3],'.17f'),'certified printed12',f'{X[h][4]//10**12}.{X[h][4]%10**12:012d}')
  print('full minus P',format(X[-1][3]-X[0][3],'.15f'))
 print('same seven 12-decimal printed controls, native strict for six in both, opposite full words differ',format(a[-1][3]-b[-1][3],'.15f'))
if __name__=='__main__':go()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T699_minimal_native_control_stencil.py

<!-- EXACT_SOURCE {"name":"verify_T699_minimal_native_control_stencil.py","bytes":2426,"sha256":"1c6f2a374f369adba7a0086529e9f798e0a71671cff4480a0b5d24823aae96d0"} -->
~~~~python
"""Fixed eight-job physical examples: one missing proper observation permits the full payoff to flip,
even if the other six exact observations AND their native bills are known identical.
No solver, arbitrary problem, private inputs, or external calls."""
from itertools import combinations
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
def make(omit,side):
 k=3;col=[0,1,2,0];B=500000;N=8;am=1000*side;change=[0]*8;change[7]=am;change[omit]=am*(-1)**omit.bit_count()
 const=change[0];unary=[change[1<<i]-const for i in range(3)]
 binary={(i,j):change[(1<<i)|(1<<j)]-const-unary[i]-unary[j]for i,j in combinations(range(3),2)}
 assert all(const+sum(unary[i]for i in range(3)if m>>i&1)+sum(z for(i,j),z in binary.items()if m>>i&1 and m>>j&1)==change[m]for m in range(8))
 chart={};O=[0]*9
 def edge(x,y,g,r):
  assert(x,y)not in chart and x!=y and 0<=g<=100000 and 0<=r<=1000;chart[x,y]=g,r
 for i,c in enumerate(col):
  a,b=2*i+1,2*i+2;O[b]=int(i>0);co=const if i==0 else 0;edge(a,b,50000+co,500);edge(b,a,50000+co+(unary[c]-5000 if i>0 else 0),500+2*int(i>0))
  if i<3:
   key=tuple(sorted((c,col[i+1])));edge(b,a+2,50000,500);edge(a,b+2,55000+binary[key],497);edge(a,a+2,50000,500);edge(b,b+2,50000,500)
 result=[]
 for mask in range(8):
  h=mask.bit_count();w=[v for i,c in enumerate(col)for v in((2*i+2,2*i+1)if mask>>c&1 else(2*i+1,2*i+2))];assert sorted(w)==list(range(1,9))and all(2*((u-1)//2)+1<=j<=2*((u-1)//2)+2 for j,u in enumerate(w,1))
  l=1;C=0
  for u in w:C+=l+O[u];l+=O[u]
  E=[chart[a,b]for a,b in zip(w,w[1:])];g=sum(a for a,b in E);r=sum(b for a,b in E);pairs=h*(h-1)//2;assert (C,g,r)==(17+h,350000-5000*h+5000*pairs+change[mask],3500+2*h-3*pairs)
  with localcontext()as ctx:ctx.prec=55;s=D(100*g)/700000*(-D(C)/B-D(r)/500000).exp()
  result.append((C,g,r,s))
 return result
def run():
 for omit in range(7):
  a,b=[make(omit,j)for j in(1,-1)];assert all(a[i]==b[i]for i in range(7)if i!=omit);assert a[7][1]-b[7][1]==2000
  for X in(a,b):
   assert all(c>X[0][0]and t<X[0][1]and r>X[0][2]for c,t,r,_ in X[1:7]);assert X[7][0]+X[7][2]==X[0][0]+X[0][2]
  if omit:assert a[7][3]>a[0][3]and b[7][3]<b[0][3]
  print('omitted state',omit,'six other native-and-exact-score controls identical; H_A,H_B',format(a[7][3],'.15f'),format(b[7][3],'.15f'),'joint changes from respective P',format(a[7][3]-a[0][3],'.15f'),format(b[7][3]-b[0][3],'.15f'))
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T700_archive_contact_control_stencils.py

<!-- EXACT_SOURCE {"name":"verify_T700_archive_contact_control_stencils.py","bytes":2459,"sha256":"4f598bb379ee5845b13138dad29256cd16603c763aa68d2e6ce6d20e23dc9304"} -->
~~~~python
"""On the unchanged 1,687 R words only: classify contact graphs and verify each exact three-/seven-word native billing identity.
Counts are partitions of at most nine fixed literal flags, not independent random graphs or produce-higher-solver tests."""
import sys,itertools,collections
from verify_T692_named_regrouped_old_controls import partition_flags,groups
from verify_T684_existing_prefix_nodes_different_edges import originals,prepare
from verify_T537_sibling_components import evaluate
def run(fs):
 T,D=originals(fs);hist=collections.Counter();N=0;pool=set();neq=0
 for k in sorted(D):
  g,W,pp,A,ne=prepare(k,T,D);V={}
  def ev(w):
   if w not in V:
    z=evaluate(g,w);assert z[3:6]==(0,0,0);V[w]=z
   return V[w]
  for a,b in itertools.combinations(W,2):
   p,h=sorted((a,b),key=lambda w:ev(w)[-1]);bl=partition_flags(p,h);n=len(bl)
   if n<2:continue
   full=(1<<n)-1;v=[];seams=[]
   for i in range(n-1):
    if bl[i][1]==bl[i+1][0]:
     cut=bl[i][1];assert p[cut-1]!=h[cut-1]and p[cut]!=h[cut];seams.append((i,i+1))
   for m in range(full+1):
    q=list(p)
    for i,(l,r)in enumerate(bl):
     if m>>i&1:q[l:r]=h[l:r]
    v.append(ev(tuple(q))[:3])
   for parts in groups(n):
    r=len(parts)
    if r<2:continue
    labels=[next(j for j,u in enumerate(parts)if u>>i&1)for i in range(n)];arcs={tuple(sorted((labels[i],labels[j])))for i,j in seams if labels[i]!=labels[j]};nn=set(itertools.combinations(range(r),2))-arcs;C={0}
    while True:
     d=C|{z for i,j in arcs if i in C or j in C for z in(i,j)}
     if d==C:break
     C=d
    if len(C)<r:
     typ='3-including-P';x=sum(parts[i]for i in C);pred=tuple(v[x][j]+v[full^x][j]-v[0][j]for j in range(3));assert pred==v[full]
    elif nn:
     typ='3-near-full';i,z=min(nn);x,y=parts[i],parts[z];pred=tuple(v[full^x][j]+v[full^y][j]-v[full^x^y][j]for j in range(3));assert pred==v[full]
    elif r>=3:
     typ='7';x,y=parts[:2];z=full^x^y;pred=tuple(v[x|y][j]+v[x|z][j]+v[y|z][j]-v[x][j]-v[y][j]-v[z][j]+v[0][j]for j in range(3));assert pred==v[full]
    else:typ='2 macros actually touch, no missing-corner identity'
    hist[r,typ]+=1;N+=1
 assert N==36207;col=['3-including-P','3-near-full','7','2 macros actually touch, no missing-corner identity']
 print('r, counts in',col)
 for i in range(2,10):print(i,[hist[i,j]for j in col])
 print('across all 36,207 anchored groupings',[sum(hist[i,j]for i in range(2,10))for j in col])
 return hist
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T701_archived_native_precision.py

<!-- EXACT_SOURCE {"name":"verify_T701_archived_native_precision.py","bytes":5029,"sha256":"b9c837901b27e4f6a8ae461c3b0288dadb202e359e1a7c65f45af449c5370d47"} -->
~~~~python
"""Measurement sensitivity, not search: 56 already archived R words, their 244 fixed endpoint pairs, and their OLD literal control words.
Compare exact endpoints against 3 already-specified rounded telemetry formats. All tests only on the eight SHA-verified own dev3 fixtures."""
import collections,itertools,sys
from fractions import Fraction as F
from verify_T684_existing_prefix_nodes_different_edges import originals
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T692_named_regrouped_old_controls import partition_flags
from verify_T691_hard_budget_score_brackets import exp_neg
G=[(100,1,10**7),(1000,10,10**6),(10000,100,10**5)] # total T/E in millifields, C/B in 1/d
def ceil(a,b):return -((-a)//b)
def rng(x,w):
 k=(2*x+w)//(2*w);return ceil((2*k-1)*w,2),ceil((2*k+1)*w,2)-1
def ranges(z,B,f):
 wt,we,d=f;c,t,e=z[:3];k=(2*c*d+B)//(2*B)
 I=[(ceil((2*k-1)*B,2*d),ceil((2*k+1)*B,2*d)-1),rng(t,wt),rng(e,we)]
 assert all(lo<=v<=hi for(lo,hi),v in zip(I,z));return I
def span(coeff,boxes,j):
 lo=hi=0
 for m,v in coeff.items():
  a,b=boxes[m][j];lo+=v*(a if v>=0 else b);hi+=v*(b if v>=0 else a)
 return lo,hi
def getdir(form,boxes,B):
 # H reconstructed from signed native fields. P is label zero. Do not double-count P's measurement uncertainty.
 coeff=dict(form);coeff[0]=coeff.get(0,0)-1;C=span(coeff,boxes,0);E=span(coeff,boxes,2)
 c0=form.get(0,0);nlo,nhi=span({m:a for m,a in form.items()if m},boxes,1)
 ratio=[c0+F(a,b)for a in (nlo,nhi)for b in boxes[0][1]];l,h=min(ratio),max(ratio);assert l>0
 lo=sign_bounds(l.numerator,E[1],C[1],l.denominator,0,0,B,6)[0];hi=sign_bounds(h.numerator,E[0],C[0],h.denominator,0,0,B,6)[1]
 return 1 if lo>0 else-1 if hi<0 else 0,span(form,boxes,0)[1]<=B
def rule(bl):
 # One preregisterable grouping per word pair: modulo 3 by order of elementary fragments, never by a score or a shared-edge value.
 r=min(3,len(bl));parts=[sum(1<<i for i in range(len(bl))if i%r==j)for j in range(r)];full=sum(parts)
 if r<2:return None
 edges={tuple(sorted((i%r,(i+1)%r)))for i in range(len(bl)-1)if bl[i][1]==bl[i+1][0]};C={0}
 while True:
  x=C|{v for a,b in edges if a in C or b in C for v in(a,b)}
  if x==C:break
  C=x
 if len(C)<r:
  x=sum(parts[i]for i in C);return {x:1,full^x:1,0:-1}
 missing=set(itertools.combinations(range(r),2))-edges
 if missing:
  i,j=min(missing);x,y=parts[i],parts[j];return {full^x:1,full^y:1,full^x^y:-1}
 if r==3:
  x,y,z=parts;return {x|y:1,x|z:1,y|z:1,x:-1,y:-1,z:-1,0:1}
 return None
def rounded(iv,d):
 a,b=[int(z*(10**d)+F(1,2))for z in iv];assert a==b;return a
def run(args):
 T,D=originals(args);rows=collections.Counter();panel=[];nwords=0
 for k in sorted(D):
  w=sorted(D[k]);z=next(x for x in T if x['case']==k);n=len(w[0]);g=graph(k[5:-len(str(n))],n);B=g[2];assert z['input']==g[-1];ev={};rounds={};den=int(g[6].sum())+100000*(n-1)
  def bill(wd):
   if wd not in ev:ev[wd]=evaluate(g,wd);assert ev[wd][3:6]==(0,0,0)
   return ev[wd][:3]
  for v in w:
   c,t,e=bill(v);iv=[100*t*y*y/den for y in exp_neg((F(c,B)+F(e,500000))/2)];rounds[v]=tuple(rounded(iv,d)for d in(2,3,4))
  J=collections.Counter()
  for p,h in itertools.combinations(w,2):
   start=bill(p);end=bill(h);lo,hi=sign_bounds(end[1],end[2],end[0],start[1],start[2],start[0],B,7);sg=1 if lo>0 else-1 if hi<0 else 0
   assert sg;J['all']+=1
   for d in range(3):
    i=(rounds[h][d]>rounds[p][d])-(rounds[h][d]<rounds[p][d]);assert i in(0,sg);J['scalar',d]+=bool(i)
   bl=partition_flags(p,h);full=(1<<len(bl))-1;formula=rule(bl);v={0:start,full:end}
   for f in set(formula or{})-v.keys():
    t=list(p)
    for i,(l,r)in enumerate(bl):
     if f>>i&1:t[l:r]=h[l:r]
    v[f]=bill(tuple(t))
   if formula:
    J['recon']+=1;J['terms',len(formula)]+=1
    assert tuple(sum(a*v[m][j]for m,a in formula.items())for j in range(3))==end
   for i,f in enumerate(G):
    boxes={m:ranges(z0,B,f)for m,z0 in v.items()};res,leg=getdir({full:1},boxes,B);assert leg and res in(0,sg);J['direct',i]+=bool(res)
    if formula:
     res,leg=getdir(formula,boxes,B);assert leg and res in(0,sg);J['indirect',i]+=bool(res)
  rows.update(J);nwords+=len(w);panel.append((k,len(w),J['all'],J['recon'],[J['indirect',i]for i in range(3)]))
 for r in panel:print(*r)
 print('nwords,unique endpoint pairs,can replay from native controls,three/seven',nwords,rows['all'],rows['recon'],[rows['terms',j]for j in(3,7)])
 for i,row in enumerate(G):print('format',row,'direct endpoint ranking',rows['direct',i],'indirect from controls',rows['indirect',i])
 print('direct raw score printed to 2,3,4 decimal places:',[rows['scalar',i]for i in range(3)])
 assert nwords==56 and rows['all']==244 and rows['recon']==rows['terms',3]+rows['terms',7]
 assert [rows['direct',i]for i in range(3)]==[242,215,43]and [rows['indirect',i]for i in range(3)]==[67,58,4]and [rows['scalar',i]for i in range(3)]==[149,232,242]and rows['terms',3]==64 and rows['terms',7]==4
 return rows
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T702_first_receipt_vs_later_winner.py

<!-- EXACT_SOURCE {"name":"verify_T702_first_receipt_vs_later_winner.py","bytes":3117,"sha256":"0adc0925915a16f5c3541aa55a465b0a55528986fe92f9504649485499fb5919"} -->
~~~~python
"""Post hoc censoring of exactly one locked, pre-existing R CSV (32 two-arm, 120s logs); no search, input generation, fits or new experiments."""
import csv,hashlib,sys
from decimal import Decimal as D
from pathlib import Path
from collections import defaultdict
def run(f):
 p=Path(f);b=p.read_bytes();assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()=='bc608acaf970f35923a55493f46266d0842ba636'
 with p.open(encoding='utf-8-sig')as h:rows=list(csv.DictReader(h))
 G=defaultdict(list)
 for z in rows:
  n=z['case'];gain=D(z['gain']);ev=int(z['events']);end=D(z['seconds']);assert end==120 and (D(z['score'])>D(z['root']))==(ev>0)==(gain>0)
  first=D(z['first'])if ev else None;last=D(z['last'])if ev else None
  if ev:assert 0<first<=last<=end
  G[n].append((z['version'],gain,first,last,z['root'],z['input_sha']))
 assert len(rows)==32 and len(G)==16 and all(len(r)==2 and {z[0]for z in r}=={'T43_2','T43_8'}and len({z[4:]for z in r})==1 for r in G.values())
 base=sum(max(z[1]for z in r)for r in G.values());cr=[];n1=n2=0;lost=D(0)
 for k,r in sorted(G.items()):
  a=[z for z in r if z[2]is not None]
  if not a:continue
  if len(a)==1:n1+=1;continue
  n2+=1;win=max(a,key=lambda z:z[1]);early=min(a,key=lambda z:z[2]);assert a[0][1]!=a[1][1]and a[0][2]!=a[1][2]
  if win!=early:gap=win[1]-early[1];lost+=gap;cr.append((k,early[0],early[2],win[0],win[2],win[2]-early[2],gap))
 print('16 matched charts: both positive/only one positive/none',n2,n1,len(G)-n2-n1)
 for t in cr:print('the earliest positive arm subsequently loses:',*t)
 print('pick first positive and discard its opponent forever: sum held/available/lost/fraction lost',base-lost,base,lost,lost/base)
 assert n2==4 and n1==4 and[k[0]for k in cr]==['dev3-blocky480','dev3-cluster470','dev3-mix500']
 for t in (5,25,100):
  time=D(t);ns=0;retain=D(0);winners_lost=0
  for k,r in G.items():
   kept=[z for z in r if z[2]is not None and z[2]<=time];ns+=len(kept);his=max([z[1]for z in kept]+[D(0)]);own=max(z[1]for z in r);retain+=his;winners_lost+=his<own
  print('no positive by',t,'stops each individual arm: promoted/32, winning charts affected, eventual portfolio held/lost, nominal serial budget saved vs 3840',ns,winners_lost,retain,base-retain,(32-ns)*(120-t))
 # At 25s resolve rankings despite no full intermediate score traces: each side either at root, known positive while other is at root, or both already at final.
 t=D(25);lose=D(0);bad=[];prom=0
 for k,r in sorted(G.items()):
  active=[z for z in r if z[2]is not None and z[2]<=t]
  if not active:keep=r
  elif len(active)==1:keep=active
  else:
   assert all(z[3]<=t for z in active);hi=max(z[1]for z in active);keep=[z for z in active if z[1]==hi]
  prom+=len(keep);delta=max(z[1]for z in r)-max(z[1]for z in keep);lose+=delta
  if delta:bad.append((k,delta))
 assert [a for a,g in bad]==['dev3-blocky480','dev3-cluster470']
 print('rank at 25s, discard strictly inferior only, KEEP both on ties: retained arms, two eventual reversals, total held/lost, percent lost',prom,bad,base-lose,lose,100*lose/base)
 return base,lost,lose
if __name__=='__main__':run(sys.argv[1])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T703_source_of_seven_old_positive_pairs.py

<!-- EXACT_SOURCE {"name":"verify_T703_source_of_seven_old_positive_pairs.py","bytes":6612,"sha256":"49bd8d2981d670c0c77dbab9b0360c188e2941e848b8af6e4848d60715791b1d"} -->
~~~~python
"""Receipt-level recreation of seven pre-specified retrospective two-switch examples. Private archives only.
Usage: python verify_T703_source_of_seven_old_positive_pairs.py R_TABLE_DIRECTORY one_or_more_of_the_three_original.in
Pure standard library; no observed paths are assumed, no solver/search. Only the 40 listed controls are checked."""
from pathlib import Path
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
import hashlib,itertools,csv,json,io,collections,sys
SHA=lambda b:hashlib.sha256(b).hexdigest()
ws=lambda w:SHA((' '.join(map(str,w))+'\n').encode())
orig={'dev3-chains8480':'b5a587c1400e0e8af52b0f85c8d00b2030a170656b97115079316b7f0725064c','dev3-cluster470':'2c2b80cd1d4e89159b979748d17d9a4215e2dee4edf0a67f1e77323b4b010a93','dev3-mix500':'436b27b0323a506b5252631a7b810b1e34d32e6767540791e3cb62e248c659a1'}
oids={'t59-proof.jsonl':'256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','t43-final.csv':'bc608acaf970f35923a55493f46266d0842ba636','t100-wins.csv':'38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','t61-out.csv':'70d9215ee95fa0180f7882c0c8e6e0cec17d8d92'}
# Matched by the following abbreviations within the FIXED byte-verified archive; fail on ambiguity. State masks in each row were frozen before this raw-file verifier.
rows=[
('dev3-chains8480','9d4f84a9e842','91ec060cf813',6,[49]),
('dev3-chains8480','fbefd7cc7476','6c121b2e8e24',6,[21,25,57]),
('dev3-cluster470','57a7175e6a60','161fdf352ac8',5,[21,25,29]),
('dev3-cluster470','ef5576193a34','c535bba14781',9,[81,85,93,97,105,109,117,125,135,145,151,153,157,167,169,327,329,337,341,343,349,359,361,365,381,405,407,429,431]),
('dev3-mix500','3dceca62c5b2','80e4841310ec',2,[1]),
('dev3-mix500','3dceca62c5b2','b15e915b66e1',3,[3]),
('dev3-mix500','3dceca62c5b2','fd875c8c9436',3,[3,5])]
def archives(r):
 sources=collections.defaultdict(lambda:collections.defaultdict(set))
 for n,h in oids.items():
  b=(Path(r)/n).read_bytes();assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()==h
  if n=='t59-proof.jsonl':
   for l in b.decode('utf-8-sig').splitlines():
    z=json.loads(l);k=z['case']
    if k in orig:
     assert z['input']==orig[k]
     for a in ('root','target'):sources[k][tuple(z[a])].add('T59-'+a)
  else:
   for z in csv.DictReader(io.StringIO(b.decode('utf-8-sig'))):
    k=z['case']
    if k not in orig or ('width'in z and z['width']!='4'):continue
    assert z['input_sha']==orig[k]
    if n=='t61-out.csv':assert D(z['seconds'])==2
    s={'t61-out.csv':'T61-2s','t43-final.csv':'T43-120s-final','t100-wins.csv':'T105-width4'}[n]
    sources[k][tuple(map(int,z['order'].split()))].add(s)
 assert {k:len(v)for k,v in sources.items()}=={'dev3-chains8480':7,'dev3-cluster470':14,'dev3-mix500':13}
 return sources
def milli(x):
 a,_,d=x.partition(b'.');assert a.isdigit()and len(d)<=3 and (not d or d.isdigit());return 1000*int(a)+int(d.ljust(3,b'0'))
def raw(f):
 b=Path(f).read_bytes();k,=[k for k,h in orig.items()if SHA(b)==h];i=iter(b.splitlines());n,l,B=map(int,next(i).split());jobs=[None]
 for _ in range(n):
  q,o,p,x=next(i).split();jobs.append((milli(q),int(o),int(p),int(x)))
 mats=[]
 for _ in range(2):mats.append([None]+[[None]+[milli(x)for x in next(i).split()]for z in range(n)])
 dag=[tuple(map(int,next(i).split()))for a in range(int(next(i)))];windows=[None]+[tuple(map(int,next(i).split()))for _ in range(n)];assert next(i,None)is None
 return k,(n,l,B,jobs,*mats,dag,windows)
def bill(g,w):
 n,l,B,j,S,R,dag,win=g;assert sorted(w)==list(range(1,n+1));pos={x:t for t,x in enumerate(w,1)};assert all(pos[x]<pos[y]for x,y in dag)and all(win[x][0]<=pos[x]<=win[x][1]for x in w)
 a=[j[x]for x in w];L=l;c=0
 for q,o,p,x in a:c+=L*p+o*x;L+=o
 # independent O(n^2) real ordered pair sum on these 92 named words, not a surrogate price.
 c2=l*sum(v[2]for v in a)+sum(v[1]*v[3]for v in a)+sum(a[h][1]*a[i][2]for i in range(n)for h in range(i));assert c==c2 and c<=B
 t=sum(v[0]for v in a)+sum(S[x][y]for x,y in zip(w,w[1:]));e=sum(R[x][y]for x,y in zip(w,w[1:]))
 return c,t,e
def dir(h,p,B,quality=True,risk=True):
 c,t,e=h;a,s,r=p;x=F(t-s,t+s)if quality else F(0);d=F(c-a,B)+(F(e-r,500000)if risk else F(0));z=sum(2*x**(2*j+1)/(2*j+1)for j in range(7))-d;w=2*abs(x)**15/(15*(1-x*x))
 if z>w:return 1
 if z< -w:return -1
 assert z==0 and w==0;return 0
def test(base,files):
 old=archives(base);done=set();halves=set();nwords=0;hist=collections.Counter();sw=collections.Counter()
 for f in files:
  k,g=raw(f);assert k not in done;done.add(k);n,l,B,j=g[:4]
  pool=old[k];mp={ws(w):w for w in pool};cache={}
  def pick(s):aa,=[w for h,w in mp.items()if h.startswith(s)];return aa
  def ev(x):
   if x not in cache:cache[x]=bill(g,x)
   return cache[x]
  for name,pa,ha,nb,ms in rows:
   if k!=name:continue
   P,H=pick(pa),pick(ha);assert pool[H]=={'T61-2s'}
   cuts=[0];aa=set();bb=set()
   for pos,(x,y)in enumerate(zip(P,H),1):
    aa.add(x);bb.add(y)
    if aa==bb:cuts.append(pos)
   blocks=[(i,j)for i,j in zip(cuts,cuts[1:])if P[i:j]!=H[i:j]];assert len(blocks)==nb;pp,hh=ev(P),ev(H);assert dir(hh,pp,B)==1
   for m in ms:
    ab=[]
    for u in (m,m^((1<<nb)-1)):
     z=list(P)
     for i,(a,b)in enumerate(blocks):
      if u>>i&1:z[a:b]=H[a:b]
     x=tuple(z);assert x not in pool and(k,ws(x))not in halves;halves.add((k,ws(x)));v=ev(x);assert v[0]>pp[0]and v[1]<pp[1]and v[2]>pp[2]and dir(v,pp,B)==-1;ab.append(v)
    assert hh[0]+pp[0]==ab[0][0]+ab[1][0]
   dc,dt,de=(h-q for h,q in zip(hh,pp));assert dc>0
   qr=(dir(hh,pp,B,risk=False),dir(hh,pp,B,quality=False));sw[qr]+=1;hist[(dt>0,de<0)]+=1
   with localcontext()as cx:
    cx.prec=40;s=lambda v:D(100*v[1])/(sum(a[0]for a in g[3][1:])+100000*(n-1))*(-D(v[0])/B-D(v[2])/500000).exp()
    if qr==(-1,-1):print(k,'full cost + only quality / only risk score differences',format(s((hh[0],hh[1],pp[2]))-s(pp),'.12f'),format(s((hh[0],pp[1],hh[2]))-s(pp),'.12f'))
    print(k,pa,ha,'proper-splits',len(ms),'P sources',','.join(sorted(pool[P])),'H sources',','.join(sorted(pool[H])),'native deltas',dc,dt,de,'raw plus',format(s(hh)-s(pp),'.12f'),'quality+fee / risk+fee sign',qr)
  nwords+=len(cache)
 if done==set(orig):
  assert nwords==92 and len(halves)==80 and sum(hist.values())==7 and hist=={(False,True):2,(True,False):1,(True,True):4}
  assert sw=={(-1,1):2,(1,1):1,(-1,-1):2,(1,-1):2}
  print('All seven H are two-second T61 stored words; all 80 distinct one-sided controls are outside the archived source words. Quality/risk-improvement types:',dict(hist),'quality-only and risk-only counterfactual signs',dict(sw))
 return len(halves),hist,sw
if __name__=='__main__':test(sys.argv[1],sys.argv[2:])

~~~~
<!-- END_EXACT_SOURCE -->
