# CHECKS 04 | source-preserving private CF2291A research record


## verify_T570_eight_fixed_roots.py

<!-- EXACT_SOURCE {"name":"verify_T570_eight_fixed_roots.py","bytes":1884,"sha256":"595f0767ab8cd4e26803f8733c0e7e0e3130ae1a9a2dbef96e624dfd5eb31e38"} -->
~~~~python
"""Eight fixed old-root/first-teacher certificates in the 12 archived R groups with at most seven nontrivial cycles, no contest solver.
Input: R/offline10h/evidence/t59-proof.jsonl. Requires other fixed graph verification files alongside.
"""
import sys,json
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import successor,components,evaluate
from verify_T541_true_scores import sign_bounds
def run(T):
 assert len(T)==12;data={};logs=[];allk=[]
 for t in T:
  a,b=successor(t['root']),successor(t['target']);j={x:i for i,x in enumerate(a)};cy=[s for s in components([j[v]for v in b])if len(s)>1];allk.append(len(cy))
  if len(cy)>7:continue
  n=len(a)-1;k=t['case'].removeprefix('dev3-').removesuffix(str(n));g=data.get(k)
  if g is None:g=data[k]=graph(k,n)
  assert g[-1]==t['input']
  v=evaluate(g,t['target']);positive=route=legal=0;best=None;ctT=0
  for mask in range(1<<len(cy)):
   h=a[:]
   for i,s in enumerate(cy):
    if mask>>i&1:
     for x in s:h[x]=b[x]
   d=components(h)
   if len(d)!=1:continue
   w=d[0][1:];s=evaluate(g,w);route+=1
   if any(s[3:6]):continue
   if w==t['target']:ctT+=1
   else:
    lb,ub=sign_bounds(s[1],s[2],s[0],v[1],v[2],v[0],g[2],3)
    assert lb>0 or ub<0;positive+=int(lb>0)
   legal+=1
   if best is None or s[-1]>best[-1]:best=s
  assert ctT==1
  ends=t['root'][0]==t['target'][0],t['root'][-1]==t['target'][-1]
  row=(k,t['tag'],len(cy),route,legal,positive,round(best[-1],9),ends);logs.append(row);print(*row)
 assert sorted(allk)==[1,2,3,4,6,6,6,7,14,15,19,19]
 assert [sum(2**x[2]for x in logs),sum(x[3]for x in logs),sum(x[4]for x in logs),sum(x[5]for x in logs)]==[350,36,24,3]
 assert [x[0]for x in logs if x[5]]==['chains8']and [x[0]for x in logs if not all(x[-1])]==['free']
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(l)for l in f if l.strip()])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T571_fixed_real_endpoints.py

<!-- EXACT_SOURCE {"name":"verify_T571_fixed_real_endpoints.py","bytes":6595,"sha256":"101d80136a4332dadb989b8ee5ade771409e143d3d8e2ceb4441bdf460ef7635"} -->
~~~~python
"""Finite audit of exactly two archived open-end real-edge supports on R/dev3-free400; not a competition solver.
Only matching enumeration in the two given degree-two colored graphs. Input: R t59-proof.jsonl.
The evaluator reconstructs the existing offline graph and checks its complete SHA. No network, no writes.
"""
import sys,json,itertools,collections,hashlib
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def checkpair(z,P,Q,mode):
 n=400;assert len(P)==len(Q)==n and mode in ('rootP','twoP')
 Z={i:set()for i in range(1,2*n+1)}
 edgeP=set(zip(P,P[1:]));edgeQ=set(zip(Q,Q[1:]))
 for i,j in edgeP|edgeQ:Z[i].add(j+n);Z[j+n].add(i)
 def pieces(S):
  S=set(S);out=[]
  while S:
   comp=set();stack=[min(S)]
   while stack:
    v=stack.pop()
    if v in comp:continue
    comp.add(v);stack.extend((Z[v]&S)-comp)
   S-=comp;ends=[v for v in comp if len(Z[v]&comp)<2];v=min(ends or comp);w=[]
   while True:
    w.append(v);nb=sorted((Z[v]&comp)-set(w))
    if not nb:break
    v=nb[0]
   assert len(comp)==len(w);out.append((not ends,w))
  return out
 def edge(a,b):
  assert b in Z[a];return (a,b-n)if a<=n else(b,a-n)
 def forced(w):return [edge(a,b)for a,b in zip(w[::2],w[1::2])]
 groups=pieces(Z);counts=collections.Counter((cy,sum(i<=n for i in w),sum(i>n for i in w))for cy,w in groups)
 C=[w for cy,w in groups if cy];D=[w for cy,w in groups if not cy]
 if mode=='rootP':
  assert sorted(len(s)//2 for s in C)==[2,2,4,14]and sorted(map(len,D))==[2]*225+[59,247]
 else:
  assert sorted(len(s)//2 for s in C)==[2,9,15,15,16,56]and sorted(map(len,D))==[2]*220+[36,98]
 assert all(len(w)%2==0 for w in C)
 # Each option is a verified matching of the original degree-two component with
 # the named missing (left = end, right = start). No optimization or pruning.
 def rm(w,holes):
  res=[];part=[]
  for v in w+[None]:
   if v is None or v in holes:
    if len(part)%2:return None
    res.extend(forced(part));part=[]
   else:part.append(v)
  return res
 def near(w,cy):
  out=[]
  for end in [v for v in w if v<=n]:
   for b in [v for v in w if v>n]:
    q=w
    if cy:
     j=q.index(end);q=q[j:]+q[:j]
    r=rm(q,{end,b})
    if r is not None:out.append((end,b-n,r))
  return out
 for w in C:
  assert len(set(forced(w))&set(forced(w[1:]+w[:1])))==0
 expected=(59520,229088)[mode=='twoP'];best=None;kw=None;rows=collections.Counter();ep=collections.Counter();costRange=[None,None];bestEndpoints=collections.defaultdict(lambda:None);ctEligible=0;otherMax=None;others=[];otherword=None;R0,PH=[evaluate(z,w)for w in (P,Q)]
 def judge(adj,start,end):
  nonlocal best,kw,otherMax,ctEligible,otherword
  rows['match']+=1;want=adj[end];adj[end]=0
  w=[];v=start
  while v:w.append(v);v=adj[v]
  adj[end]=want
  if len(w)!=n:return
  assert w[-1]==end;rows['route']+=1
  aux=(start in (P[0],Q[0]),end in(P[-1],Q[-1]));x=evaluate(z,w);assert x[3:5]==(0,0)
  ep[(aux,'route')]+=1
  if x[5]:rows['over']+=1;return
  ep[(aux,'legal')]+=1;rows['legal']+=1
  if best is None or x[-1]>best[-1]:best,kw=x,w
  last=bestEndpoints[aux]
  if last is None or x[-1]>last[-1]:bestEndpoints[aux]=x
  if w!=P and w!=Q:
   others.append((x[0],x[1],x[2]));assert len(set(w))==400 and set(zip(w,w[1:]))<=edgeP|edgeQ
   if otherMax is None or x[-1]>otherMax[-1]:otherMax,otherword=x,w
  if x[-1]>PH[-1]+1e-12:rows['beatsH']+=1
  if aux==(True,True):ctEligible+=1
  for i,f in enumerate((min,max)):
   costRange[i]=x[0] if costRange[i] is None else f(x[0],costRange[i])
 base=[0]*(n+1);odd=[w for w in D if len(w)%2]
 for w in D:
  if len(w)%2==0:
   for i,j in forced(w):base[i]=j
 if mode=='rootP':
  assert len(odd)==2
  h=next(w for w in odd if w[0]>n);t=next(w for w in odd if w[0]<=n)
  opts=[[ (v if v<=n else v-n,rm(w,{v})) for v in w[::2]] for w in [h,t]];assert [len(a)for a in opts]==[124,30]and all(r is not None for opt in opts for _,r in opt)
 else:
  assert not odd
  # One deficient component; each unchanged cycle independently chooses one of its two perfect matchings.
  pathDef=[u for w in D for u in near(w,False)];cycleDef=[near(w,True)for w in C]
  assert len(pathDef)==1616 and sum(map(len,cycleDef))==3927
 for mask in range(1<<len(C)):
  arc=base[:]
  for j,w in enumerate(C):
   v=w[1:]+w[:1]if mask>>j&1 else w
   for a,b in forced(v):arc[a]=b
  if mode=='rootP':
   for start,ch in opts[0]:
    for a,b in ch:arc[a]=b
    for end,ct in opts[1]:
     for a,b in ct:arc[a]=b
     judge(arc,start,end)
  else:
   allOpts=itertools.chain(pathDef,*(a for j,a in enumerate(cycleDef)if not(mask>>j&1)))
   for end,start,ch in allOpts:
    w=arc[:]
    for a,b in ch:w[a]=b
    judge(w,start,end)
 assert rows['match']==expected and abs(evaluate(z,kw)[-1]-best[-1])<1e-12
 print(mode,'counts',rows,'endtype',dict(ep),'maxes',[(k,v[-1])for k,v in bestEndpoints.items()])
 print('winner',kw[0],kw[-1],best,'wordsha',hashlib.sha256((' '.join(map(str,kw))+'\n').encode()).hexdigest(),'isPQ',kw==P,kw==Q)
 print('otherMax',otherMax,'range',costRange,'first P,Q',R0[-1],PH[-1],'nothrow',ctEligible)
 assert tuple(rows[k]for k in ['route','legal','over','beatsH'])==((444,261,183,0)if mode=='rootP'else(649,410,239,0)) and kw==Q
 assert set(bestEndpoints)=={(False,False),(True,False),(False,True),(True,True)}
 assert len(others)==rows['legal']-2 and len(set(others))==len(others)
 if otherMax is not None:
  a,b=best,otherMax
  # Exact rational log enclosure from each legal nonparent to its reported maximum, and then to each parent.
  assert all((c,t,e)==b[:3]or sign_bounds(b[1],b[2],b[0],t,e,c,z[2],3)[0]>0 for c,t,e in others)
  assert all(sign_bounds(x[1],x[2],x[0],b[1],b[2],b[0],z[2],3)[0]>0 for x in (R0,PH))
  oe=set(zip(otherword,otherword[1:]));print('nonparent max word endpoints,sha,edge deltas vs P/H',otherword[0],otherword[-1],hashlib.sha256((' '.join(map(str,otherword))+'\n').encode()).hexdigest(),len(oe-edgeP),len(oe-edgeQ))
  print('winner vs best nonparent signbounds',list(map(float,sign_bounds(a[1],a[2],a[0],b[1],b[2],b[0],z[2],3))))
 return rows,kw,best
def run(T):
 A=next(x for x in T if (x['case'],x['tag'])==('dev3-free400','T43_2'));B=next(x for x in T if(x['case'],x['tag'])==('dev3-free400','T43_8'));z=graph('free',400)
 assert A['input']==B['input']==z[-1]=='58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948'and A['root']==B['root'];R,L,H=A['root'],B['target'],A['target']
 for x,tag in ((R,'rootP'),(L,'twoP')):checkpair(z,x,H,tag)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(x)for x in f if x.strip()])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T572_fixed_ancestry.py

<!-- EXACT_SOURCE {"name":"verify_T572_fixed_ancestry.py","bytes":3792,"sha256":"d9fde1b43a2c2ce5eac25415eabf5e55d67ea912b7aa5829ddc5c7f193a0d3aa"} -->
~~~~python
"""Static retrospective: 12 archived endpoints, 8 R input SHAs. Input T59,T43 finals,T105 events,T100 winners. No search."""
import csv,json,sys,itertools,math
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def read(t,f,e,w):
 seq=lambda a:list(map(int,a.split()))
 E={(v['case'],v['key']):v for v in e if v['group']=='strong'};gcache={};tab=[];wins=[]
 for r in t:
  k=r['case'];tag=r['tag'];n=len(r['root']);kind=k.removeprefix('dev3-').removesuffix(str(n))
  if k not in gcache:gcache[k]=graph(kind,n)
  z=gcache[k];ix,L,B,o,p,q,Q,S,U,wi,dag,sha=z;assert sha==r['input']
  F=next(v for v in f if v['case']==k and v['version']==tag);F2=next(v for v in f if v['case']==k and v['version']!=tag)
  assert F['input_sha']==F2['input_sha']==sha and F['seconds']==F2['seconds']
  tw=[x for x in t if x['case']==k]
  hs={x['tag']:next((seq(y['order'])for y in w if y['case']==k and y['key']==x['tag']and y['width']=='4'),x['target'])for x in tw}
  assert all((x['target']==hs[x['tag']])==(E[k,x['tag']]['same']=='1')for x in tw)
  H=hs[tag];P=seq(F['order']);root=r['root'];peer=seq(F2['order'])
  def uni(words):return list(dict.fromkeys(tuple(q)for q in words))
  # All first parents on this same graph, both oracle refinements, plus other arm end; NOT honest available-at-start signals.
  W0=uni([root,r['target']]);W1=uni([root]+[x['target']for x in tw]+list(hs.values()));W2=uni(W1+[peer])
  charge=evaluate(z,P);h=evaluate(z,H);Wtop=max((evaluate(z,v)for v in W2),key=lambda v:v[-1])
  assert all(v[3:6]==(0,0,0) for v in [charge,h,Wtop]) and abs(charge[-1]-float(F['score']))<1e-10
  def diff(a,b):return sign_bounds(a[1],a[2],a[0],b[1],b[2],b[0],B,3)
  if P==H:continue
  assert diff(charge,h)[0]>0
  def met(W):
   aset=lambda word:set(zip(word,word[1:]))
   novel=aset(P)-set().union(*(aset(v) for v in W));I=[0]*(n+1)
   for i,j in enumerate(H):I[j]=i
   def pos(a):
    P1=[0]*(n+1)
    for i,j in enumerate(a):P1[j]=i
    return P1
   allPos=[pos(j)for j in W];tpos=pos(P);c=[0,0];val=[0,0];span=[];costH,C0=h[0],charge[0];oo=[0]+[int(o[i])for i in ix];pp=[0]+[int(p[i])for i in ix];ne=len(novel)
   # Pair inversions H to F where H orientation occurs in every word of this given panel.
   for i,u in enumerate(H):
    for v in H[i+1:]:
     if tpos[u]<tpos[v]:continue
     good=all(zp[u]<zp[v]for zp in allPos);jkey=int(good);c[jkey]+=1;val[jkey]+=oo[v]*pp[u]-oo[u]*pp[v]
     if good:span.append(I[v]-I[u])
   assert sum(val)==C0-costH
   return ne,c[1],max(span,default=0),sum(d>32 for d in span),val[1],val[0]
  a,b=met(W1),met(W2)
  row=(kind,tag,len(W2),len(W1),a,b,charge[-1]-Wtop[-1],charge[-1]-h[-1],charge[0]-h[0]);tab.append(row)
  if diff(charge,Wtop)[0]>0:wins.append(row)
  print(kind,tag,'pool(0,1,2)',len(W0),len(W1),len(W2),'(newArcs,unanimous flips,maxspan,n>32,fee consensus vs H,fee rest)',a,b,'beats all',round(row[-3],9),'vs H',round(row[-2],9),'DC',row[-1])
 assert len(tab)==9 and len(wins)==5
 assert [r[:2]for r in wins]==[('blocky','T43_2'),('chains8','T43_8'),('cluster','T43_2'),('gain','T43_8'),('mix','T43_2')]
 assert sum(r[5][0]>0 and r[5][1]>0 for r in tab)==8 and sum(r[5][4]>0 for r in tab)==4 and sum(r[5][4]<0 for r in tab)==4 and sum(r[5][0]>0 and r[5][1]>0 for r in wins)==4
 assert [r[5][:2]for r in tab]==[(38,352),(15,83),(0,0),(3,5),(83,2016),(7,107),(74,598),(12,115),(5,47)]
 print('arms with strict global dominance against offered words',[(r[0],r[1])for r in wins]);print('paper groups',len(tab),len(wins))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:t=[json.loads(x)for x in f if x.strip()]
 a=[]
 for p in sys.argv[2:]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 read(t,*a)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T573_heldout_full_corpus.py

<!-- EXACT_SOURCE {"name":"verify_T573_heldout_full_corpus.py","bytes":3732,"sha256":"8bf30f55aee19fefc833b692fe0fc8af9226388235f1ad1e76bbfe6527db1943"} -->
~~~~python
"""Static leave-one-complete-word-out audit of the eight named dev3 graphs. No search across permutations.
Args R/t59-proof.jsonl, t43-final.csv, t100-wins.csv, t61-out.csv (optional named case).
Every occurrence of the held word in every source is excluded. Only top archived unique word per graph.
"""
import sys,json,csv,itertools,collections
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
EXPECTED={'blocky':(9,13,82,19,24,110),'chains8':(7,0,0,0,0,0),'cluster':(14,6,25,9,5,21),'dense':(2,99,1042,212,84,1504),'free':(5,137,4480,272,115,5932),'gain':(4,71,592,134,74,823),'mix':(13,0,0,0,0,0),'window':(2,96,1583,262,89,2358)}
def audit(T,F,H,S,case):
 T=[u for u in T if u['case']==case];F=[u for u in F if u['case']==case];H=[u for u in H if u['case']==case and str(u['width'])=='4'];S=[u for u in S if u['case']==case]
 n=len(T[0]['root']);k=case.removeprefix('dev3-').removesuffix(str(n));g=graph(k,n);assert all(u['input']==g[-1]for u in T)and all(u['input_sha']==g[-1]for u in F+H+S)
 catalog=collections.defaultdict(list);words=lambda v:tuple(map(int,v.split()))
 def put(w,source,sc):
  x=tuple(w);catalog[x].append((source,None if sc is None else float(sc)))
 for x in T:put(x['root'],'root',None);put(x['target'],'first'+x['tag'],None)
 for x in F:put(words(x['order']),'final'+x['version'],x['score'])
 for x in H:put(words(x['order']),'refine'+x['key'],x['score'])
 for x in S:put(words(x['order']),'short',x['score'])
 actual={}
 for w,rows in catalog.items():
  o=evaluate(g,w);assert o[3:6]==(0,0,0) and all(v is None or abs(v-o[-1])<1e-9 for _,v in rows);actual[w]=o
 rank=sorted(actual,key=lambda w:actual[w][-1],reverse=True);best=rank[0];h=actual[best]
 assert all(sign_bounds(h[1],h[2],h[0],s[1],s[2],s[0],g[2],3)[0]>0 for w,s in actual.items()if w!=best)
 src=rank[1:];m=len(src);pos=[{a:i for i,a in enumerate(w)}for w in src];e=[set(zip(w,w[1:]))for w in src]
 masks=lambda vals:sum((1<<j)for j,b in enumerate(vals)if b)
 cond=[set(),set(),set(),set()];new=[];inv=0;outside=[]
 for a,b in zip(best,best[1:]):
  v=masks((a,b) in t for t in e);cond[0].add(v)
  if not v:new.append((a,b))
 for i,a in enumerate(best):
  pv=[x[a] for x in pos];dv=max(0,min(pv)-i,i-max(pv));outside.append(dv)
  cond[2].update([masks(x<=i for x in pv),masks(x>=i for x in pv)])
  for b in best[i+1:]:
   v=masks(x[a]<x[b]for x in pos);cond[1].add(v);inv+=(not v)
 cond[3].update([masks(w[0]==best[0]for w in src),masks(w[-1]==best[-1]for w in src)])
 res=(len(rank),len(new),inv,sum(x>0 for x in outside),max(outside),sum(outside));assert res==EXPECTED[k]
 print(case,'pool,target,next,gap,these are blockers not scores',res,h[-1],actual[rank[1]][-1],h[-1]-actual[rank[1]][-1],set(a for a,v in catalog[best]))
 if k not in ('chains8','mix'):return
 assert all(0 not in s for s in cond);sz=1<<m;sets=[set.union(*cond),*cond];res=[]
 for req in sets:
  good=[mask for mask in range(1,sz)if all(i&mask for i in req)];minC=min(v.bit_count()for v in good);good=[v for v in good if v.bit_count()==minC];res.append((minC,good))
 assert all(res[j]==res[0]for j in (1,2,3))and res[0][0]==2;mn,mm=res[0]
 assert len(mm)==(9 if k=='chains8'else 1)
 if k=='mix':assert mm==[129] # ranks 2 and 9, apart from rank1 itself
 print('smallest cover for real edges, all pair-consensus, position range and endpoints',mn,len(mm),mm)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(x)for x in f if x.strip()]
 A=[]
 for p in sys.argv[2:5]:
  with open(p,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
 for k in sorted({t['case']for t in T}):
  if len(sys.argv)==5 or k==sys.argv[5]:audit(T,*A,k)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T574_fixed_mix_recovery.py

<!-- EXACT_SOURCE {"name":"verify_T574_fixed_mix_recovery.py","bytes":2808,"sha256":"5835c7d1eb9565d05d14fd0fc17ab99f2e02e892ede645e6ad51b4d3553f3eee"} -->
~~~~python
"""Recompute R's fixed mix500 end from the ONLY two other catalog words that contain every required real edge.
True R scores, same graph. Six physical routes from sixteen possible matchings; no competition solver or actual submission.
Args R/t43-final.csv and t61-out.csv. Source of price modes: R/offline10h/dilute.py.
"""
import json,csv,sys,itertools
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate,successor,components
from verify_T541_true_scores import sign_bounds
def audit(F,S):
 k='dev3-mix500';f=next(x for x in F if(x['case'],x['version'])==(k,'T43_2'))
 def source(mode,seed):return next(x for x in S if(x['case'],x['source'],str(x['mode']),str(x['seed']))==(k,'T43_2',str(mode),str(seed)))
 p,q=source(1,1917389231),source(2,76319577803);P,Q,H=[list(map(int,x['order'].split()))for x in(p,q,f)];z=graph('mix',500)
 assert all(x['input_sha']==z[-1]for x in [p,q,f]);assert len(set(map(tuple,[P,Q,H])))==3 and {w[0]for w in [P,Q,H]}=={449}and {w[-1]for w in [P,Q,H]}=={435}
 a,b=successor(P),successor(Q);inv={v:i for i,v in enumerate(a)};cy=[s for s in components([inv[v]for v in b])if len(s)>1];assert [(min(s),len(s))for s in cy]==[(2,4),(18,9),(24,11),(32,8)]
 tab={};hist={};invalid={};ww={}
 for m in range(16):
  y=a[:]
  for j,s in enumerate(cy):
   if m>>j&1:
    for v in s:y[v]=b[v]
  cc=components(y);hist[len(cc)]=hist.get(len(cc),0)+1
  if len(cc)>1:continue
  w=cc[0][1:];e=evaluate(z,w)
  if any(e[3:6]):invalid[m]=e[3:6];continue
  tab[m]=e;ww[m]=w
 assert set(tab)=={0,4,11,15}and invalid=={9:(20,2,0),13:(20,2,0)}and hist=={1:6,2:6,3:2,4:2}
 assert ww[0]==P and ww[4]==H and ww[15]==Q and tab[0][:3]==(13958478109155,69179559,42241)and tab[4][:3]==(13963950617307,69207513,42252)
 rank=[4,0,15,11]
 assert all(sign_bounds(tab[v][1],tab[v][2],tab[v][0],tab[u][1],tab[u][2],tab[u][0],z[2],3)[0]>0 for v,u in zip(rank,rank[1:]))
 R,B=set(),set();start=0;non=[]
 for i,(u,v)in enumerate(zip(P,Q)):
  R.add(u);B.add(v)
  if R==B:
   if i>start:non.append((start,i,sum(x!=y for x,y in zip(P[start:i+1],Q[start:i+1]))))
   start=i+1;R.clear();B.clear()
 assert non==[(319,414,43),(438,492,43)]and all(tab[0][j]+tab[15][j]==tab[4][j]+tab[11][j]for j in range(3))
 for mask,w in ww.items():
  g=P[:]
  if mask&4:g[319:415]=Q[319:415]
  if mask&11:g[438:493]=Q[438:493]
  assert g==w
 raw=set(zip(H,H[1:]));print('edge deficits in two individual short words',*[len(raw-set(zip(v,v[1:])))for v in(P,Q)]);assert [len(raw-set(zip(v,v[1:])))for v in(P,Q)]==[11,21]
 print('graph SHA',z[-1],'mask,score,components',[(m,tab[m][-1],tab[m][:3])for m in rank],'phys',hist,'invalid',invalid,'domains',non)
if __name__=='__main__':
 A=[]
 for f in sys.argv[1:3]:
  with open(f,encoding='utf-8-sig')as fh:A.append(list(csv.DictReader(fh)))
 audit(*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T575_raw_log_rank.py

<!-- EXACT_SOURCE {"name":"verify_T575_raw_log_rank.py","bytes":2428,"sha256":"f190229acea510dad99b1db54eab303287af7bf2c2f673e9f76b17d4fa8bc314"} -->
~~~~python
"""36 predeclared recombinations of two disjoint triples of the R/free400 high parent; fixed score calculation. No solver.
Input t59-proof.jsonl. Also checks a 7-task position-window/hard-budget example.
"""
import itertools,sys,json,math
from fractions import Fraction as F
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def run(T):
 t=next(x for x in T if (x['case'],x['tag'])==('dev3-free400','T43_2'));z=graph('free',400);assert t['input']==z[-1];w=t['target']
 left,right=10,250;n=3;A=list(itertools.permutations(w[left:left+n]));B=list(itertools.permutations(w[right:right+n]));X={}
 for i,a in enumerate(A):
  for j,b in enumerate(B):
   v=w[:];v[left:left+n]=a;v[right:right+n]=b;X[i,j]=evaluate(z,v)
 assert len(X)==36 and all(x[3:6]==(0,0,0)for x in X.values())
 H=X[0,0];aa=[X[i,0][1]-H[1]for i in range(6)];bb=[X[0,j][1]-H[1]for j in range(6)]
 assert len(set(aa))==len(set(bb))==6 and all(x[c]==X[i,0][c]+X[0,j][c]-H[c]for(i,j),x in X.items()for c in range(3))
 u=[F(a,H[1]+a)for a in aa];v=[F(b,H[1]+b)for b in bb]
 for (i,j),x in X.items():assert (1-u[i]*v[j])==F(x[1]*H[1],X[i,0][1]*X[0,j][1])
 rho=max(abs(a*b)for a in u for b in v);err=lambda k:rho**(k+1)/((k+1)*(1-rho));print('score range',min(x[-1]for x in X.values()),max(x[-1]for x in X.values()),'integer a,b',aa,bb)
 print('rho,log error bound r=0,1,2; raw r=0,1',float(rho),*[float(err(k))for k in range(3)],*[max(x[-1]for x in X.values())*math.expm1(float(err(k)))for k in(0,1)])
 # fixed seven tasks, each local (A,B) has three alternatives depending on position of its only O=1 item. There are no variable interfaces.
 # Named ids are 0..6; A=(0,1,2), sep=3, B=(4,5,6); O_0=O_4=1; p=q=L0=1; no directed rewards/risks.
 O=[1,0,0,0,1,0,0]
 # Build local candidate at bill a by inserting the named heavy after 2-a of its light siblings.
 loc=lambda start,a:list(range(start+1,start+1+(2-a)))+[start]+list(range(start+1+(2-a),start+3))
 C=lambda v:len(v)+sum(O)+sum(O[t]*(len(v)-i-1)for i,t in enumerate(v));kt=[]
 for a in range(3):
  rr=[]
  for b in range(3):
   q=loc(0,a)+[3]+loc(4,b);cc=C(q);assert cc==13+a+b;rr.append(int(cc<=15))
  kt.append(rr)
 assert kt==[[1,1,1],[1,1,0],[1,0,0]]
 print('true hard-budget support, raw rank1 variable denominator common -> legal rank3',kt)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(x)for x in f if x.strip()])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T576_score_price.py

<!-- EXACT_SOURCE {"name":"verify_T576_score_price.py","bytes":3892,"sha256":"5557a0870afcfbe11e9f9f1137cf35f83152e68f68db19d7a07b7f1972e8f2f8"} -->
~~~~python
"""Rank audit of 56 fixed stored solver outputs (same corpus/whole-word hashes as T573). Not an optimizer.
Args R/t59-proof.jsonl, t43-final.csv, t100-wins.csv, t61-out.csv; optional final named case.
Also proves n=3 scoring counterexample to all fixed linear quality prices.
"""
import json,csv,sys,itertools,math
from fractions import Fraction as F
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def tab(T,FS,H,S,case):
 r=[v for v in T if v['case']==case];n=len(r[0]['root']);z=graph(case.removeprefix('dev3-').removesuffix(str(n)),n);root=tuple(r[0]['root']);words={root}|{tuple(x['target'])for x in r};rhs=[u for u in FS+H+S if u['case']==case and ('width'not in u or str(u['width'])=='4')]
 assert all(v['input']==z[-1]for v in r)and all(v['input_sha']==z[-1]for v in rhs)
 for v in rhs:words.add(tuple(map(int,v['order'].split())))
 ev={w:evaluate(z,w)for w in words}
 assert all(u[3:6]==(0,0,0)for u in ev.values())
 for x in rhs:assert abs(ev[tuple(map(int,x['order'].split()))][-1]-float(x['score']))<1e-9
 rank=sorted(words,key=lambda v:ev[v][-1],reverse=True);return z[2],ev[root][1],[ev[w][:3]+(ev[w][-1],)for w in rank]
def bounds(k,B,base,ev):
 lo=F(0);hi=None;tl=F(0);th=None;Z=500000*B;mxdev=F(0);gap=float('inf')
 for i,(c,t,e,score)in enumerate(ev):
  mxdev=max(mxdev,abs(F(t-base,base)))
  d=500000*c+B*e
  for j,(c0,t0,e0,score0)in enumerate(ev[i+1:],i+1):
   assert sign_bounds(t,e,c,t0,e0,c0,B,3)[0]>0;dd=d-(500000*c0+B*e0);dt=t-t0;gap=min(gap,score-score0)
   if dt==0:assert dd<0;continue
   h=F(dd*base,Z*dt)
   if dt>0:
    lo=max(lo,h)
    if i==0:tl=max(tl,h)
   else:
    hi=h if hi is None else min(hi,h)
    if i==0:th=h if th is None else min(th,h)
   assert F(Z*dt,base)>dd
 assert lo<1 and(hi is None or hi>1);return lo,hi,tl,th,mxdev,len(ev)*(len(ev)-1)//2,gap
def tiny():
 # Three tasks A,B,X = 0,1,2, Qsum=10; sole DAG A->B, all true windows full, six possible base permutations.
 O=[0,0,1000];p=[43,49,1];q=[1,1,1];B=100000;L=1;W={(0,2):10,(2,0):20};run=[]
 for w in itertools.permutations(range(3)):
  if w.index(0)>w.index(1):continue
  C=L*sum(p)+sum(x*y for x,y in zip(O,q))+sum(O[u]*p[v]for i,u in enumerate(w)for v in w[i+1:]);t=10+sum(W.get((u,v),0)for u,v in zip(w,w[1:]));assert C<=B
  run.append((w,C,t,100*t/210*math.exp(-C/B)))
 a,b,c=sorted(run,key=lambda x:x[2]);assert [(x[1],x[2])for x in(a,b,c)]==[(1093,10),(50093,20),(93093,30)]
 for v in (a,c):assert sign_bounds(b[2],0,b[1],v[2],0,v[1],B,7)[0]>0
 low=F(b[1]-a[1],B*(b[2]-a[2]));high=F(c[1]-b[1],B*(c[2]-b[2]));assert low==F(49,1000)>F(43,1000)==high
 print('3-task no scalar price witness',run,low,high)
def run(T,F1,H,S,k1=None):
 A=[]
 for k in sorted({x['case']for x in T}):
  if k1 is not None and k1!=k:continue
  r=bounds(k,*tab(T,F1,H,S,k));A.append(r);print(k,'full/top slopes',*[None if v is None else float(v)for v in r[:4]],'max quality variation,nrank,min original gap',float(r[4]),r[5:])
 if k1 is None:
  l=max(v[0]for v in A);h=min(v[1]for v in A if v[1]is not None);tl=max(v[2]for v in A);th=min(v[3]for v in A if v[3]is not None)
  assert sum(v[5]for v in A)==244 and (l,h,tl,th)==(F(36473082457462543902413,36496501168738415400000),F(1093418107853124935871,1090219170312731000000),F(1773444655979969012299,1794261860272670625000),F(207336661176494006612,206431991240044921875)) and l<1<h and tl<1<th
  print('full universal exact bounds',l,h,'winner bounds',tl,th,'max absolute relative quality change',max(v[4]for v in A),'min true within graph original gap',min(v[-1]for v in A))
 tiny()
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:t=[json.loads(x)for x in f if x.strip()]
 a=[]
 for p in sys.argv[2:5]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 run(t,*a,k1=None if len(sys.argv)==5 else sys.argv[5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T577_fixed_margins.py

<!-- EXACT_SOURCE {"name":"verify_T577_fixed_margins.py","bytes":1878,"sha256":"0666a0eced00384efdef6ec5bbb8360c40d7fcb0b299af85d7f0441e61b07f30"} -->
~~~~python
"""Sensitivity of R's 56 fixed records to surrogate cost/risk weights, with original legal budget unchanged.
No new heuristic, no inversions inferred from external traces. Same four source files/optional case as T576."""
import sys,json,csv
from fractions import Fraction as F
from verify_T576_score_price import tab
from verify_T541_true_scores import sign_bounds
MODES=['cost','risk','both']
def cert(k,B,base,ev):
 fixed={m:[]for m in MODES};winner={m:[]for m in MODES};out=[]
 for i,(c,t,e,sc)in enumerate(ev):
  for j,(cc,tt,ee,sc0)in enumerate(ev[i+1:],i+1):
   gl,gu=sign_bounds(t,e,c,tt,ee,cc,B,5);assert gl>0
   ac=abs(F(c-cc,B));ar=abs(F(e-ee,500000))
   for mode,h in zip(MODES,(ac,ar,ac+ar)):
    if h:
     v=(gl/h,gu/h,k,i,j);fixed[mode].append(v)
     if i==0:winner[mode].append(v)
   if (i,j)==(0,1):
    xs=[t-tt,cc-c,ee-e];out=[sum(x>0 for x in xs),xs,sc-sc0]
 def best(v):
  x=min(v,key=lambda x:x[0]);assert all(z==x or x[1]<z[0]for z in v);return x
 return {m:best(x)for m,x in fixed.items()},{m:best(x)for m,x in winner.items()},out
def allres(A):
 for mode in MODES:
  for i in(0,1):
   z=[x[i][mode]for x in A];w=min(z,key=lambda v:v[0]);assert all(v==w or w[1]<v[0]for v in z);print(mode,'all'if i==0 else'champs',*[round(float(v)*100,9)for v in w[:2]],*w[2:])
 assert [i[2][0]for i in A].count(1)==5 and [i[2][0]for i in A].count(2)==3
def run(T,X,H,S,k1=None):
 A=[]
 for k in sorted({x['case']for x in T}):
  if k1 and k1!=k:continue
  r=cert(k,*tab(T,X,H,S,k));A.append(r);print(k,'champ % radii',*[round(float(r[1][m][0])*100,8)for m in MODES],r[2])
 if not k1:allres(A)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:t=[json.loads(x)for x in f if x.strip()]
 a=[]
 for p in sys.argv[2:5]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 run(t,*a,k1=None if len(sys.argv)==5 else sys.argv[5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T578_graph_holdout.py

<!-- EXACT_SOURCE {"name":"verify_T578_graph_holdout.py","bytes":3107,"sha256":"b52e37ebd71e121492b213420313cf9c703df1421b1ff63ff03605d872a66441"} -->
~~~~python
"""Static scoring audit, 47 different archive input SHAs plus the earlier 8.
Strong files: t59-proof.jsonl,t43-final.csv,t100-wins.csv,t61-out.csv.
Then t105-events.csv and front1-valid.csv..front4-valid.csv. No graph solver or candidate generation.
"""
import json,csv,sys,itertools,math,collections
from decimal import Decimal as D
from fractions import Fraction as F
from verify_T576_score_price import tab
def milli(s):
 z=D(s)*1000;v=z.to_integral_value();assert abs(z-v)<D('0.000001');return int(v)
def order_cert(k,B,ev):
 lo=min(x[1]for x in ev);hi=max(x[1]for x in ev);assert lo>0;rank=sorted(ev,key=lambda x:x[3],reverse=True);worst=None;count=0
 for i,(c,t,e,s) in enumerate(rank):
  for j,(cc,tt,ee,ss)in enumerate(rank[i+1:],i+1):
   assert s>ss;dt=t-tt;pen=F(c-cc,B)+F(e-ee,500000)
   gap=min(F(dt,lo),F(dt,hi))-pen;assert gap>0,(k,i,j,gap)
   v=(gap,k,i,j);worst=min(v,worst)if worst else v;count+=1
 return count,worst
def external(K,E,fronts):
 D0={x['case']:x for x in fronts[0]};assert len(D0)==64 and len(set(x['input_sha']for x in D0.values()))==64
 M=[{x['case']:x for x in t}for t in fronts];assert all(set(v)==set(D0)for v in M)
 P={};nr=0;maxerr=0
 for k,x in D0.items():
  if k in K:continue
  er=[v for v in E if v['case']==k and v['group']=='late']
  if not er:continue
  rr=[];cc=int(x['cost']);bb=int(x['B']);tt=milli(x['quality']);ee=milli(x['E']);ss=float(x['score'])
  for d in M:
   v=d[k];assert int(v['B'])==bb and v['input_sha']==x['input_sha']and v['verdict']=='valid';rr.append((int(v['cost']),milli(v['quality']),milli(v['E']),float(v['score'])))
  nr+=len(er)
  for v in er:rr.append((int(v['cost']),int(v['quality']),int(v['risk']),float(v['score'])))
  by={}
  for c,t,e,s in rr:
   assert c<=bb and t>0;rec=ss*(t/tt)*math.exp(-(c-cc)/bb-(e-ee)/500000);maxerr=max(maxerr,abs(rec-s));assert abs(rec-s)<1e-10
   if (c,t,e)in by:assert abs(by[c,t,e]-s)<1e-10
   by[c,t,e]=s
  ev=[(a,b,c,s)for(a,b,c),s in by.items()];P[k]=(bb,ev)
 assert len(P)==47 and nr==83 and sum(len(x[1])for x in P.values())==134
 assert collections.Counter(len(v[1])for v in P.values())=={2:18,3:20,4:8,6:1}
 q=[order_cert(k,B,v)for k,(B,v)in P.items()];u=min(x[1]for x in q);assert sum(i for i,r in q)==141 and u[1:]==('dev0-chains450',1,2)
 print('new nonoverlapping ledger cases',len(P),'late rows',nr,'distinct component triples',sum(len(v)for b,v in P.values()),'all141 ranks strictly certified, worst log margin',u[0],float(u[0]),'ledger validation diff',maxerr)
 return P
def run(T,FS,H,S,E,FR):
 keys={x['case']for x in T};assert len(keys)==8
 C=[order_cert(k,B,v)for k in keys for B,_,v in[tab(T,FS,H,S,k)]];x=min(a[1]for a in C);assert sum(i for i,r in C)==244 and x[1:]==('dev3-blocky480',6,7)
 print('old complete-word corpus244 ranks also strictly certified under any in-band derivative, tight margin',x[0],float(x[0]));external(keys,E,FR)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:t=[json.loads(x)for x in f if x.strip()]
 a=[]
 for p in sys.argv[2:]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 run(t,*a[:4],a[4:])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T579_uniform_fee_projection.py

<!-- EXACT_SOURCE {"name":"verify_T579_uniform_fee_projection.py","bytes":3312,"sha256":"bd5335d2d2b3d92968ef76ee919632c3ae2dadc091fa2db94fae52f62a1ee967"} -->
~~~~python
"""Fixed cost-value audit. No optimization. Classical pair-flow projection under uniform permutations, then only R's 56 recorded words."""
import sys,csv,json,math,itertools,collections
from fractions import Fraction as F
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def model(o,p,constant):
 n=len(o);O=sum(o);P=sum(p);op=sum(a*b for a,b in zip(o,p));mu=F(2*constant+O*P-op,2);div=[a*P-b*O for a,b in zip(o,p)]
 xo=[n*a-O for a in o];yp=[n*b-P for b in p]
 area=F(sum(a*a for a in xo)*sum(b*b for b in yp)-sum(a*b for a,b in zip(xo,yp))**2,n**4)
 vrest=area/12;vslot=F((n+1)*sum(d*d for d in div),12*n)
 def slot(w):return mu+F(sum((n+1-2*i)*div[j]for i,j in enumerate(w,1)),2*n)
 return mu,vrest,vslot,slot
def small():
 for o,p in[([2,0,4,7,3],[1,8,2,5,4]),([1,4,2,0,6,7],[5,11,7,3,15,17]),([1,1,1],[1,1,1])]:
  n=len(o);mu,rr,ss,slot=model(o,p,0);res=[];v=[];bins=collections.defaultdict(int)
  for w in itertools.permutations(range(n)):
   c=sum(o[a]*p[b]for i,a in enumerate(w)for b in w[i+1:]);d=c-slot(w);res.append(d*d);v.append((c-mu)**2)
   for i,j in enumerate(w):bins[i,j]+=d
  tri=sum(((o[j]-o[i])*(p[k]-p[i])-(o[k]-o[i])*(p[j]-p[i]))**2 for i,j,k in itertools.combinations(range(n),3))
  assert all(x==0 for x in bins.values())and sum(res)/len(res)==rr==F(tri,12*n)and sum(v)/len(v)==rr+ss
def fixed(k,words,root):
 n=len(root);g=graph(k.removeprefix('dev3-').removesuffix(str(n)),n);ix,L,B,o,p,q,Q,S,R,W,E,sha=g
 o,p,q=[[int(x[a])for a in ix]for x in(o,p,q)];const=L*sum(p)+sum(a*b for a,b in zip(o,q));mu,rr,ss,slot=model(o,p,const)
 arr=[]
 for w in words:
  v=evaluate(g,w);r=slot([u-1 for u in w]);arr.append((v,r,v[0]-r,w))
 arr.sort(key=lambda t:t[0][-1],reverse=True);rrank=sorted(range(len(arr)),key=lambda j:math.log(arr[j][0][1])-float(arr[j][1]/B)-arr[j][0][2]/500000,reverse=True)
 cr=cf=0;cnt=0
 for i,(a,sa,_,w)in enumerate(arr):
  for j,(b,sb,_,_)in enumerate(arr[i+1:],i+1):
   assert sign_bounds(a[1],a[2],a[0],b[1],b[2],b[0],B,5)[0]>0
   lb,ub=sign_bounds(a[1],a[2],sa,b[1],b[2],sb,B,5);assert lb>0 or ub<0;first=rrank.index(i)<rrank.index(j);assert first==(lb>0)
   cf+=ub<0;cnt+=1;cr+=(a[0]-b[0])*(sa-sb)<0
 D=[x[2]for x in arr];sig=math.sqrt(rr);gap=arr[0][0][-1]-arr[rrank[0]][0][-1]
 rows=(cnt,cr,cf,rrank[0],gap,float(100*ss/(ss+rr)),sig/B,float((max(D)-min(D))/B));print(k,*rows)
 return rows
def group(T,F0,H,S,k):
 t=[x for x in T if x['case']==k];n=len(t[0]['root']);w={tuple(x['root'])for x in t}|{tuple(x['target'])for x in t}
 w.update(tuple(map(int,x['order'].split()))for x in F0+H+S if x['case']==k and('width'not in x or str(x['width'])=='4'))
 return fixed(k,w,t[0]['root'])
def run(T,F0,H,S,k1=None):
 small();tab=[group(T,F0,H,S,k)for k in sorted({x['case']for x in T})if not k1 or k1==k]
 if not k1:
  assert [sum(x[j]for x in tab)for j in range(3)]==[244,26,51]and sum(x[3]!=0 for x in tab)==3
  print('totals',*[sum(x[j]for x in tab)for j in range(3)],sum(x[3]!=0 for x in tab))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:t=[json.loads(s)for s in f if s.strip()]
 a=[]
 for p in sys.argv[2:5]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 run(t,*a,k1=None if len(sys.argv)==5 else sys.argv[5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T580_slot_plus_edges.py

<!-- EXACT_SOURCE {"name":"verify_T580_slot_plus_edges.py","bytes":3983,"sha256":"26c03dbc932247fabf03119e2e34fe756cd583815b7955abb9452a5d305429a0"} -->
~~~~python
"""MSE of adjacency accounting: small all-permutation identities; fixed 56 historical words only for empirical comparison.
Same four R files as T573/T579. No general solver, no new contest runs."""
import sys,json,csv,math,itertools,collections
from fractions import Fraction as F
from verify_T579_uniform_fee_projection import model
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def setup(o,p,c0):
 n=len(o);mu,rr,ss,slot=model(o,p,c0);P=sum(p);O=sum(o);d=[a*P-b*O for a,b in zip(o,p)]
 def a(i,j):return n*(o[i]*p[j]-o[j]*p[i])-d[i]+d[j]
 def arc(w):return F(sum(a(i,j)for i,j in zip(w,w[1:])),n)
 L=F(n-1,2*(n+1));return rr,slot,a,arc,L
def ls(n): # small, fixed numerics from tridiagonal normal equations, only a verification of projection, not permutation choice.
 assert 3<=n<=7
 if n==3:return[F(1,4)]*2
 K=n-1;t=F(1,n-2);ad=[F(1)]*K;rhs=[F(1,2)]*K
 for i in range(1,K):
  q=t/ad[i-1];ad[i]-=q*t;rhs[i]-=q*rhs[i-1]
 sol=[F(0)]*K
 for i in reversed(range(K)):sol[i]=(rhs[i]-(t*sol[i+1]if i+1<K else 0))/ad[i]
 return sol
def small():
 for n in range(3,7):
  o=[0,3,7,2,6,8][:n];p=[3,8,4,2,5,9][:n];rr,slot,a,arc,L=setup(o,p,0);lam=ls(n);res=[F(0),F(0)];slots=collections.defaultdict(F);seams=collections.defaultdict(F);sel=collections.defaultdict(F)
  for w in itertools.permutations(range(n)):
   c=sum(o[x]*p[y]for j,x in enumerate(w)for y in w[j+1:]);r=c-slot(w);a0=r-L*arc(w);a1=r-sum(lam[j]*a(x,y)/n for j,(x,y)in enumerate(zip(w,w[1:])))
   res[0]+=a0*a0;res[1]+=a1*a1
   for j,x in enumerate(w):slots[j,x]+=a0;slots[-j-1,x]+=a1
   for j,(x,y)in enumerate(zip(w,w[1:])):seams[x,y]+=a0;sel[j,x,y]+=a1
  assert all(v==0 for b in(slots,seams,sel)for v in b.values())
  assert res[0]/math.factorial(n)==rr*F((n-2)*(n-3),n*(n+1))
  assert res[1]/math.factorial(n)==rr*(1-F(12,n*(n-1))*sum(lam))
  print('small',n,'best fractions of slot residual left',res[0]/(math.factorial(n)*rr),res[1]/(math.factorial(n)*rr),lam)
def fixed(k,words):
 n=len(next(iter(words)));z=graph(k.removeprefix('dev3-').removesuffix(str(n)),n);ix,L,B,o,p,q,Q,S,R,W,E,sha=z;o,p,q=[[int(x[a])for a in ix]for x in(o,p,q)];rr,slot,A,arc,alpha=setup(o,p,L*sum(p)+sum(x*y for x,y in zip(o,q)))
 ev=[]
 for w in words:
  v=evaluate(z,w);g=[u-1 for u in w];cc=slot(g);ev.append((v,cc,cc+alpha*arc(g)))
 ev.sort(key=lambda y:y[0][-1],reverse=True);wrong=[0,0];mism=[0,0,0,0];cf=[0,0];ranks=[]
 for z0 in(1,2):ranks.append(sorted(range(len(ev)),key=lambda j:math.log(ev[j][0][1])-float(ev[j][z0]/B)-ev[j][0][2]/500000,reverse=True))
 for i,(x,sa,ea)in enumerate(ev):
  for j,(y,sb,eb)in enumerate(ev[i+1:],i+1):
   signs=[]
   for l,(a,b)in enumerate(((sa,sb),(ea,eb))):
    lo,hi=sign_bounds(x[1],x[2],a,y[1],y[2],b,B,4);assert lo>0 or hi<0;assert (lo>0)==(ranks[l].index(i)<ranks[l].index(j));wrong[l]+=hi<0;cf[l]+=(x[0]-y[0])*(a-b)<0;signs.append(int(hi<0))
   mism[2*signs[0]+signs[1]]+=1
 out=(len(ev)*(len(ev)-1)//2,wrong,cf,mism,[r[0]for r in ranks]);print(k,'pairs,score reversals,fee reversals,joint wrong patterns,chosen rank0',out);return out
def run(T,FS,H,S,k1=None):
 small();groups=[]
 for k in sorted({x['case']for x in T}):
  if k1 and k!=k1:continue
  words={tuple(x['root'])for x in T if x['case']==k}|{tuple(x['target'])for x in T if x['case']==k}|{tuple(map(int,x['order'].split()))for x in FS+H+S if x['case']==k and ('width'not in x or str(x['width'])=='4')}
  groups.append(fixed(k,words))
 if not k1:
  assert sum(x[0]for x in groups)==244 and [sum(x[3][i]for x in groups)for i in range(4)]==[192,1,4,47]
  print('sum 244, both right/edge wrong only/slot wrong only/both wrong flags as 00/01/10/11',192,1,4,47)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(u)for u in f if u.strip()]
 a=[]
 for p in sys.argv[2:5]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 run(T,*a,k1=None if len(sys.argv)==5 else sys.argv[5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T581_all_window_fee_projection.py

<!-- EXACT_SOURCE {"name":"verify_T581_all_window_fee_projection.py","bytes":2911,"sha256":"204734c6e82b0a7c04e1e7e14ea8a15f9902b5f5044eedc96c8459856db9f3d7"} -->
~~~~python
"""Uniform statistical approximation of ALREADY GIVEN costs on permutation space. 
Exact fixed n<=6 verification, and a rational-error certificate for the size-500 position-only regression.
This code does not construct high-scoring permutations of a contest graph, read problem input, or submit anything."""
import math,itertools,collections
from fractions import Fraction as F
from verify_T580_slot_plus_edges import setup
def small_normal(n,w):
 es=[(i,j)for i in range(n)for j in range(i+w,n)];adj=[set()for i in range(n)]
 for i,j in es:adj[i].add(j);adj[j].add(i)
 a=[F(0)for k in range(n)];seen=set()
 for u in range(n):
  if u in seen:continue
  st=[u];c={u}
  while st:
   i=st.pop()
   for v in adj[i]-c:st.append(v);c.add(v)
  seen|=c;ids=sorted(c)[1:];m=len(ids)
  mat=[[F(len(adj[i])if i==j else(-1 if j in adj[i]else 0))for j in ids]+[F(sum(1 if j>i else -1 for j in adj[i]))]for i in ids]
  for col in range(m):
   p=next(i for i in range(col,m)if mat[i][col]);mat[p],mat[col]=mat[col],mat[p];v=mat[col][col];mat[col]=[z/v for z in mat[col]]
   for i in range(m):
    if i==col:continue
    v=mat[i][col];mat[i]=[x-v*y for x,y in zip(mat[i],mat[col])]
  for i,r in zip(ids,mat):a[i]=r[-1]
 return a,sum((1-a[i]+a[j])**2 for i,j in es)
def tiny():
 for n in (4,5,6):
  o=[4,0,6,2,3,8][:n];p=[2,7,5,3,8,1][:n];rr,slot,An,arc,L=setup(o,p,0)
  fr=[]
  for w in range(1,(n+1)//2+1):
   a,ss=small_normal(n,w);tab=collections.defaultdict(F);sq=F(0)
   for v in itertools.permutations(range(n)):
    c=sum(o[x]*p[y]for i,x in enumerate(v)for y in v[i+1:]);r=c-slot(v)
    for i in range(n):
     for j in range(i+1,min(n,i+w)):r-=(1-a[i]+a[j])*An(v[i],v[j])/(2*n)
    sq+=r*r
    for i in range(n-w+1):tab[i,v[i:i+w]]+=r
   assert all(r==0 for r in tab.values());assert sq/math.factorial(n)==rr*F(6,(n-1)*(n-2))*ss
   fr.append(F(6,(n-1)*(n-2))*ss)
  print('all actual window-conditional residual sums zero and true residual fractions',n,fr)
def interval(n,w,D=10**12):
 import numpy as np
 I,J=np.triu_indices(n,w);g=np.zeros(n);np.add.at(g,I,1);np.add.at(g,J,-1);L=np.zeros((n,n));np.add.at(L,(I,I),1);np.add.at(L,(J,J),1);L[I,J]=-1;L[J,I]=-1
 # Float only proposes a position potential. All certified bounds below use integers.
 approx=np.linalg.lstsq(L,g,rcond=None)[0];t=[int(round(float(v)*D))for v in approx];div=[0]*n;sq=0
 for i in range(n):
  for j in range(i+w,n):
   r=D-t[i]+t[j];div[i]+=r;div[j]-=r;sq+=r*r
 e=F(sq,D*D);loss=F(n*(n-1)*sum(x*x for x in div),D*D);scale=F(6,(n-1)*(n-2));return max(F(0),e-loss)*scale,e*scale
if __name__=='__main__':
 tiny();res={}
 for w in (1,2,8,16,32,64,100,125,166,200,249,250):
  lo,hi=interval(500,w);assert hi-lo<F(1,10**11);res[w]=(lo,hi);print(500,w,round(float(lo),12),round(float(hi),12),'exact interval width',float(hi-lo))
 assert all(res[w][1]<res[v][0]for v,w in zip(list(res),list(res)[1:]));assert res[250][0]==0 and res[250][1]<F(1,10**14)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T582_fixed_width_strong_scores.py

<!-- EXACT_SOURCE {"name":"verify_T582_fixed_width_strong_scores.py","bytes":3786,"sha256":"7e099281a809806c1d5a563508a922d47f64804ec6acd6ab827c370957964100"} -->
~~~~python
"""Evaluate already stored archive outputs with uniform-statistical fixed-width cost representations. 
Same four R archives as T573. No search. Margin checks certify whether rounding the position-only least squares could change any reported ranking."""
import json,csv,sys,math,itertools
from functools import lru_cache
from fractions import Fraction as F
from verify_T579_uniform_fee_projection import model
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
WIDTH=(2,8,16,32,64,100)
@lru_cache(None)
def potentials(n,w,D=10**12):
 import numpy as np
 I,J=np.triu_indices(n,w);L=np.zeros((n,n));np.add.at(L,(I,I),1);np.add.at(L,(J,J),1);L[I,J]=-1;L[J,I]=-1
 d=np.zeros(n);np.add.at(d,I,1);np.add.at(d,J,-1);x=np.linalg.lstsq(L,d,rcond=None)[0];a=[int(round(float(v)*D))for v in x]
 b=[0]*n
 for i in range(n):
  for j in range(i+w,n):
   r=D-a[i]+a[j];b[i]+=r;b[j]-=r
 return a,max(map(abs,b))
def static(k,W):
 n=len(next(iter(W)));z=graph(k.removeprefix('dev3-').removesuffix(str(n)),n);ix,L,B,o,p,q,Q,S,R,ws,E,sha=z;o,p,q=[[int(x[t])for t in ix]for x in(o,p,q)];mu,rr,ss,slot=model(o,p,L*sum(p)+sum(a*b for a,b in zip(o,q)));sO=sum(o);sP=sum(p);d=[a*sP-b*sO for a,b in zip(o,p)];A=[[n*(o[i]*p[j]-o[j]*p[i])-d[i]+d[j]for j in range(n)]for i in range(n)];M=max(max(map(abs,row))for row in A);D=10**12;ev=sorted([(evaluate(z,w),tuple(x-1 for x in w))for w in W],key=lambda x:x[0][-1],reverse=True);old=[slot(v)for h,v in ev];rows=[]
 for w in WIDTH:
  a,maxeta=potentials(n,w,D);g=n-4*(w-1);assert g>0
  # M = n*max |A_true|. For any pair of words the unknown exact-potential difference in TOTAL FEE is bounded by errC (not log).
  errC=F(2*(w-1)*M*maxeta,D*g);prices=[]
  for ub,((e,v),st)in enumerate(zip(ev,old)):
   nr=0
   for i in range(n):
    xx=A[v[i]];ai=a[i]
    for j in range(i+1,min(i+w,n)):nr+=(D-ai+a[j])*xx[v[j]]
   prices.append(st+F(nr,2*n*D))
  cf=ci=0;ranks=sorted(range(len(ev)),key=lambda j:math.log(ev[j][0][1])-float(prices[j]/B)-ev[j][0][2]/500000,reverse=True);minmar=None
  for i,(h,_)in enumerate(ev):
   for j,(v,_)in enumerate(ev[i+1:],i+1):
    lo,hi=sign_bounds(h[1],h[2],prices[i],v[1],v[2],prices[j],B,4);guard=errC/B;assert lo>guard or hi<-guard,(k,w,i,j,lo,hi,guard)
    assert(lo>0)==(ranks.index(i)<ranks.index(j));cf+=hi<0;minmar=min(abs(lo),abs(hi),minmar) if minmar is not None else min(abs(lo),abs(hi))
    assert abs(prices[i]-prices[j])>errC
    ci+=(h[0]-v[0])*(prices[i]-prices[j])<0
  row=(ci,cf,ranks[0],float(errC/B),float(minmar));rows.append(row)
 print(k,'cost reversals,score reversals,top-as-true-rank(0-based)',[x[:3]for x in rows],'largest absolute comparison toll log uncertainty',max(x[3]for x in rows));return rows
def run(T,FS,H,S,k1=None):
 allr=[]
 for k in sorted({x['case']for x in T}):
  if k1 and k1!=k:continue
  W={tuple(x['root'])for x in T if x['case']==k}|{tuple(x['target'])for x in T if x['case']==k}|{tuple(map(int,x['order'].split()))for x in FS+H+S if x['case']==k and('width'not in x or str(x['width'])=='4')}
  allr.append(static(k,W))
 if not k1:
  assert [sum(x[j][1]for x in allr)for j in range(len(WIDTH))]==[48,46,43,35,39,35] and [sum(x[j][2]>0 for x in allr)for j in range(len(WIDTH))]==[2,1,5,3,3,1]
  print('WIDTH',WIDTH,'fee wrong',[sum(x[j][0]for x in allr)for j in range(len(WIDTH))],'score wrong',[sum(x[j][1]for x in allr)for j in range(len(WIDTH))],'champ wrong',[sum(x[j][2]>0 for x in allr)for j in range(len(WIDTH))])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(s)for s in f if s.strip()]
 a=[]
 for p in sys.argv[2:5]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 run(T,*a,k1=None if len(sys.argv)==5 else sys.argv[5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T583_adjacent_vs_order.py

<!-- EXACT_SOURCE {"name":"verify_T583_adjacent_vs_order.py","bytes":4073,"sha256":"1ef644f225516d6aad48bb4d58b66487dcd8ee3f5500d0d41faf5ce48787e8ae"} -->
~~~~python
"""Pure physical value statistics. Fixed eight original R graph matrices and already stored words; no solver generation, no official data."""
import json,csv,sys,math,itertools
from fractions import Fraction as F
from verify_T579_uniform_fee_projection import model
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def feature(o,p,w):
 n=len(o);M=sum(sum(row)for row in w);M2=sum(x*x for row in w for x in row);R=[sum(row)for row in w];C=[sum(col)for col in zip(*w)];rev=sum(w[i][j]*w[j][i]for i in range(n)for j in range(n)if i!=j)
 gg=F(M2,n)+F(M*M+M2-sum(x*x for x in R+C)-rev,n*(n-1))-F(M*M,n*n)
 cov=F(sum((o[i]*p[j]-o[j]*p[i])*(w[i][j]-w[j][i])for i in range(n)for j in range(i+1,n)),2*n)
 return cov,gg
def gap(o,p):
 n=len(o);d=[x*sum(p)-y*sum(o)for x,y in zip(o,p)]
 cat=[0,0,0];maxW=None
 for i in range(n):
  for j in range(i+1,n):
   b=o[i]*p[j]-o[j]*p[i];g1=b;order=b+d[i]-d[j];far=d[i]-d[j]-b;cat[0]+=g1*order<0;cat[1]+=g1*far<0;cat[2]+=g1==0 or order==0; 
   if g1*order<0 and(maxW is None or abs(order)>abs(maxW[3])):maxW=(i,j,b,order,far)
 return cat,maxW
def tiny():
 o=[3,1,10];p=[2,1,1];n=3;W=[[0,3,1],[0,0,9],[4,2,0]];P={};sample=[]
 for w in itertools.permutations(range(n)):
  c=sum(o[i]*p[j]for l,i in enumerate(w)for j in w[l+1:]);g=sum(W[i][j]for i,j in zip(w,w[1:]));P[w]=c;sample.append((c,g))
 mu=F(sum(P.values()),len(P));cov,var=feature(o,p,W);m=F(sum(g for c,g in sample),len(sample));assert cov==sum((c-mu)*(v-m)for c,v in sample)/len(sample) and var==sum((v-m)**2 for c,v in sample)/len(sample)
 d=[x*sum(p)-y*sum(o)for x,y in zip(o,p)]
 for u,v in itertools.permutations(range(n),2):
  b=o[u]*p[v]-o[v]*p[u]
  for g in range(1,n):
   val=[c-mu for w,c in P.items()if w.index(v)-w.index(u)==g];assert sum(val)/len(val)==F(b,2)+F(g-1,2*(n-2))*(d[u]-d[v]-2*b)
  val=[c-mu for w,c in P.items()if w.index(v)>w.index(u)];assert sum(val)/len(val)==F(b+d[u]-d[v],6)
 for z in (2,3):
  for s in itertools.permutations(range(n),z):
   X=[i for i in range(n)if i not in s];inside=sum(o[x]*p[y]-o[y]*p[x]for i,x in enumerate(s)for y in s[i+1:]);extra=sum((z+1-2*i)*sum(o[x]*p[y]-o[y]*p[x]for y in X)for i,x in enumerate(s,1));
   seg=[v-mu for w,v in P.items()if any(w[j:j+z]==s for j in range(n-z+1))];sub=[v-mu for w,v in P.items()if tuple(sorted(s,key=w.index))==s];assert sum(seg)/len(seg)==F(inside,2) and sum(sub)/len(sub)==F(inside,2)+F(extra,2*(z+1))
 print('three tasks actual cost offsets for u,v adjacent, order-only, extreme',F(1,2),-F(5,6),-F(7,2))
def fixed(k,woods):
 n=len(next(iter(woods)));z=graph(k.removeprefix('dev3-').removesuffix(str(n)),n);ix,L,B,o,p,q,Q,S,R,W,E,sha=z;o0=[int(i)for i in o];p0=[int(i)for i in p];mu,rr,ss,slot=model(o0,p0,0);vals=[]
 for w in(S,R):
  cov,var=feature(o0,p0,w.tolist());vals.append(float(cov)/math.sqrt(float((rr+ss)*var)))
 cat,hard=gap(o0,p0);ww=[evaluate(z,x)for x in woods];out=[0]*4
 for a,b in itertools.combinations(ww,2):
  dc=a[0]-b[0];out[0]+=dc*(a[1]-b[1])>0;out[1]+=dc*(a[1]-b[1])<0;out[2]+=dc*(a[2]-b[2])>0;out[3]+=dc*(a[2]-b[2])<0
 print(k,'full-uniform corr(C,S/R),adj-order sign reversals,adj-end sign reversals,any ties among D or order-only; corpus signs',vals,cat,hard,out)
 return vals,cat,out
def run(T,FS,H,S,k1=None):
 tiny();rows=[]
 for k in sorted({x['case']for x in T}):
  if k1 and k1!=k:continue
  W={tuple(x['root'])for x in T if x['case']==k}|{tuple(x['target'])for x in T if x['case']==k}|{tuple(map(int,x['order'].split()))for x in FS+H+S if x['case']==k and('width'not in x or str(x['width'])=='4')}
  rows.append(fixed(k,W))
 if not k1:
  assert sum(r[1][0]for r in rows)==75487 and list(map(sum,zip(*(r[2]for r in rows))))==[140,104,92,152]
  print('corpus cost-quality/risk concord/discord',list(map(sum,zip(*(r[2]for r in rows)))))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(u)for u in f if u.strip()]
 a=[]
 for p in sys.argv[2:5]:
  with open(p,encoding='utf-8-sig')as f:a.append(list(csv.DictReader(f)))
 run(T,*a,k1=None if len(sys.argv)==5 else sys.argv[5])

~~~~
<!-- END_EXACT_SOURCE -->
