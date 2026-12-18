# H48 source-preserving CHECKS 2 | private R/self-made references only

## verify_T641_cluster_two_losing_neighbors.py

<!-- EXACT_SOURCE {"name":"verify_T641_cluster_two_losing_neighbors.py","bytes":2806,"sha256":"f75f1c71262a562a37dc566badd3e7083601330cd50c1ebf6fec024cb6d5e626"} -->
~~~~python
"""A fixed previously archived R/cluster470 Q, two specified local toggles and four full words. No optimizer invoked.
Proves both individual signs, the nonlinear joint sign, and its exact fee margin, with the original physical 470-task input."""
import sys,hashlib,json,csv
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words,_succ
from verify_T537_sibling_components import evaluate
from verify_T629_true_single_swap_panel import certified
def sha(w):return hashlib.sha256((' '.join(map(str,w))+'\n').encode()).hexdigest()
def run(p59,p43,p61):
 g,w=original(p59,'cluster',470);w,qq=words(p59,p43,p61,'dev3-cluster470');Q=next(q for q in qq if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88')
 qr={v:i for i,v in enumerate(Q)};joint=w[:38]+tuple(sorted(w[38:],key=qr.__getitem__));assert sha(joint)=='1186837ccf70a35575fbbc69ae83d82fb2bf8e14f1a2016d6d8c146446e7e5d8' and joint not in qq
 assert len(qq)==12 and len(set(w[:38])-set(Q[:38]))==3
 def toggle(L,R):return Q[:24]+(joint[24:33]if L else Q[24:33])+(joint[33:41]if R else Q[33:41])+Q[41:]
 x=[toggle(l,r)for l,r in ((0,0),(1,0),(0,1),(1,1))];assert x[0]==Q and x[-1]==joint
 z=[evaluate(g,t)for t in x];assert all(a[3:6]==(0,0,0)for a in z);C,T,E=z[0][:3];B=g[2]
 d=[(u[0]-C,u[1]-T,u[2]-E)for u in z];assert d==[(0,0,0),(632719802,-14351,336),(-979302948,141,90),(-346583146,-1897,-7)]
 signs=[certified(T+dt,E+de,C+dc,T,E,C,B)for dc,dt,de in d];assert signs==[0,-1,-1,1]
 assert all(certified(z[-1][1],z[-1][2],z[-1][0],zz[1],zz[2],zz[0],B)>0 for zz in map(lambda t:evaluate(g,t),qq))
 assert [sum(a!=b for a,b in zip(_succ(Q),_succ(t)))for t in x]==[0,3,4,6]
 assert sum(a!=b for a,b in zip(Q,joint))==15 and sum(a!=b for a,b in zip(_succ(w),_succ(joint)))==117
 A=lambda v:g[0][v-1];S,R=g[7:9];L0,L1,R0,R1=Q[32],joint[32],Q[33],joint[33];assert (L0,L1,R0,R1)==(275,374,444,354)
 def cross(F):return int(F[A(L1),A(R1)]+F[A(L0),A(R0)]-F[A(L1),A(R0)]-F[A(L0),A(R1)])
 assert (cross(S),cross(R))==(12313,-433)
 dc,dt,de=d[-1];tests=[('discard quality complement',dt-cross(S),de,dc),('discard risk complement',dt,de-cross(R),dc),('discard true fee saving',dt,de,0)]
 for name,t,e,c in tests:
  s=certified(T+t,E+e,C+c,T,E,C,B);assert s<0;print(name,'relative sign',s)
 lo=0;hi=-dc
 while hi-lo>1:
  mid=(lo+hi)//2
  if certified(T+dt,E+de,C-mid,T,E,C,B)>0:hi=mid
  else:lo=mid
 assert certified(T+dt,E+de,C-hi,T,E,C,B)>0 and certified(T+dt,E+de,C-lo,T,E,C,B)<0
 print('C,T,E,B',C,T,E,B,'minimal integer fee saving sufficient with actual joint G/R',hi,'actual',-dc,'slack',-dc-hi)
 print('real 00,10,01,11',[(dd,zz[-1],zz[-1]-z[0][-1])for dd,zz in zip(d,z)],'all whole records legal, full source witnesses',len(qq))
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T642_real_context_classes.py

<!-- EXACT_SOURCE {"name":"verify_T642_real_context_classes.py","bytes":2513,"sha256":"d307973701f8d31f697398430be46e0fe5b75b1f98634f7363909638650de135"} -->
~~~~python
"""Closed, fixed 437 suffix-first labels on one R/cluster470 archived Q. Two choices of left prefix have the same job set.
Actual right continuations are single moves (insertion or swap) from Q. This measures relative preference of left option, not total score gains."""
import sys,collections
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
from verify_T641_cluster_two_losing_neighbors import sha
def run(p59,p43,p61):
 g,w=original(p59,'cluster',470);w,qq=words(p59,p43,p61,'dev3-cluster470');Q=next(q for q in qq if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');qr={v:i for i,v in enumerate(Q)}
 joint=w[:38]+tuple(sorted(w[38:],key=qr.__getitem__));L=Q[:24]+joint[24:33];assert len(L)==33 and set(L)==set(Q[:33]);C,T,E,*_=evaluate(g,Q);B=g[2]
 si=g[0];S,R=g[7:9];x0,x1=si[275-1],si[374-1];res=[]
 for op in ('insert','swap'):
  cnt=collections.Counter();vv=[];maxwin=None;minwin=None
  for j in range(33,len(w)):
   right=list(Q[33:]);i=j-33
   if op=='insert':right.insert(0,right.pop(i))
   else:right[0],right[i]=right[i],right[0]
   b=Q[:33]+tuple(right);t=L+tuple(right);p=evaluate(g,b);h=evaluate(g,t);y=si[right[0]-1]
   d=(h[0]-p[0],h[1]-p[1],h[2]-p[2]);expect=632719802,7573+int(S[x1,y])-int(S[x0,y]),183+int(R[x1,y])-int(R[x0,y]);assert d==expect and p[3:5]==h[3:5]
   if p[3] or p[4]:cnt['reject-structure']+=1;continue
   if p[5]or h[5]:cnt['reject-either-budget']+=1;continue
   cnt['true']+=1;sg=certified(h[1],h[2],h[0],p[1],p[2],p[0],B);cnt['win'if sg>0 else'equal'if sg==0 else'lose']+=1
   if d[1]<=0 and d[2]>=0:assert sg<0;cnt['pareto-triple-loses']+=1
   if sg>0:
    cnt['benefit-when-right-originally-lower']+=int(certified(p[1],p[2],p[0],T,E,C,B)<0)
    cnt['whole-joint-above-Q']+=int(certified(h[1],h[2],h[0],T,E,C,B)>0)
   rr=h[-1]-p[-1];ee=(rr,right[0],j+1,d,p[-1],h[-1]);vv.append((right[0],sg));maxwin=ee if maxwin is None or ee>maxwin else maxwin;minwin=ee if minwin is None or ee<minwin else minwin
  print(op,'original suffix first options',len(w)-33,'certified counts',dict(cnt),'best/worst relative left delta',maxwin,minwin)
  res.append(dict(vv))
 common=set(res[0])&set(res[1]);print('same front labels true under both right constructions; conditional sign differs',len(common),sum(res[0][j]!=res[1][j]for j in common))
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T643_boundary_strengths.py

<!-- EXACT_SOURCE {"name":"verify_T643_boundary_strengths.py","bytes":2409,"sha256":"02ab425180c1c02004c422b1666c84a82468341a2ce252ffc55e32d4a4943879"} -->
~~~~python
"""All 437 possible successor labels after the same 33-job prefix set of one R/cluster470 record.
Proves score direction independent of *all later* suffix order when elementary original gain bounds suffice; feasibility/budget separated."""
import sys,collections,math
import numpy as np
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T629_true_single_swap_panel import certified
def run(p59,p43,p61):
 g,w=original(p59,'cluster',470);w,qq=words(p59,p43,p61,'dev3-cluster470');Q=next(q for q in qq if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');B=g[2];ix=g[0];S,R=g[7],g[8]
 K=632719802;pre=[int(ix[t-1])for t in Q[:33]];F=[int(ix[t-1])for t in Q[33:]];row=S[np.ix_(F,F)].copy();safeMin=row.copy();np.fill_diagonal(safeMin,100001);safeMax=row.copy();np.fill_diagonal(safeMax,-1)
 cMin=safeMin.min(axis=0);cMax=safeMax.max(axis=0);rMin=safeMin.min(axis=1);rMax=safeMax.max(axis=1)
 Lout=int(rMin.sum()-rMin.max());Uout=int(rMax.sum()-rMax.min());base=int(g[6].sum())+sum(int(S[a,b])for a,b in zip(pre,pre[1:]))
 allcnt=collections.Counter();possible=collections.Counter();witness={};amb=[];setpre=set(pre);x0=int(ix[275-1]);x1=int(ix[374-1]);stat=[]
 for i,job in enumerate(Q[33:]):
  y=F[i];Lo=base+int(S[x0,y])+max(Lout,int(cMin.sum()-cMin[i]));Hi=base+int(S[x0,y])+min(Uout,int(cMax.sum()-cMax[i]));ds=7573+int(S[x1,y])-int(S[x0,y]);dr=183+int(R[x1,y])-int(R[x0,y])
  a=certified(Lo+ds,dr,K,Lo,0,0,B);b=certified(Hi+ds,dr,K,Hi,0,0,B);cls='win-all'if a==b==1 else'lose-all'if a==b==-1 else'unresolved'
  allcnt[cls]+=1;ready=g[9][y,0]<=33<=g[9][y,1]and all(x in setpre for x,z in g[10]if z==y)
  if ready:possible[cls]+=1
  if cls=='unresolved':amb.append((job,bool(ready),a,b))
  if job in (444,354,306):witness[job]=(ds,dr,Lo,Hi,a,b,cls,bool(ready))
  stat.append((job,ds,dr,Lo,Hi,cls,bool(ready)))
 print('any native first label',dict(allcnt),'immediately possible by real direct DAG and slot34 window',dict(possible),'witnesses',witness,'marginal labels',amb)
 assert dict(allcnt)=={'lose-all':232,'unresolved':93,'win-all':112} and dict(possible)=={'lose-all':71,'unresolved':23,'win-all':28}
 assert witness[444][4:7]==(-1,-1,'lose-all') and witness[354][4:7]==(1,1,'win-all')
 return stat
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T644_exact_full_line_valley.py

<!-- EXACT_SOURCE {"name":"verify_T644_exact_full_line_valley.py","bytes":2609,"sha256":"470a9d2c36fc380c9e63296941652f0cf1d05e02ae91b038f0d3264267b8f2fa"} -->
~~~~python
"""Exhaustive small n and full named n=500 prefix-path certificates for one explicit bidirectional-line scoring family.
All p=q=L0=1, O=0, B=n, all task quality/risk zero, unrestricted windows, no DAG.
1000 * edge reward F forward, F+e backward, zero for every other edge (F,e integers milliunits)."""
import itertools,math,collections
def arcs(w):
 z=(0,*w);return dict(zip(z,(*w,0)))
def classify(w):
 n=len(w);old=tuple(range(1,n+1));s0=arcs(old);sx=arcs(w);d=sum(sx[t]!=s0[t]for t in s0);f=sum(j==i+1 for i,j in zip(w,w[1:]));r=sum(j+1==i for i,j in zip(w,w[1:]));bad=n-1-f-r;ends=int(w[0]!=1)+int(w[-1]!=n)
 assert d==r+bad+ends;return d,r,bad,ends
def exhaustive(n,F,e):
 G=collections.defaultdict(lambda:-10**30);pos=[];q=tuple(range(n,0,-1));P=q[::-1];seen=0
 for w in itertools.permutations(P):
  if w==P:continue
  d,r,b,s=classify(w);delta=e*r-F*b;seen+=1
  if w!=q:assert b>=1 and d>=r+2
  if delta>0:pos.append((d,w))
  G[d]=max(G[d],delta)
 for h in range(3,n+1):
  assert max(x for d,x in G.items()if d<=h)==(h-2)*e-F
 assert min(k for k,w in pos)==min(n+1,F//e+3)
 if (n-2)*e<F:assert [(n+1,q)]==pos
 return seen
def path(n,F,e,h):
 P=tuple(range(1,n+1));Q=P[::-1];vs=[P]
 def A(j):return tuple(range(j,0,-1))+tuple(range(j+1,n+1))
 if h==n+1:vs.append(Q)
 else:vs.extend(A(j)for j in range(h-1,n+1))
 vals=[]
 for i,w in enumerate(vs):
  d,r,b,e0=classify(w);delta=r*e-b*F;vals.append(delta)
  if i:
   a0,a1=arcs(vs[i-1]),arcs(w);assert sum(a0[v]!=a1[v]for v in a0)<=h
 assert min(vals)==(0 if h==n+1 else min(0,(h-2)*e-F))and vals[-1]==(n-1)*e
 return min(vals),vals[-1]
def run():
 for n in range(3,9):
  seen=0
  for F,e in ((90000,100),(60000,30000),(40000,30000),(50000,50000)):
   seen+=exhaustive(n,F,e)
   for h in range(3,n+2):path(n,F,e,h)
  print('n',n,'exhaustive nonroot words across four depth scales',seen)
 n=500;F=99800;e=200
 for h in (3,4,17,100,250,499,500,501):
  lo,r=path(n,F,e,h);print('n500 cap',h,'native milli minimum',lo,'global gain',r,'raw valley cost',-lo/1000/(n-1)*math.exp(-1))
 # Grid sharpness at n500: largest score using an unknown edge is realizable by a rotation of the reversed chain.
 x=tuple(range(250,0,-1))+tuple(range(500,250,-1));d,r,b,u=classify(x);assert r==498 and b==1
 assert 498*100000<499*99800 and 498*100000>499*99799
 # The calibrated sharp min support also recovers a useful contrast with the much wider 94/100 gap.
 assert min(501,94000//6000+3)==18
 print('n500 unique better word all 501 old successors changed; max nonteacher reward 49800000 < old 49800200, nearest lower grid reverses inequality')
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T645_same_endpoint_future_flip.py

<!-- EXACT_SOURCE {"name":"verify_T645_same_endpoint_future_flip.py","bytes":3479,"sha256":"82d1682789b68ad0bcd780a4308f94d8c5f049244fe69c720da2e5b58c45e57f"} -->
~~~~python
"""Same 33-prefix inventories and SAME first suffix label. Does the distant true quality denominator alone ever reverse the preference?
Only predeclared R/cluster470 old teacher. Fix actual suffix ordinals; compare one or simple separated swaps starting at/after old slot 101. No contest solver."""
import sys,collections
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def run(a,b,c):
 g,w=original(a,'cluster',470);w,qq=words(a,b,c,'dev3-cluster470');Q=next(q for q in qq if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');qr={x:i for i,x in enumerate(Q)};joint=w[:38]+tuple(sorted(w[38:],key=qr.__getitem__));L=Q[:24]+joint[24:33];n=len(Q);ix,L0,B,o,p,q,qs,S,R,W,edges,gin=g
 total=exists=ctone=ctmany=0;found={};allone=[];best=None
 for op in ('insert','swap'):
  for sj in range(33,n):
   rt=list(Q[33:]);j=sj-33
   if op=='insert':rt.insert(0,rt.pop(j))
   else:rt[0],rt[j]=rt[j],rt[0]
   z=Q[:33]+tuple(rt);h=L+tuple(rt);Z=evaluate(g,z);H=evaluate(g,h);y=rt[0]
   if Z[3:6]!=(0,0,0)or H[3:6]!=(0,0,0):continue
   total+=1;C,T,E=Z[:3];K,ds,dr=H[0]-C,H[1]-T,H[2]-E;assert K==632719802;sig=lambda t:certified(t+ds,dr,K,t,0,0,B);sg=sig(T);v=[int(ix[u-1])for u in z];moves=[];hit=False
   for i in range(100,n-1):
    x,y0=v[i:i+2]
    if W[x,1]<i+1 or W[y0,0]>i or (x,y0)in edges:continue
    right=v[i+2]if i+2<n else None;u=v[i-1]
    def dd(F):return int(F[u,y0]+F[y0,x]-F[u,x]-F[x,y0])+(int(F[x,right]-F[y0,right])if right is not None else 0)
    dt,de=dd(S),dd(R);dc=int(o[y0]*p[x]-o[x]*p[y0])
    if C+dc+K>B:continue
    moves.append((dt,i,dc,de))
    if sig(T+dt)!=sg:
     allone.append((op,sj+1,y,i+1,sg,sig(T+dt)));ctone+=1;hit=True
   for phase in range(3):
    group=[z for z in moves if z[1]%3==phase]
    for label,order in [(-1,sorted((z for z in group if z[0]<0))),(1,sorted((z for z in group if z[0]>0),reverse=True))]:
     dt=de=dc=0;rp=[]
     for mv in order:
      dt+=mv[0];rp.append(mv[1]);dc+=mv[2];de+=mv[3]
      if C+dc+K>B:continue
      if sig(T+dt)==sg:continue
      ctMany=1;ctmany+=1;hit=True
      ny=list(z);nh=list(h)
      for i in rp:ny[i],ny[i+1]=ny[i+1],ny[i];nh[i],nh[i+1]=nh[i+1],nh[i]
      z2=evaluate(g,ny);h2=evaluate(g,nh);assert z2[:6]==(C+dc,T+dt,E+de,0,0,0)and h2[:6]==(C+dc+K,T+dt+ds,E+de+dr,0,0,0)
      assert certified(H[1],H[2],H[0],Z[1],Z[2],Z[0],B)==sg and certified(h2[1],h2[2],h2[0],z2[1],z2[2],z2[0],B)==sig(T+dt)
      entry=(len(rp),op,sj+1,y,phase,label,tuple(i+1 for i in sorted(rp)),sg,sig(T+dt),Z[:3],H[:3],z2[:3],h2[:3],(Z[-1],H[-1],z2[-1],h2[-1]),(ds,dr,K))
      if best is None or entry<best:best=entry
      xkey=(op,y)
      if xkey not in found or entry<found[xkey]:found[xkey]=entry
      break
   exists+=int(hit)
 print('valid contexts',total,'any true sign-reversible within stated perturbations',exists,'single adjacent physical witnesses',ctone,'multi profiles',ctmany,'events by distinct before-suffix',len(found),'best witness',best,'one',allone[:10],flush=True)
 assert (total,exists,ctone,ctmany)==(154,1,15,3) and best[3]==141 and best[0]==1
 assert certified(60529164+14085,96,632719802,60529164,0,0,B)>0 and certified(60529165+14085,96,632719802,60529165,0,0,B)<0
 return best,found
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T646_cluster_all_threecuts.py

<!-- EXACT_SOURCE {"name":"verify_T646_cluster_all_threecuts.py","bytes":2756,"sha256":"e7e916e81e8688dd8c4840fe9ed5d17e27873358518677b1089192781aacbac5"} -->
~~~~python
"""All genuine 3-cut rewirings of the one strong Q used by the real T641 blind positive, with the actual directed DAG, individual windows and integer budget.
Not a contest solver or repeated new optimizer. Sanity sample physically rescores accepted and rejected complete words."""
import numpy as np,sys,collections,math
from verify_T631_free_threecut_certificate import original,tables,trueword
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def go(fs):
 g,w=original(fs[0],'cluster',470);w,qs=words(*fs,'dev3-cluster470');q=next(q for q in qs if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88')
 n=len(q);g0=list(q);ix=g[0];P=np.array([int(ix[t-1])for t in q]);idx=np.argsort(P);B=g[2];C,T,E,*zz=evaluate(g,q);o,p,S,R=tables(g,q);L=np.arange(n)-g[9][P,0];U=g[9][P,1]-np.arange(n)
 lm=np.zeros((n+1,n+1),dtype=int);um=lm.copy()
 for i in range(n):
  lm[i,i+1:]=np.minimum.accumulate(L[i:]);um[i,i+1:]=np.minimum.accumulate(U[i:])
 mat=np.zeros((n,n),dtype=int)
 for a,b in g[10]:mat[idx[a],idx[b]]=1
 pre=np.zeros((n+1,n+1),dtype=int);pre[1:,1:]=mat.cumsum(0).cumsum(1);count=collections.Counter();positive=[];best=None;records=[]
 for b in range(1,n):
  a=np.arange(b)[:,None];c=np.arange(b+1,n+1)[None,:];wok=(um[a,b]>=c-b)&(lm[b,c]>=b-a)
  dct=pre[b,c]-pre[a,c]-pre[b,b]+pre[a,b];ok=wok&(dct==0)
  dc=(o[c]-o[b])*(p[b]-p[a])-(o[b]-o[a])*(p[c]-p[b]);true=ok&(dc+C<=B)
  def ds(F):return F[a,b]+F[c,a]+F[b,c]-F[a,a]-F[b,b]-F[c,c]
  dt,de=ds(S),ds(R);count.update(all=int(true.size),win=int(wok.sum()),dag=int((dct==0).sum()),both=int(ok.sum()),true=int(true.sum()))
  aa,kk=np.nonzero(true);dc1=dc[aa,kk];dt1=dt[aa,kk];de1=de[aa,kk];hh=500000*B*dt1.astype(object)-(500000*dc1.astype(object)+B*de1.astype(object))*T
  for z in np.flatnonzero(hh>=0):
   i,j,k=int(aa[z]),b,b+1+int(kk[z]);d,t,r=map(int,(dc1[z],dt1[z],de1[z]));s=certified(T+t,E+r,C+d,T,E,C,B);count['maybe']+=1;count['rise'if s>0 else'eq'if s==0 else'not']+=1
   if s>0:
    u=trueword(g0,i,j,k);v=evaluate(g,u);assert v[:6]==(C+d,T+t,E+r,0,0,0)
    positive.append((v[-1]-zz[-1],(i,j,k),(d,t,r),sha(u)))
  if b in (1,2,24,33,38,57,90,126,197,333,400,468,469):
   for ai,ci in {(0,0),(b-1,n-b-1),(b//2,(n-b)//2)}:
    y=int(ai);z=int(ci);k=b+1+z;out=trueword(g0,y,b,k);val=evaluate(g,out);assert val[:3]==(C+dc[y,z],T+dt[y,z],E+de[y,z])and (val[3]==0)==(dct[y,z]==0)and(val[4]==0)==bool(wok[y,z])and(val[5]==0)==bool(dc[y,z]+C<=B)
 print('Q true threecut',dict(count),'positive first 10',sorted(positive,reverse=True)[:10]);return count,positive
if __name__=='__main__':go(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T647_cluster_all_fourcuts.py

<!-- EXACT_SOURCE {"name":"verify_T647_cluster_all_fourcuts.py","bytes":4034,"sha256":"8fe39d6c352d66609eceaf0b326348ed083d85d929d2fadbb47c0a83dda7e5c4"} -->
~~~~python
"""Complete static four-cut audit of ONE named R/cluster470 Q (T641), not contest solver.
All unequal lengths, true individual windows/DAG and whole-order budget. Exact d range for fixed a,b,c."""
import numpy as np,sys,collections,math
from verify_T631_free_threecut_certificate import original,tables
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
from verify_T632_free_fourcut_invoice import exchanged
def go(fs):
 g,w=original(fs[0],'cluster',470);_,qs=words(*fs,'dev3-cluster470');q=next(q for q in qs if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');Q=list(q)
 n=len(q);P=np.array([int(g[0][z-1])for z in q]);pos=np.argsort(P);C,T,E,*zz=evaluate(g,q);B=g[2];o,p,S0,R0=tables(g,q);D=lambda f:f+f.T-np.diag(f)[:,None]-np.diag(f)[None,:];S,R=D(S0),D(R0);L=np.arange(n)-g[9][P,0];U=g[9][P,1]-np.arange(n)
 um=np.zeros((n+1,n+1),dtype=np.int64);lm=um.copy()
 for i in range(n):um[i,i+1:]=np.minimum.accumulate(U[i:]);lm[i,i+1:]=np.minimum.accumulate(L[i:])
 M=np.zeros((n,n),dtype=bool)
 for i,j in g[10]:M[pos[i],pos[j]]=True
 pre=np.zeros((n+1,n+1),dtype=int);pre[1:,1:]=M.cumsum(0).cumsum(1);out=collections.Counter();high=[];best=None
 for c in range(2,n):
  a=np.arange(c-1)[:,None];b=np.arange(1,c)[None,:];tri=a<b
  perTail=np.where(M[:c,c:],np.arange(c,n)[None,:],n).min(axis=1);future=np.minimum.accumulate(perTail[::-1])[::-1][:-1,None]
  clow=np.minimum.accumulate(L[c:]);maxRight=(c+np.searchsorted(-clow,-(c-a[:,0]),side='right'))[:,None]
  noM=(pre[b,c]-pre[a,c]-pre[b,b]+pre[a,b])==0
  lo=np.maximum(c+1,c+b-a-lm[b,c]);hw=np.minimum(np.minimum(b+um[a,b],c+b-a+um[b,c]),maxRight)
  hi=np.minimum(hw,future);umask=tri&noM&(hi>=lo);ii,jj=np.nonzero(umask);aa=a[:,0][ii];bb=b[0][jj]
  vals=hi[ii,jj]-lo[ii,jj]+1;out['all']+=sum(int(c-a0-1)*(n-c)for a0 in range(c-1));out['window']+=int(np.where(tri,np.maximum(hw-lo+1,0),0).sum());out['dag']+=int(np.where(tri&noM,np.maximum(future-c,0),0).sum())
  if not len(ii):continue
  groups=np.repeat(np.arange(len(ii)),vals);dd=lo[ii,jj][groups]+np.arange(len(groups))-np.repeat(np.r_[0,np.cumsum(vals)[:-1]],vals);aa=aa[groups];bb=bb[groups];out['both']+=len(dd)
  dC=(p[c]-p[aa])*(o[dd]-o[bb])-(o[c]-o[aa])*(p[dd]-p[bb]);ok=C+dC<=B;out['true']+=int(ok.sum())
  vv=np.flatnonzero(ok);a0,b0,d0=aa[vv],bb[vv],dd[vv];dc=dC[vv];dt=S[a0,c]+S[b0,d0];de=R[a0,c]+R[b0,d0]
  h=500000*B*dt.astype(object)-(500000*dc.astype(object)+B*de.astype(object))*T
  for k in np.flatnonzero(h>=0):
   cuts=int(a0[k]),int(b0[k]),c,int(d0[k]);z,t,e=map(int,(dc[k],dt[k],de[k]));s=certified(T+t,E+e,C+z,T,E,C,B);out['maybe']+=1;out['rise'if s>0 else'eq'if s==0 else'not']+=1
   if s>0:
    u=exchanged(Q,*cuts);v=evaluate(g,u);assert v[:6]==(C+z,T+t,E+e,0,0,0);high.append((v[-1]-zz[-1],cuts,(z,t,e),sha(u)))
  if c in (2,7,35,67,143,281,370,468,469):
   for k in set([0,len(dd)-1,*range(0,len(dd),max(1,len(dd)//4))]):
    u=exchanged(Q,int(aa[k]),int(bb[k]),c,int(dd[k]));v=evaluate(g,u);assert v[3:6]==(0,0,int(C+dC[k]>B)) and v[0]==C+dC[k]
 # Fully independent structural test for 800 deterministic arbitrary cuts + 500 short ones.
 rng=np.random.default_rng(617031);replays=0
 for k in range(1300):
  if k<800:a,b,c,d=sorted(map(int,rng.choice(n+1,4,replace=False)))
  else:
   aa=int(rng.integers(0,n-11));a,b,c,d=sorted(map(int,rng.choice(np.arange(aa,aa+12),4,replace=False)))
  da=(pre[b,d]-pre[a,d]-pre[b,b]+pre[a,b])+(pre[c,d]-pre[b,d]-pre[c,c]+pre[b,c]);shift=(d-c)-(b-a);wv=um[a,b]>=d-b and lm[c,d]>=c-a and -lm[b,c]<=shift<=um[b,c]
  u=exchanged(Q,a,b,c,d);val=evaluate(g,u);assert (val[3]==0)==(da==0) and(val[4]==0)==bool(wv);replays+=1
 assert out['all']==math.comb(n+1,4);print('Q all physical fourcuts',dict(out),'13e2 independent whole permutations',replays,'positive top ten',sorted(high,reverse=True)[:10],flush=True);return out,high
if __name__=='__main__':go(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T648_cluster_fivecut_hull18.py

<!-- EXACT_SOURCE {"name":"verify_T648_cluster_fivecut_hull18.py","bytes":3713,"sha256":"f70d2ad3ebb45c22112f80ea42f538cb0210f1f868445d631898da79c45a5fc3"} -->
~~~~python
"""All eight relative four-block orders when exactly five old successor arcs change, hull ≤18, on the one named R/cluster470 Q.
Strict finite scope; includes unequal blocks and both real endpoints. Does not claim to cover wider fivecuts."""
import sys,itertools,collections,math
import numpy as np
from verify_T631_free_threecut_certificate import original,tables
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def go(fs,limit=18):
 g,w=original(fs[0],'cluster',470);_,qs=words(*fs,'dev3-cluster470');q=next(q for q in qs if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');n=len(q);P=np.array([int(g[0][z-1])for z in q]);rank=np.argsort(P);B=g[2];C,T,E,*raw=evaluate(g,q);o,p,S,R=tables(g,q);l=np.arange(n)-g[9][P,0];u=g[9][P,1]-np.arange(n)
 lo=np.zeros((n+1,n+1),dtype=int);hi=lo.copy()
 for j in range(n):lo[j,j+1:]=np.minimum.accumulate(l[j:]);hi[j,j+1:]=np.minimum.accumulate(u[j:])
 mat=np.zeros((n,n),dtype=np.int32)
 for a,b in g[10]:mat[rank[a],rank[b]]=1
 pre=np.zeros((n+1,n+1),dtype=np.int32);pre[1:,1:]=mat.cumsum(0).cumsum(1)
 perm=[x for x in itertools.permutations(range(4))if all(v!=u+1 for u,v in zip((-1,*x),(*x,4)))];assert len(perm)==8
 ct=collections.Counter();best=[];by=collections.Counter();direct=0
 for h in range(4,limit+1):
  trip=np.array(list(itertools.combinations(range(1,h),3)),dtype=np.int32).T;starts=np.arange(n-h+1)[:,None]
  steps=[np.zeros((1,trip.shape[1]),dtype=np.int32),*[t[None,:]for t in trip],np.zeros((1,trip.shape[1]),dtype=np.int32)+h];x=[starts+j for j in steps];length=[steps[i+1]-steps[i]for i in range(4)]
  sl=[lo[x[i],x[i+1]]for i in range(4)];sh=[hi[x[i],x[i+1]]for i in range(4)]
  D={(i,j):pre[x[i+1],x[j+1]]-pre[x[i],x[j+1]]-pre[x[i+1],x[j]]+pre[x[i],x[j]]for i,j in itertools.combinations(range(4),2)}
  for sigma in perm:
   target=0;ok=np.ones(x[0].shape,dtype=bool);invs=[]
   for k in sigma:
    shift=target-steps[k];ok&=(shift>=-sl[k])&(shift<=sh[k]);target=target+length[k]
   for i,j in D:
    if sigma.index(i)>sigma.index(j):ok&=(D[i,j]==0);invs.append((i,j))
   aa,bb=np.nonzero(ok);cuts=[y[aa,bb]for y in x];ct['all']+=int(ok.size);ct['structure']+=len(aa)
   if not len(aa):continue
   O=[o[cuts[i+1]]-o[cuts[i]]for i in range(4)];V=[p[cuts[i+1]]-p[cuts[i]]for i in range(4)];dc=sum(O[j]*V[i]-O[i]*V[j]for i,j in invs);valid=C+dc<=B;ct['legal']+=int(valid.sum())
   before=[0]+[v+1 for v in sigma];after=[*sigma,4]
   def seam(F):return sum(F[cuts[a],cuts[b]]-F[cuts[a],cuts[a]]for a,b in zip(before,after))
   dt=seam(S);de=seam(R);vv=np.flatnonzero(valid);hh=500000*B*dt[vv].astype(object)-(500000*dc[vv].astype(object)+B*de[vv].astype(object))*T
   for k in vv[hh>=0]:
    s=certified(T+int(dt[k]),E+int(de[k]),C+int(dc[k]),T,E,C,B);ct['maybe']+=1;ct['pos'if s>0 else'eq'if s==0 else'neg']+=1
    if s>0:
     t=[int(y[k])for y in cuts];v=q[:t[0]]+sum((q[t[i]:t[i+1]]for i in sigma),())+q[t[-1]:];rr=evaluate(g,v);assert rr[:6]==(C+dc[k],T+dt[k],E+de[k],0,0,0);best.append((rr[-1]-raw[-1],h,t,sigma,sha(v)));by[h]+=1
   if h in (4,7,11,15,18)and len(vv):
    k=vv[len(vv)//2];t=[int(y[k])for y in cuts];v=q[:t[0]]+sum((q[t[i]:t[i+1]]for i in sigma),())+q[t[-1]:];rr=evaluate(g,v);assert rr[:6]==(C+dc[k],T+dt[k],E+de[k],0,0,0);direct+=1
 assert ct['all']==sum((n-h+1)*math.comb(h-1,3)*8 for h in range(4,limit+1))
 print('max hull',limit,'all eight true fivecut geometries',dict(ct),'physical crosschecks',direct,'wins by hull',dict(by),'top',sorted(best,reverse=True)[:8]);return ct,best
if __name__=='__main__':go(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T649_cluster_sixcut_hull18.py

<!-- EXACT_SOURCE {"name":"verify_T649_cluster_sixcut_hull18.py","bytes":4084,"sha256":"aecd631f32ba8137eb2e6ce97e69146f8e855a41489c2cbeaa86df5cb3559b6b"} -->
~~~~python
"""All relative five-block orders when exactly six old successor arcs change, hull ≤18, on the one named R/cluster470 Q.
Strict finite scope; includes unequal blocks and both real endpoints. Does not claim to cover wider fivecuts."""
import sys,itertools,collections,math
import numpy as np
from verify_T631_free_threecut_certificate import original,tables
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def go(fs,limit=18,kblocks=5):
 g,w=original(fs[0],'cluster',470);_,qs=words(*fs,'dev3-cluster470');q=next(q for q in qs if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');n=len(q);P=np.array([int(g[0][z-1])for z in q]);rank=np.argsort(P);B=g[2];C,T,E,*raw=evaluate(g,q);o,p,S,R=tables(g,q);l=np.arange(n)-g[9][P,0];u=g[9][P,1]-np.arange(n)
 lo=np.zeros((n+1,n+1),dtype=int);hi=lo.copy()
 for j in range(n):lo[j,j+1:]=np.minimum.accumulate(l[j:]);hi[j,j+1:]=np.minimum.accumulate(u[j:])
 mat=np.zeros((n,n),dtype=np.int32)
 for a,b in g[10]:mat[rank[a],rank[b]]=1
 pre=np.zeros((n+1,n+1),dtype=np.int32);pre[1:,1:]=mat.cumsum(0).cumsum(1)
 m=kblocks;assert m in (4,5);perm=[x for x in itertools.permutations(range(m))if all(v!=u+1 for u,v in zip((-1,*x),(*x,m)))];assert len(perm) in (8,36)
 ct=collections.Counter();best=[];by=collections.Counter();direct=0
 for h in range(m,limit+1):
  trip=np.array(list(itertools.combinations(range(1,h),m-1)),dtype=np.int32).T;starts=np.arange(n-h+1)[:,None]
  steps=[np.zeros((1,trip.shape[1]),dtype=np.int32),*[t[None,:]for t in trip],np.zeros((1,trip.shape[1]),dtype=np.int32)+h];x=[starts+j for j in steps];length=[steps[i+1]-steps[i]for i in range(m)]
  sl=[lo[x[i],x[i+1]]for i in range(m)];sh=[hi[x[i],x[i+1]]for i in range(m)]
  D={(i,j):pre[x[i+1],x[j+1]]-pre[x[i],x[j+1]]-pre[x[i+1],x[j]]+pre[x[i],x[j]]for i,j in itertools.combinations(range(m),2)}
  for sigma in perm:
   target=0;ok=np.ones(x[0].shape,dtype=bool);invs=[]
   for k in sigma:
    shift=target-steps[k];ok&=(shift>=-sl[k])&(shift<=sh[k]);target=target+length[k]
   for i,j in D:
    if sigma.index(i)>sigma.index(j):ok&=(D[i,j]==0);invs.append((i,j))
   aa,bb=np.nonzero(ok);cuts=[y[aa,bb]for y in x];ct['all']+=int(ok.size);ct['structure']+=len(aa)
   if not len(aa):continue
   O=[o[cuts[i+1]]-o[cuts[i]]for i in range(m)];V=[p[cuts[i+1]]-p[cuts[i]]for i in range(m)];dc=sum(O[j]*V[i]-O[i]*V[j]for i,j in invs);valid=C+dc<=B;ct['legal']+=int(valid.sum())
   before=[0]+[v+1 for v in sigma];after=[*sigma,m]
   def seam(F):return sum(F[cuts[a],cuts[b]]-F[cuts[a],cuts[a]]for a,b in zip(before,after))
   dt=seam(S);de=seam(R);vv=np.flatnonzero(valid);J=500000*dt[vv]-T*de[vv];scale=1<<19;mult=(B*scale)//(500000*T)
   assert not len(vv) or max(int(np.max(np.abs(J)))*(mult+1),int(np.max(np.abs(dc[vv])))*scale)<(1<<63)
   # Integer upper interval for B/(500000T), without writing its large exact products into int64.
   keep=vv[J*np.where(J>=0,mult+1,mult)>=dc[vv]*scale]
   for k in keep:
    if (500000*int(dt[k])-T*int(de[k]))*B-500000*T*int(dc[k])<0:continue
    s=certified(T+int(dt[k]),E+int(de[k]),C+int(dc[k]),T,E,C,B);ct['maybe']+=1;ct['pos'if s>0 else'eq'if s==0 else'neg']+=1
    if s>0:
     t=[int(y[k])for y in cuts];v=q[:t[0]]+sum((q[t[i]:t[i+1]]for i in sigma),())+q[t[-1]:];rr=evaluate(g,v);assert rr[:6]==(C+dc[k],T+dt[k],E+de[k],0,0,0);best.append((rr[-1]-raw[-1],h,t,sigma,sha(v)));by[h]+=1
   if h in (4,7,11,15,18)and len(vv):
    k=vv[len(vv)//2];t=[int(y[k])for y in cuts];v=q[:t[0]]+sum((q[t[i]:t[i+1]]for i in sigma),())+q[t[-1]:];rr=evaluate(g,v);assert rr[:6]==(C+dc[k],T+dt[k],E+de[k],0,0,0);direct+=1
 assert ct['all']==sum((n-h+1)*math.comb(h-1,m-1)*len(perm) for h in range(m,limit+1))
 print('max hull',limit,'physical orders per cut set',len(perm),'total geometries',dict(ct),'physical crosschecks',direct,'wins by hull',dict(by),'top',sorted(best,reverse=True)[:8]);return ct,best
if __name__=='__main__':go(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T650_context_edge_robustness.py

<!-- EXACT_SOURCE {"name":"verify_T650_context_edge_robustness.py","bytes":2979,"sha256":"4c86791ea28ffb3acc53cadeb6d18c0dddbf765ad0d03034a097b6523f08cffc"} -->
~~~~python
"""One edge absent from Q and BOTH singleton controls of T641, but present in multiple other archived donors, including all four literal prefix sources: exact milli-grid flip thresholds, all other entries fixed.
Small four-task sharp counterexample with both singleton patches strictly Pareto-dominated. Original budget/format used."""
import sys,math,itertools,json,collections
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T537_sibling_components import evaluate
from verify_T629_true_single_swap_panel import certified
def actual(fs):
 g,w=original(fs[0],'cluster',470);w,qq=words(*fs,'dev3-cluster470');q=next(q for q in qq if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');qr={v:i for i,v in enumerate(q)};j=w[:38]+tuple(sorted(w[38:],key=qr.__getitem__));L=q[:24]+j[24:33]+q[33:];R=q[:33]+j[33:41]+q[41:];edge=(374,354)
 assert [edge in set(zip(t,t[1:]))for t in (q,L,R,j)]==[False,False,False,True]
 p=evaluate(g,q);y=evaluate(g,j);B=g[2];oldS=int(g[7][g[0][374-1],g[0][354-1]]);oldR=int(g[8][g[0][374-1],g[0][354-1]]);assert(oldS,oldR)==(36368,558)
 def sg(s,r):return certified(y[1]+s-oldS,y[2]+r-oldR,y[0],p[1],p[2],p[0],B)
 edges=[]
 for r in range(1001):
  lo=-1;hi=100001
  while hi-lo>1:
   u=(lo+hi)//2
   if sg(u,r)>0:hi=u
   else:lo=u
  if hi<=100000:assert sg(hi,r)>0
  if hi>0:assert sg(hi-1,r)<0
  edges.append(hi)
 wins=sum(100001-k for k in edges);assert all(a<=b for a,b in zip(edges,edges[1:]))
 # fixed actual S, find exact risk threshold and fixed actual R smallest S.
 ry=max(r for r in range(1001)if sg(oldS,r)>0);sm=edges[oldR];print('edge',edge,'grid native',oldS,oldR,'fixed true S: max R still wins',ry,'smallest worsening risk raising flips',ry-oldR+1,'fixed true R: minimum S needed to win',sm,'smallest lowering quality flips',oldS-sm+1,'positive grid assignments',wins,'/',100001*1001,'minS for risks0/555/558/561/1000',[(r,edges[r])for r in (0,555,558,561,1000)])
 return edges,wins
def tiny():
 # Four true labels, two slot-pairs. Unit task prices, output (0,1,0,1), Q_i=1, B=100; all four true costs under the cap.
 n=4;P=(1,2,3,4);O=[0,1,0,1];B=100
 S={(2,3):50000,(1,3):0,(2,4):0,(1,4):100000};R={(2,3):500,(1,3):1000,(2,4):1000,(1,4):0}
 def bill(w):
  c=l=0
  for u in w:c+=1+l+O[u-1];l+=O[u-1]
  t=4000+sum(S.get((a,b),0)for a,b in zip(w,w[1:]));e=sum(R.get((a,b),0)for a,b in zip(w,w[1:]));score=100*t/304000*math.exp(-c/B-e/500000);return c,t,e,score
 ws=[(1,2,3,4),(2,1,3,4),(1,2,4,3),(2,1,4,3)];v=[bill(y)for y in ws];c0,t0,e0,_=v[0]
 for z in v[1:3]:assert z[0]>c0 and z[1]<t0 and z[2]>e0 and certified(z[1],z[2],z[0],t0,e0,c0,B)<0
 assert all(z[0]<=B for z in v) and certified(v[3][1],v[3][2],v[3][0],t0,e0,c0,B)>0
 print('four task true words and (C,T,E,raw)',list(zip(ws,v)),'joint vs P',v[3][-1]-v[0][-1])
if __name__=='__main__':actual(sys.argv[1:4]);tiny()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T651_free_anchor_panel.py

<!-- EXACT_SOURCE {"name":"verify_T651_free_anchor_panel.py","bytes":1633,"sha256":"fb04d6ef3224011a51cc50b6d8d454106da4fbc48ba5f643022e92b9f0ac09c3"} -->
~~~~python
"""Finite direction test for THE SAME five R/free400 archived words. Rotate which one supplies the slots; no new input or solver.
Current receiver's tasks stay in its respective intervals. All other four can donate the internal order. Compare certified maxima, not independent trials."""
import sys,collections
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words,_succ
from verify_T640_real_window_donor_tilings import donated
from verify_T638_free_touching_tilings import solve
from verify_T639_free_minimum_oracle_span import reverse
from verify_T537_sibling_components import evaluate
from verify_T641_cluster_two_losing_neighbors import sha
def run(fs,case='free',n=400,inds=None):
 g,p=original(fs[0],case,n);p,qq=words(*fs,'dev3-'+case+str(n));pool=[p,*qq];names=[('old P',),*map(tuple,qq.values())];top=max(pool,key=lambda t:evaluate(g,t)[-1]);topv=evaluate(g,top)[-1];res=[]
 for i in range(len(pool))if inds is None else inds:
  w=pool[i];qs={t:set(names[j])for j,t in enumerate(pool)if j!=i}
  tab,_=donated(*fs,case,n,True,(w,qs));ref=top;seen=set()
  for step in range(4):
   if tuple(ref)in seen:break
   seen.add(tuple(ref));y,H,b,sp=solve(tab,ref,False);r=evaluate(g,y)
   if H==0:break
   ref=y
  rev,ct=reverse(tab,ref,n);assert H==rev
  print('ANCHOR',i,sha(w),'raw',evaluate(g,w)[-1],'best true',r[-1],'delta vs old overall best',r[-1]-topv,'exact?',H==0,'new?',y not in pool,'cuts vs anchor',sum(a!=b for a,b in zip(_succ(w),_succ(y))),'shape',b,'sha',sha(y),flush=True);res.append((i,y,r,H,b))
 return res
if __name__=='__main__':run(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T652_free_novel_word_audit.py

<!-- EXACT_SOURCE {"name":"verify_T652_free_novel_word_audit.py","bytes":4464,"sha256":"63da44def36c5db04188b3856b73602924bd926df12ee1d3c41a837d76322967"} -->
~~~~python
"""Actual order equality mask, not a hash, excludes the four archived teachers as full outputs.
Frozen original free400 P only; no iteration across pool, no new solver instances."""
import sys,collections,contextlib,io
import numpy as np
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words,point,_succ
from verify_T537_sibling_components import evaluate
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T629_true_single_swap_panel import certified
def masks(w,qs):
 n=len(w);r=[np.array([{v:i for i,v in enumerate(z)}[x]for x in w])for z in qs];allx=[]
 for i,ri in enumerate(r):
  A=np.zeros((n,n+1),dtype=np.int32)
  for j,rj in enumerate(r):
   ranks=np.arange(n);inv=((ri[:,None]<ri[None,:])!=(rj[:,None]<rj[None,:]))&(ranks[:,None]<ranks[None,:]);M=np.zeros((n+1,n+1),dtype=np.int32);M[1:,1:]=inv.cumsum(0).cumsum(1)
   for a in range(n):
    b=np.arange(a+1,n+1);low=np.minimum.accumulate(rj[a:]);high=np.maximum.accumulate(rj[a:]);nd=M[b,b]-M[a,b]-M[b,a]+M[a,a];A[a,a+1:]|=((low==a)&(high==b-1)&(nd==0)).astype(np.int32)<<j
  allx.append(A)
 return allx,r
def family(fs):
 g,w=original(fs[0]);w,qd=words(*fs,'dev3-free400');qs=list(qd);n=len(w);P=np.array([int(g[0][v-1])for v in w]);mt,rank=masks(w,qs);N=np.zeros((n+1,n+1),dtype=np.int64)
 S=N.copy();R=N.copy();S[:n,:n]=g[7][P[:,None],P[None,:]];R[:n,:n]=g[8][P[:,None],P[None,:]];S,R=S.tolist(),R.tolist();col=[{}for a in w]
 for i,q in enumerate(qs):
  with contextlib.redirect_stdout(io.StringIO()):st=point(g,w,q,qd[q],True)
  v=rank[i];ind={z:k for k,z in enumerate(q)}
  for a in range(n):
   lo=hi=a;x=a-1 if a else n
   for b in range(a+1,n+1):
    j=b-1
    if v[j]<v[lo]:lo=j
    if v[j]>v[hi]:hi=j
    dc,dt,de,k=st[a,b];s=dt-S[x][lo]+S[x][a]-S[hi][b]+S[j][b];e=de-R[x][lo]+R[x][a]-R[hi][b]+R[j][b];m=int(mt[i][a,b])
    if ((a+37)*(b+43))%1019==0 or (a==0 and b==n):
     sub=tuple(sorted(w[a:b],key=ind.__getitem__));assert m==sum((1<<j)for j,p in enumerate(qs)if p[a:b]==sub)
    col[a].setdefault((b,lo,hi,dc,s,e,m),i)
 return g,w,qs,S,R,col
def solve(tab,ref,reversecheck=True):
 g,w,qs,S,R,col=tab;m=len(qs);n=len(w);B=g[2];C,T,E,*_=evaluate(g,w);cr,tr,er,*_=evaluate(g,ref);K=500000*tr;ALL=(1<<m)-1
 W=[[B*(500000*s-tr*r)for s,r in zip(xx,yy)]for xx,yy in zip(S,R)];v=[{}for _ in range(n+1)];pr=[{}for _ in range(n+1)];v[0][n,ALL]=0
 for a in range(n):
  x=a-1 if a else n;cache={}
  for (b,f,l,dc,dt,de,mc),i in col[a].items():
   if (f,mc)not in cache:
    v0={}
    for (p,m0),value in v[a].items():
     mask=m0&mc;val=value+W[p][f]-W[x][a]
     if mask not in v0 or val>v0[mask][0]:v0[mask]=(val,p,m0)
    cache[f,mc]=v0
   bl=B*(500000*dt-tr*de)-K*dc
   for mask,(t,p,m0)in cache[f,mc].items():
    val=t+bl
    if(l,mask)not in v[b]or val>v[b][l,mask]:v[b][l,mask]=val;pr[b][l,mask]=(a,p,m0,i)
 # Compare with P if P is allowed. 0 mask excludes every exact named old teacher.
 peak,last=max((t,last)for (last,mc),t in v[n].items()if mc==0);b=n;mask=0;bs=[]
 while b:
  a,last,mask,i=pr[b][last,mask];bs.append((a,b,i));b=a
 rank=[{u:i for i,u in enumerate(t)}for t in qs];y=[];shape=[]
 for a,b,i in bs[::-1]:
  z=tuple(sorted(w[a:b],key=rank[i].__getitem__));y.extend(z)
  if z!=w[a:b]:shape.append((a,b,i))
 y=tuple(y);vv=evaluate(g,y);assert y not in qs and vv[3:6]==(0,0,0);assert peak==B*(500000*(vv[1]-T)-tr*(vv[2]-E))-K*(vv[0]-C)
 H=peak-(B*(500000*(tr-T)-tr*(er-E))-K*(cr-C))
 if reversecheck:
  u=[{}for _ in range(n+1)];u[n][n,ALL]=0
  for a in range(n-1,-1,-1):
   cache={}
   for(b,f,l,dc,dt,de,mc),i in col[a].items():
    key=(b,l,mc)
    if key not in cache:
     dd={}
     for (nf,mf),t in u[b].items():
      mm=mc&mf;val=t+W[l][nf]-W[b-1][b]
      if mm not in dd or val>dd[mm]:dd[mm]=val
     cache[key]=dd
    inc=B*(500000*dt-tr*de)-K*dc
    for mm,t in cache[key].items():
     val=t+inc
     if(f,mm)not in u[a]or val>u[a][f,mm]:u[a][f,mm]=val
  assert max(t for (f,mm),t in u[0].items()if mm==0)==peak
 print('nonteacher exact order mask',sum(map(len,col)),'full donor words rejected',len(qs),'conditional states',sum(map(len,v)),'H vs ref',H,'raw',vv[-1],'vs P',vv[-1]-evaluate(g,w)[-1],'shape',shape,'sha',sha(y),flush=True)
 return y,H,shape
def run(fs):
 tab=family(fs);ref=tab[1];yy=set();out=[]
 while ref not in yy and len(yy)<5:
  yy.add(ref);y,H,s=solve(tab,ref);out.append((y,H,s))
  if H==0:break
  ref=y
 return out
if __name__=='__main__':run(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T653_exact_target_dicts.py

<!-- EXACT_SOURCE {"name":"verify_T653_exact_target_dicts.py","bytes":2651,"sha256":"bb293e0cbd438f95072dd5133cc7391452d5a8490a875e452872660aa711faca"} -->
~~~~python
"""Necessary and sufficient fixed-target membership in the P-slot contiguous tiling language with a named donor dictionary.
No optimization/search over unknown words. Exact primitive common-prefix components, explicit supplying parents or a missing component."""
import sys,collections,hashlib,itertools
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words
from verify_T641_cluster_two_losing_neighbors import sha
def certificate(P,H,donors):
 assert sorted(P)==sorted(H);at={u:i for i,u in enumerate(P)};m=-1;cuts=[0];n=len(P)
 for t,u in enumerate(H,1):
  m=max(m,at[u])
  if m==t-1:cuts.append(t)
 rank=[{v:i for i,v in enumerate(q)}for q in donors];seg=[]
 for a,b in zip(cuts,cuts[1:]):
  hs=H[a:b];assert set(hs)==set(P[a:b]);providers=tuple(j for j,r in enumerate(rank)if all(r[x]<r[y]for x,y in zip(hs,hs[1:])))
  seg.append((a,b,providers))
 ok=all(t[2]for t in seg);span=max(b-a for a,b,pr in seg)
 if ok:
  full=tuple(v for a,b,pr in seg for v in sorted(P[a:b],key=rank[pr[0]].__getitem__));assert full==H
 return ok,span,seg
def run(fs):
 g0,P=original(fs[0]);P,qs=words(*fs,'dev3-free400');A=[P,*qs];r=[]
 for i,H in enumerate(A[1:],1):
  ok,s,seg=certificate(P,H,A[1:]);other=certificate(P,H,[q for q in A[1:]if q!=H]);print('free teacher',i,'span',s,'non-units',[(a,b)for a,b,p in seg if b-a>1],'without itself?',other[0]);r.append(s)
 gc,P=original(fs[0],'cluster',470);P,qs=words(*fs,'dev3-cluster470');D=[P,*qs];Q=next(q for q in qs if sha(q)=='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88');qr={v:i for i,v in enumerate(Q)}
 H=P[:38]+tuple(sorted(P[38:],key=qr.__getitem__));assert sha(H)=='1186837ccf70a35575fbbc69ae83d82fb2bf8e14f1a2016d6d8c146446e7e5d8'
 total=[]
 # Literal stronger representation of this one H: one contiguous interval and a single stored donor.
 whole=[]
 for i,d in enumerate(D):
  if d==Q:continue
  rk={v:k for k,v in enumerate(d)}
  if Q[:24]+tuple(sorted(Q[24:41],key=rk.__getitem__))+Q[41:]==H:whole.append(i)
 assert whole==[0,5,8,9];print('cluster whole 17-consecutive H literal donor ids',whole)
 for i,p in enumerate(D):
  donors=[q for q in D if q!=p];ok,s,seg=certificate(p,H,donors);nons=[(a,b,tuple(D.index(donors[j])for j in z)) for a,b,z in seg if b-a>1];total.append((i,ok,s,nons))
  if p in (P,Q):print('cluster P/Q high anchor',i,ok,s,'non-singleton components/exact donor ids',nons)
 print('all old cluster receivers (id,can express new H,min component span if supplied,missing count)',[(i,ok,s,sum(not b for a,c,b in seg))for i,ok,s,seg in total]);return r,total
if __name__=='__main__':run(sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T654_literal_parentage.py

<!-- EXACT_SOURCE {"name":"verify_T654_literal_parentage.py","bytes":2437,"sha256":"c9a4d7c61d6cc31cac2ea588b917484eca4f629b24994dae6698e4f4e4474794"} -->
~~~~python
"""Literal archive provenance for T641's fixed word. Exact prefix/suffix equalities and reciprocal arithmetic only; no new candidate search."""
import sys,collections,itertools
from verify_T635_free_teacher_single_strip import words
from verify_T631_free_threecut_certificate import original
from verify_T596_fixed_exchange_debt import original as allwords
from verify_T641_cluster_two_losing_neighbors import sha
from verify_T537_sibling_components import evaluate
from verify_T629_true_single_swap_panel import certified
def run(f59,f43,f100,f61):
 g,_=original(f59,'cluster',470);P,qs=words(f59,f43,f61,'dev3-cluster470');D=[P,*qs];Q=D[-1];assert sha(Q).startswith('c91b6a651473')
 rank={v:j for j,v in enumerate(Q)};H=P[:38]+tuple(sorted(P[38:],key=rank.__getitem__));assert sha(H)=='1186837ccf70a35575fbbc69ae83d82fb2bf8e14f1a2016d6d8c146446e7e5d8'
 T,all_=allwords([f59,f43,f100,f61]);extra=all_['dev3-cluster470']-set(D);assert len(extra)==1
 more=next(iter(extra));assert sha(more)=='90a54953f1b0fe6d87a9ca4fc299efabd86613c4f058d289bf0fe039cba9c194';D.append(more)
 # Literal all pairs / cut positions, inclusive k=1..469: H equality, no scoring these strings.
 n=len(H);rows=[]
 for (i,u),(j,v)in itertools.permutations(enumerate(D),2):
  ks=[k for k in range(1,n)if u[:k]+v[k:]==H]
  if ks:assert ks==list(range(ks[0],ks[-1]+1));rows.append((i,j,ks[0],ks[-1],len(ks)))
 assert rows==[(0,12,41,84,44),(5,12,41,84,44),(8,12,41,84,44),(9,12,41,230,190)]
 ar=lambda w:set(zip((0,*w),(*w,0)));new=ar(H)-ar(Q);old=ar(Q)-ar(H);assert len(new)==len(old)==6
 assert sorted(new)==[(129,283),(200,330),(221,444),(275,148),(369,4),(374,354)]
 assert all(new<=ar(D[i])for i in (0,5,8,9));assert ar(H)<=ar(Q)|ar(P)
 for i,j,l,r,ct in rows:
  sender=D[i];J=Q[:l]+sender[l:];v=[evaluate(g,z)for z in (sender,Q,H,J)];assert all(z[3:6]==(0,0,0)for z in v)
  assert all(v[2][k]+v[3][k]==v[0][k]+v[1][k]for k in range(3))
  c,t,e=v[0][:3];rr=v[3];assert certified(rr[1],rr[2],rr[0],t,e,c,g[2])<0
  print('sender,recipient ids/digests',i,j,sha(sender),sha(Q),'prefix cuts inclusive',l,r,'raw P/Q/H/J',*[round(z[-1],12)for z in v],'J sha',sha(J))
 print('fixed target support',len(D),'old words',len(rows),'distinct parent pairs',sum(z[-1]for z in rows),'literal cut positions counted by ordered parents; all six new Q arcs already inherited from P. The extra T100-inclusive word is not a new provider.')
if __name__=='__main__':run(*sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->
