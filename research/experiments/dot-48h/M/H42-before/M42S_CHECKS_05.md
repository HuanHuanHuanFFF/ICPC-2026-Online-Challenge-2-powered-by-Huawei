# CHECKS 05 | source-preserving private CF2291A research record


## verify_T584_hidden_masks.py

<!-- EXACT_SOURCE {"name":"verify_T584_hidden_masks.py","bytes":1948,"sha256":"dc379d0798bd60866ab45edfdbc0a2b3d33e8929a6c81e4445cb841e6d0ab7ed"} -->
~~~~python
"""Pure slot-mask geometry only; not a permutation optimizer. Exhaustively inspect every simple observation-complement graph up to 6 slots.
Recheck the two elementary bounds vs earlier certified n500 interval values; no contest data or solver."""
import itertools,math,sys
from fractions import Fraction as F
from verify_T581_all_window_fee_projection import interval
def exact(n,es):
 adj=[[]for i in range(n)]
 for i,j in es:adj[i].append((j,-1));adj[j].append((i,1))
 h={}
 for u in range(n):
  if u in h:continue
  h[u]=0;st=[u]
  while st:
   v=st.pop()
   for j,dx in adj[v]:
    if j in h:
     if h[j]!=h[v]+dx:return False
    else:h[j]=h[v]+dx;st.append(j)
 return True
def exhaust():
 for n in range(3,7):
  es=list(itertools.combinations(range(n),2));f=n*n//4;expected=set()
  for size in {n//2,(n+1)//2}:
   for start in range(n-size+1):
    group=set(range(start,start+size));mask=sum(1<<j for j,(u,v)in enumerate(es)if(u in group)!=(v in group));expected.add(mask)
  hits=set();maxe=0
  for mask in range(1<<len(es)):
   if mask.bit_count()<f:continue
   g=[e for j,e in enumerate(es)if mask>>j&1]
   if exact(n,g):hits.add(mask);maxe=max(maxe,len(g))
  assert hits==expected and maxe==f and len(hits)==(n if n%2 else n//2);print('slots,max unknown pairs,#attaining masks',n,maxe,len(hits))
 # triangle-free does not suffice: long ascending triple path+closing edge forces three steps = one.
 assert not exact(4,[(0,1),(1,2),(2,3),(0,3)])
def bounds(n,w):
 choose=lambda a,b:math.comb(a,b)if a>=b else 0
 lo=F(choose(n-2*w+2,3),choose(n,3));sc=F(6,(n-1)*(n-2))
 up=1-sc*sum((n-d)*(1-F(2*d,n))**2 for d in range(1,w));step=sc*sum(choose(k-w+1,2)for k in(n//2,(n+1)//2))
 return lo,min(up,step)
if __name__=='__main__':
 exhaust()
 for w in(2,8,16,32,64,100,125,200,249,250):
  lo,up=bounds(500,w);a,b=interval(500,w);assert lo<=a<=b<=up
  print('n=500',w,'elementary [%]',float(100*lo),float(100*up),'true',float(100*a),float(100*b))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T585_T586_position_moments.py

<!-- EXACT_SOURCE {"name":"verify_T585_T586_position_moments.py","bytes":5830,"sha256":"77c32fee2ece9f75464723b73f5b6c3aed45afd5e20676c020525822474dceda"} -->
~~~~python
"""Read-only assessment of 12 frozen, self-owned R/T59 root->first two-word position panels.
Computes descriptive uniform-toggle moments for three raw components, not their extrema. No route search/solver."""
import sys,json,itertools,math
from fractions import Fraction as Fq
from verify_T541_true_scores import sign_bounds
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def one(z,models):
 R=z['root'];P=z['target'];n=len(R);k=z['case'][5:-len(str(n))];g=models.setdefault(k,None)
 if g is None:g=models[k]=graph(k,n)
 assert g[-1]==z['input'];ix,L,B,o,p,q,Q,S,E,W,edges,_=g
 rr=[int(ix[u-1]) for u in R];pp=[int(ix[u-1]) for u in P];idx={u:i for i,u in enumerate(rr)};f=[idx[u]for u in pp];G=[-1]*n;groups=[];seen=set()
 for i in range(n):
  if i in seen:continue
  j=i;c=[]
  while j not in seen:seen.add(j);c.append(j);j=f[j]
  assert i==j
  if len(c)>1:
   for j in c:G[j]=len(groups)
   groups.append(sorted(c))
 m=len(groups);d=list(range(m));pairs=list(itertools.combinations(d,2));LL=[[0]*m for _ in range(3)];KK=[{ab:0 for ab in pairs} for _ in range(3)];o0=list(map(lambda u:int(o[u]),rr));p0=list(map(lambda u:int(p[u]),rr));do=[int(o[v])-w for v,w in zip(pp,o0)];dp=[int(p[v])-w for v,w in zip(pp,p0)]
 for c in groups:assert sum(do[j] for j in c)==sum(dp[j] for j in c)==0
 def put(t,i,j,li,lj,kk):
  a,b=G[i],G[j]
  if a!=-1:LL[t][a]+=li
  if b!=-1:LL[t][b]+=lj
  if a==-1 or b==-1:assert kk==0
  elif a==b:LL[t][a]+=kk
  else:KK[t][tuple(sorted((a,b)))]+=kk
 for i in range(n-1):
  for j in range(i+1,n):put(0,i,j,do[i]*p0[j],o0[i]*dp[j],do[i]*dp[j])
  j=i+1
  for t,M in ((1,S),(2,E)):
   A,C=rr[i],pp[i];D,F=rr[j],pp[j];v00=int(M[A,D]);v01=int(M[A,F]);v10=int(M[C,D]);v11=int(M[C,F]);put(t,i,j,v10-v00,v01-v00,v11-v10-v01+v00)
 baseline=evaluate(g,R);assert baseline[3:6]==(0,0,0) and evaluate(g,P)[3:6]==(0,0,0)
 for bi in ({0,(1<<m)-1,sum(1<<i for i in d[::2]),sum(1<<i for i in d[1::2])}|{1<<i for i in d[:3]}|{(70368744177664//u)&((1<<m)-1) for u in (13,19,37)}):
  b=[bi>>i&1 for i in d];w=[v if h!=-1 and b[h] else u for u,v,h in zip(R,P,G)];actual=evaluate(g,w)[:3]
  for t in range(3):
   assert actual[t]==baseline[t]+sum(a*x for a,x in zip(LL[t],b))+sum(x*b[i]*b[j]for(i,j),x in KK[t].items())
 direct=nonzero=0;kkcross=0
 for (a,b)in pairs:
  aa=groups[a];bb=groups[b]
  if len(aa)==len(bb)==2:
   direct+=1
   if aa[0]>bb[0]:aa,bb=bb,aa
   i,j=aa;k,l=bb;cross=(i<k<j<l);kk=(do[i]*dp[k]-dp[i]*do[k]) if cross else 0
   assert kk==KK[0][(a,b)]
   nonzero+=bool(kk);kkcross+=cross
 sec=[];coords=[]
 for t in range(3):
  K=KK[t];ls=[2*LL[t][a]+sum(K[tuple(sorted((a,b)))] for b in d if a!=b)for a in d]
  coords.append(ls+[K[ab]for ab in pairs]);second=sum(x*x for x in K.values());lin=sum(x*x for x in ls);sec.append(second/(second+lin) if second+lin else 0.)
 kC,kT,kE=(sum(t.values())for t in KK);v0=baseline[:3];v1=evaluate(g,P)[:3];mu4=[2*(a+b)-k for a,b,k in zip(v0,v1,(kC,kT,kE))]
 ub=[]
 for c,t,e in (v0,v1):
  lo,hi=sign_bounds(mu4[1],Fq(mu4[2],4),Fq(mu4[0],4),4*t,e,c,B,5);assert lo<=hi<0;ub.append(math.exp(float(hi)))
 aC,aT,aE=coords;Cmax4=mu4[0]+sum(map(abs,aC));CZ=[Fq(v,B)+Fq(h,500000)for v,h in zip(aC,aE)]
 mC,mT,mE=[Fq(v,4)for v in mu4];mZ=mC/B+mE/500000;cv=sum(v*w for v,w in zip(aT,CZ))/16;varZ=sum(w*w for w in CZ)/16;deltaz=sum(map(abs,CZ))/4;capT=int(Q.sum())+100000*(n-1);arith=[]
 for c,t,e in (v0,v1):
  delta=mZ-Fq(c,B)-Fq(e,500000);dd=abs(delta)+deltaz;assert dd<1
  lower=(mT-cv-mT*delta)/t;upper=lower+capT*(varZ+delta**2)/(2*(1-dd)*t)
  assert 0<lower<=upper<1;arith.append((float(lower),float(upper)))
 ra={u:i for i,u in enumerate(rr)};pa={u:i for i,u in enumerate(pp)};viol=0
 for u,v in edges:
  u,v=int(u),int(v);u0,u1,v0,v1=ra[u],pa[u],ra[v],pa[v];assert u0<v0 and u1<v1
  if G[u0]!=G[v0] and max(u0,u1)>=min(v0,v1):viol+=1
 if z['case']=='dev3-free400':
  assert m==(8 if z['tag']=='T43_2' else 13)
  assert Cmax4<=4*B and not viol
  numerical=[];above=[0,0];bothparents=[baseline,evaluate(g,P)]
  for bi in range(1<<m):
   w=[v if h!=-1 and (bi>>h)&1 else u for u,v,h in zip(R,P,G)];a=evaluate(g,w);assert a[3:6]==(0,0,0);numerical.append(a[-1])
   for j,pv in enumerate(bothparents):
    c,t,e=a[:3];c0,t0,e0=pv[:3];lo,hi=sign_bounds(t,e,c,t0,e0,c0,B,5)
    assert hi<0 or lo>0 or (t==t0 and 500000*(c-c0)+B*(e-e0)==0)
    above[j]+=(lo>0)
  mean=math.fsum(numerical)/len(numerical);ratios=[mean/x[-1]for x in bothparents];assert all(lo<=r<=hi for r,(lo,hi) in zip(ratios,arith))
  assert above==[1,0] and abs(mean-{'T43_2':50.40732114731095,'T43_8':44.03894928876271}[z['tag']])<1e-10
  print('EXACT entire named free panel',z['tag'],len(numerical),'mean of real scores,ratio to root/first,strictly above each incl parents',mean,ratios,above)
 assert Cmax4<=4*B and (viol==0)==(z['case']=='dev3-free400')
 print('TRUE RAW MEAN',z['case'],z['tag'],arith, 'all fit window, number of possibly bad precedences,allfitbudgetcert',viol,Cmax4<=4*B,'linear/squareerr',float(cv/mT),float(varZ))
 print('J',z['case'],z['tag'],*[round(r,7)for r in ub], 'positive/negative K for T,E',[(sum(x>0 for x in K.values()),sum(x<0 for x in K.values()))for K in KK[1:]])
 print(z['case'],z['tag'],'groups',m,'nonzero component-pairs',*[sum(x!=0 for x in T.values())for T in KK],'of',len(pairs),'second / variance(C,T,E)',*[round(v,8)for v in sec],'transpositions/interleaved/nonzero',direct,kkcross,nonzero)
 return m,direct,kkcross,nonzero,sec
def run(T):
 assert len(T)==12;models={};res=[one(t,models)for t in T]
 print('panels pair totals/chords',*[sum(r[i]for r in res)for i in (1,2,3)])
 for k in range(3):
  vals=sorted(r[-1][k]for r in res);print('range/median',k,min(vals),(vals[5]+vals[6])/2,max(vals))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(z)for z in f if z.strip()])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T587_joint_slot_arc_domains.py

<!-- EXACT_SOURCE {"name":"verify_T587_joint_slot_arc_domains.py","bytes":4109,"sha256":"ea7a2cca690e217abc07677f8859914c7208f594fd5cc49f460a2c4f3fc413fe"} -->
~~~~python
"""Comparison of the exact-slot and true-parent-edge *observations* for fixed two-word pairs.
On a frozen 56-word, 8-input R catalog, checks membership of a third already stored word, never optimizes a graph.
Args t59-proof.jsonl t43-final.csv t100-wins.csv t61-out.csv. No new solver."""
import sys,csv,json,itertools,collections,math
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def interface(p,q):
 ix={u:i for i,u in enumerate(p)};g=[-1]*len(p);seen=set();m=0
 for i in range(len(p)):
  if i in seen:continue
  cy=[];a=i
  while a not in seen:seen.add(a);cy.append(a);a=ix[q[a]]
  assert a==i
  if len(cy)>1:
   for a in cy:g[a]=m
   m+=1
 nbr=[set()for _ in range(m)];wt=collections.Counter()
 for a,b in zip(g,g[1:]):
  if a>=0 and b>=0 and a!=b:nbr[a].add(b);nbr[b].add(a);wt[tuple(sorted((a,b)))]+=1
 owner={};c=0
 for j in range(m):
  if j not in owner:
   todo=[j];owner[j]=c
   for a in todo:
    for b in nbr[a]:
     if b not in owner:owner[b]=c;todo.append(b)
   c+=1
 return g,wt,owner,c
def small():
 for n in (3,4,5):
  W=list(itertools.permutations(range(n)));p=W[0];edges=lambda w:set(zip(w,w[1:]))
  for q in W:
   g,wt,own,c=interface(p,q);E=edges(p)|edges(q);count=0
   for w in W:
    if any(x not in (y,z)for x,y,z in zip(w,p,q)):continue
    b={}
    for i,a in enumerate(g):
     if a>=0:
      v=(w[i]==q[i]);assert b.setdefault(a,v)==v
    cut=sum(k for (a,e),k in wt.items()if b[a]!=b[e]);assert len(edges(w)-E)==cut;count+=(cut==0)
   assert count==1<<c
def audit(T,D,smallcheck=True):
 if smallcheck:small()
 ct=collections.Counter();amb=[0]*4;wins=[0]*4;total=0;uniq=set();rootrows=[];hold=[]
 for case,raw in sorted(D.items()):
  rr=[x for x in T if x['case']==case];n=len(rr[0]['root']);z=graph(case[5:-len(str(n))],n);assert all(s['input']==z[-1]for s in rr)
  w=list({tuple(x)for x in raw});ev={p:evaluate(z,p)for p in w};w.sort(key=lambda p:ev[p][-1],reverse=True)
  assert all(v[3:6]==(0,0,0)for v in ev.values());assert all(sign_bounds(ev[p][1],ev[p][2],ev[p][0],ev[q][1],ev[q][2],ev[q][0],z[2],5)[0]>0 for p,q in zip(w,w[1:]))
  E=[set(zip(v,v[1:]))for v in w];hh=collections.Counter()
  for t in rr:
   g,wt,o,c=interface(t['root'],t['target']);rootrows.append((case,t['tag'],len(o),c,sum(wt.values())))
  for i,j in itertools.combinations(range(len(w)),2):
   p,q=w[i],w[j];g,wt,own,c=interface(p,q);hh[c]+=1;ct[c]+=1;total+=1;eu=E[i]|E[j]
   for h,v in enumerate(w):
    if h in (i,j):continue
    missingpos=sum(a not in (b,d)for a,b,d in zip(v,p,q));missingarc=len(E[h]-eu);cat=2*(missingpos==0)+(missingarc==0);amb[cat]+=1
    if h<i:wins[cat]+=1;uniq.add((case,h))if cat==3 else None
    if cat in (1,2):hold.append((case,h+1,i+1,j+1,missingpos,missingarc,ev[v][-1]))
    if cat==3:assert c>1
  print(case,'joint dimensions',sorted(hh.items()))
 print('parent panels',rootrows);print('full',total,sorted(ct.items()),amb,wins,'distinct joint third words beating both',sorted(uniq));print('one-sided witnesses',hold)
 assert len(rootrows)==12 and [v[0]for v in rootrows if v[3]>1]==['dev3-chains8480']and next(v[3]for v in rootrows if 'chains8'in v[0])==3
 assert sorted(ct.items())==[(1,168),(2,40),(3,18),(4,13),(5,3),(6,2)]and total==244 and amb==[2310,4,1,34]and wins==[764,1,0,18]and len(uniq)==5
 assert [(r[0],r[1:6])for r in hold if r[0]in ('dev3-free400','dev3-blocky480')]==[('dev3-blocky480',(7,4,9,0,2)),('dev3-free400',(2,3,5,8,0))]
def main(T,F,H,S):
 D={}
 for case in {x['case']for x in T}:
  r=[x for x in T if x['case']==case];d={tuple(x['root'])for x in r}|{tuple(x['target'])for x in r};rows=[v for v in F+H+S if v['case']==case and('width'not in v or str(v['width'])=='4')]
  assert all(v['input_sha']==r[0]['input']for v in rows);d.update(tuple(map(int,v['order'].split()))for v in rows);D[case]=d
 audit(T,D)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(s)for s in f if s.strip()]
 A=[]
 for x in sys.argv[2:5]:
  with open(x,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
 main(T,*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T588_splice_arc_benchmarks.py

<!-- EXACT_SOURCE {"name":"verify_T588_splice_arc_benchmarks.py","bytes":2799,"sha256":"f692abf1f2ab8d31e548c470150a49f360b0c8d99dbe5ca8e49b477176875d02"} -->
~~~~python
"""Attribute value loss of unbiased position-cycle splices to actual off-parent seams on 12 fixed R/T59 records.
All data are user-owned synthetic instances. No permutation optimizer or new runs."""
import sys,json,collections
from fractions import Fraction as F
from verify_T565_long_endpoints import graph
def one(t,models):
 P=t['root'];Q=t['target'];n=len(P);k=t['case'][5:-len(str(n))]
 if k not in models:models[k]=graph(k,n)
 g=models[k];assert g[-1]==t['input'];ix=g[0];S,R=g[7:9];p=[int(ix[v-1])for v in P];q=[int(ix[v-1])for v in Q];a2pos={u:i for i,u in enumerate(p)};cycles=[None]*n;seen=set();m=0
 for i in range(n):
  if i in seen:continue
  j=i;cy=[]
  while j not in seen:seen.add(j);cy.append(j);j=a2pos[q[j]]
  if len(cy)>1:
   for j in cy:cycles[j]=m
   m+=1
 arcs=set(zip(p,p[1:]))|set(zip(q,q[1:]));ghost=[]
 for i in range(n-1):
  if None in (cycles[i],cycles[i+1])or cycles[i]==cycles[i+1]:continue
  aa,bb,cc,dd=p[i],p[i+1],q[i],q[i+1]
  assert len({aa,bb,cc,dd})==4
  ghost.extend([(aa,dd,aa,bb,cc,dd),(cc,bb,aa,bb,cc,dd)])
 G={(u,v)for u,v,*_ in ghost};stat=[collections.defaultdict(lambda:[0,0,0,F(0),F(0)])for _ in (0,1)];rows=[];cols=[]
 for M in (S,R):
  forbidden=arcs|G|{(u,u)for u in range(n)}
  fi=collections.defaultdict(set);fj=collections.defaultdict(set)
  for u,v in forbidden:fi[u].add(v);fj[v].add(u)
  rows.append({u:F(int(M[u,:].sum())-sum(int(M[u,v])for v in fi[u]),n-len(fi[u])) for u,v in G})
  cols.append({v:F(int(M[:,v].sum())-sum(int(M[u,v])for u in fj[v]),n-len(fj[v])) for u,v in G})
 for u,v,aa,bb,cc,dd in ghost:
  for j,M in enumerate((S,R)):
   st=stat[j][(u,v)in arcs];st[0]+=1;st[1]+=int(M[aa,bb])+int(M[cc,dd]);st[2]+=int(M[u,v]);st[3]+=rows[j][u];st[4]+=cols[j][v]
 def pack(a):
  N,pa,val,mr,mc=a;return [N]+[float(v/(N*1000))for v in (F(pa,2),val,mr,mc)] if N else[N]*5
 def imp(a):return F(a[1]-2*a[2],8)
 print(t['case'],t['tag'],'unique ghosts,slots',len(G),len(ghost)//2)
 for d in stat:
  assert d[True][0]==0
  keep,new=d[True],d[False];total=imp(keep)+imp(new)
  print('new [parent, spliced, matched-out, matched-in] ',pack(new),'old',pack(keep),'new share of lost parent value',float(imp(new)/total) if total else 0.)
 return stat,len(G),len(ghost)//2
def run(T):
 assert len(T)==12;models={};z=[one(t,models)for t in T];print('multiset counts',sum(u[1]for u in z),sum(u[2]for u in z))
 assert sum(u[1]for u in z)==2422 and sum(u[2]for u in z)==1238
 for t in range(2):
  by=[list(map(sum,zip(*(x[0][t][b]for x in z))))for b in (False,True)];print('aggregate',[(x[0],*[float(v/(1000*x[0])) for v in (F(x[1],2),*x[2:])]) for x in by if x[0]],'wtd new fraction',(by[0][1]-2*by[0][2])/sum(x[1]-2*x[2]for x in by))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(l)for l in f if l.strip()])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T589_segment_traffic.py

<!-- EXACT_SOURCE {"name":"verify_T589_segment_traffic.py","bytes":3204,"sha256":"64a982f6bbb6ebcaf1ae5dea03b8cae69aa972ca76666e4e1d262005dc63c6cb"} -->
~~~~python
"""Two observed parents only: difference-run traffic and missing-label counts in word splices.
Static joint-representation audit, no general graph search. Args original R T59, T43-final, T100-wins, T61-out."""
import json,itertools,sys,csv,collections
from fractions import Fraction as F
from verify_T587_joint_slot_arc_domains import interface
def traffic(p,q):
 n=len(p);runs=[-1]*n;r=0
 for i in range(n):
  if p[i]!=q[i]:
   if i==0 or runs[i-1]==-1:r+=1
   runs[i]=r-1
 loc={a:i for i,a in enumerate(q)};W=collections.Counter();link=[set() for _ in range(r)];B=[0]*r
 for i,u in enumerate(p):
  a,b=runs[i],runs[loc[u]]
  if a!=b:
   assert a>=0 and b>=0;W[a,b]+=1;link[a].add(b);link[b].add(a);B[a]+=1;B[b]-=1
 assert not any(B);cc=[];seen=set()
 for i in range(r):
  if i in seen:continue
  s=[i];seen.add(i)
  for a in s:
   for b in link[a]:
    if b not in seen:s.append(b);seen.add(b)
  cc.append(tuple(s))
 assert len(cc)==interface(p,q)[-1]
 return runs,W,cc
def small():
 for n in (3,4,5):
  p=tuple(range(n))
  for q in itertools.permutations(p):
   r,W,cc=traffic(p,q);R=1+max(r);legal=0;missing=[];E=set(zip(p,p[1:]))|set(zip(q,q[1:]))
   for g in itertools.product((0,1),repeat=R):
    w=[q[i]if a>=0 and g[a]else p[i]for i,a in enumerate(r)];assert set(zip(w,w[1:]))<=E
    t=n-len(set(w));d=sum(z for (a,b),z in W.items()if g[a]!=g[b]);assert d==2*t;missing.append(t);legal+=not t
   u=sum(W.values());z2=sum((W[a,b]+W[b,a])**2 for a,b in itertools.combinations(range(R),2))
   mean=F(sum(missing),len(missing));assert mean==F(u,4)and sum((v-mean)**2 for v in missing)/len(missing)==F(z2,16)and legal==1<<len(cc)
def audit(T,D):
 small();tab=[]
 for case,V in sorted(D.items()):
  for p,q in itertools.combinations({tuple(w)for w in V},2):
   r,W,cc=traffic(p,q);tab.append((1+max(r),len(cc),sum(W.values())))
 stats=collections.Counter(('one'if r==c==1 else 'all-independent'if r==c else 'coupled')for r,c,w in tab)
 assert len(tab)==244 and stats=={'one':11,'all-independent':8,'coupled':225}and min(v[0]for v in tab)==1 and max(v[0]for v in tab)==26
 nsort=sorted(v[2]for v in tab);assert(nsort[0],nsort[121],nsort[122],nsort[-1])==(0,20,21,123)
 orig={}
 for z in T:
  r,W,cc=traffic(z['root'],z['target']);orig[z['case'],z['tag']]=(1+max(r),len(cc),sum(W.values()))
 assert orig['dev3-blocky480','T43_8']==(25,1,86)and orig['dev3-chains8480','T43_8']==(5,3,4)
 print('12 frozen panels (nruns,components,cross-label traffic)',sorted(orig.items()));print('full244 run independence',stats,'ascending transfer counts first, central pair, last',nsort[0],nsort[121],nsort[122],nsort[-1])
def main(T,E,H,S):
 D={}
 for k in {u['case']for u in T}:
  r=[z for z in T if z['case']==k];W={tuple(z['root'])for z in r}|{tuple(z['target'])for z in r};s=[z for z in E+H+S if z['case']==k and ('width'not in z or str(z['width'])=='4')];assert all(z['input_sha']==r[0]['input'] for z in s);W.update(tuple(map(int,z['order'].split()))for z in s);D[k]=W
 audit(T,D)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(u)for u in f if u.strip()]
 A=[]
 for x in sys.argv[2:5]:
  with open(x,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
 main(T,*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T590_sharp_parent_deficits.py

<!-- EXACT_SOURCE {"name":"verify_T590_sharp_parent_deficits.py","bytes":3954,"sha256":"100ce0171a8ec05abea404c328b573bee98f759c7560524adb65b1c34550061a"} -->
~~~~python
"""Two explicit common-endpoint parent/child triples on 8 and 500 labels; no general solver/no search."""
from math import exp
def permute_blocks(B):
 # Swap adjacent block pairs; if odd, finish with an explicit 3-cycle. No block stays in its own index.
 k=len(B);assert k>=2;lim=k if not k%2 else k-3
 return [B[j]for i in range(0,lim,2)for j in (i+1,i)]+([]if not k%2 else [B[lim+1],B[lim+2],B[lim]])
def audit(n):
 assert n in (8,500)
 H=list(range(1,n+1));E=lambda w:set(zip(w,w[1:]));rank=lambda x:100*x/(n-1)*exp(-n/(1000*n))
 blocks=[H[i:i+2]for i in range(0,n,2)];P=sum(blocks[:1]+permute_blocks(blocks[1:-1])+blocks[-1:],[]);ob=[H[i:i+2]for i in range(1,n-1,2)];Q=H[:1]+sum(permute_blocks(ob),[])+H[-1:]
 def e1(p,q,h):
  assert sorted(p)==sorted(q)==sorted(h)==list(range(1,n+1))
  assert p[0]==q[0]==h[0]and p[-1]==q[-1]==h[-1]
  db=len(E(h)-(E(p)|E(q)));dp=sum(y!=u and y!=v for u,v,y in zip(p,q,h))
  hits=[len(E(h)&E(v))for v in (p,q)]
  print(n,dp,db,hits,[rank(x)for x in hits+[n-1]])
  return dp,db,hits
 loc={u:i for i,u in enumerate(P)};seen=set();C=[]
 for i in range(n):
  if i in seen:continue
  j=i;cy=[]
  while j not in seen:seen.add(j);cy.append(j);j=loc[Q[j]]
  if len(cy)>1:C.append(cy)
 assert len(C)==2;hit=[]
 for b in range(4):
  w=P[:]
  for k,cy in enumerate(C):
   if b>>k&1:
    for i in cy:w[i]=Q[i]
  hit.append(len(E(w)&E(H)))
 assert hit==[n//2,n//2-1,n//2-1,n//2] and (n!=500 or list(map(len,C))==[248,2]);print('exact fixed four words',list(map(len,C)),hit)
 a=e1(P,Q,H);assert a[:2]==(n-4,0)
 if n==500:assert a[2]==[250,250]
 P=H[:];Q=P[:];p0=list(range(1,n-1,2));p1=list(range(2,n-1,2))
 for s in (p0,p1):
  for j,k in zip(s,s[1:]+s[:1]):Q[j]=P[k]
 assert Q==[1]+list(range(4,n))+[2,3,n]
 H=[Q[i]if i in p0 else P[i]for i in range(n)];a=e1(P,Q,H);assert a==(0,n-3,[1,1])
import json,csv,sys,collections,itertools
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def stats(T,D):
 X=[]
 for case,W0 in sorted(D.items()):
  r=next(u for u in T if u['case']==case);n=len(r['root']);g=graph(case[5:-len(str(n))],n);assert g[-1]==r['input']
  V={tuple(w):evaluate(g,w)for w in W0};assert all(v[3:6]==(0,0,0)for v in V.values());w=sorted(V,key=lambda v:V[v][-1],reverse=True);E=[set(zip(v,v[1:]))for v in w]
  for a,b in zip(w,w[1:]):
   c,t,e=V[a][:3];c0,t0,e0=V[b][:3];assert sign_bounds(t,e,c,t0,e0,c0,g[2],5)[0]>0
  for h in range(len(w)-2):
   row=[]
   for i,j in itertools.combinations(range(h+1,len(w)),2):
    x=len(E[h]-(E[i]|E[j]));y=sum(c not in (a,b)for c,a,b in zip(w[h],w[i],w[j]));row.append((x,y))
   a=min(x for x,y in row);b=min(y for x,y in row);v=min(max(x,y)for x,y in row);X.append((case,h+1,a,b,v,(a,b)in row))
   if h==0:print('best per graph',X[-1])
 data={k:tuple(sum(v[j]<=k for v in X)for j in (2,3,4))for k in (0,2,4,8,16,32,64,128,256)};assert len(X)==40 and sum(not v[-1]for v in X)==10 and data[0]==(6,5,5)and data[2]==(11,6,5)and data[8]==(17,12,11)and data[16]==(26,14,14)
 mid=[[sorted(v[i]for v in X)[j]for j in (0,19,20,39)]for i in (2,3,4)];assert mid==[[0,10,10,137],[0,49,54,375],[0,49,54,375]]
 print('number of target words reachable within declared deficit (edge,slot,joint per same pair)',data,'min,mid,mid,max',mid)
def main(T,F,H,S):
 D={}
 for k in {x['case']for x in T}:
  r=[x for x in T if x['case']==k];d={tuple(v['root'])for v in r}|{tuple(v['target'])for v in r};others=[x for x in F+H+S if x['case']==k and ('width'not in x or str(x['width'])=='4')];assert all(x['input_sha']==r[0]['input']for x in others);d.update(tuple(map(int,x['order'].split()))for x in others);D[k]=d
 stats(T,D)
if __name__=='__main__':
 audit(8);audit(500);A=[]
 if len(sys.argv)>1:
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(u)for u in f if u.strip()]
  for fn in sys.argv[2:5]:
   with open(fn,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
  main(T,*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T591_protected_consensus.py

<!-- EXACT_SOURCE {"name":"verify_T591_protected_consensus.py","bytes":3610,"sha256":"26ea5e2c4e4060ebaa76af5b127d6c527cf2fe95f30900602b14a470c17291b0"} -->
~~~~python
"""Exact Hamming-slack identity and fixed archive item counts. No search, no solver.
Four original R files as T587; alternatively --cache PRIVATE_FIXED_56_WORDS_JSON for the exact same words."""
import sys,json,csv,itertools,collections
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def succ(w):
 s=[0]*(len(w)+1);s[0]=w[0]
 for a,b in zip(w,w[1:]):s[a]=b
 return tuple(s)
def hist(p,q,r):
 m=sum(c not in(a,b) for a,b,c in zip(p,q,r));f=sum(a==b!=c for a,b,c in zip(p,q,r))
 ham=lambda a,b:sum(x!=y for x,y in zip(a,b))
 assert m+f==ham(p,r)+ham(r,q)-ham(p,q);return m,f
def stats(T,D):
 triple=[[0]*6 for _ in range(2)];per=[]
 for k,raw in sorted(D.items()):
  t=next(u for u in T if u['case']==k);n=len(t['root']);z=graph(k[5:-len(str(n))],n);assert z[-1]==t['input'];ev={tuple(w):evaluate(z,w)for w in raw};W=sorted(ev,key=lambda w:ev[w][-1],reverse=True);assert all(v[3:6]==(0,0,0)for v in ev.values())
  for a,b in zip(W,W[1:]):
   c,v,e=ev[a][:3];d,t,f=ev[b][:3];assert sign_bounds(v,e,c,t,f,d,z[2],5)[0]>0
  S=[succ(w)for w in W];E=[set(zip(w,w[1:]))for w in W]
  for i,j in itertools.combinations(range(len(W)),2):
   for h in range(len(W)):
    if h in (i,j):continue
    p,pb=hist(W[i],W[j],W[h]);e,eb=hist(S[i],S[j],S[h]);oldmiss=len(E[h]-(E[i]|E[j]));assert e==oldmiss+(W[h][0]not in(W[i][0],W[j][0]))+(W[h][-1]not in(W[i][-1],W[j][-1]))
    for l in range(2 if h<i else 1):triple[l]=[a+b for a,b in zip(triple[l],(1,p,pb,oldmiss,e,eb))]
  for h in range(len(W)-2):
   rr=W[h+1:];es=set.intersection(*E[h+1:]);br=es-E[h]
   bp=sum(len({p[j]for p in rr})==1 and rr[0][j]!=u for j,u in enumerate(W[h]));per.append((k,h+1,len(rr),len(es),len(br),bp))
   if h==0:print('winner',per[-1], 'first actual shared broken arcs',sorted(br)[:2])
 assert triple==[[2349,382422,153153,113095,114250,83215],[783,122563,46140,35121,35506,25161]]and len(per)==40
 assert (sum(a[4]>0 for a in per),sum(a[4]for a in per),sum(a[5]>0 for a in per),sum(a[5]for a in per))==(27,518,16,737)
 print('triples (N,slot-missing,slot-broken-consensus,true-edge-missing,edge-with-dummy-missing,edge-with-dummy-broken-consensus)',triple)
 for t in (2,3,5,8):
  L=[a for a in per if a[2]>=t];print('weaker pool size at least',t,len(L),'break every-parent true-edge/absolute-slot consensus',sum(a[4]>0 for a in L),sum(a[5]>0 for a in L))
def cached(path):
 with open(path)as f:C=json.load(f)
 assert C['source_blob']==['256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92']
 A=C['alphabet'];D={};T=[]
 for k,(sha,rows,rr) in C['graphs'].items():
  W=[tuple(64*A.index(w[i])+A.index(w[i+1])for i in range(0,len(w),2))for w in rows];D[k]=W;T.extend(dict(case=k,tag=tag,input=sha,root=W[i],target=W[j])for tag,i,j in rr)
 return T,D
def main(T,E,H,S):
 D={}
 for k in sorted({u['case']for u in T}):
  t=[v for v in T if v['case']==k];rows=[v for v in E+H+S if v['case']==k and ('width'not in v or str(v['width'])=='4')];assert all(v['input_sha']==t[0]['input']for v in rows)
  w={tuple(p['root'])for p in t}|{tuple(p['target'])for p in t};w.update(tuple(map(int,u['order'].split()))for u in rows);D[k]=w
 stats(T,D)
if __name__=='__main__':
 if sys.argv[1]=='--cache':stats(*cached(sys.argv[2]))
 else:
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(u)for u in f if u.strip()]
  A=[]
  for fn in sys.argv[2:5]:
   with open(fn,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
  main(T,*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T592_shared_arc_quality.py

<!-- EXACT_SOURCE {"name":"verify_T592_shared_arc_quality.py","bytes":3433,"sha256":"a8d82fc0ae079dd8d91dfddcc0a035db3f4760faf3aee4ca255e9115326467b3"} -->
~~~~python
import sys,json,csv,collections
from fractions import Fraction as F
from verify_T591_protected_consensus import cached,succ
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def attrs(T,D):
 m=[0]*4;occ=[];rowstat=[];cover=collections.defaultdict(set);targetcounts=[]
 for k,raw in sorted(D.items()):
  r=next(t for t in T if t['case']==k);n=len(r['root']);g=graph(k[5:-len(str(n))],n);assert r['input']==g[-1];ix,A,B=g[0],g[7],g[8];W=sorted({tuple(w)for w in raw},key=lambda w:evaluate(g,w)[-1],reverse=True);E=[set(zip(v,v[1:]))for v in W]
  val=lambda M,u,v:int(M[ix[u-1],ix[v-1]])
  for h in range(len(W)-2):
   shared=set.intersection(*E[h+1:]);absent=shared-E[h];keep=shared&E[h];ht=succ(W[h]);local=[0]*4
   if not absent:continue
   pairs=[];kept=[(val(A,u,v),val(B,u,v))for u,v in keep];sa,ra=[],[]
   for u,v in absent:
    sv,rv=val(A,u,v),val(B,u,v);sa.append(sv);ra.append(rv)
    w=ht[u]
    if w==0:continue
    s,r=val(A,u,w),val(B,u,w)
    typ=(s<sv and rv<r,s>sv and rv>r)
    j=0 if typ[0]else 1 if typ[1]else 2 if s==sv or r==rv else 3
    local[j]+=1
    key=(k,u,v);cover[j].add(key)
    dominates=sum(sv>=a and rv<=b and (sv>a or rv<b)for a,b in kept)
    rowS=sum(val(A,u,y)>sv for y in range(1,n+1)if y!=u)
    rowR=sum(val(B,u,y)<rv for y in range(1,n+1)if y!=u)
    occ.append((k,h+1,u,v,w,j,sv,rv,s,r,F(dominates,len(keep)),rowS,rowR,n))
   targetcounts.append((k,h+1,local));m=[a+b for a,b in zip(m,local)];rowstat.append((k,h+1,F(sum(sa),len(sa))-F(sum(a for a,b in kept),len(kept)),F(sum(ra),len(ra))-F(sum(b for a,b in kept),len(kept))))
 assert m==[134,113,2,268] and len(occ)==517 and sum(t[2][0]>0 for t in targetcounts)==23
 assert len({(v[0],v[2],v[3])for v in occ})==517
 assert sum(v[11]*100<(v[13]-1)*5 and v[12]*100<(v[13]-1)*5 and v[5]==0 for v in occ)==89
 print('replaceable real tails counts old dominates,new dominates,tiedcomponent,mixed',m,'distinct by old',list(map(lambda j:len(cover[j]),range(4))),'number of targets with case',*[sum(t[2][i]>0 for t in targetcounts)for i in range(4)])
 print('mean on broken vs kept positive/negative same-target',[(sum(t[i]>0 for t in rowstat),sum(t[i]<0 for t in rowstat))for i in (2,3)])
 for t in (F(1,2),F(9,10)):
  print('broken dominates kept overlap threshold',t,sum(v[10]>=t for v in occ),sum(v[10]>=t and v[5]==0 for v in occ))
 for t in (5,10,25):
  print('old top in S and R within true outgoing row (strictly better count)',t,sum(v[11]*100<(v[13]-1)*t and v[12]*100<(v[13]-1)*t for v in occ),sum(v[11]*100<(v[13]-1)*t and v[12]*100<(v[13]-1)*t and v[5]==0 for v in occ))
 cand=sorted((v for v in occ if v[5]==0 and v[1]==1),key=lambda v:-v[10]);print('highest pairwise domination among graph-winner lost common arcs where new outgoing worse in both',cand[:3])
if __name__=='__main__':
 if sys.argv[1]=='--cache':attrs(*cached(sys.argv[2]))
 else:
  with open(sys.argv[1],encoding='utf-8-sig')as fh:T=[json.loads(l)for l in fh if l.strip()]
  A=[]
  for f in sys.argv[2:5]:
   with open(f,encoding='utf-8-sig')as fh:A+=list(csv.DictReader(fh))
  D={}
  for k in {x['case']for x in T}:
   t=[x for x in T if x['case']==k];d={tuple(x['root'])for x in t}|{tuple(x['target'])for x in t};o=[x for x in A if x['case']==k and ('width'not in x or str(x['width'])=='4')];assert all(x['input_sha']==t[0]['input']for x in o);d.update(tuple(map(int,x['order'].split()))for x in o);D[k]=d
  attrs(T,D)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T593_near_half_energy.py

<!-- EXACT_SOURCE {"name":"verify_T593_near_half_energy.py","bytes":2401,"sha256":"0f9ac97d97a835a1fc67bfde0e6c787a72ae9ec9a74008206c43ddabf82d9961"} -->
~~~~python
"""Far-window energy of a numerical statistic for already given permutations. Only slot counts; no contestant inputs, routes or solver.
Exact elementary near-half bounds cross-checked against a small Fraction normal-equation reference and fixed T581 certified intervals."""
import math
from fractions import Fraction as F
from verify_T581_all_window_fee_projection import small_normal,interval
def bnds(n,w,l0=None):
 d=n-2*w;assert 0<d<=w;U=F(d*(d+2),6);g=[F(j*(j+1),2*(d+1))for j in range(1,d+1)];V=2*sum(t*t for t in g);assert sum(g)==U
 s=(w+d+1)//2;assert s>=d;hi1=V/s-U*U/s**2
 lo=V/(w+2*d);den=2*sum((w+j)*g[j-1]**2 for j in range(1,d+1))+2*U*U;lo1=V**2/den;assert 0<lo<=lo1
 ell=l0 if l0 is not None else min(w-d,max(1,math.isqrt(max(1,w*d))))
 assert 0<=ell<=w-d
 sh=w-ell;h=d+ell+1;blocks=(sh+h-1)//h;hi2=V/sh+(2+blocks)*U**2/sh**2
 return U,V,lo1,min(hi1,hi2),hi1,hi2,ell
def exactramp(n,w):
 d=n-2*w;mid=[F(d+1-k,d+1)for k in range(1,d+1)];a=[F(1)]*w+mid+[F(0)]*w;assert len(a)==n
 rv=[F(0)]*n;sq=F(0)
 for i in range(n):
  for j in range(i+w,n):r=1-a[i]+a[j];sq+=r*r;rv[i]+=r;rv[j]-=r
 U,V,lo,hi,*_=bnds(n,w);exp=[F(j*(j+1),2*(d+1))for j in range(d,0,-1)]+[F(0)]*(n-2*d)+[-F(j*(j+1),2*(d+1))for j in range(1,d+1)]
 assert rv==exp and sq==U and sum(x*x for x in rv)==V
 return U
def explicit(n,w,ell):
 d=n-2*w;U,V,lo,hi,h1,h2,k=bnds(n,w,ell);s=w-ell;h=d+ell+1
 bb=[F(j*(j+1),2*(d+1))for j in range(d,0,-1)];b=bb+[F(0)]*(n-2*d)+[-x for x in bb[::-1]];div=[F(0)]*n;cost=F(0)
 for i in range(s):
  for k in range(s):
   j=n-s+k;u=(b[i]-b[j])/s
   if i//h==k//h:u-=U/(s*min(h,s-i//h*h))
   if u:
    assert j-i>=w;div[i]+=u;div[j]-=u;cost+=u*u
 assert div==b and cost<=h2
def run():
 ct=0
 for n in range(3,24):
  for w in range(1,n):
   if not 0<n-2*w<=w:continue
   U=exactramp(n,w);a,E=small_normal(n,w);U,V,lo,hi,h1,h2,ell=bnds(n,w);assert lo<=U-E<=hi
   for t in {0,ell,w-(n-2*w)}:explicit(n,w,t)
   ct+=1
 print('exact small (n,w) measures and explicit balanced flows:',ct)
 for n,w in [(499,249),(500,249),(500,245),(500,240),(500,225),(500,200),(500,167)]:
  d=n-2*w;U,V,lo,hi,*_=bnds(n,w);f=F(6,(n-1)*(n-2));el,eh=interval(n,w);el/=f;eh/=f
  assert U-hi<=el<=eh<=U-lo
  print(n,w,d,'Etrial',float(U),'E bounds',float(U-hi),float(U-lo),'true',float(el),float(eh),'true correction/(V/w)',float((U-eh)/(V/w)),'rho',float(el*f),'finite leading',float(U*f))
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T594_short_window_series.py

<!-- EXACT_SOURCE {"name":"verify_T594_short_window_series.py","bytes":1701,"sha256":"b765b2e87ead5acc9121edbcc572519bd7f6ab53f41ec8b9654fe9b5cbb60abc"} -->
~~~~python
"""Short-window series for the value error on a uniformly random existing ordering; position graph only.
Exact rational series and rigorous tail with integer Laplacian bracket; no target graph, optimization candidates or solver."""
from fractions import Fraction as F
import math
from verify_T581_all_window_fee_projection import small_normal,interval
def short(n,h,K):
 assert h>=1 and 4*h<n and K>=0
 J=[(i,j)for i in range(n)for j in range(i+1,min(n,i+h+1))]
 vv=[0]*n;S=0
 for i,j in J:
  t=n-2*(j-i);vv[i]+=t;vv[j]-=t;S+=t*t
 # b integer-scaled by n and sign immaterial in quadratic series.
 sf=sum(vv);assert sf==0 and all(not x for x in vv[h:n-h]);u=vv[:];moments=[];base=F((n-1)*(n-2),6)-F(S,n*n)
 for k in range(K+2):
  moments.append(sum(x*y for x,y in zip(vv,u)))
  new=[0]*n
  for i,j in J:d=u[i]-u[j];new[i]+=d;new[j]-=d
  u=new
 assert all(x>=0 for x in moments)
 loss=sum(F(t,n**(k+3))for k,t in enumerate(moments[:K+1]));rem=F(moments[K+1],n**(K+4))/(1-F(4*h,n));scale=F(6,(n-1)*(n-2))
 return (base-loss-rem)*scale,(base-loss)*scale
def approx(n,h):
 return 1-F(6*h,n)+F(15*h*h-3*h,n*n)-F(20*h**3-15*h*h+7*h,n**3)
def run():
 ct=0
 for n in range(5,25):
  for h in range(1,(n-1)//4+1):
   e=small_normal(n,h+1)[1]*F(6,(n-1)*(n-2));a,b=short(n,h,3);assert a<=e<=b
   a1,b1=short(n,h,2);assert a1<=a<=b<=b1;ct+=1
 print('exact small graphs:',ct)
 for w in (2,8,16,32,64,100):
  n=500;h=w-1;tr=interval(n,w);a,b=short(n,h,5);a0,b0=short(n,h,0)
  assert a<=tr[1] and tr[0]<=b and a0<=a<=b<=b0
  print(n,w,'polynomial %.11f, certified 6 term [%.13f,%.13f], independent rho, widths'%(float(approx(n,h)),float(a),float(b)),float(tr[0]),float(b-a),float(b0-a0))
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T595_macroscopic_mask.py

<!-- EXACT_SOURCE {"name":"verify_T595_macroscopic_mask.py","bytes":2436,"sha256":"6aabaef4567974e93b27e6cb121a48df55458a38b2b49631de88096751c8eeee"} -->
~~~~python
"""Position-mask statistics only. No contest instance/solver/search. 
Exact polynomial, positive log interval, sampled undifferentiated continuous equations,
and exact-discrete interval from T581 on four unweighted position graphs."""
from fractions import Fraction as F
import math
from verify_T581_all_window_fee_projection import interval
a=F(11,24);d=1-2*a;b=1-a
A=(1-d*d)*(1-5*d*d);B=24*d-40*d**3
C=b*(A/d+B)/(A-a*B);N=3*b*b
assert (C,N)==(F(302809,2178), F(169,192))
poly=[F(1),0,-6,0,5]
for j,v in enumerate(poly):
    assert (j+2)*(j+1)*(poly[j+2] if j+2<len(poly) else 0)+(12-j*(j-1))*v==0
# log(a/d)=2 atanh(9/13), omitted tail is positive and geometrically bounded.
x=F(9,13);m=110
lr=2*sum((x**(2*k+1)/(2*k+1) for k in range(m)),F(0))
er=2*x**(2*m+1)/((2*m+1)*(1-x*x))
lo,hi=N/(C+lr+er),N/(C+lr)
assert hi-lo<F(1,10**37)
rho=float((lo+hi)/2)
a,d,b,A,B=map(float,[a,d,b,A,B])
def J(x):return math.log(x/(b-x))/b**2+1/(b*(b-x))
c=-rho/6;k=(0.5-c*J(d))*a/A
def h(x):
    z=2*(a+x)-1
    return k*(1-z*z)*(1-5*z*z)
def hp(x):
    z=2*(a+x)-1
    return k*(-24*z+40*z**3)
def g(x):
    if x>0.5:return -g(1-x)
    if x<d:return 1-h(x)/(b-x)
    if x<a:return 0.5+c*J(x)
    return hp(x-a)
def integ(fun,t,s):
    cuts=[t]+[z for z in [d,a,0.5,1-a,1-d] if t<z<s]+[s]
    total=0.
    for u,v in zip(cuts,cuts[1:]):
        n=max(16,2*int((v-u)*800));step=(v-u)/n
        total+=step/3*(fun(u)+fun(v)+sum((4 if j%2 else 2)*fun(u+j*step) for j in range(1,n)))
    return total
def divergence(x):
    l=max(0.,x-a);r=max(0.,1-x-a)
    return r-l-(r+l)*g(x)+integ(g,0.,l)+integ(g,1-r,1.)
if __name__=='__main__':
    print('exact rho = (169/192)/(302809/2178 + log(11/2)); center %.15g; rational interval width %.2g'%(rho,float(hi-lo)))
    print('k,c',k,c)
    assert abs(k*B-(0.5+c*J(a)))<1e-12
    pts=[i/48 for i in range(49)]+[d,a,0.5,1-a,1-d]
    mx=max(abs(divergence(z)) for z in pts)
    print('max sampled undifferentiated continuous Euler residual',mx)
    assert mx<2e-10
    def rminusl(x):return max(0.,1-x-a)-max(0.,x-a)
    direct=6*(b*b/2-integ(lambda x:rminusl(x)*g(x),0.,1.))
    assert abs(direct-rho)<5e-10
    err=[]
    for n in (48,120,240,480):
        w=n*11//24;lower,upper=interval(n,w);v=float((upper+lower)/2)
        assert upper-lower<F(1,10**10);err.append(v-rho)
        print('discrete n,w,rho,normalized excess',n,w,round(v,13),round(n*(v-rho),8))
    assert all(x>y>0 for x,y in zip(err,err[1:]))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T596_fixed_exchange_debt.py

<!-- EXACT_SOURCE {"name":"verify_T596_fixed_exchange_debt.py","bytes":7560,"sha256":"9fe680cd9828f05bdf4ebfab17ee48ae45b005f6012a006ae072b56427046463"} -->
~~~~python
"""Attribution for two supplied existing words. No generated candidate, no contest search."""
import sys,math,collections,statistics
from fractions import Fraction as F
import numpy as np
from verify_T591_protected_consensus import cached,succ
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def classify(a,b):
 return 2 if a<0 and b>0 else 1 if a>0 and b<0 else 0
def single(z,P,H,pe,he):
 n=len(P);sp,sh=succ(P),succ(H);ip={v:u for u,v in enumerate(sp)}
 group={};cs=[]
 for u in range(n+1):
  if sp[u]==sh[u]or u in group:continue
  s=[];v=u
  while v not in group:group[v]=len(cs);s.append(v);v=ip[sh[v]]
  assert v==u and len(s)>=2;cs.append(s)
 for u in range(n+1):
  v=u;p=[]
  while v not in group:p.append(v);v=sp[v]
  for k in p:group[k]=group[v]
 assert len(group)==n+1
 ix,O,p,S,R=z[0],z[3],z[4],z[7],z[8];B=z[2]; M=len(cs)
 def w(U,u,v):return int(U[ix[u-1],ix[v-1]]) if u and v else 0
 ds=[sum(w(S,u,sh[u])-w(S,u,sp[u])for u in s)for s in cs];de=[sum(w(R,u,sh[u])-w(R,u,sp[u])for u in s)for s in cs]
 assert sum(ds)==he[1]-pe[1] and sum(de)==he[2]-pe[2]
 derv=sorted(q/(he[1]-pe[1]) for q in sign_bounds(he[1],0,0,pe[1],0,0,1,5)) if he[1]!=pe[1] else [F(1,pe[1])]*2
 ii,jj=np.triu_indices(n,1);ph=dict(zip(H,range(n)));q=np.array([ph[i]for i in P]);flip=q[ii]>q[jj];ii,jj=ii[flip],jj[flip];zP=np.array([ix[v-1]for v in P]);i,j=zP[ii],zP[jj];dc=O[j]*p[i]-O[i]*p[j];assert int(dc.sum())==he[0]-pe[0]
 gg=np.array([group[v]for v in P],dtype=int);gi,gj=gg[ii],gg[jj];same=gi==gj
 uv=np.zeros(M,dtype=np.int64);neg=np.zeros(M,dtype=np.int64);pos=np.zeros(M,dtype=np.int64)
 np.add.at(uv,gi[same],dc[same])
 for dest,mask in ((neg,(~same)&(dc<0)),(pos,(~same)&(dc>0))):
  np.add.at(dest,gi[mask],dc[mask]);np.add.at(dest,gj[mask],dc[mask])
 assert int((2*uv+neg+pos).sum())==2*int(dc.sum())
 T=[]
 for i in range(M):
  s,e=ds[i],de[i];v=sorted(x*s for x in derv);ad=(v[0]-F(e,500000),v[1]-F(e,500000))
  clamp=lambda f:1 if f[0]>0 else -1 if f[1]<0 else 0
  assert clamp(ad)!=0 or s==e==0
  rr=(ad[0]-F(int(uv[i]+pos[i]),B),ad[1]-F(int(uv[i]+neg[i]),B))
  sym=sum(ad)/2-F(int(2*uv[i]+neg[i]+pos[i]),2*B)
  T.append((len(cs[i]),s,e,clamp(ad),clamp(rr),sym,tuple(cs[i]),tuple(map(int,(uv[i],neg[i],pos[i])))))
 return T,group,sp,sh
def run(T,D):
 allrows=[];matched=[];adjrows=[];panels={};best=[]
 for k,raw in sorted(D.items()):
  t=next(v for v in T if v['case']==k);n=len(t['root']);z=graph(k[5:-len(str(n))],n);assert z[-1]==t['input']
  ev={tuple(w):evaluate(z,w)for w in raw};W=sorted(ev,key=lambda w:ev[w][-1],reverse=True);E=[set(zip(w,w[1:]))for w in W]
  val=lambda M,u,v:int(M[z[0][u-1],z[0][v-1]])
  for j in range(len(W)-1):
   for l in range(j+1,len(W)):
    H,P=W[j],W[l];ar,gr,sp,sh=single(z,P,H,ev[P],ev[H]);r=(k,j+1,l+1,ar);allrows.append(r)
    if l==j+1:
     adjrows.append(r)
     if l+1<len(W):
      broken=set.intersection(*E[l:])-E[j]
      for u,v in broken:
       newtail=sh[u];ih={b:a for a,b in enumerate(sh)};other=ih[v];s,risk=z[7:9]
       def comp(x,y):
        if x==0 or y==0:return -1
        return int(val(s,u,v)>val(s,x,y) and val(risk,u,v)<val(risk,x,y))
       assert gr[u]==gr[other]
       comp1,comp2=comp(u,newtail),comp(other,v);a=ar[gr[u]]
       matched.append((k,j+1,l+1,u,v,comp1,comp2,gr[u],a[0],a[1],a[2],a[3],a[4],float(a[5])))
  for t in [v for v in T if v['case']==k]:
   P,H=tuple(t['root']),tuple(t['target']);a=single(z,P,H,ev[P],ev[H])[0];panels[(k,t['tag'])]=a
 def sr(ar):
  a=[r for _,_,_,l in ar for r in l];print('transitions/cycles',len(ar),len(a),'countDeltaS,R strictly both bad/good',sum(x[1]<0 and x[2]>0 for x in a),sum(x[1]>0 and x[2]<0 for x in a),'seam negative/positive',sum(x[3]<0 for x in a),sum(x[3]>0 for x in a),'for all inversion allocations neg/unsure/pos',*[sum(x[4]==k for x in a)for k in (-1,0,1)],'has nonempty certified negative group',sum(any(x[4]<0 for x in l) for _,_,_,l in ar),'all adjacency negative',sum(all(x[3]<0 for x in l)for _,_,_,l in ar),'all adjacency positive',sum(all(x[3]>0 for x in l)for _,_,_,l in ar),'mixed signs',sum(any(x[3]<0 for x in l)and any(x[3]>0 for x in l)for _,_,_,l in ar))
 sr(allrows);sr(adjrows);sr([(k,t,t,v)for (k,t),v in panels.items()])
 print('matched',len(matched),'both alternatives real',sum(min(x[5:7])>=0 for x in matched),'worse same tail/head/both',*[sum(p(x)for x in matched)for p in [lambda x:x[5]==1,lambda x:x[6]==1,lambda x:x[5]==x[6]==1]])
 for name,ex in [('all',matched),('tail_loss',[x for x in matched if x[5]==1]),('both_end_loss',[x for x in matched if x[5]==x[6]==1])]:
  print(name,'rows',len(ex),'adjcycle negative, certneg,certpos',*[sum(x[i]==q for x in ex)for i,q in [(11,-1),(12,-1),(12,1)]],'unique underlying group',len({(x[0],x[1],x[7])for x in ex}), 'targets',len({(x[0],x[1])for x in ex}))
 print('double loss best target examples',sorted([x for x in matched if x[1]==1 and x[5]==x[6]==1],key=lambda x:x[13])[:5])
 for (k,t),a in sorted(panels.items()):print('first',k,t,'cycles',len(a),'bad seam',sum(x[3]<0 for x in a),'robust debit',sum(x[4]<0 for x in a))
 return allrows,adjrows,panels,matched

def original(args):
 import csv,json
 with open(args[0],encoding='utf-8-sig')as fh:T=[json.loads(x)for x in fh if x.strip()]
 extra=[]
 for fn in args[1:4]:
  with open(fn,encoding='utf-8-sig')as fh:extra+=list(csv.DictReader(fh))
 D={}
 for k in {t['case']for t in T}:
  ts=[t for t in T if t['case']==k];ww={tuple(x['root'])for x in ts}|{tuple(x['target'])for x in ts};rr=[x for x in extra if x['case']==k and ('width'not in x or str(x['width'])=='4')]
  assert all(x['input_sha']==ts[0]['input']for x in rr);ww.update(tuple(map(int,x['order'].split()))for x in rr);D[k]=ww
 return T,D
def witness(T):
 t=next(r for r in T if r['case']=='dev3-dense480' and r['tag']=='T43_2')
 P,H=tuple(t['root']),tuple(t['target']);z=graph('dense',480);assert t['input']==z[-1]
 pe,he=evaluate(z,P),evaluate(z,H);v,gr,sp,sh=single(z,P,H,pe,he);u=gr[22];a=v[u]
 assert len(a[6])==12 and sum(gr[x]==u for x in P)==41 and (a[1],a[2],a[7])==(-5671,628,(1340500124,-7505774500,7434627372))
 # Second implementation: compare canonical unordered labels and recompute both endpoint bills from physical rank; no use of source-order inverted triangle.
 rP,rH={x:i for i,x in enumerate(P)},{x:i for i,x in enumerate(H)}
 ix,O,p=z[0],z[3],z[4];inside=down=up=0
 for x in range(1,481):
  for y in range(1,x):
   if (rP[x]<rP[y])==(rH[x]<rH[y]):continue
   a0,b0=(x,y)if rH[x]<rH[y]else(y,x)
   new=int(O[ix[a0-1]])*int(p[ix[b0-1]]);old=int(O[ix[b0-1]])*int(p[ix[a0-1]])
   delta=new-old
   if gr[x]==u and gr[y]==u:inside+=delta
   elif gr[x]==u or gr[y]==u:down+=min(delta,0);up+=max(delta,0)
 assert (inside,down,up)==a[7]and a[4]==-1
 print('dense480 supplied first gain',pe[-1],he[-1],'; witness cycle tails',a[6],'; dS,dR,partitionCost',a[1:3],a[7])
def validate(T,D):
 a,b,p,m=run(T,D);flat=[x for *_,s in a for x in s]
 assert len(a)==244 and len(flat)==2294 and sum(x[4]<0 for x in flat)==298 and sum(any(x[4]<0 for x in t[-1])for t in a)==166
 assert len(b)==48 and sum(any(x[4]<0 for x in t[-1])for t in b)==28
 assert len(p)==12 and sum(any(x[4]<0 for x in l)for l in p.values())==7
 assert len(m)==518 and len({(x[0],x[3],x[4])for x in m})==518 and sum(x[5]==x[6]==1 for x in m)==47
 assert sum(x[5]==x[6]==1 and x[11]<0 for x in m)==32 and sum(x[5]==x[6]==1 and x[12]<0 for x in m)==5
 witness(T)
if __name__=='__main__':
 validate(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T597_coalition_debt.py

<!-- EXACT_SOURCE {"name":"verify_T597_coalition_debt.py","bytes":5698,"sha256":"198934e08e854dd425b94f48a0a412414522b1784fdcfb44173dee16368175d7"} -->
~~~~python
"""A posteriori imbalance of a pair of fully specified permutations. No new word, optimization of a score, or contest solver. Integer max-flow is only on the loss-allocation ledger."""
from collections import deque,Counter
from fractions import Fraction as F
import sys,math,itertools,statistics
import numpy as np
from verify_T596_fixed_exchange_debt import original,cached,graph,evaluate,single,sign_bounds
def maxcover(b,es):
 # Group -> pair-of-groups flow, only to assign existing discrepancy bills.
 m=len(b);s=m+len(es);t=s+1;D=[max(0,-z)for z in b];total=sum(D);g=[[]for _ in range(t+1)]
 def add(u,v,c):
  if c:
   a=[v,len(g[v]),c];d=[u,len(g[u]),0];g[u].append(a);g[v].append(d)
 for i,d in enumerate(D):add(s,i,d)
 for j,(i,l,k)in enumerate(es):
  k0=m+j;add(i,k0,total+1);add(l,k0,total+1);add(k0,t,k)
 flow=0
 while True:
  h=[-1]*len(g);h[s]=0;q=deque([s])
  while q:
   u=q.popleft()
   for v,rev,c in g[u]:
    if c and h[v]<0:h[v]=h[u]+1;q.append(v)
  if h[t]<0:break
  ind=[0]*len(g)
  def augment(u,request):
   if u==t:return request
   while ind[u]<len(g[u]):
    e=g[u][ind[u]];v,rev,c=e
    if c and h[v]==h[u]+1:
     delta=augment(v,min(c,request))
     if delta:e[2]-=delta;g[v][rev][2]+=delta;return delta
    ind[u]+=1
   return 0
  while (v:=augment(s,total+1)):flow+=v
 X={i for i in range(m)if h[i]>=0};w=sum(D[i]for i in X)-sum(k for i,j,k in es if i in X or j in X)
 assert w==total-flow and all(D[i]>0 for i in X);return w,X
def ledger(z,P,H,pe,he,concise=False):
 a,gr,sp,sh=single(z,P,H,pe,he);m=len(a);n=len(P);B=z[2];dd=10**24;scale=dd*500000*B;cp=[]
 sl=sorted(x/(he[1]-pe[1])for x in sign_bounds(he[1],0,0,pe[1],0,0,1,6))if he[1]!=pe[1]else [F(1,pe[1])]*2;ll=math.floor(sl[0]*dd);lh=math.ceil(sl[1]*dd)
 pairs=np.zeros((m,m),dtype=np.int64);i,j=np.triu_indices(n,1);qpos=dict(zip(H,range(n)));r=np.array([qpos[v]for v in P]);f=r[i]>r[j];i,j=i[f],j[f];gs=np.array([gr[v]for v in P]);g1=gs[i];g2=gs[j];f=g1!=g2;i,j=i[f],j[f];g1,g2=g1[f],g2[f];ix=np.array([z[0][v-1]for v in P]);o,p=z[3:5];v=abs(o[ix[j]]*p[ix[i]]-o[ix[i]]*p[ix[j]]);np.add.at(pairs,(np.minimum(g1,g2),np.maximum(g1,g2)),v)
 b0=[];b1=[];E=[]
 for i,(size,ds,dr,ac,cc,sym,ids,(internal,neg,pos))in enumerate(a):
  assert int(pairs[i,:].sum()+pairs[:,i].sum())==pos-neg
  fixed=dr*dd*B+(internal+pos)*dd*500000
  x,y=sorted(z1*ds for z1 in (ll,lh));b0.append(x*500000*B-fixed);b1.append(y*500000*B-fixed)
  E.extend((i,j,int(pairs[i,j])*dd*500000)for j in range(i+1,m)if pairs[i,j])
 lo,X=maxcover(b1,E);hi,Y=maxcover(b0,E)
 assert lo<=hi and (lo>0)==(hi>0) and hi-lo<=sum(y-x for x,y in zip(b0,b1))
 solo=sum(x[4]<0 for x in a);assert not solo or lo>0
 mx=max((max(0,-b0[i])-sum(k for u,v,k in E if i in(u,v)) for i in range(m)),default=0);assert (mx>0)==(solo>0)
 # For small ledgers, recheck the exact optimum by all cut subsets and no flow.
 if m<=9:
  cert=0
  for bits in itertools.product((0,1),repeat=m):
   val=-sum(v*y for v,y in zip(b1,bits))-sum(k for i,j,k in E if bits[i]or bits[j])
   cert=max(cert,val)
  assert cert==lo
 ds=sign_bounds(he[1],he[2],he[0],pe[1],pe[2],pe[0],B,6);assert ds[0]>0
 return m,solo,F(lo,scale),F(hi,scale),tuple(sorted(X)),float((ds[0]+ds[1])/2),[a[i][6]for i in sorted(X)],b0,b1,E,scale
def main(T,D):
 A=[];F0=[];A1=[];cases=[]
 for k,raw in sorted(D.items()):
  tt=[t for t in T if t['case']==k];n=len(tt[0]['root']);z=graph(k[5:-len(str(n))],n);assert z[-1]==tt[0]['input']
  ee={tuple(w):evaluate(z,w)for w in raw};W=sorted(ee,key=lambda w:ee[w][-1],reverse=True)
  for i,h in enumerate(W):
   for j,p in enumerate(W[i+1:],i+1):
    tag=[t['tag']for t in tt if tuple(t['root'])==p and tuple(t['target'])==h]
    m,s,lo,hi,X,logv,groups,b0,b1,E,scale=ledger(z,p,h,ee[p],ee[h]);row=(k,i+1,j+1,m,s,lo,hi,X,logv,groups);A.append(row)
    if j==i+1:A1.append(row)
    for v in tag:F0.append((v,row))
    if lo>0 and not s:
     # Keep one concrete certified group deficit and independent minimal size if small.
     den=scale;mincard=None
     for a in range(2,min(m,4)+1):
      for U in itertools.combinations(range(m),a):
       deficit=-sum(b1[t]for t in U)-sum(k for i,j,k in E if i in U or j in U)
       if deficit>0:mincard=(a,U,F(deficit,den));break
      if mincard:break
     cases.append((row,mincard))
 def pr(A):
  pos=[r for r in A if r[5]>0];hs=[r for r in pos if r[4]==0]
  print('n,has solitary loss,has mandatory aggregate loss,only hidden coalition,zero even pessimistic',len(A),sum(bool(r[4])for r in A),len(pos),len(hs),sum(not r[6]for r in A),'median exact-bracket debt',float(statistics.median(r[5]for r in A)), 'median ratios among positive',statistics.median(float(r[5])/r[8]for r in pos),'maxwidth',max(float(r[6]-r[5])for r in A))
 pr(A);pr(A1);pr([r for _,r in F0]);print('panel observations',[(tag,r[0],r[3],r[4],round(float(r[5]),8))for tag,r in F0])
 for r,v in sorted(cases,key=lambda t:(t[0][3],-float(t[0][5])))[:6]:print('coalitional case',r[:5],'min indiv+ vs certified debt',float(r[5]),'global gain',r[8],'maxdeficit set',r[7],'; first small card positive',None if v is None else(v[0],v[1],float(v[2])), 'tails',r[9])
 return A,A1,F0,cases

def validated(T,D):
 a,ne,p,c=main(T,D)
 assert (len(a),sum(r[5]>0 for r in a),sum(bool(r[4])for r in a))==(244,177,166)
 assert (len(ne),sum(r[5]>0 for r in ne))==(48,31)
 assert (len(p),sum(r[5]>0 for _,r in p))==(12,8) and len(c)==11
 w=next(r for t,r in p if t=='T43_2'and r[0]=='dev3-mix500')
 assert w[3:5]==(4,0)and w[7]==(0,2)and F(45327,10**8)<w[5]<w[6]<F(45328,10**8)
 print('hidden-coalition pairs by graph (not independent)',Counter(r[0]for r,_ in c))
if __name__=='__main__':validated(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->
