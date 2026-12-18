# CHECKS 02 | source-preserving private CF2291A research record


## verify_T538_fixed_routes.py

<!-- EXACT_SOURCE {"name":"verify_T538_fixed_routes.py","bytes":5388,"sha256":"7254046f64653ea6336475ae66f0a0d828805b754352aeb36ade96dcc570f315"} -->
~~~~python
"""M/T538--539. Certificate checker for FOUR SPECIFIED OLD RECORDS on exactly two named
synthetic graphs (R offline10h/evidence/t59-proof.jsonl, blob 256c71a4...). Only static route
reconstruction, archive integrity checks, and <=128 enumerated presets. Not a contest solver.
Usage: python3 -B verify_T538_fixed_routes.py path/to/t59-proof.jsonl
"""
import sys,json,collections
from verify_T537_sibling_components import successor,components,mix_fixture,evaluate

def data_for(data,name):
 tags={'free400':('T43_8','T43_2','58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948'),
       'mix500':('T43_2','T43_8','436b27b0323a506b5252631a7b810b1e34d32e6767540791e3cb62e248c659a1')}
 t1,t2,sha=tags[name];s={a['tag']:a for a in data if a['case']=='dev3-'+name}
 assert s[t1]['root']==s[t2]['root'] and s[t1]['input']==s[t2]['input']==sha
 return [successor(q)for q in (s[t1]['root'],s[t1]['target'],s[t2]['target'])]

def row_cycles(ref,other):
 inv=[0]*len(ref)
 for u,v in enumerate(ref):inv[v]=u
 cycles=components([inv[v]for v in other]);which={u:i for i,ls in enumerate(cycles)for u in ls}
 return inv,cycles,which

def packets(kind,raw):
 p,a,b=data_for(raw,kind);inv,C,k=row_cycles(p,a);n=len(p)-1
 # Internal row->column classes automatically balance for p and a. Label every distinct
 # recorded b-only edge: tail in class s, occupied p-column in class t. The complete b
 # visits every row/column once, so its class quotient is Eulerian.
 E=[(u,b[u],inv[b[u]],k[u],k[inv[b[u]]])for u in range(n+1)if b[u]not in (p[u],a[u])]
 out=[[]for a0 in C];inn=[[]for a0 in C]
 for i,e in enumerate(E):out[e[3]].append(i);inn[e[4]].append(i)
 assert all(len(x)==len(y)for x,y in zip(out,inn))
 # Bounded data only (20/44 cycles). Count parallel edges distinctly. Root each simple
 # cycle at its least class number so cyclic shifts are not counted.
 cycles=[]
 def visit(root,at,path,seen):
  for i in out[at]:
   v=E[i][4]
   if v==root:cycles.append(path+[i])
   elif v>root and v not in seen:visit(root,v,path+[i],seen|{v})
 for s in range(len(C)):
  if out[s]:visit(s,s,[],{s})
 cov=collections.Counter(i for cyc in cycles for i in cyc);assert set(cov)==set(range(len(E)))
 total=0;plen=collections.Counter();phys=collections.Counter();leg=[];grp=[]
 z=mix_fixture()if kind=='mix500' else None
 for cyc in cycles:
  # The sole extra incoming head and outgoing row per class are deleted. On the remaining
  # bipartite even ring this pins all choices. Check the resulting matches directly.
  R={E[i][3]:E[i][0]for i in cyc};H={E[i][4]:E[i][2]for i in cyc}
  assert len(R)==len(H)==len(cyc)and R.keys()==H.keys();h0=p[:]
  for s,u in R.items():
   cc=C[s];at=cc.index(u);distance=(cc.index(H[s])-at)%len(cc)
   for j in range(distance or len(cc),len(cc)):
    t=cc[(at+j)%len(cc)];h0[t]=a[t]
   h0[u]=b[u]
  free=[cc for s,cc in enumerate(C)if s not in R and len(cc)>1]
  ph=collections.Counter()
  for mask in range(1<<len(free)):
   h=h0[:]
   for j,cc in enumerate(free):
    if mask>>j&1:
     for t in cc:h[t]=a[t]
   assert sorted(h)==list(range(n+1))
   assert {(u,v)for u,v in enumerate(h)if v not in (p[u],a[u])}=={E[i][:2]for i in cyc}
   comps=components(h);ph[len(comps)]+=1;phys[len(comps)]+=1;total+=1
   if len(comps)==1:
    assert z is not None
    sc=evaluate(z,comps[0][1:]);leg.append(tuple(sc[3:6]))
    assert not sc[-1]
  plen[len(cyc)]+=1;grp.append(ph)
 assert (len(E),len(cycles),total,sum(phys.values()))==((141,44,87,87)if kind=='free400'else(34,20,75,75))
 if kind=='free400':
  assert set(cov.values())=={1}and plen=={1:14,2:11,3:2,4:7,5:2,6:3,7:2,9:1,10:2}
  assert len(leg)==0 and sum(all(not(j%2)for j in g)for g in grp)==21 and sum(all(j%2 for j in g)for g in grp)==23
 else:assert sorted(leg)==[(4,3,0),(4,3,0),(26,11,0)]and max(cov.values())==4
 print('T538',kind,'new',len(E),'packets',dict(sorted(plen.items())),'matching',total,'physical circle counts',dict(sorted(phys.items())),'DAG/window/cap',leg)

def actual_pairs(kind,data):
 _,a,b=data_for(data,kind);_,C,_=row_cycles(a,b);C=[c for c in C if len(c)>1];n=len(a)-1
 full=(1<<len(C))-1;measures=[]
 for mask in range(full+1):
  h=a[:]
  for j,cc in enumerate(C):
   if mask>>j&1:
    for u in cc:h[u]=b[u]
  cycles=components(h);real=[len(c)-(0 in c)for c in cycles]
  assert sum(real)==n
  measures.append((len(real),n-max(real),n-real[0]))
 assert [s for s,val in enumerate(measures)if val[0]==1]==[0,full]
 def threshold(k,mono):
  def reachable(lim):
   seen={0};q=collections.deque([0])
   while q:
    s=q.popleft()
    for j in range(len(C)):
     t=s^(1<<j)
     if (not mono or t>s)and t not in seen and measures[t][k]<=lim:
      seen.add(t);q.append(t)
   return full in seen
  return next(t for t in sorted({v[k]for v in measures})if reachable(t))
 results=[[threshold(k,mono)for mono in (True,False)]for k in range(3)]
 assert results==([[4,4],[58,52],[58,52]]if kind=='free400'else [[3,3],[24,24],[24,24]])
 print('T539',kind,[len(c)for c in C],dict(sorted(collections.Counter(v[0]for v in measures).items())),
       'thresholds count,off-largest,off-sentinel; monotone / general walk',results)
if __name__=='__main__':
 if len(sys.argv)!=2:raise SystemExit('Supply the R t59-proof.jsonl private archive.')
 with open(sys.argv[1],encoding='utf-8-sig')as f:d=[json.loads(s)for s in f if s.strip()]
 for kind in ('free400','mix500'):packets(kind,d);actual_pairs(kind,d)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T540_fixed_pairs.py

<!-- EXACT_SOURCE {"name":"verify_T540_fixed_pairs.py","bytes":2883,"sha256":"f468cb5dcbf8c756993f595b1e6b461de7c376c0795c2ecf9fd242d982549a31"} -->
~~~~python
"""M/T540. Exact two elementary-quotient-cycle domain on the same two fixed private R pairs as T538.
Checks 946/109 distinct sets only, 664/97 complete matches. Not an outer search or contest solver."""
import sys,json,numpy as np
from itertools import combinations
from collections import Counter
from verify_T538_fixed_routes import data_for,row_cycles
from verify_T537_sibling_components import components,mix_fixture,evaluate
from verify_T532_free400 import generated

def check(kind,data):
 p,a,b=data_for(data,kind);n=len(p)-1;inv,C,k=row_cycles(p,a)
 E=[(u,b[u],inv[b[u]],k[u],k[inv[b[u]]])for u in range(n+1)if b[u]not in (p[u],a[u])]
 out=[[]for _ in C]
 for i,e in enumerate(E):out[e[3]].append(i)
 cycles=[]
 def rec(s,u,path,seen):
  for ei in out[u]:
   v=E[ei][4]
   if v==s:cycles.append(frozenset(path+[ei]))
   elif v>s and v not in seen:rec(s,v,path+[ei],seen|{v})
 for i,ar in enumerate(out):
  if ar:rec(i,i,[],{i})
 assert len(cycles)==(44 if kind=='free400'else 20)
 pairs={x|y for x,y in combinations(cycles,2)if x.isdisjoint(y)}
 if kind=='free400':
  ix,L,B,O,P,q,Q,S,R,sha=generated();z=(ix,L,B,O,P,q,Q,S,R,np.array([[0,n-1]]*n),set(),sha)
 else:z=mix_fixture()
 yes=total=0;gradable=[]
 for en in pairs:
  es=[E[i]for i in en];rows={e[0]for e in es};heads={e[2]for e in es};fixed={e[3]for e in es}
  h0=p[:];compatible=True
  for i in fixed:
   cc=C[i];at=next(j for j,u in enumerate(cc)if u in rows);x=0
   for j in range(1,len(cc)+1):
    u=cc[(j+at)%len(cc)];x+=int(u in heads)-int(u in rows)
    if x not in (0,1)or u in rows and x:compatible=False;break
    h0[u]=b[u]if u in rows else a[u]if x else p[u]
   if not compatible:break
  if not compatible:continue
  yes+=1;free=[g for i,g in enumerate(C)if len(g)>1 and i not in fixed]
  for mask in range(1<<len(free)):
   h=h0[:]
   for j,cc in enumerate(free):
    if mask>>j&1:
     for u in cc:h[u]=a[u]
   assert sorted(h)==list(range(n+1))
   assert {(u,v)for u,v in enumerate(h)if v not in(p[u],a[u])}=={e[:2]for e in es}
   total+=1;P1=components(h)
   if len(P1)==1:
    c,t,r,d,w,cx,raw,sc=evaluate(z,P1[0][1:]);gradable.append((len(en),c,t,r,d,w,cx,sc))
 print(kind,'distinct sets / nonempty / exact matching / physical single / legal',len(pairs),yes,total,len(gradable),sum(v[-1]>0 for v in gradable))
 for v in sorted(gradable):print('   ',v)
 if kind=='free400':
  assert (len(pairs),yes,total,len(gradable))==(946,336,664,4)
  scores=sorted(v[-1]for v in gradable)
  assert all(abs(v-u)<1e-10 for v,u in zip(scores,[38.67588204108906,49.09030412409617,52.998552923913536,53.02393540525667]))
 else:
  assert (len(pairs),yes,total,len(gradable))==(109,40,97,2)
  assert sorted((x[4],x[5],x[6])for x in gradable)==[(6,8,0),(7,8,0)]
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:d=[json.loads(t)for t in f if t.strip()]
 for c in ('free400','mix500'):check(c,d)


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T541_true_scores.py

<!-- EXACT_SOURCE {"name":"verify_T541_true_scores.py","bytes":3551,"sha256":"9432521f69faa6f75cd40acf77b09b423cd45be15a1cf233d5e34562a8d78673"} -->
~~~~python
"""Confirm the actual first-success teacher tuples for the four named R/dev3 paired graphs.
No solver or rerun of R; reconstruct only the original input matrices and evaluate eight supplied
permutations. For positive original score, return a rigorous rational sign interval.
"""
import math,sys,json,hashlib,numpy as np
from fractions import Fraction
from verify_T532_free400 import generated
from verify_T537_sibling_components import mix_fixture,evaluate

def other(kind,n):
 assert (kind,n)in [('cluster',470),('blocky',480)]
 i=np.arange(n);r=np.random.default_rng(1140611+int(hashlib.sha256(kind.encode()).hexdigest()[:7],16)+n*238)
 L=int(r.integers(1,200001));o=r.integers(0,50001,n);p=r.integers(1,10001,n);q=r.integers(1,10001,n);Q=r.integers(0,100001,n);S=r.integers(0,100001,(n,n));R=r.integers(0,1001,(n,n));ids=r.permutation(n);edges=set()
 if kind=='cluster':
  cl=r.integers(12,size=n);same=cl[None,:]==cl[:,None];S[:]=S//2+same*50000;R[:]=R//2+(~same)*500;rad=n//3;portion=.6
 else:
  gr=r.integers(0,8,n);rel=(gr[:,None]+1)%8==gr[None,:];S[:]=S//4+rel*70000;R[:]=R//3+(~rel)*350;rad=n//2;portion=.5
 for _ in range(n):
  aa=int(r.integers(n-1));bb=int(r.integers(aa+1,n));edges.add((aa,bb))
 win=np.column_stack([i*0,i*0+n-1]);sel=r.random(n)<portion
 win[sel,0]=np.maximum(0,i-r.integers(0,rad+1,n))[sel];win[sel,1]=np.minimum(n-1,i+r.integers(0,rad+1,n))[sel]
 np.fill_diagonal(S,0);np.fill_diagonal(R,0)
 B=math.ceil(int(np.dot(L+np.cumsum(o)-o,p)+np.dot(o,q))*(1+.035));ix=np.argsort(ids)
 def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
 def lines():
  yield f'{n} {L} {B}'
  for t in ix:yield f'{fp(Q[t])} {o[t]} {p[t]} {q[t]}'
  for m in S,R:
   for t in ix:yield ' '.join(map(fp,m[t,ix].tolist()))
  yield str(len(edges))
  for aa,bb in sorted(edges):yield f'{ids[aa]+1} {ids[bb]+1}'
  for t in ix:yield f'{win[t,0]+1} {win[t,1]+1}'
 sha=hashlib.sha256(('\n'.join(lines())+'\n').encode()).hexdigest()
 return ix,L,B,o,p,q,Q,S,R,win,edges,sha

def sign_bounds(t1,e1,c1,t0,e0,c0,B,m=1):
 assert t1>0 and t0>0 and m>=1
 x=Fraction(t1-t0,t1+t0)
 s=2*sum(x**(2*j+1)/(2*j+1)for j in range(m))-Fraction(e1-e0,500000)-Fraction(c1-c0,B)
 rem=2*abs(x)**(2*m+1)/(2*m+1)/(1-x*x)
 lo,hi=(s,s+rem)if x>=0 else(s-rem,s)
 return lo,hi
def run(dat):
 for kind,n,low,high,expected in [('free',400,'T43_8','T43_2',(53.79733228455322,53.806371176051)),('mix',500,'T43_2','T43_8',(34.65470508566693,34.655229250152836)),('cluster',470,'T43_8','T43_2',(33.3387745388661,33.34297665331197)),('blocky',480,'T43_2','T43_8',(41.00260028701992,41.00262993693569))]:
  if kind=='free':
   ix,L,B,O,p,q,Q,S,R,sha=generated();z=(ix,L,B,O,p,q,Q,S,R,np.array([[0,n-1]]*n),set(),sha)
  elif kind=='mix':z=mix_fixture()
  else:z=other(kind,n)
  b=z[2];name='dev3-'+kind+str(n);r={t['tag']:t for t in dat if t['case']==name}
  assert r[low]['input']==r[high]['input']==z[-1] and r[low]['root']==r[high]['root']
  L,H=[evaluate(z,r[k]['target'])for k in [low,high]]
  assert list(L[3:6])==list(H[3:6])==[0,0,0]and abs(expected[0]-L[-1])<5e-12 and abs(expected[1]-H[-1])<5e-12
  c,t,e=H[:3];c0,t0,e0=L[:3];lo,hi=sign_bounds(t,e,c,t0,e0,c0,b);assert 0<lo<=hi
  terms=[math.log1p((t-t0)/t0),-(e-e0)/500000,-(c-c0)/b]
  print(name,z[-1],'budget',b,'gcd',math.gcd(b,500000),'low/high',L[:3],H[:3],'diff(T,r,C)',(t-t0,e-e0,c-c0),'log components',terms,'true log interval %.16g %.16g'%(float(lo),float(hi)),'width',float(hi-lo))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(q)for q in f if q.strip()])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T543_thresholds.py

<!-- EXACT_SOURCE {"name":"verify_T543_thresholds.py","bytes":1772,"sha256":"ad77fb5f95a5756118bb168a93a7bcf0e83e88cede60a11c9bf04a1b751b02a2"} -->
~~~~python
"""Static exact comparisons for the four original named teacher pairs from M/T541 and T542's n=2 example.
This is not a solver; it checks eight given triples at two adjacent integer budgets.
"""
from fractions import Fraction as F
from decimal import Decimal as D,getcontext
from math import exp
from verify_T541_true_scores import sign_bounds
CASES=[["dev3-free400","10477810072210","5487099425303","56863828","23567","5493323834250","56856667","23123"],["dev3-mix500","15612139336264","13952817060143","69199422","42722","13955427427901","69242777","42944"],["dev3-cluster470","15557150383800","12485626695163","60930964","79229","12469088392413","60939432","79767"],["dev3-blocky480","14676680407262","10608989134438","64422303","34694","10611058234655","64472037","35009"]]
NEAR={'dev3-free400':8167876391717,'dev3-mix500':14317004502172,'dev3-cluster470':17649653817875,'dev3-blocky480':14601783459059}
def main():
 getcontext().prec=65
 base=250000000000000
 for b in (base-1,base,base+1):
  c12,c21=60001,500060001;t12=t21=300000;e12,e21=1,0
  lo,hi=sign_bounds(t12,e12,c12,t21,e21,c21,b)
  assert lo==hi==F(base-b,500000*b)
  a=100*exp(-c12/b-e12/500000);z=100*exp(-c21/b-e21/500000)
  print('n2',b,'12-minus-21 exact log',lo,'double:',a.hex(),z.hex())
 for name,b,c0,t0,e0,c1,t1,e1 in CASES:
  b,c0,t0,e0,c1,t1,e1=map(int,(b,c0,t0,e0,c1,t1,e1));h=NEAR[name]
  assert h>=max(c0,c1)
  ln,u=sign_bounds(t1,e1,c1,t0,e0,c0,h,m=3);v,un=sign_bounds(t1,e1,c1,t0,e0,c0,h+1,m=3)
  assert (u<0<v if c1>c0 else un<0<ln)
  ah=(D(t1)/D(t0)).ln()-D(e1-e0)/500000;real=D(c1-c0)/ah
  assert int(real)==h
  print(name,'two admissible adjacent budgets',h,h+1,'log signs',('−/+' if c1>c0 else '+/−'),'cross',real,'relative to actual',real/D(b)-1)
if __name__=='__main__':main()


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T544_two_cuts.py

<!-- EXACT_SOURCE {"name":"verify_T544_two_cuts.py","bytes":3447,"sha256":"7643c3823cbc6b90c8266ff0bcae42b849755af9da5f77b01438fc322293d9f7"} -->
~~~~python
"""Audit two already documented positive changes. Reads original root/teacher and the released
winning order; reassembles only the four prescribed subcases, never runs a solver or a batch.
Usage: python3 -B verify_T544_two_cuts.py R/t59-proof.jsonl R/t100-wins.csv
"""
import csv,hashlib,json,math,sys,numpy as np
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import successor,components,evaluate
def check(kind,n,key,records,wins):
 name=f'dev3-{kind}{n}';t=next(r for r in records if r['case']==name and r['tag']==key)
 root,teacher=t['root'],t['target'];rows=[0]+root;p=successor(root);h=successor(teacher)
 v=[w for w in wins if w['case']==name and w['key']==key]
 assert len({r['order']for r in v})==1
 win=list(map(int,v[0]['order'].split()));h2=successor(win);z=other(kind,n)
 assert t['input']==z[-1]==v[0]['input_sha']
 known={'blocky':'860fdf64e9a0af157cbdeb170be8a123066aca8660b0134b08cf01a9007ec2bf','cluster':'2a74490e12380cd814cfc393bb370f4402ee0e7e3b897994d6999b68087290cc'}[kind]
 assert hashlib.sha256(np.asarray(win,dtype='<i4').tobytes()).hexdigest()==known
 inv={v:u for u,v in enumerate(p)}
 def observe(f):
  cuts=[i for i,u in enumerate(rows)if f[u]!=p[u]]
  rank={rows[i]:j for j,i in enumerate(cuts)}
  return cuts,[rank[inv[f[rows[i]]]]for i in cuts]
 orig,order=observe(h);new,ord2=observe(h2)
 assert ord2==order and all(a//4==b//4 for a,b in zip(orig,new));dif=[(j,a,b)for j,(a,b)in enumerate(zip(orig,new))if a!=b]
 assert dif==([(44,223,221),(46,231,229)]if kind=='blocky'else [(28,131,128),(30,137,136)])
 allw=[];vv=[]
 for mask in range(4):
  cuts=orig[:]
  for j,(i,a,b)in enumerate(dif):
   if mask>>j&1:cuts[i]=b
  hh=p[:]
  assert all(a<b for a,b in zip(cuts,cuts[1:]))
  for i,j in enumerate(order):hh[rows[cuts[i]]]=p[rows[cuts[j]]]
  co=components(hh);assert len(co)==1
  w=co[0][1:];allw.append(w);v0=evaluate(z,w);assert all(k==0 for k in v0[3:6]);vv.append(v0)
 assert allw[0]==teacher and allw[3]==win
 for k in (1,2,3):
  c,tv,e=vv[k][:3];c0,t0,e0=vv[0][:3];low,hi=sign_bounds(tv,e,c,t0,e0,c0,z[2],3)
  assert hi<0 if k<3 else low>0
 # Verify all four actual task words, not simply their resulting scores.
 if kind=='blocky':x=221;A=[323,467];M=[192,477,452,350,11,13];B=[155,424]
 else:x=132;A=[51,422,457];M=[301,302,390];B=[195]
 lim=x+len(A+M+B);left,right=teacher[x-1],teacher[lim]
 for aa,w in zip([A+M+B,M+B+A,A+B+M,B+M+A],allw):assert w==teacher[:x]+aa+teacher[lim:]
 def rect(W):
  ix=z[0];val=lambda u,v:int(W[ix[u-1],ix[v-1]])
  return (val(left,B[0])+val(A[-1],M[0])-val(left,M[0])-val(A[-1],B[0]),
          val(M[-1],A[0])+val(B[-1],right)-val(M[-1],right)-val(B[-1],A[0]))
 cross=[vv[3][i]+vv[0][i]-vv[1][i]-vv[2][i]for i in (0,1,2)]
 assert cross==([0,294783,-1598]if kind=='blocky'else[0,35183,-1329])
 assert sum(rect(z[7]))==cross[1]and sum(rect(z[8]))==cross[2]
 assert len(set(zip(teacher,teacher[1:]))-set(zip(win,win[1:])))==4
 print(name,'cuts',dif,'scores',[q[-1]for q in vv],'C/T/E interaction',cross,'endpoint S/R',rect(z[7]),rect(z[8]))
 print('log synergy bounds',*[float(t)for t in sign_bounds(vv[0][1]*vv[3][1],cross[2],0,vv[2][1]*vv[1][1],0,0,1,3)])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:recs=[json.loads(a)for a in f if a.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:wins=list(csv.DictReader(f))
 check('cluster',470,'T43_2',recs,wins);check('blocky',480,'T43_8',recs,wins)


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T545_fixed_windows.py

<!-- EXACT_SOURCE {"name":"verify_T545_fixed_windows.py","bytes":4529,"sha256":"71ec55abb1797a3c75f68d095fdba37c4107eaab8b55b55db430466d629e8d9c"} -->
~~~~python
"""M/T545, exactly two known intervals on two fixed R records; top two and local barrier.
No full-instance optimizer. Verify superfluous true constraints, integer top-three tangent scores
over 7!/10! local permutations, and the exact first-step bottleneck for the named moves.
Usage: verify_T545_fixed_windows.py t59-proof.jsonl t100-wins.csv
"""
import sys,json,csv,itertools,math
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate

def verify(k,n,tag,x,lim,expected,raw,wins):
 name=f'dev3-{k}{n}';r=next(z for z in raw if z['case']==name and z['tag']==tag)
 wr=[z for z in wins if z['case']==name and z['key']==tag];assert len({z['order']for z in wr})==1
 old=tuple(r['target']);win=tuple(map(int,wr[0]['order'].split()));z=other(k,n);ix,L,B,o,p,q,Q,S,R,windows,dag,sha=z;assert sha==r['input']==wr[0]['input_sha']
 seq=old[x:lim];m=len(seq);assert m in(7,10)and old[:x]+win[x:lim]+old[lim:]==win and sorted(seq)==sorted(win[x:lim])
 def score(q):return evaluate(z,old[:x]+tuple(q)+old[lim:])
 fullv=score(seq);winv=score(win[x:lim]);assert fullv[-1]>0 and winv[-1]>fullv[-1]
 local={int(ix[t-1])for t in seq}
 # No internal edge, all original windows span the entire interval. Any cross-DAG edge retains
 # order. Every cost change is over internal pairs with each direction change <=5e8.
 assert not any(a in local and b in local for a,b in dag)
 assert all(windows[t,0]<=x and windows[t,1]>=lim-1 for t in local)
 assert fullv[0]+math.comb(m,2)*500000000<=B
 maskall=(1<<m)-1;left=old[x-1];right=old[lim];assert len(fullv)>=7
 def dpcert(anchor):
  T=score(anchor)[1];den=500000*T
  U=lambda a,b:B*(500000*int(S[ix[a-1],ix[b-1]])-T*int(R[ix[a-1],ix[b-1]]))
  P=[int(p[ix[t-1]])for t in seq];O=[int(o[ix[t-1]])for t in seq];tot=[0]*(maskall+1)
  for ma in range(1,maskall+1):tot[ma]=tot[ma&(ma-1)]+O[(ma&-ma).bit_length()-1]
  # Given set and last task, every continuation has the same future integer-price terms.
  # Top3 sufficient for the first/second/strict all-remaining upper bound. Distinct words
  # retained even at integer ties.
  dp={};arc={(a,b):U(a,b) for a in (left,)+seq for b in seq+(right,) if a!=b}
  for s in range(m):dp[1<<s,s]=[(arc[left,seq[s]],(s,))]
  for h in range(1,maskall+1):
   for s in range(m):
    if not h>>s&1 or h==1<<s:continue
    pr=h^(1<<s);cand=[]
    for u in range(m):
     if pr>>u&1:
      add=arc[seq[u],seq[s]]-den*tot[pr]*P[s]
      cand.extend((v+add,pth+(s,))for v,pth in dp[pr,u])
    dp[h,s]=sorted(cand, reverse=True)[:3]
  end=sorted(((v+arc[seq[s],right],t)for s in range(m)for v,t in dp[maskall,s]),reverse=True)[:3]
  def val(w):
   v=t=0;pr=left
   for a in w:v+=arc[pr,a]-den*t*int(p[ix[a-1]]);t+=int(o[ix[a-1]]);pr=a
   return v+arc[pr,right]
  ref=val(anchor)
  for v,pth in end:assert val([seq[i]for i in pth])==v
  return [(v-ref,tuple(seq[i]for i in order))for v,order in end],len(dp)
 cert,states=dpcert(seq);assert cert[0][1]==win[x:lim]and cert[1]==(0,seq)and cert[2][0]==expected<0
 c,t,e=winv[:3];c0,t0,e0=fullv[:3];assert sign_bounds(t,e,c,t0,e0,c0,B,m=3)[0]>0
 bound=fullv[-1]*math.exp(cert[2][0]/(500000*t0*B))
 def moves(w):
  for a,b,c in itertools.combinations(range(len(w)+1),3):yield w[:a]+w[b:c]+w[a:b]+w[c:]
  for a,b in itertools.combinations(range(len(w)),2):
   v=list(w);v[a],v[b]=v[b],v[a];yield tuple(v)
 neigh=set(moves(seq));assert win[x:lim]not in neigh and seq not in neigh
 choices={p:score(p)for p in neigh};assert all(vals[-1]>0 for vals in choices.values())
 mid=max(choices,key=lambda s:choices[s][-1]);assert win[x:lim]in set(moves(mid));mv=choices[mid]
 for a,sv in choices.items():
  if a!=mid:
   cc,tt,ee=sv[:3];cc0,tt0,ee0=mv[:3];assert sign_bounds(tt,ee,cc,tt0,ee0,cc0,B,m=3)[1]<0
 assert mid==( (155,467,192,477,452,350,11,13,323,424)if n==480 else(457,301,302,390,51,422,195))
 print(name,'all local words',math.factorial(m),'states',states,'integer tangent scores top 3',[(v,order)for v,order in cert])
 print('true first / second',winv[-1],fullv[-1],'other score <=',bound)
 print('one-step distinct neighbors',len(neigh),'best and barrier',mv[-1],fullv[-1]-mv[-1],'barrier/gain',(fullv[-1]-mv[-1])/(winv[-1]-fullv[-1]))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:raw=[json.loads(q)for q in f if q.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:wins=list(csv.DictReader(f))
 verify('cluster',470,'T43_2',132,139,-274910249966873862235200,raw,wins)
 verify('blocky',480,'T43_8',221,231,-224950757325157954208112,raw,wins)


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T546_r_credit.py

<!-- EXACT_SOURCE {"name":"verify_T546_r_credit.py","bytes":1568,"sha256":"b845d5d06505a1f11ae642cd362481cf818681afdaf267c6a0a0a03bf948d2be"} -->
~~~~python
"""Static aggregation of two pre-existing private R CSV tables, never a solver."""
import csv,sys
from collections import defaultdict
from decimal import Decimal as D
def read(p):
 with open(p,encoding='utf-8-sig')as f:return list(csv.DictReader(f))
def main():
 t102,t105=map(read,sys.argv[1:3]);unique={(r['case'],r['key']):r for r in t105};assert len(unique)==110
 base={};groups=defaultdict(list)
 for r in t102:
  if r['mode']!='1':continue
  k=r['case'],r['key'];t=unique[k];old,tar,sc=map(D,[r['old'],r['target'],r['score']]);assert tar==D(t['target'])and old<tar
  cap=max(D(0),sc-old)if r['legal']=='1'else D(0);g=tar-old;clip=min(g,cap)
  val=(g,clip,cap-clip,int(r['hits']),int(r['legal']),cap)
  groups[int(r['width']),r['tag']].append(val)
  if k in base:assert base[k]==old
  base[k]=old
 assert len(base)==110
 for cat in ('all','late','strong'):
  gg=[(D(r['target'])-base[k],D(r['score'])-D(r['target']))for k,r in unique.items()if cat=='all'or cat==r['group']]
  orig=sum(x[0]for x in gg);extra=sum(x[1]for x in gg)
  assert all(a>0 and b>=0 for a,b in gg)
  print('T105',cat,len(gg),'historical step',orig,'out-minus-teacher',extra,'strict',sum(x[1]>0 for x in gg),'share of all',extra/(orig+extra))
  for wid in (1,2,4,8):
   ar=sum((v for (w,c),v in groups.items()if w==wid and (cat=='all'or c==cat)),[]);s=[sum(v[i]for v in ar)for i in range(6)]
   assert len(ar)==len(gg)and s[0]==orig and s[2]==0
   print('T102',cat,wid,'legal/hit/positive',s[4],s[3],sum(v[5]>0 for v in ar),'recovered',s[1],'share',s[1]/orig)
if __name__=='__main__':main()


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T547_budget_champions.py

<!-- EXACT_SOURCE {"name":"verify_T547_budget_champions.py","bytes":3040,"sha256":"52a6db15f68a0ec8c06f3ab6807d9643cb0dcb1a563745c5a97d71628884c49b"} -->
~~~~python
"""T547: certify the real parametric two-candidate local ranking for the two predetermined R intervals.
Only the four endpoint price tables and the eight input hash checks are evaluated. No more R runs.
"""
import sys,json,csv,math
from fractions import Fraction as F
from decimal import Decimal as D,getcontext
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate

def check(name,n,key,x,j,raw,wins):
 r=next(t for t in raw if t['case']==f'dev3-{name}{n}' and t['tag']==key);P=tuple(r['target'])
 wr=next(t for t in wins if t['case']==r['case'] and t['key']==key);H=tuple(map(int,wr['order'].split()));z=other(name,n);ix,L,B,o,p,q,Q,S,R,W,edges,sha=z
 assert sha==r['input']==wr['input_sha']and P[:x]+H[x:j]+P[j:]==H and sorted(P[x:j])==sorted(H[x:j])
 v=P[x:j];m=len(v);N=(1<<m)-1;left=P[x-1];right=P[j]
 ev=lambda a:evaluate(z,P[:x]+tuple(a)+P[j:])
 old=ev(v);new=ev(H[x:j]);c0,t0,e0=old[:3];c,t,e=new[:3];floor=min(c0,c)
 Cmin=ev(sorted(v,key=lambda t:F(int(o[ix[t-1]]),int(p[ix[t-1]]))))[0]
 Cmax=ev(sorted(v,key=lambda t:F(int(o[ix[t-1]]),int(p[ix[t-1]])),reverse=True))[0]
 assert Cmin<floor<max(c0,c)<Cmax
 os=[int(o[ix[u-1]])for u in v];ps=[int(p[ix[u-1]])for u in v];osum=[sum(os[k]for k in range(m)if a>>k&1)for a in range(N+1)]
 for ln,ld in [(0,1),(1,floor)]:
  for anc,T in [(v,t0),(H[x:j],t)]:
   den=500000*T;U={(u,w):ld*(500000*int(S[ix[u-1],ix[w-1]])-T*int(R[ix[u-1],ix[w-1]]))for u in(left,)+v for w in v+(right,)if u!=w}
   dp={}
   for s in range(m):dp[1<<s,s]=[(U[left,v[s]],(v[s],))]
   for a in range(1,N+1):
    for s in range(m):
     if not a>>s&1 or a==1<<s:continue
     pr=a^(1<<s);vals=[]
     for u in range(m):
      if pr>>u&1:
       d=U[v[u],v[s]]-ln*den*osum[pr]*ps[s];vals.extend((t+d,seq+(v[s],))for t,seq in dp[pr,u])
     dp[a,s]=sorted(vals,reverse=True)[:3]
   fin=sorted(((a0+U[v[s],right],seq)for s in range(m)for a0,seq in dp[N,s]),reverse=True)[:3]
   assert {seq for a0,seq in fin[:2]}=={v,H[x:j]}
   base=next(a0 for a0,seq in fin if seq==anc);assert fin[2][0]<base
   print(name,'inverse budget',ln,ld,'anchor',('old'if anc==v else'new'),'other max integer tangent',fin[2][0]-base)
 getcontext().prec=55
 dc=c-c0;adj=(D(t)/D(t0)).ln()-D(e-e0)/500000;b=D(dc)/adj;lo=int(b)
 s=sign_bounds(t,e,c,t0,e0,c0,lo,4);u=sign_bounds(t,e,c,t0,e0,c0,lo+1,4)
 assert (s[1]<0<u[0] if dc>0 else u[1]<0<s[0]);assert lo==(3169090309758 if n==480 else 27418356537209)
 assert (Cmin,Cmax)==((10610414626389,10612117426143)if n==480 else(12466731021614,12470083953465))
 print('min/max physical cost',Cmin,Cmax,'lowest one of pair',floor,'ineligible band / total-min',float(F(floor-Cmin,Cmin)),'/ local fee span',float(F(floor-Cmin,Cmax-Cmin)),'two thresholds',lo,lo+1)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:raw=[json.loads(s)for s in f if s.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:wins=list(csv.DictReader(f))
 check('cluster',470,'T43_2',132,139,raw,wins);check('blocky',480,'T43_8',221,231,raw,wins)


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T548_one_frontier.py

<!-- EXACT_SOURCE {"name":"verify_T548_one_frontier.py","bytes":3129,"sha256":"0a9fd56a6bdae1fbf4dbd94a19bccba7bba3c503869e144f7191e07899c72e5c"} -->
~~~~python
"""T548: hand-sized exact integer-budget envelope for the 7 actual labels of one specified saved R solution.
Full local domain has 5040 elements; all input code and scores belong to existing private dev3-cluster470.
Use: python3 -B verify_T548_one_frontier.py private/R/t59-proof.jsonl
"""
import sys,json,itertools,math
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate
def main(rec):
 z=other('cluster',470);ix,L,B,o,p,q,Q,S,R,W,dg,sha=z;assert sha==rec['input']
 root=rec['target'];x,j=132,139;basis=tuple(root[x:j]);left=root[x-1];right=root[j];bt=evaluate(z,root)
 assert basis==(51,422,457,301,302,390,195)and not any(a in set(ix[t-1]for t in basis)and b in set(ix[t-1]for t in basis)for a,b in dg)
 assert all(W[ix[t-1],0]<=x and W[ix[t-1],1]>=j-1 for t in basis)
 def loc(ms):
  c=t=e=oo=0;last=left
  for u in ms:
   c+=oo*int(p[ix[u-1]]);oo+=int(o[ix[u-1]]);t+=int(S[ix[last-1],ix[u-1]]);e+=int(R[ix[last-1],ix[u-1]]);last=u
  return c,t+int(S[ix[last-1],ix[right-1]]),e+int(R[ix[last-1],ix[right-1]])
 c0=loc(basis);const=[bt[i]-c0[i]for i in range(3)]
 rows=[]
 for word in itertools.permutations(basis):
  c,t,e=[a+b for a,b in zip(loc(word),const)];rows.append((c,t,e,word))
 rows.sort();assert len(rows)==len({s[0]for s in rows})==5040
 def compare(a,b,cap):
  c,t,e=a[:3];p0,t0,e0=b[:3]
  if cap is None:lo,hi=sign_bounds(t,e,0,t0,e0,0,1,3)
  else:lo,hi=sign_bounds(t,e,c,t0,e0,p0,cap,3)
  assert hi<0 or lo>0
  return 1 if lo>0 else -1
 # Ascending true cost: an earlier word with larger no-fee intercept strictly wins wherever
 # the later word is eligible. Every sign below is a rational bound; never just float ordering.
 frontier=[]
 for u in rows:
  if not frontier or compare(u,frontier[-1],None)>0:frontier.append(u)
 assert len(frontier)==11
 lower,upper=frontier[0][0],frontier[9][0]
 assert lower==12466731021614 and upper==12467859288315
 for i,u in enumerate(frontier[:10]):
  for v in frontier[:i]:
   assert compare(u,v,lower)>0 and compare(u,v,upper)>0
 # For b>=upper, other nine are below H at both affine-in-1/b endpoints; when P becomes
 # best it also beats H. Use exact adjacent integer budgets for the one price crossing.
 H,P=frontier[9:];assert P[-1]==basis
 for a in frontier[:9]:assert compare(H,a,upper)>0 and compare(H,a,None)>0
 f=27418356537209
 assert compare(H,P,f)>0 and compare(H,P,f+1)<0 and H[0]<P[0]<=f and compare(H,P,P[0])>0
 expected=[12466731021614,12466748364489,12466755481481,12466772021900,12466789364775,12466814203667,12466870437410,12466889158289,12466894897277,12467859288315,f+1]
 assert expected==[a[0]for a in frontier[:10]]+[f+1]
 for low,a in zip(expected,frontier):
  v=evaluate(z,root[:x]+list(a[-1])+root[j:]);assert v[:3]==a[:3]and v[3:6]==(0,0,0)
  print(low,'winning labels',a[-1],'cost',a[0],'T',a[1],'E',a[2])
 print('before first budget: no legal word; last budget continues to 10^15. filtered',len(rows)-len(frontier))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:r=next(q for q in map(json.loads,f)if q['case']=='dev3-cluster470'and q['tag']=='T43_2')
 main(r)


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T549_local_stability.py

<!-- EXACT_SOURCE {"name":"verify_T549_local_stability.py","bytes":2525,"sha256":"e08e0b75b01a790c4cb115dd0bea8a709ddbc382b7bb7efba7df52608660a639"} -->
~~~~python
"""Exact perturbation radii of the two already certified small-window champions, fixed original budget.
Only ageed R self-made data; hypothetical input sensitivity, not an instruction to change a contest input.
"""
import sys,json,csv,itertools,math
from fractions import Fraction as F
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate
def check(kind,n,key,m,srisk,urisk,squal,third,raw,wins):
 name=f'dev3-{kind}{n}';r=next(s for s in raw if s['case']==name and s['tag']==key);P=r['target'];h=next(s for s in wins if s['case']==name and s['key']==key);H=list(map(int,h['order'].split()))
 z=other(kind,n);ix,L,B,o,p,q,Q,S,R,W,dag,sha=z;assert sha==h['input_sha']==r['input']
 c0,t0,e0=evaluate(z,P)[:3];c1,t1,e1=evaluate(z,H)[:3]
 lo,hi=sign_bounds(t1,e1,c1,t0,e0,c0,B,m=3)
 gap3=lo-F(third,500000*t0*B);assert gap3>0 # H-versus-any-not-P lower margin from T545
 cur=set(zip(H,H[1:]));base=set(zip(P,P[1:]));hp=cur-base;ph=base-cur
 assert len(hp)==len(ph)==4
 ra=lambda e:int(R[ix[e[0]-1],ix[e[1]-1]]);sa=lambda e:int(S[ix[e[0]-1],ix[e[1]-1]])
 def favor(d):return sum(min(d,1000-ra(e))for e in hp)+sum(min(d,ra(e))for e in ph)
 assert srisk-1<lo*500000<=hi*500000<srisk and max(1000-ra(e)for e in hp)>=srisk
 assert favor(urisk-1)<lo*500000<=hi*500000<favor(urisk)
 assert F(2*(m+1)*urisk,500000)<gap3
 # Tight L1 quality radius: increasing P-only if its coefficient is larger, else decreasing H-only.
 # Same-arc work affects the margin by only the absolute coefficient difference.
 KH=500000*c1+B*e1;KP=500000*c0+B*e0
 if KH>KP:
  edge=max(ph,key=lambda e:100000-sa(e));assert 100000-sa(edge)>=squal
  def margin(d):return sign_bounds(t1,e1,c1,t0+d,e0,c0,B,m=3)
 else:
  assert KH<KP;edge=max(hp,key=sa);assert sa(edge)>=squal
  def margin(d):return sign_bounds(t1-d,e1,c1,t0,e0,c0,B,m=3)
 assert margin(squal-1)[0]>0 and margin(squal)[1]<0
 assert F(squal,int(sum(Q)))<gap3
 print(name,'log H-P',float(lo),float(hi),'other gap >',float(gap3),'risk L1/Linf',srisk,urisk,'actual maximal cumulative steps',favor(urisk-1),favor(urisk),'S-L1',squal,'one legal witness',edge,sa(edge),'beneficiary',('P'if KH>KP else 'drop H'))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:rs=[json.loads(s)for s in f if s.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:ws=list(csv.DictReader(f))
 check('cluster',470,'T43_2',7,18,3,2083,-274910249966873862235200,rs,ws)
 check('blocky',480,'T43_8',10,71,11,9079,-224950757325157954208112,rs,ws)


~~~~
<!-- END_EXACT_SOURCE -->

## verify_T550_independent_windows.py

<!-- EXACT_SOURCE {"name":"verify_T550_independent_windows.py","bytes":3137,"sha256":"33666ec36fb93f1db12c272506aa619e9c17d0fe375bcb8fddfb3ac1303992df"} -->
~~~~python
"""Static arithmetic on the already published R/wait52 pair and four named 5-item words.
No solver, no batches and no generation of candidate paths."""
import csv,hashlib,math,sys
import numpy as np
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def fixed():
 n=450;g=np.random.default_rng(278371+int(hashlib.sha256(b'local').hexdigest()[:7],16)+n*238)
 L=int(g.integers(1,200001));O=g.integers(0,50001,n);p=g.integers(1,10001,n);q=g.integers(1,10001,n);Q=g.integers(0,100001,n);S=g.integers(0,100001,(n,n));R=g.integers(0,1001,(n,n));ids=g.permutation(n);edges=set()
 for _ in range(3*n):
  a=int(g.integers(n-1));b=int(g.integers(a+1,min(a+max(10,n//8)+1,n)));edges.add((a,b))
 i=np.arange(n);W=np.column_stack([i*0,i*0+n-1]);sel=g.random(n)<.43;r=n//5
 W[sel,0]=np.maximum(0,i-g.integers(0,r+1,n))[sel];W[sel,1]=np.minimum(n-1,i+g.integers(0,r+1,n))[sel]
 np.fill_diagonal(S,0);np.fill_diagonal(R,0)
 B=math.ceil(int(np.dot(L+O.cumsum()-O,p)+np.dot(O,q))*(1+.003));ix=np.argsort(ids)
 def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
 def lines():
  yield f'{n} {L} {B}'
  for t in ix:yield f'{fp(Q[t])} {O[t]} {p[t]} {q[t]}'
  for m in S,R:
   for t in ix:yield ' '.join(map(fp,m[t,ix].tolist()))
  yield str(len(edges))
  for a,b in sorted(edges):yield f'{ids[a]+1} {ids[b]+1}'
  for t in ix:yield f'{W[t,0]+1} {W[t,1]+1}'
 sha=hashlib.sha256(('\n'.join(lines())+'\n').encode()).hexdigest()
 return ix,L,B,O,p,q,Q,S,R,W,edges,sha
def toy():
 n=5;S=np.zeros((5,5),dtype=np.int64);R=np.zeros((5,5),dtype=np.int64)
 S[1,0]=S[2,3]=1500;R[2,3]=R[3,4]=750;R[1,0]=R[0,2]=749
 ix=np.arange(n);glob=np.full(n,1,dtype=np.int64)
 return ix,1,5,0*glob,glob,glob,np.array([100000]*4+[98500]),S,R,np.array([[0,4]]*5),set(),'named-5'
def check(z,w):
 f=[evaluate(z,x)for x in w];assert all(a[3:6]==(0,0,0) for a in f)
 C,T,E=zip(*[a[:3]for a in f]);B=z[2];score=[v[-1]for v in f];dj=lambda vals:vals[3]-vals[2]-vals[1]+vals[0]
 assert dj(C)==dj(T)==dj(E)==0
 d1,d2=T[1]-T[0],T[2]-T[0];num,den=T[0]*T[3],T[1]*T[2];assert num-den==-d1*d2
 dg=[s-score[0]for s in score];bounds=[sign_bounds(t,e,c,T[0],E[0],C[0],B,3)for c,t,e in zip(C,T,E)]
 print(z[-1],B,'C/T/E',list(zip(C,T,E)),'whole scores',score,'gains',dg,'raw mixed',dj(score),'quality slopes',d1,d2,'mixed log',math.log1p((num-den)/den),'signs',[('+'if lo>0 else('-'if hi<0 else'='))for lo,hi in bounds]);return f
def run(path):
 with open(path,encoding='utf-8-sig')as fd: r=list(csv.DictReader(fd))
 assert [v['index']for v in r]==['941','942'];P,H=[list(map(int,v['order'].split()))for v in r];assert len(P)==len(H)==450
 z=fixed();assert r[0]['input_sha']==r[1]['input_sha']==z[-1]=='b4b7ee6f15fe6e5c13135441a0d33d28ca2dc43682fdea3e149075a0ebe98763'
 A=P.copy();A[204:211]=H[204:211];D=P.copy();D[232:238]=H[232:238];J=A.copy();J[232:238]=D[232:238];assert J==H and P!=A!=J!=D!=P
 f=check(z,[P,A,D,H]);assert all(abs(f[j][-1]-float(r[k]['score']))<1e-11 and f[j][0]==int(r[k]['cost'])for j,k in [(0,0),(3,1)])
 check(toy(),[[1,2,3,4,5],[2,1,3,4,5],[1,2,3,5,4],[2,1,3,5,4]])
if __name__=='__main__':run(sys.argv[1])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T551_frozen_certificate_range.py

<!-- EXACT_SOURCE {"name":"verify_T551_frozen_certificate_range.py","bytes":3233,"sha256":"9eef7d5bed19ff0b9538acc919023fd1bc815e113033251ed039452a54df171b"} -->
~~~~python
"""Budget rescaling of the saved T535 verification for its *one* named 400-item teacher/24-fixed-seam neighborhood.
No solver is invoked and the old 3 integer duals are not modified or refit."""
from pathlib import Path
import json,math
from fractions import Fraction as F
from functools import cmp_to_key
from verify_T532_free400 import generated
from verify_T533_certificate import sig,TEACHERSHA,CASEHASH,allowed,matching_dual,forced,other_loss
def main():
 h=Path(__file__).resolve().parent
 dual=json.loads((h/'T535_joint25_certificate.json').read_text());orig=json.loads((h/'T533_private_certificate.json').read_text());teacher=orig['teacher']
 assert dual['version']=='T535/fixed-joint25/1' and sig(teacher)==dual['teacher_sha256']==TEACHERSHA
 ix,L,B,o,p,q,Q,S,R,sha=generated();assert sha==dual['input_sha256']==CASEHASH
 w=[int(ix[t-1])for t in teacher];cuts=dual['cuts'];assert len(w)==400 and len(cuts)==24 and len(dual['rounds'])==3
 parts=[w[i:j]for i,j in zip([0]+cuts,cuts+[400])];O=[sum(int(o[x]) for x in a)for a in parts];P=[sum(int(p[x])for x in a)for a in parts];b=25;N=26
 def internal(a):
  e=L;C=0
  for t in a:C+=e*int(p[t])+int(o[t])*int(q[t]);e+=int(o[t])
  return C
 ct=internal(w);k=sum(map(internal,parts))
 def bill(order):
  n=0;c=k
  for a in order:c+=n*P[a];n+=O[a]
  return c
 def cmp(i,j):
  d=O[i]*P[j]-O[j]*P[i];return (d>0)-(d<0)
 so=sorted(range(b),key=cmp_to_key(cmp));cmin=bill(so);assert ct==bill(list(range(b)))
 fl={}
 for k0,i in enumerate(so):
  for j in so[k0+1:]:
   left=[x for x in so if x not in (i,j)];assert cmp(i,j)==-1
   fl[i,j]=min(bill(left[:l]+[j,i]+left[l:])for l in range(24))
 T=int(Q.sum())+sum(int(S[x,y])for x,y in zip(w,w[1:]));D=500000*T
 U=[[0]*26 for _ in range(26)]
 for i,a in enumerate(parts):
  for j,c in enumerate(parts):
   if i!=j:U[i][j]=500000*int(S[a[-1],c[0]])-T*int(R[a[-1],c[0]])
 par=list(range(1,N))+[0];up=sum(U[i][k]for i,k in enumerate(par))
 z=dict(b=b,N=N,unit=D,U=U,par=par,up=up,tcost=ct,cmin=cmin,B=B,floor=fl);rel=set();lines=[]
 for j,du in enumerate(dual['rounds']):
  ok=allowed(z,rel);top=matching_dual(z,ok,du);new=forced(z,top)
  assert rel<=new and all(a<b for a,b in new) and len(new)==[204,227,227][j]
  if new!=rel:
   floor=min(fl[x]for x in new-rel);lines.append((top-up,ct-floor));print('class',j,'top rel',top-up,'floor',floor,'members',len(new-rel))
  rel=new
 gap=other_loss(z,ok,du);lines.append((-gap,ct-cmin));print('final',gap,'Cmin',cmin,'D',D)
 assert lines[0][0]>0 and lines[0][1]<0 and lines[1][0]==0 and lines[1][1]<0 and lines[2][0]<0 and lines[2][1]>0
 upper=F(-lines[0][1]*D,lines[0][0]); lower=F(-lines[2][1]*D,lines[2][0])
 first=max(ct,lower.numerator//lower.denominator+1);last=(upper.numerator-1)//upper.denominator
 def active(u):return max(F(a,D)+F(c,u)for a,c in lines)
 assert first>ct and first<=B<=last and active(first)<0 and active(first-1)>=0 and active(last)<0 and active(last+1)>=0
 print('teacher cost',ct,'lower,upper',lower,upper,'integer range',first,last,'nominal B',B,'relative deltas',float(F(first-B,B)),float(F(last-B,B)),'nominal-log',active(B))
 print('known worst margins at nominal half-range',float(active((B+first)//2)),float(active((B+last)//2)))
if __name__=='__main__':main()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T552_gauge_witnesses.py

<!-- EXACT_SOURCE {"name":"verify_T552_gauge_witnesses.py","bytes":1321,"sha256":"f1e17a4971eaa87e0179097b7e67c62048970bb2d1590dcf0ad4f291c6e06749"} -->
~~~~python
"""Static fee-gauge witnesses for the four fully known R/dev3 fixture inputs.
No candidate search, no official inputs, no readout from CF scores."""
from fractions import Fraction as F
import math
from verify_T532_free400 import generated
from verify_T537_sibling_components import mix_fixture
from verify_T541_true_scores import other
def run():
 for name,z in [('free400',generated()),('mix500',mix_fixture()),('cluster470',other('cluster',470)),('blocky480',other('blocky',480))]:
  ix,L,B,o,p=z[:5];v=[(int(o[i]),int(p[i])) for i in ix]
  def det(i,j):return v[i][0]*v[j][1]-v[j][0]*v[i][1]
  n=len(v);low=next(i for i,(a,b)in enumerate(v) if a<b);hi=next(i for i,(a,b)in enumerate(v)if a+b>50000)
  i,j=next((i,j)for i in range(n)for j in range(n)if det(i,j)>10000*(v[i][1]+v[j][1]))
  g=det(i,j)
  a,b=next((x,y)for x in range(n)for y in range(x+1,n)if math.gcd(det(x,y),g)==1)
  assert math.gcd(g,det(a,b))==1
  print(name,z[-1], 'anchor', (i+1,j+1,v[i],v[j],g,10000*(v[i][1]+v[j][1])),'coprime',(a+1,b+1,v[a],v[b],det(a,b)),'shears',(low+1,v[low],hi+1,v[hi]))
  if name=='free400':
   H=5493323834250;slack=B-H;assert B==10477810072210 and slack>(n-1)*500000000
   print('free: old true slack',slack,'one-relocation worst', (n-1)*500000000,'two known rows',2*n-3,'pairs',n*(n-1)//2)
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T553_two_coordinate_faces.py

<!-- EXACT_SOURCE {"name":"verify_T553_two_coordinate_faces.py","bytes":3497,"sha256":"570f6499d6f2615a6354d444977512a9261a09a89171f6503223bb6ed646f1b2"} -->
~~~~python
"""Archived two R fixed windows only. Recheck their four (total base quality, inverse budget)
corners with the old T545 integer subset/last certificate, never a full-graph solver."""
from fractions import Fraction as F
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate
import sys,json,csv,math
def run(k,n,tag,l,h,raw,wins):
 z=other(k,n);ix,L,B,o,p,q,Q,S,R,W,E,sha=z;rr=next(t for t in raw if t['case']==f'dev3-{k}{n}'and t['tag']==tag);wr=next(t for t in wins if t['case']==rr['case']and t['key']==tag)
 assert sha==rr['input']==wr['input_sha'];P=tuple(rr['target']);H=tuple(map(int,wr['order'].split()));seq=P[l:h];m=len(seq);left=P[l-1];right=P[h];assert len(P)==n and m in(7,10)and H[:l]+P[l:h]+H[h:]==P and sorted(H[l:h])==sorted(seq)
 orig=int(sum(Q));assert not any(a in {int(ix[v-1])for v in seq} and b in {int(ix[t-1])for t in seq}for a,b in E);assert all(W[ix[v-1],0]<=l and W[ix[v-1],1]>=h-1 for v in seq)
 ev=lambda u:evaluate(z,P[:l]+tuple(u)+P[h:])[:3];cp,tp,ep=ev(seq);ch,th,eh=ev(H[l:h]);N=(1<<m)-1
 O=[int(o[ix[t-1]])for t in seq];pi=[int(p[ix[t-1]])for t in seq];OS=[sum(O[i]for i in range(m)if a>>i&1)for a in range(N+1)]
 def termcap(bu,base,an):
  dB=bu.denominator;Bup=bu.numerator;T=(th if an=='H'else tp)-orig+base;den=500000*T
  arc={(u,v):Bup*(500000*int(S[ix[u-1],ix[v-1]])-T*int(R[ix[u-1],ix[v-1]]))for u in(left,)+seq for v in seq+(right,)if u!=v}
  dp={}
  for i in range(m):dp[1<<i,i]=[(arc[left,seq[i]],(i,))]
  for a in range(1,N+1):
   for i in range(m):
    if not a>>i&1 or a==1<<i: continue
    pr=a^(1<<i);v=[]
    for j in range(m):
     if not pr>>j&1:continue
     gain=arc[seq[j],seq[i]]-den*OS[pr]*pi[i]*dB
     v.extend((x+gain,w+(i,))for x,w in dp[pr,j])
    dp[a,i]=sorted(v,reverse=True)[:4]
  out=sorted([(a+arc[seq[i],right],tuple(seq[p]for p in w))for i in range(m)for a,w in dp[N,i]],reverse=True)[:4]
  def weight(word):
   a=0;B=0;pr=left
   for t in word:a+=arc[pr,t]-den*dB*B*int(p[ix[t-1]]);B+=int(o[ix[t-1]]);pr=t
   return a+arc[pr,right]
  anchor=weight(H[l:h] if an=='H' else seq);records=[]
  for a,u in out:
   assert weight(u)==a;c,t,e=ev(u);lo,hi=sign_bounds(t-orig+base,e,c,T,(eh if an=='H'else ep),(ch if an=='H'else cp),bu,m=4);records.append((a-anchor,('H'if u==H[l:h]else('P'if u==seq else u)),(float(lo),float(hi))))
  return records
 for Qbase in (0,100000*n):
  for bu in [F(min(cp,ch),1),F(10**15,1)]:
   for an in ['P','H']:
    r=termcap(bu,Qbase,an);print(k,Qbase,bu,an,r[0][1],r[1][1],r[2][0],r[2][2][1]);assert set([q[1]for q in r[:2]])=={'P','H'} and r[2][0]<0
 assert tp-orig>(m+1)*100000 and th>tp
 if k=='blocky':
  assert cp==10611058234655<ch==10611627354949 and (th-tp,eh-ep,ch-cp)==(17512,46,569120294)
  lo,hi=sign_bounds(th-orig+100000*n,eh,ch,tp-orig+100000*n,ep,cp,cp,4);assert lo>0;print('blocky worst H/P',float(lo),float(hi))
 else:
  assert ch==12467859288315<cp==12469088392413 and (th-tp,eh-ep,ch-cp)==(1534,35,-1229104098)
  for x,b in [(47000000,23664503650630),(0,41579457199834)]:
   lo,hi=sign_bounds(th-orig+x,eh,ch,tp-orig+x,ep,cp,b,4);lo2,hi2=sign_bounds(th-orig+x,eh,ch,tp-orig+x,ep,cp,b+1,4)
   assert lo>0>hi2;print('cluster crossing',x,b,b+1,float(lo),float(hi2))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:A=[json.loads(t)for t in f if t.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:C=list(csv.DictReader(f))
 run('cluster',470,'T43_2',132,139,A,C);run('blocky',480,'T43_8',221,231,A,C)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T554_two_real_coarse_cells.py

<!-- EXACT_SOURCE {"name":"verify_T554_two_real_coarse_cells.py","bytes":4536,"sha256":"215bfcb4fa5d5144394e31aa7b7b6de38e23e4f8f65cbea94fdee346f2997c67"} -->
~~~~python
"""M/T554: only the 24/48 observational cut assignments on the two positive, archived R words."""
import sys,json,csv,itertools,math,collections
from functools import cmp_to_key
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate
def inspect(k,n,key,l,h,records,blind,wins):
 z=other(k,n);t=next(r for r in records if r['case']==f'dev3-{k}{n}'and r['tag']==key);b=next(r for r in blind if r['case']==t['case']and r['key']==key);v=next(r for r in wins if r['case']==t['case']and r['key']==key);assert z[-1]==t['input']==b['sha']==v['input_sha']
 root=t['root'];P=t['target'];H=list(map(int,v['order'].split()));assert b['root']==root and P[:l]+H[l:h]+P[h:]==H and b['width']==4
 ring=[0]+root+[0];mid=set(P[l:h])
 def cuts(word):
  true=dict(zip([0]+word,word+[0]));return [i for i in range(n+1)if true[ring[i]]!=ring[i+1]]
 def spell(cu):
  a,b0=[0]+list(cu),list(cu)+[n];chunks=[root[i:j]for i,j in zip(a,b0)];return [x for i in b['order']for x in chunks[i]]
 old=cuts(P);high=cuts(H);assert old!=high and b['bins']==[i//4 for i in old]==[i//4 for i in high] and spell(old)==P and spell(high)==H
 mutable=[i for i in range(n+1)if ring[i]in mid or ring[i+1]in mid]
 vars={g:[i for i in mutable if i//4==g]for g in sorted({i//4 for i in mutable})};options=[list(itertools.combinations(am,sum(i in old for i in am)))for am in vars.values()]
 anchor=set(old)-set(mutable);cnt=math.prod(map(len,options));assert cnt==(24 if k=='cluster'else 48)
 candidates={};bad=0
 for comb in itertools.product(*options):
  cu=tuple(sorted(set(itertools.chain.from_iterable(comb))|anchor));w=spell(cu);assert len(w)==n and len(set(w))==n
  if w[:l]!=P[:l] or w[h:]!=P[h:]:bad+=1;continue
  assert tuple(cuts(w))==cu and sorted(w[l:h])==sorted(P[l:h]);s=evaluate(z,w);assert s[3:6]==(0,0,0)
  assert cu not in candidates;candidates[cu]=(tuple(w[l:h]),s)
 c0=tuple(old);c1=tuple(high);v0=candidates[c0][1];v1=candidates[c1][1];B=z[2]
 def comp(a,b):
  ca,ta,ea=candidates[a][1][:3];cb,tb,eb=candidates[b][1][:3];lo,hi=sign_bounds(ta,ea,ca,tb,eb,cb,B,3)
  if lo>0:return 1
  if hi<0:return -1
  assert (ta,500000*ca+B*ea)==(tb,500000*cb+B*eb);return 0
 levels=sorted(candidates,key=cmp_to_key(comp),reverse=True);assert levels[:2]==[c1,c0]
 assert all(comp(a,b)>0 for a,b in zip(levels,levels[1:]));D=tuple(i for i,(x,y)in enumerate(zip(old,high))if x!=y); assert len(D)==2

 boxes=[j for j in range(len(old))if len({tu[j]for tu in candidates})>1]
 def coord(cu):return tuple(cu[j]for j in boxes)
 expectedgrid=set(itertools.product(range(128,132),range(136,138))) if k=='cluster' else set(itertools.product(range(221,224),range(228,232)))
 assert {coord(cu)for cu in candidates}==expectedgrid and len(set(w for w,_ in candidates.values()))==len(candidates)
 def find(S,adj):
  queue=collections.deque([c0]);prev={c0:None}
  while queue:
   a=queue.popleft()
   if a==c1:
    way=[]
    while a is not None:way.append(a);a=prev[a]
    return way[::-1]
   for h0 in S:
    if h0 not in prev and adj(a,h0):prev[h0]=a;queue.append(h0)
  return None
 def compare(a,b,md):
  dif=[j for j,(u,v)in enumerate(zip(a,b))if u!=v]
  if len(dif)!=1:return False
  j=dif[0]
  if md=='unit':return abs(a[j]-b[j])==1
  if md=='direct':return (j in D)and a[j]==old[j] and b[j]==high[j]
  if md=='toward':return (j in D) and min(old[j],high[j])<=a[j]<=max(old[j],high[j]) and min(old[j],high[j])<=b[j]<=max(old[j],high[j]) and abs(b[j]-high[j])<abs(a[j]-high[j])
  return True
 print(t['case'],'total projected assignments/valid',cnt,len(candidates),'out',bad,'varying ranks',boxes,'teacher/high',coord(c0),coord(c1),'different',D)
 for md in ['direct','toward','any','unit']:
  out=None
  for i,cu in enumerate(levels):
   if cu in (c0,c1):continue
   path=find(set(levels[:i+1]),lambda a,b:compare(a,b,md))
   if path:
    assert find(set(levels[:i]),lambda a,b:compare(a,b,md))is None
    out=(i+1,candidates[cu][1][-1],v0[-1]-candidates[cu][1][-1],[coord(a)for a in path]);break
  assert out is not None;iex=({'direct':3,'toward':3,'any':3,'unit':5}if k=='cluster'else{'direct':7,'toward':6,'any':6,'unit':6});assert out[0]==iex[md];print(md,out)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:A=[json.loads(x)for x in f if x.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:B=[json.loads(x)for x in f if x.strip()]
 with open(sys.argv[3],encoding='utf-8-sig')as f:C=list(csv.DictReader(f))
 inspect('cluster',470,'T43_2',132,139,A,B,C);inspect('blocky',480,'T43_8',221,231,A,B,C)

~~~~
<!-- END_EXACT_SOURCE -->
