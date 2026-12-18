# H48 source-preserving CHECKS 3 | private R/self-made references only

## verify_T655_archive_literal_parentage.py

<!-- EXACT_SOURCE {"name":"verify_T655_archive_literal_parentage.py","bytes":2178,"sha256":"1c3c771e15ee99c6b82ee2914a61d3747ce5866c72e3c6af84ab96ecfd2bbb82"} -->
~~~~python
"""Fixed R T59/T43/T100/T61 archived endpoints only. Check whether a pre-existing word has already been written as some two other words' literal prefix and suffix. Never generates or scores an unobserved candidate."""
import sys,collections,itertools
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T641_cluster_two_losing_neighbors import sha
def match(h,src):
 # Exact literal lengths (not common-member sets). For i,j all k in [n-LCS(j),LCP(i)] give h.
 n=len(h);p=[next((i for i,(a,b)in enumerate(zip(h,x))if a!=b),n)for x in src];s=[next((i for i,(a,b)in enumerate(zip(reversed(h),reversed(x)))if a!=b),n)for x in src]
 return [(i,j,max(1,n-s[j]),min(n-1,p[i])) for i,j in itertools.permutations(range(len(src)),2) if max(1,n-s[j])<=min(n-1,p[i])]
def run(fs):
 T,D=original(fs);overall=[];ex=[]
 for name,raw in sorted(D.items()):
  n=len(next(iter(raw)));g=graph(name[5:-len(str(n))],n);assert next(t['input']for t in T if t['case']==name)==g[-1]
  rank=sorted(raw,key=lambda z:(-evaluate(g,z)[-1],z));scr=[evaluate(g,z)[-1]for z in rank];assert all(x>y for x,y in zip(scr,scr[1:]))
  rows=[]
  for k,h in enumerate(rank):
   src=[q for q in rank if q!=h];rels=match(h,src);rr=[(rank.index(src[i]),rank.index(src[j]),l,r)for i,j,l,r in rels]
   for a,b,l,r in rr:
    for cut in {l,(l+r)//2,r}:assert rank[a][:cut]+rank[b][cut:]==h
    if l>1:assert rank[a][:l-1]+rank[b][l-1:]!=h
    if r<n-1:assert rank[a][:r+1]+rank[b][r+1:]!=h
   lower=[(a,b,l,r)for a,b,l,r in rr if a>k and b>k];rows.append((k,len(rr),len(lower),sum(r-l+1 for a,b,l,r in rr),sum(r-l+1 for a,b,l,r in lower)))
   if rr:ex.append((name,k+1,len(rr),len(lower),[(a+1,b+1,l,r)for a,b,l,r in lower]))
  o=(name,len(rank),sum(r[1]>0 for r in rows),sum(r[2]>0 for r in rows),rows[0][1],rows[0][4],sum(r[3]for r in rows));overall.append(o);print('case',*o)
 assert list(map(sum,zip(*(row[1:]for row in overall))))==[56,6,5,3,178,2151];print('totals',list(map(sum,zip(*(row[1:]for row in overall)))));print('positive witnesses',ex)
 return overall,ex
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T656_fixed_slot_donor_coverage.py

<!-- EXACT_SOURCE {"name":"verify_T656_fixed_slot_donor_coverage.py","bytes":2648,"sha256":"f80dacf464113ee04d6cd5ed335dd8699d2f6e22edc9aad8682fedf9ea510f14"} -->
~~~~python
"""Descriptive provenance of 56 named existing R endpoints, no candidate generation: at each exact same slot, did some OTHER archived word already contain H's known task? If yes, which contiguous runs already spell the full H?"""
import sys,itertools,collections
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def cover(h,D):
 n=len(h);runs=[[0]*(n+1)for z in D]
 for j,z in enumerate(D):
  for i in range(n-1,-1,-1):
   if h[i]==z[i]:runs[j][i]=1+runs[j][i+1]
 M=[max((r[i]for r in runs),default=0)for i in range(n)];missing=[i for i,v in enumerate(M)if v==0]
 if missing:return missing,None
 p=0;blocks=[]
 while p<n:
  j=max(range(len(D)),key=lambda j:runs[j][p]);end=p+runs[j][p];assert end>p and D[j][p:end]==h[p:end];blocks.append((p,end,j));p=end
 # Independent O(n^2*m) shortest tiling on observed H only.
 inf=n+1;dp=[inf]*(n+1);dp[-1]=0
 for p in range(n-1,-1,-1):dp[p]=1+min(dp[p+1:p+M[p]+1])
 assert len(blocks)==dp[0];return [],blocks
def run(fs):
 T,D=original(fs);full=[];tops=[]
 for name,raw in sorted(D.items()):
  n=len(next(iter(raw)));g=graph(name[5:-len(str(n))],n);assert next(t['input'] for t in T if t['case']==name)==g[-1]
  rank=sorted(raw,key=lambda z:-evaluate(g,z)[-1]);rows=[]
  for pos,h in enumerate(rank):
   src=[q for q in rank if q!=h];m,b=cover(h,src);trueArcs=set(zip(h,h[1:]));missingArc=trueArcs-set().union(*(set(zip(q,q[1:]))for q in src));two=[]
   if not m:
    for i,j in itertools.combinations(range(len(src)),2):
     mh,bb=cover(h,[src[i],src[j]])
     if bb:two.append((len(bb),i,j,bb))
   res=(name,pos+1,len(m),len(missingArc),len(b)if b else None,min((k for k,*_ in two),default=None));rows.append(res);full.append(res)
  tops.append(rows[0]);print('per_held',name,'raw',len(rows),'with_slot_holes',sum(r[2]>0 for r in rows),'with_missing_arc',sum(r[3]>0 for r in rows),'slots_complete_minsegs',[(r[1],r[4],r[5])for r in rows if r[4] is not None],'top',rows[0][1:])
 print('complete',sum(r[2]==0 for r in full),'of',len(full),'arcs_complete',sum(r[3]==0 for r in full),'joint',sum(r[2]==r[3]==0 for r in full),'histogram_all_donors',dict(collections.Counter(r[4] for r in full)),'histogram_two',dict(collections.Counter(r[5] for r in full)),'held_tops',tops)
 assert len(full)==56 and sum(r[2]==0 for r in full)==13 and sum(r[3]==0 for r in full)==15 and sum(r[2]==r[3]==0 for r in full)==12
 assert collections.Counter(r[4]for r in full)=={None:43,2:6,3:3,4:2,5:2}
 assert collections.Counter(r[5]for r in full)=={None:45,2:6,3:3,5:2}
 return full
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T657_all_proper_three_way_dominated.py

<!-- EXACT_SOURCE {"name":"verify_T657_all_proper_three_way_dominated.py","bytes":2486,"sha256":"09c54d038fa2e5d2dc3e4492ab1a2dbcc906584f7a3d6186355839c23dbf2e3c"} -->
~~~~python
"""Pure finite witness for strict three-way dominance of EVERY proper switch on an exactly specified two-orientation line.
No contest solver or unknown search. k=250 physically fits n=500. Primitive costs are computed from actual task lists for each named pattern."""
import math,itertools,collections
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
def physical(k,flags,L=200000):
 n=2*k;o={2*i+1:0 for i in range(k)}|{2*i+2:1 for i in range(k)};labels=tuple(y for i,z in enumerate(flags) for y in ((2*i+2,2*i+1)if z else(2*i+1,2*i+2)));assert sorted(labels)==list(range(1,n+1))
 assert all(2*((v-1)//2)+1<=p<=2*((v-1)//2)+2 for p,v in enumerate(labels,1))
 S={};R={}
 for i in range(k):
  a=2*i+1;b=a+1;S[b,a]=400
  if i+1<k:
   u=a+2;v=b+2;S[b,u]=S[a,v]=100000;R[b,v]=R[a,u]=1000
 length=L;c=0
 for v in labels:c+=length+o[v];length+=o[v]
 t=sum(S.get((a,b),0)for a,b in zip(labels,labels[1:]));r=sum(R.get((a,b),0)for a,b in zip(labels,labels[1:]));a=sum(flags);m=sum(a!=b for a,b in zip(flags,flags[1:]))
 base=2*k*L+k*k;B=base+k;formula=(base+a,100000*(k-1)+400*a-100000*m,1000*m);assert (c,t,r)==formula and c<=B
 with localcontext()as ctx:
  ctx.prec=48;score=D(t)/D(1000*(n-1))*(-D(c)/B-D(r)/500000).exp()
 return c,t,r,score,labels
def run():
 for k in range(2,12):
  base=physical(k,(0,)*k);v=[]
  for z in itertools.product((0,1),repeat=k):
   c,t,r,x,word=physical(k,z);a=sum(z)
   if 0<a<k:assert c>base[0] and t<base[1] and r>base[2] and x<base[3]
   v.append((a,x,z))
  for h in range(1,k):
   v1=max(x for a,x,z in v if 0<a<=h);assert v1==physical(k,(1,)*h+(0,)*(k-h))[3]
 k=250;L=200000;p=physical(k,(0,)*k);q=physical(k,(1,)*k);base=p[0];B=q[0]
 assert base==100062500 and B==100062750 and p[:3]==(base,24900000,0)and q[:3]==(B,25000000,0)
 # log(T1/T0) > 1 - T0/T1, native rational strict lower bound suffices.
 assert F(q[1]-p[1],q[1])>F(k,B)
 arcs=lambda w:dict(zip((0,*w),(*w,0)));a,b=arcs(p[-1]),arcs(q[-1]);assert sum(a[u]!=b[u]for u in a)==501
 for h in (1,25,125,249,250):
  cur=physical(k,(1,)*h+(0,)*(k-h));print('max flags on first move',h,'C/Gm/Rm',cur[:3],'raw',format(cur[3],'.15f'),'vs P',format(cur[3]-p[3],'.15f'))
 for z in ((i%2 for i in range(k)),(int(i%7 in(1,3,4))for i in range(k))):physical(k,tuple(z))
 print('all 2^250 words legal; all 2^250-2 mixed words strictly Pareto-dominated by P; global Q uniquely better, exact B, physical changes 501; trivial identifiable optimum.')
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T658_sharp_pareto_coalition_limits.py

<!-- EXACT_SOURCE {"name":"verify_T658_sharp_pareto_coalition_limits.py","bytes":2761,"sha256":"1ffc02a97703c85c9d7ec22678b71dcca1b39a089c9d2cff693f94ddda5bca3e"} -->
~~~~python
"""Sharp finite native-benefit bounds on one preset two-orientation interval chain, using independent true raw-word accounting.
No solver, unknown input, or competition submission. All material examples are named here."""
import sys,itertools,decimal
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
def case(k,gap=1,riskgap=1,L=200000):
 # gap and riskgap in 1/1000 native units, strictly positive; no reward exceeds 100, no risk exceeds 1.
 assert k>=2 and 0<gap<100000 and 0<riskgap<1000
 o=[i%2 for i in range(2*k)];S={};R={};base=2*k*L+k*k;B=base+k
 for i in range(k):
  a,b=2*i+1,2*i+2
  if i==0 or i==k-1:S[b,a]=100000-gap;R[a,b]=1000-riskgap
  if i+1<k:
   S[b,a+2]=100000;S[a,b+2]=100000;R[b,b+2]=1000;R[a,a+2]=1000
 def ledger(bits):
  z=tuple(q for i,h in enumerate(bits)for q in ((2*i+2,2*i+1)if h else(2*i+1,2*i+2)));assert len(z)==2*k and sorted(z)==list(range(1,2*k+1))and all((u-1)//2==j//2 for j,u in enumerate(z))
  c=0;l=L
  for u in z:c+=l+o[u-1];l+=o[u-1]
  t=sum(S.get(e,0)for e in zip(z,z[1:]));r=sum(R.get(e,0)for e in zip(z,z[1:]));a=sum(bits);end=int(bits[0])+int(bits[-1]);m=sum(x!=y for x,y in zip(bits,bits[1:]))
  assert (c,t,r)==(base+a,100000*(k-1)+(100000-gap)*end-100000*m,2*(1000-riskgap)-(1000-riskgap)*end+1000*m) and c<=B
  with localcontext()as ctx:
   ctx.prec=48;sc=D(t)/D(1000*(2*k-1))*(-D(c)/B-D(r)/500000).exp()
  return c,t,r,sc
 return ledger,B
def run():
 for k in (2,3,4,6,9):
  for gap,rg in ((1,1),(235,46),(49999,499),(90000,900)):
   ev,B=case(k,gap,rg);p=ev((0,)*k);h=ev((1,)*k);assert h[1]-p[1]==200000-2*gap and p[2]-h[2]==2000-2*rg and h[0]-p[0]==k
   all_=list(itertools.product((0,1),repeat=k));records={z:ev(z)for z in all_}
   for z,r in records.items():
    if 0<sum(z)<k:assert r[0]>=p[0]+1 and r[1]<=p[1]-gap and r[2]>=p[2]+rg
   for cut in range(1,k):
    x=records[(1,)*cut+(0,)*(k-cut)];y=records[(0,)*cut+(1,)*(k-cut)]
    assert x[1]-p[1]==y[1]-p[1]==-gap and x[2]-p[2]==y[2]-p[2]==rg
    assert h[1]+p[1]-x[1]-y[1]==200000 and x[2]+y[2]-h[2]-p[2]==2000
 k=250;ev,B=case(k);p=ev((0,)*k);h=ev((1,)*k);a=ev((1,)+(0,)*(k-1));b=ev((1,)+(0,)*(k-2)+(1,));assert p[:3]==(100062500,24900000,1998)and h[:3]==(100062750,25099998,0)
 assert F(h[1]-p[1],h[1])+F(p[2]-h[2],500000)>F(k,B)
 with localcontext()as ctx:
  ctx.prec=42;bound=(1+D(199998)/D(p[1]))*(D(1998)/D(500000)-D(k)/B).exp()
  assert abs(h[3]/p[3]-bound)<D('1e-39')
 for name,r in zip(('all0','one end','both ends only','all1'),(p,a,b,h)):print(name,'(C,Tm,Em)',r[:3],'raw',format(r[3],'.15f'),'delta',format(r[3]-p[3],'.15f'))
 print('Sharp extents both achieved: +199.998 original quality, -1.998 risk; +0.2206081590291 raw; every nontrivial proper subset all-three worse.')
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T659_three_disconnected_real_interactions.py

<!-- EXACT_SOURCE {"name":"verify_T659_three_disconnected_real_interactions.py","bytes":1940,"sha256":"15d653bd4f53d2288967f0cf6aaaf064f984e73ad87086409516c56834e3f474"} -->
~~~~python
"""Third mixed contrast for eight physical, already archived/identified R/chains8480 words. Independent integer identity and Decimal crosscheck; no contest solver."""
import sys,json,itertools,math
from decimal import Decimal as D,localcontext
from fractions import Fraction as F
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def run(f59):
 a=next(r for r in (json.loads(x)for x in open(f59,encoding='utf-8-sig')if x.strip())if r['case']=='dev3-chains8480'and r['tag']=='T43_8');g=graph('chains8',480);assert g[-1]==a['input'];z=[]
 for m in range(8):
  w=a['root'].copy()
  for j,(l,r)in enumerate(((156,211),(5,23),(281,306))):
   if m>>j&1:w[l:r]=a['target'][l:r]
  v=evaluate(g,w);assert v[3:6]==(0,0,0);z.append(v)
 T=z[0][1];a,b,c=[z[1<<j][1]-T for j in range(3)];assert (a,b,c)==(104183,-10587,66141)
 for m in range(8):
  assert all(z[m][i]==z[0][i]+sum(z[1<<j][i]-z[0][i]for j in range(3)if m>>j&1)for i in range(3))
 t=[y[1]for y in z];up=t[7]*t[1]*t[2]*t[4];down=t[6]*t[5]*t[3]*t[0];assert up-down==a*b*c*(2*T+a+b+c)<0
 with localcontext()as ctx:
  ctx.prec=60;true=(D(up)/down).ln();lo=2*D(abs(a*b*c))/max(t)**3;hi=2*D(abs(a*b*c))/min(t)**3;assert lo<abs(true)<hi
  raw=[D(100*v[1])/D(int(g[6].sum())+100000*479)*(-D(v[0])/g[2]-D(v[2])/500000).exp()for v in z]
  contrast=sum((-1)**(3-m.bit_count())*s for m,s in enumerate(raw));print('R/chains8480 fixed T568 physical 8; T0/three milli changes',T,a,b,c,'true log third',true,'abs bounds',lo,hi,'raw additive contrast',contrast)
 # Symbolic factor identity numerically rechecked on small signed exact scalars, including zero and mixed shifts.
 for T0 in range(6,15):
  for x,y,w in itertools.product(range(-2,3),repeat=3):
   if min(T0,T0+x,T0+y,T0+w,T0+x+y,T0+x+w,T0+y+w,T0+x+y+w)<=0:continue
   assert (T0+x+y+w)*(T0+x)*(T0+y)*(T0+w)-T0*(T0+x+y)*(T0+x+w)*(T0+y+w)==x*y*w*(2*T0+x+y+w)
if __name__=='__main__':run(sys.argv[1])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T660_tightness_rigidity.py

<!-- EXACT_SOURCE {"name":"verify_T660_tightness_rigidity.py","bytes":1637,"sha256":"c73590eebfe71757e8f4cc6fc3d377a32cf1e0197e422c79a0fd9436fe75c16b"} -->
~~~~python
"""Elementary exhaustive check of the fixed three-toggle equality and remainder identity, no optimization, no unknown graph."""
import itertools,collections
def valid(k,U,uv,G):
 def score(z):
  b=tuple((z>>i)&1 for i in range(k));return sum(x*v for x,v in zip(b,uv))+sum(t[2*b[i]+b[i+1]]-t[0] for i,t in enumerate(G))
 v=[score(z)for z in range(1<<k)]
 if not all(x<=-1 for x in v[1:-1]):return None
 F=v[-1];slack=2*U-2-F;assert slack>=0
 for j,t in enumerate(G,1):
  mask=(1<<j)-1;left=-v[mask];right=-v[((1<<k)-1)^mask];s=(U-t[0],U-t[3],t[1],t[2],left-1,right-1)
  assert min(s)>=0 and sum(s)==slack
 if not slack:
  assert all(t==(U,0,0,U)for t in G) and uv==(U-1,)+(0,)*(k-2)+(U-1,)
 return slack
# Avoid evaluating entire large set if not necessary; per fixed small k=3 and native values in 0..2.
U=2;K=3;tabs=list(itertools.product(range(U+1),repeat=4));C=collections.Counter()
# Integer score primitive from one-flag increments and pairwise cross differences, crosschecked below.
for a,b in itertools.product(tabs,repeat=2):
 sup=(a[0]+a[3]-a[1]-a[2],b[0]+b[3]-b[1]-b[2]);aff=(a[2]-a[0],a[1]-a[0]+b[2]-b[0],b[1]-b[0])
 for uv in itertools.product(range(-2,3),repeat=3):
  x,y,z=(l+r for l,r in zip(uv,aff));xx=x+y+sup[0];yy=y+z+sup[1];xz=x+z
  if max(x,y,z,xx,yy,xz)>=0:continue
  v=x+y+z+sum(sup);sl=2*U-2-v;assert sl>=0;C[sl]+=1
  assert (U-a[0])+(U-a[3])+a[1]+a[2]+(-x-1)+(-yy-1)==sl
  assert (U-b[0])+(U-b[3])+b[1]+b[2]+(-xx-1)+(-z-1)==sl
  if sl<=1:assert valid(K,U,uv,(a,b))==sl
print('raw tables/elementary unary triples',len(tabs)**2*125,'strict proper faces',sum(C.values()),'slack0/1/count',C[0],C[1],len(C));print(C)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T661_archive_both_halves_counterfactual.py

<!-- EXACT_SOURCE {"name":"verify_T661_archive_both_halves_counterfactual.py","bytes":4206,"sha256":"494689de205d1b35ebab8cfd43bc437512a7a74cf1a5cae1531b37461f7095ff"} -->
~~~~python
"""Fixed R-56 retrospective. For each of the 244 already existing unequal-score sibling pairs, does a single common-set boundary split its actual better endpoint into two independently three-way losing parts? Only four closed source words compared at a prescribed boundary; no optimizer or solver."""
import sys,itertools,collections,math
from verify_T565_long_endpoints import graph
from verify_T596_fixed_exchange_debt import original
from verify_T537_sibling_components import evaluate
from verify_T629_true_single_swap_panel import certified
from verify_T641_cluster_two_losing_neighbors import sha
def dig(g,w):
 ix,L,B,O,p,q,Q,S,R,W,D,hs=g;A=[int(ix[x-1])for x in w];C,T,E,*z=evaluate(g,w);assert z[:3]==[0,0,0]
 pc=[0];pt=[0];pe=[0];sets=[0];length=L
 for j,u in enumerate(A):
  pc.append(pc[-1]+int(p[u])*length+int(q[u])*int(O[u]));length+=int(O[u])
  pt.append(pt[-1]+(int(S[A[j-1],u])if j else 0));pe.append(pe[-1]+(int(R[A[j-1],u])if j else 0));sets.append(sets[-1]|(1<<(w[j]-1)))
 assert pc[-1]==C and pt[-1]+int(Q.sum())==T and pe[-1]==E
 return A,pc,pt,pe,sets,(int(C),int(T),int(E)),z[-1]
def run(fs):
 T,D=original(fs);allrows=[];tot=collections.Counter();cases=[]
 for name,Z in sorted(D.items()):
  n=len(next(iter(Z)));g=graph(name[5:-len(str(n))],n);B=g[2];assert next(t['input']for t in T if t['case']==name)==g[-1];S,R=g[7:9];roots=sorted(Z);pre=[dig(g,w)for w in roots];marks=collections.Counter();counts=collections.Counter()
  for a,b in itertools.combinations(range(len(roots)),2):
   a,b=(a,b)if pre[a][6]<pre[b][6]else(b,a);P,H=roots[a],roots[b];pa,pc,pt,pe,ps,old,praw=pre[a];ha,hc,ht,he,hs,win,hraw=pre[b];c,t,e=old;C,T1,E=win;assert certified(T1,E,C,t,e,c,B)>0
   lo=next(i for i,(u,v)in enumerate(zip(P,H))if u!=v);last=n-next(i for i,(u,v)in enumerate(zip(P[::-1],H[::-1]))if u!=v);seen=set();nchg=0;pair=collections.Counter();spot=0
   for k in range(1,n):
    nchg+=P[k-1]!=H[k-1]
    if not lo<k<last or ps[k]!=hs[k]:continue
    counts['cut_positions']+=1;pair['cut_positions']+=1
    if nchg in seen:continue
    seen.add(nchg);counts['distinct_controls']+=1;pair['distinct_controls']+=1
    rc=hc[k]-pc[k];xC=c+rc;yC=C-rc
    def cross(F,HP,PP,tot0,tot1):
     h0,h1=ha[k-1],ha[k];p0,p1=pa[k-1],pa[k];df=HP[k]-PP[k]
     xv=tot0+df+int(F[h0,p1])-int(F[p0,p1]);yv=tot1-df+int(F[p0,h1])-int(F[h0,h1]);return xv,yv
    xT,yT=cross(S,ht,pt,t,T1);xE,yE=cross(R,he,pe,e,E);X=(xC,xT,xE);Y=(yC,yT,yE)
    if True: # all 219 successful common cut-control pairs also checked as entire physical words
     xw=H[:k]+P[k:];yw=P[:k]+H[k:];assert tuple(evaluate(g,xw)[:6])==(*X,0,0,int(xC>B));assert tuple(evaluate(g,yw)[:6])==(*Y,0,0,int(yC>B));counts['direct']+=2
    if max(xC,yC)>B:counts['not_both_feasible']+=1;pair['not_both_feasible']+=1;continue
    counts['both_feasible']+=1;pair['both_feasible']+=1
    dx=int(xC>c and xT<t and xE>e);dy=int(yC>c and yT<t and yE>e);sx=certified(xT,xE,xC,t,e,c,B);sy=certified(yT,yE,yC,t,e,c,B)
    if dx+dy:counts['one_or_two_strict_pareto_losers']+=1;pair['one_or_two_strict_pareto_losers']+=1
    if dx+dy==2:counts['two_strict_pareto_losers']+=1;pair['two_strict_pareto_losers']+=1
    if sx<0 and sy<0:
     counts['two_score_losers']+=1;pair['two_score_losers']+=1;qs=T1+t-xT-yT;qr=e+E-xE-yE;f=pa[k-1]!=ha[k-1] and pa[k]!=ha[k]
     if qs==qr==0:counts['two_score_losers_native_additive']+=1;pair['two_score_losers_native_additive']+=1
     if dx+dy>=1:counts['two_score_losers_some_strict_pareto']+=1;pair['two_score_losers_some_strict_pareto']+=1
     allrows.append((name,a+1,b+1,k,dx+dy,qs,qr,f,hraw-praw,X,Y,old,win,sha(P),sha(H)))
   for key in pair:marks[key]+=1
   marks['all']+=1
  cases.append((name,dict(counts),dict(marks)));tot.update(counts);print(name,'distinct categories',dict(counts),'pairs with any',dict(marks))
 assert (tot['cut_positions'],tot['distinct_controls'],tot['both_feasible'],tot['two_score_losers'],tot['two_strict_pareto_losers'],tot['direct'])==(9669,219,219,91,3,438)
 print('overall distinct',dict(tot),'pairs any',sum((collections.Counter(z[2])for z in cases),collections.Counter()),'top',sorted(allrows,key=lambda z:-z[8])[:3]);return cases,allrows
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T662_real_strict_dominance_mix.py

<!-- EXACT_SOURCE {"name":"verify_T662_real_strict_dominance_mix.py","bytes":3357,"sha256":"045ef65b1c0ef8eb68535047db1af0554cefbad6f01707fcec8c0f5180821c5e"} -->
~~~~python
"""Standalone proof of three fixed R/dev3-mix500 four-word faces, all from the user's original T43_2/T61 archive. No solver, no external data. Only standard library.
Usage: python3 -B this.py dev3-mix500.in t61-out.csv"""
from pathlib import Path
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
import csv,io,sys,hashlib
GH='436b27b0323a506b5252631a7b810b1e34d32e6767540791e3cb62e248c659a1'
BASE='3dceca62c5b2d47085d1fcdaeb1072fc857749c1d0349c672ee50bcca43e593d'
TARGETS=(('b15e915b66e1e27bd3281c9cb7cefda08ca47631fef9d0621aba3ed712f563bb',327),('fd875c8c9436788621f2cdd817f749419a55cf836f6a1dca4cfb049d9b98a52c',415),('80e4841310ec506350d5bf19d7c8abeb21fd3ecd4a82ab805977c4cd0dafc633',327))
sha=lambda x:hashlib.sha256(x).hexdigest()
wordsha=lambda z:sha((' '.join(map(str,z))+'\n').encode())
def get(gfn,ffn):
 raw=Path(gfn).read_bytes();assert sha(raw)==GH;g=iter(raw.splitlines())
 n,L,B=map(int,next(g).split());assert n==500
 def mi(s):
  a,x,b=s.partition(b'.');assert len(b)<=3;return int(a)*1000+int((b+b'000')[:3])
 J=[]
 for _ in range(n):
  a,o,p,q=next(g).split();J.append((mi(a),int(o),int(p),int(q)))
 S=[[mi(x)for x in next(g).split()]for _ in range(n)];R=[[mi(x)for x in next(g).split()]for _ in range(n)]
 edges=[tuple(map(int,next(g).split()))for _ in range(int(next(g)))];W=[tuple(map(int,next(g).split()))for _ in range(n)];assert list(g)==[]and all(len(f)==n for f in S+R)
 f=Path(ffn).read_bytes();assert hashlib.sha1(('blob %d\0'%len(f)).encode()+f).hexdigest()=='70d9215ee95fa0180f7882c0c8e6e0cec17d8d92'
 Z={};ids=sorted([BASE,*[h for h,k in TARGETS]])
 for r in csv.DictReader(io.StringIO(f.decode('utf-8-sig'))):
  if r['case']!='dev3-mix500':continue
  z=tuple(map(int,r['order'].split()));h=wordsha(z)
  if h not in ids:continue
  assert r['input_sha']==GH and r['source']=='T43_2'and r['seconds']=='2.0';Z[h]=z
 assert sorted(Z)==ids
 def evaluate(z):
  assert sorted(z)==list(range(1,n+1));pos={u:i for i,u in enumerate(z,1)}
  assert all(pos[a]<pos[b]for a,b in edges)and all(lo<=pos[u]<=hi for u,(lo,hi)in enumerate(W,1))
  c=L*sum(t[2]for t in J)+sum(o*q for _,o,_,q in J)+sum(J[a-1][1]*J[b-1][2]for i,a in enumerate(z)for b in z[i+1:])
  assert c<=B;t=sum(x[0]for x in J)+sum(S[a-1][b-1]for a,b in zip(z,z[1:]));e=sum(R[a-1][b-1]for a,b in zip(z,z[1:]))
  with localcontext()as ctx:
   ctx.prec=48;score=D(100*t)/D(sum(x[0]for x in J)+100000*(n-1))*(-D(c)/B-D(e)/500000).exp()
  return c,t,e,score
 return Z,evaluate,B
def run(gfn,ffn):
 Z,ev,B=get(gfn,ffn);p=Z[BASE];c,t,e,s=ev(p);assert(c,t,e)==(13951369689554,69147653,42359)
 for h,k in TARGETS:
  a=Z[h];assert set(p[:k])==set(a[:k]);x=a[:k]+p[k:];y=p[:k]+a[k:];ss=[ev(v)for v in (p,x,y,a)];assert all(len(set(v))==len(v)for v in(p,x,y,a))
  for z in ss[1:3]:assert z[0]>c and z[1]<t and z[2]>e and z[3]<s
  cc,tt,ee,hh=ss[3];u=F(tt-t,tt+t);mid=2*(u+u**3/3+u**5/5)-F(cc-c,B)-F(ee-e,500000);err=2*abs(u)**7/(7*(1-u*u));assert mid-err>0 and hh>s
  print('fixed T61 source hashes',BASE,h,'cut',k,'seam4',p[k-1],a[k-1],p[k],a[k]);print('full root/left/right/target hashes',[wordsha(w)for w in(p,x,y,a)])
  print('X,Y,H native fee/Gm/Rm and raw deltas',[(z[0]-c,z[1]-t,z[2]-e,format(z[3]-s,'.12f'))for z in ss[1:]],'C/Tm/Em interaction',[ss[3][i]+ss[0][i]-ss[1][i]-ss[2][i]for i in range(3)])
if __name__=='__main__':run(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T663_shared_seam_ablation_scope.py

<!-- EXACT_SOURCE {"name":"verify_T663_shared_seam_ablation_scope.py","bytes":2635,"sha256":"b61dd437a0849066bd280f31e014ff6d4317a85c2110effa0027ab24644e53d7"} -->
~~~~python
"""Four-counterfactual attribution on the 91 FIXED archived endpoint splits with two losing halves (T661).
Separates algebraically removing a four-corner contrast from changing a single old physical input entry within legal finite bounds."""
import sys,collections,contextlib,io,math
from verify_T596_fixed_exchange_debt import original
from verify_T661_archive_both_halves_counterfactual import run as panel
from verify_T565_long_endpoints import graph
from verify_T629_true_single_swap_panel import certified
def run(fs):
 with contextlib.redirect_stdout(io.StringIO()):_,rows=panel(fs)
 T,Z=original(fs);graphs={};word={};abstract=collections.Counter();clipped=collections.Counter();permits=collections.Counter();per=collections.defaultdict(collections.Counter);duals=[];curv=[];ext=collections.Counter()
 for name,a,b,k,dom,gs,gr,flag,gain,X,Y,old,H,oldsha,hsha in rows:
  c,t,e=old;cc,tt,ee=H
  if name not in graphs:
   word[name]=sorted(Z[name]);n=len(word[name][0]);graphs[name]=graph(name[5:-len(str(n))],n)
  g=graphs[name];P=word[name][a-1];Q=word[name][b-1];q0,q1=Q[k-1:k+1];ix,B=g[0],g[2];u,v=int(ix[q0-1]),int(ix[q1-1]);s1=int(g[7][u,v]);r1=int(g[8][u,v]);s0=s1-gs;r0=r1-gr
  assert flag and (gs!=0 or gr!=0)and set(Q[:k])==set(P[:k]);qedges=lambda w:set(zip(w,w[1:]));assert(q0,q1)not in qedges(P)and(q0,q1)not in qedges(Q[:k]+P[k:])and(q0,q1)not in qedges(P[:k]+Q[k:])
  def sg(s,r):return certified(tt+s-s1,ee+r-r1,cc,t,e,c,B)
  assert sg(s1,r1)>0
  s2=max(0,min(100000,s0));r2=max(0,min(1000,r0));okS=s2==s0;okR=r2==r0;permits[okS,okR]+=1
  aa=(sg(s0,r0),sg(s1,r0),sg(s0,r1));dd=(sg(s2,r2),sg(s1,r2),sg(s2,r1));abstract[aa]+=1;clipped[dd]+=1;per[name][dd]+=1
  worst=(sg(0,1000),sg(s1,1000),sg(0,r1));ext[worst]+=1
  # Ureal finite algebraic scalar interaction without any shared seam term.
  v0=X[1]-t;v1=Y[1]-t;pure=math.log1p(-v0*v1/((t+v0)*(t+v1)));curv.append((pure,v0*v1))
  if dom==2:duals.append((name,k,gain,s1,r1,s0,r0,s2,r2,aa,dd,worst))
 assert sum(abstract.values())==91 and dict(abstract)=={(-1,-1,-1):58,(-1,1,-1):20,(-1,-1,1):11,(-1,1,1):2} and sum(ct for q,ct in clipped.items()if q[0]<0)==90 and sum(ct for q,ct in ext.items()if q[0]<0)==91
 print('91 raw shared-neutral legal S,R',dict(permits),'abstract neutral / S alone / R alone',dict(abstract),'clipped',dict(clipped),'true extreme',dict(ext),'per clipped',dict(per),'three strong',duals)
 print('native-independent curvature sign+/-/zero,max abs',sum(x>0 for x,_ in curv),sum(x<0 for x,_ in curv),sum(x==0 for x,_ in curv),max(abs(x)for x,_ in curv))
 return abstract,clipped,permits,duals,ext,curv
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T664_old_edge_can_dominate_new.py

<!-- EXACT_SOURCE {"name":"verify_T664_old_edge_can_dominate_new.py","bytes":1925,"sha256":"f2236a022401416504161d8edd93f2d408b93f84ad12de46d30f9cb7c06cb83e"} -->
~~~~python
"""Fixed retrospective of the same 91 known R source faces. Cross-interaction is not the difference between original and target edge. Prints the literal accounting for one physically two-way dominated-half witness."""
import sys,io,contextlib,collections
from verify_T661_archive_both_halves_counterfactual import run as group
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
def run(fs):
 with contextlib.redirect_stdout(io.StringIO()):_,rows=group(fs)
 _,W=original(fs);gp={};wd={};co=collections.Counter();pair=collections.defaultdict(set);native=collections.Counter();fixed=[]
 for name,a,b,k,sd,ds,dr,f,gain,X,Y,old,H,_,_ in rows:
  if name not in wd:
   wd[name]=sorted(W[name]);n=len(wd[name][0]);gp[name]=graph(name[5:-len(str(n))],n)
  g=gp[name];P=wd[name][a-1];Q=wd[name][b-1];o,h=P[k-1],Q[k-1];u,v=P[k],Q[k];ix=g[0]
  at=lambda x,y:(int(g[7][ix[x-1],ix[y-1]]),int(g[8][ix[x-1],ix[y-1]]))
  oo,y,x,j=at(o,u),at(o,v),at(h,u),at(h,v);domin=lambda p,q:p[0]>q[0]and p[1]<q[1]
  idx=1 if domin(j,oo)else -1 if domin(oo,j)else 0;co[idx]+=1;pair[idx].add((name,a,b))
  parts=[]
  for z,kseam in ((X,x),(Y,y)):
   parts.append((z[1]-old[1]-(kseam[0]-oo[0]),z[2]-old[2]-(kseam[1]-oo[1])))
  assert sum(w[0]for w in parts)+j[0]-oo[0]==H[1]-old[1]and sum(w[1]for w in parts)+j[1]-oo[1]==H[2]-old[2]
  native[sum(s>0 and r<0 for s,r in parts)]+=1
  if sd==2:
   fixed.append((k,idx,(oo,x,y,j),parts,H[1]-old[1],H[2]-old[2],gain))
 assert co=={0:63,1:17,-1:11};ff=next(q for q in fixed if q[0]==415)
 assert ff[1:6]==(-1,((98142,30),(3264,179),(22165,952),(82364,137)),[(23277,-9),(8375,-214)],15874,-116)
 print('target seam vs old (1 dominates,-1 dominated,0 other)',dict(co),'pairs with any',{k:len(v)for k,v in pair.items()},'number of strictly quality+risk improving INNER parts',dict(native),'all paired strict witnesses',fixed)
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T665_sharp_two_control_raw_ceiling.py

<!-- EXACT_SOURCE {"name":"verify_T665_sharp_two_control_raw_ceiling.py","bytes":2079,"sha256":"8a056f9c40fd0c9d8751ea125f5c9781bde6654513f452f13acc99e332c10a58"} -->
~~~~python
"""Two-control raw score product identity for fixed preset in-place toggles. No optimization.
Pure equality examples run without arguments; optional original R mix500.in and t61-out.csv give the three fixed retrospective controls."""
import sys,math
from decimal import Decimal as D,localcontext
from verify_T658_sharp_pareto_coalition_limits import case
def check(v,B,k,dG=D('.001'),dR=D('.001'),is_equal=False):
 p,x,y,h=v;C,Tm,Em,praw=p;assert Tm>0
 assert h[0]+C==x[0]+y[0]and all(w[0]>C and w[1]<Tm and w[2]>Em for w in(x,y))
 a,b=Tm-x[1],Tm-y[1];G=h[1]+Tm-x[1]-y[1];S=x[2]+y[2]-h[2]-Em
 assert Tm*h[1]-x[1]*y[1]==Tm*G-a*b
 with localcontext()as ctx:
  ctx.prec=43;T=D(Tm)/1000;d1,d2=D(a)/1000,D(b)/1000;gi=D(G)/1000;ri=D(S)/1000
  U=D(h[0]-C)/B+D(x[2]+y[2]-2*Em)/D(500000);rx,ry,rh=[w[3]/praw for w in(x,y,h)]
  e=D('.002')
  exact=(e*ri).exp()*(rx*ry+(-U).exp()*(gi/T-d1*d2/T**2))
  assert abs(rh-exact)<D('1e-39') and gi<=200 and ri<=2 and d1>=dG and d2>=dG
  L=D(k)/B+2*e*dR;A=(-L).exp()*(D(200)/T-dG*dG/T**2);upper=(2*e).exp()*(rx*ry+A)
  assert rh<=upper+D('1e-39')
  if is_equal:assert abs(rh-upper)<D('1e-39')
  need=(-2*e).exp()-A
  lower=need.sqrt()if need>0 else D(0)
  return rh,upper,lower,praw*(1-lower)
def run(argv):
 for k in (2,3,7,19,250):
  ev,B=case(k);p=ev((0,)*k);h=ev((1,)*k)
  for j in sorted({1,k//2,k-1}):
   x=ev((1,)*j+(0,)*(k-j));y=ev((0,)*j+(1,)*(k-j));check((p,x,y,h),B,k,is_equal=True)
 print('k2,3,7,19,250 equality at named prefix/complement cuts (true legal scores); universal coefficient sharp not numerical tolerance')
 if not argv:return
 from verify_T662_real_strict_dominance_mix import get,TARGETS,BASE
 Z,ev,B=get(*argv);w=Z[BASE];p=ev(w)
 for h,k in TARGETS:
  q=Z[h];x=ev(q[:k]+w[k:]);y=ev(w[:k]+q[k:]);hh=ev(q);rh,upper,m,rawmargin=check((p,x,y,hh),B,2);print('R boundary',k,'absolute H-P',format(hh[3]-p[3],'.12f'),'generic max H-P given both true controls',format(p[3]*(upper-1),'.12f'),'both-drop greater than this rules out hidden win on THIS root/family',format(rawmargin,'.12f'))
if __name__=='__main__':run(sys.argv[1:])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T666_known_equality_shell.py

<!-- EXACT_SOURCE {"name":"verify_T666_known_equality_shell.py","bytes":2192,"sha256":"53879a6250da09a7520f48910917d4732f00d08e4398aa0f627278beb463348d"} -->
~~~~python
"""Exact bookkeeping on ONE explicit 250-pair equality example (T658); brute checks only its tiny k<=10 analogues. No contest solver."""
from decimal import Decimal as D,localcontext
from itertools import product,permutations
from math import factorial
from verify_T658_sharp_pareto_coalition_limits import case

def features(b):
 k=len(b); a=sum(b);e=b[0]+b[-1];z=sum(x==0 and(i==0 or b[i-1]==1)for i,x in enumerate(b))
 return a,e,z

def run():
 for k in range(2,10):
  ev,B=case(k); base=ev((0,)*k);known={}; shallow=set()
  for w in product((0,1),repeat=k):
   a,e,z=features(w);c,t,r,s=ev(w);mask=sum(bit<<i for i,bit in enumerate(w));known[mask]=(a,e,z,s)
   if z:
    assert (c-base[0],t-base[1],r-base[2])==(a,-200000*(z-1)-e,2000*(z-1)+e)
    if z==1:shallow.add(mask)
   else:assert a==k and (c-base[0],t-base[1],r-base[2])==(k,199998,-1998)
  assert len(shallow)==k*(k+1)//2 and 0 in shallow
  if k>=3:
   assert max(v[3]for v in known.values()if v[2]>=2)==ev((0,1)+(0,)*(k-2))[3]
   assert min(known[m][3]for m in shallow)==ev((1,0)+(1,)*(k-2))[3]
  for h in range(1,k):
   last=(1<<(k-h))-1
   assert max(v[3]for v in known.values()if k-h<=v[0]<k)==known[last][3]
   scores=[known[(1<<i)-1][3] for i in range(1,k-h+1)]+[known[(1<<k)-1][3]]
   assert min(scores)==known[last][3]
  if k<=8:
   hits=0
   for p in permutations(range(k)):
    m=0
    for i in p[:-1]:
     m|=1<<i
     if m not in shallow:break
    else:hits+=1
   assert hits==2**(k-1)
 k=250;ev,B=case(k);p=ev((0,)*k)
 for label,w in [('best proper shell',(1,)+(0,)*(k-1)),('last proper best h1',(1,)*(k-1)+(0,)),('worst proper shell',(1,0)+(1,)*(k-2)),('best outside shell',(0,1)+(0,)*(k-2)),('winner',(1,)*k)]:
  x=ev(w);print(label,'a/e/z',features(w),'native Δ(C,Gm,Rm)',tuple(x[i]-p[i]for i in range(3)),'raw relative P',format(x[3]-p[3],'.15f'))
 with localcontext()as ctx:
  ctx.prec=40;ct=k*(k+1)//2-1;print('shallow proper masks',ct,'fraction',D(ct)/(2**k-2),'monotone paths avoiding deeper band',2**(k-1),'fraction',D(2**(k-1))/factorial(k))
 for h in (1,25,125,249):print('allowed changed flags',h,'best lowest score minus P',format(ev((1,)*(k-h)+(0,)*h)[3]-p[3],'.15f'))
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T667_named_cube_barriers.py

<!-- EXACT_SOURCE {"name":"verify_T667_named_cube_barriers.py","bytes":2346,"sha256":"a6c114be52169a5bcdbe7bfeb86565aaa9efd82c7002a52cc05e0f9e61d0ab95"} -->
~~~~python
"""All 4/8 physical combinations of the original literal intervals for three already disclosed R/mix500 historical endpoint pairs.
Each entry is independently billed by T662's all-orders raw reader; all comparisons certified by rational logarithm brackets. No solver or search outside the 3 named cubes."""
from verify_T662_real_strict_dominance_mix import get,wordsha,BASE,TARGETS
from fractions import Fraction as F
from itertools import permutations
import sys
def sign(x,y,B):
 c,t,e,s=x;d,u,v,ss=y;z=F(t-u,t+u);lo=2*(z+z**3/3+z**5/5)-F(c-d,B)-F(e-v,500000);er=2*abs(z)**7/(7*(1-z*z))
 if (c,t,e)==(d,u,v):return 0
 assert lo-er>0 or lo+er<0;f=1 if lo-er>0 else -1;assert f==(1 if s>ss else -1);return f
def run(gfn,rfn):
 Z,ev,B=get(gfn,rfn);p=Z[BASE];root=ev(p);global_words=set();exp=(('b15e915b',[(197,256),(317,327),(327,485)],(4,6,7),4,2),('fd875c8c',[(317,327),(327,415),(415,478)],(1,3,7),3,1),('80e48413',[(317,327),(327,485)],(2,3),2,1))
 for (h,cut),(s,bounds,route,gate,rnk)in zip(TARGETS,exp):
  assert h.startswith(s);q=Z[h];u=v=0;starts=[0]
  for i,(x,y)in enumerate(zip(p,q),1):
   u|=1<<x;v|=1<<y
   if u==v:starts.append(i)
  ds=[(i,j)for i,j in zip(starts,starts[1:])if p[i:j]!=q[i:j]];assert ds==bounds
  k=len(ds);y={};ww={};N=1<<k
  for z in range(N):
   w=list(p)
   for j,(a,b)in enumerate(ds):
    if (z>>j)&1:w[a:b]=q[a:b]
   w=tuple(w);y[z]=ev(w);ww[z]=wordsha(w);global_words.add(w)
  assert y[0]==root and ww[N-1]==h and len(set(ww.values()))==N
  S={0,1}if k==3 else {0};out={a^(1<<i)for a in S for i in range(k)}-S
  assert all(sign(y[j],y[gate],B)<=0 for j in out) and all(sign(y[j],y[gate],B)>0 for j in S)
  assert all(sign(y[j],y[gate],B)>=0 for j in route)and all((a^b).bit_count()==1 for a,b in zip((0,)+route,route))
  assert route[-1]==N-1 and 1+sum(sign(e,y[N-1],B)>0 for e in y.values())==rnk
  dips=[]
  for order in permutations(range(k)):
   mask=0;vs=[]
   for i in order[:-1]:
    mask|=1<<i;vs.append(y[mask][3]-root[3])
   dips.append(min(vs))
  assert max(dips)==y[gate][3]-root[3]
  print(s,'native labels not written; 1-based blocks',[(a+1,b)for a,b in ds],'cube size',N,'frontier',sorted(out),'best dip',format(y[gate][3]-root[3],'.12f'),'target rank',rnk,'highest raw',format(max(v[3] for v in y.values()),'.12f'))
 assert len(global_words)==17
if __name__=='__main__':run(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T668_panel_cut_quantifiers_and_pins.py

<!-- EXACT_SOURCE {"name":"verify_T668_panel_cut_quantifiers_and_pins.py","bytes":4064,"sha256":"496daa990a207ad86dc7041fec1782335c40154b498c16512b00b3b6820b3511"} -->
~~~~python
"""User-owned R retrospective on the fixed 244 pairs only. Distinguish 'one cut loses in both halves' from 'every cut loses in both halves' and overlay the physically immobile original-window pins. No contest solver."""
import sys,collections,itertools
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T629_true_single_swap_panel import certified
from verify_T662_real_strict_dominance_mix import BASE,TARGETS,wordsha
def run(fs):
 T,D=original(fs);tot=collections.Counter();grp=collections.defaultdict(collections.Counter);debts=[];per={}
 for name,Z in sorted(D.items()):
  n=len(next(iter(Z)));g=graph(name[5:-len(str(n))],n);ix,L,B,O,p,q,Q,S,R,W,dag,fp=g;assert fp==next(r['input']for r in T if r['case']==name)
  wins=[(int(W[ix[v-1],0]),int(W[ix[v-1],1]))for v in range(1,n+1)];pins=[(j+1,a)for j,(a,b)in enumerate(wins)if a==b and 0<a<n-1]
  w=sorted(Z);score={z:evaluate(g,z)for z in w};ct=collections.Counter();TSET={h for h,j in TARGETS}
  for A,H in itertools.combinations(w,2):
   A,H=(A,H)if score[A][-1]<score[H][-1]else(H,A);C,G,E=score[A][:3];C1,G1,E1=score[H][:3];assert certified(G1,E1,C1,G,E,C,B)>0;ct['all']+=1
   changed=[(v,j,sorted(set(A[:j])-set(H[:j])),sorted(set(H[:j])-set(A[:j])))for v,j in pins if set(A[:j])!=set(H[:j])];key='pin crossing'if changed else'no pinned-set gap';gg=grp[key];gg['all']+=1
   starts=[0];a=h=0
   for i,(u,v)in enumerate(zip(A,H),1):
    a|=1<<u;h|=1<<v
    if a==h:starts.append(i)
   idx=[(i,j)for i,j in zip(starts,starts[1:])if A[i:j]!=H[i:j]]
   if len(idx)<2:continue
   ct['splittable']+=1;gg['splittable']+=1;lft=[];rgt=[];strong=[];features=[]
   for i in range(1,len(idx)):
    k=idx[i-1][1];X=H[:k]+A[k:];Y=A[:k]+H[k:];ev=[evaluate(g,z)for z in(X,Y)];assert all(t[3:6]==(0,0,0) for t in ev)
    signs=[certified(z[1],z[2],z[0],G,E,C,B)for z in ev];lft.append(signs[0]);rgt.append(signs[1])
    strong.append(all(f[0]>C and f[1]<G and f[2]>E for f in ev));features.append((k,signs))
   ct['faces']+=len(lft);gg['faces']+=len(lft);Lneg=[x<0 for x in lft];Rneg=[x<0 for x in rgt];both=[a and b for a,b in zip(Lneg,Rneg)]
   obs={'some cut both lose':any(both),'every cut both lose':all(both),'both preset sweeps dip':any(Lneg)and any(Rneg),'a sweep stays no lower':not(any(Lneg)and any(Rneg)),'both sweeps stay no lower':not any(Lneg)and not any(Rneg),'some cut both strict three-way':any(strong),'every cut both strict three-way':all(strong),'no cut both loses but each sweep dips':not any(both)and any(Lneg)and any(Rneg)}
   for t,yes in obs.items():
    if yes:ct[t]+=1;gg[t]+=1
   if any(strong):
    hp,hh=wordsha(A),wordsha(H);assert hp==BASE and hh in TSET and len(changed)==1
    v,j,out,inc=changed[0];assert v==60 and j+1==362 and len(out)==len(inc)==1 and A[j]==H[j]==60
    bt=[(i+1,j1)for i,j1 in idx if i<=j<j1];assert len(bt)==1
    debts.append((hh[:8],len(idx),bt[0],[(u,A.index(u)+1,H.index(u)+1)for u in out+inc],features))
  per[name]=dict(ct);tot.update(ct)
 assert (tot['all'],tot['splittable'],tot['faces'],tot['some cut both lose'],tot['some cut both strict three-way'])==(244,105,219,67,3)and grp['pin crossing']['all']==71
 assert (tot['every cut both lose'],tot['both preset sweeps dip'],tot['a sweep stays no lower'],tot['both sweeps stay no lower'],tot['every cut both strict three-way'])==(32,68,37,12,1)
 assert (grp['pin crossing']['splittable'],grp['pin crossing']['some cut both lose'],grp['pin crossing']['every cut both lose'],grp['pin crossing']['some cut both strict three-way'])==(21,11,8,3)
 print('ALL',dict(tot),'pinned',dict(grp['pin crossing']),'other',dict(grp['no pinned-set gap']))
 for n,x in per.items():print(n,*[x.get(k,0)for k in ('splittable','some cut both lose','every cut both lose','both preset sweeps dip','a sweep stays no lower','some cut both strict three-way','every cut both strict three-way')])
 for x in sorted(debts):print('fixed strong/cross-pins:',x)
 return tot,grp,per,debts
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T669_two_actual_pin_transfers_only.py

<!-- EXACT_SOURCE {"name":"verify_T669_two_actual_pin_transfers_only.py","bytes":4889,"sha256":"38bd6868f3dcecc453d5ea695f0d931fb27d9f2fbb6c2ef6906456a3e7163b77"} -->
~~~~python
"""T669: static exhaustive accounting on the existing R/mix500 and exactly its two already known T668 crossing pairs.
Keep the order of all 498 other tasks fixed to one named old file. Check all permissible left/right placements of the two prespecified labels. Does not add to a contest solver or use external data."""
from pathlib import Path
from fractions import Fraction as F
from decimal import Decimal as D,localcontext
import hashlib,math,sys,collections
from verify_T662_real_strict_dominance_mix import get,BASE,TARGETS,GH,wordsha
def sign(x,y,B):
 c,t,e=x;d,u,v=y;m=500000*B*(t-u);tau=500000*(c-d)+B*(e-v)
 if t==u and tau==0:return 0
 if m<=u*tau:return -1
 if m>=t*tau:return 1
 z=F(t-u,t+u);m1=2*(z+z**3/3+z**5/5)-F(c-d,B)-F(e-v,500000);rem=2*abs(z)**7/(7*(1-z*z));assert m1-rem>0 or m1+rem<0;return 1 if m1-rem>0 else -1
def run(gf,rf):
 Z,evalfull,B=get(gf,rf);P=Z[BASE];raw=Path(gf).read_bytes();assert hashlib.sha256(raw).hexdigest()==GH;it=iter(raw.splitlines());n,L,cap=map(int,next(it).split());assert cap==B
 def milli(b):
  s,_,d=b.partition(b'.');return int(s)*1000+int((d+b'000')[:3])
 jobs=[None]
 for _ in range(n):
  s,o,p,q=next(it).split();jobs.append((milli(s),int(o),int(p),int(q)))
 G=[[0]*(n+1)]+[[0]+[milli(x)for x in next(it).split()]for _ in range(n)]
 E=[[0]*(n+1)]+[[0]+[milli(x)for x in next(it).split()]for _ in range(n)]
 dag=[tuple(map(int,next(it).split()))for _ in range(int(next(it)))];W=[None]+[tuple(map(int,next(it).split()))for _ in range(n)];assert list(it)==[]
 I=361;pin=P[I];assert pin==60 and W[pin]==(362,362);QC=sum(j[0]for j in jobs[1:]);base=evalfull(P);obs=[]
 for u,v in [(198,431),(76,428)]:
  assert u in P[:I]and v in P[I+1:];ll=list(P[:I]);ll.remove(u);rr=list(P[I+1:]);rr.remove(v);lset=set(ll)|{v};rset=set(rr)|{u};group={i:0 if i in lset else 1 if i==pin else 2 for i in P}
  assert all(group[a]<=group[b] for a,b in dag)
  leftdag=[(a,b)for a,b in dag if group[a]==group[b]==0];rightdag=[(a,b)for a,b in dag if group[a]==group[b]==2]
  offR=L+sum(jobs[z][1]for z in lset)+jobs[pin][1]
  def bill(word,lo,length,prev,arcs):
   pos={x:i for i,x in enumerate(word,lo)}
   if not all(W[x][0]<=i<=W[x][1]for x,i in pos.items())or not all(pos[a]<pos[b]for a,b in arcs):return None
   c=t=e=0
   for x in word:
    _,o,p,q=jobs[x];c+=length*p+o*q;length+=o;t+=G[prev][x];e+=E[prev][x];prev=x
   return c,t,e
  LS={};RS={}
  def build(k,j):
   return tuple(ll[:k]+[v]+ll[k:]+[pin]+rr[:j]+[u]+rr[j:])
  for k in range(I):
   b=bill(ll[:k]+[v]+ll[k:]+[pin],1,L,0,leftdag)
   if b is not None:LS[k]=b
  for j in range(n-1-I):
   b=bill(rr[:j]+[u]+rr[j:],I+2,offR,pin,rightdag)
   if b is not None:RS[j]=b
  words=[];counts=collections.Counter()
  for k,(c,t,e) in LS.items():
   for j,(cc,tt,ee)in RS.items():
    z=(c+cc,QC+t+tt,e+ee)
    if z[0]>B:counts['over']+=1;continue
    sx=sign(z,base[:3],B);counts[sx]+=1;counts['dominated by P']+=int(z[0]>base[0] and z[1]<base[1] and z[2]>base[2])
    counts[('raw native signs',tuple((b>a)-(b<a) for b,a in zip(z,base[:3])))]+=1
    words.append((math.log(z[1])-z[0]/B-z[2]/500000,k,j,z))
  assert words
  # Direct ordinary sequential physical accounting on EVERY retained actual word, not solely differentiated budgets.
  def flat(w):
   rank={v:i for i,v in enumerate(w,1)};assert sorted(w)==list(range(1,n+1))and all(W[u][0]<=i<=W[u][1]for u,i in rank.items())and all(rank[a]<rank[b]for a,b in dag)
   c=0;T=QC;r=0;prev=0;length=L
   for v0 in w:
    _,o,p,q=jobs[v0];c+=length*p+o*q;length+=o;T+=G[prev][v0];r+=E[prev][v0];prev=v0
   assert c<=B;return c,T,r
  for _,k,j,z in words:assert flat(build(k,j))==z
  best=max(words);w=build(best[1],best[2]);f=evalfull(w);assert f[:3]==best[3]
  assert sum(sign(z,best[3],B)==0 for _,k,j,z in words)==1 and all(sign(z,best[3],B)<=0 for _,k,j,z in words)
  # Verify full physical input bill at each extreme, each corner of structurally available slots, and a deterministic range of additional full words.
  qs={(best[1],best[2]),(min(LS),min(RS)),(max(LS),min(RS)),(min(LS),max(RS)),(max(LS),max(RS))}
  qs.update((k,j)for _,k,j,z in words[::max(1,len(words)//12)])
  for k,j in qs:
   c,t,e=LS[k];cc,tt,ee=RS[j];z=(c+cc,QC+t+tt,e+ee)
   if z[0]<=B:assert evalfull(build(k,j))[:3]==z
  obs.append((u,v,len(LS),len(RS),len(words),dict(counts),best[1]+1,best[2]+I+2,tuple(f[i]-base[i]for i in range(3)),f[3]-base[3],wordsha(w)))
  print('pair',u,v,'geometry without windows',I*(n-1-I),'DAG/window slots left/right',len(LS),len(RS),'true C<=B',len(words),'sign counts',dict(counts),'unique best new v/u slots',best[1]+1,best[2]+I+2,'best ΔC/Tm/Em/raw',tuple(f[i]-base[i]for i in range(3)),format(f[3]-base[3],'.15f'),'best SHA',wordsha(w))
 assert [(x[2],x[3],x[4],x[5][-1],x[5]['dominated by P'],x[6],x[7])for x in obs]==[(15,67,1005,1005,1003,360,409),(26,11,286,286,286,328,393)]
 return obs
if __name__=='__main__':run(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->
