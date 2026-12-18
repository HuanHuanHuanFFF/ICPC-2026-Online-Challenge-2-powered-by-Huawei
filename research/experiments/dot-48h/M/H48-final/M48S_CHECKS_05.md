# H48 source-preserving CHECKS 5 | private R/self-made references only

## verify_T682_all_fixed_donor_cohorts.py

<!-- EXACT_SOURCE {"name":"verify_T682_all_fixed_donor_cohorts.py","bytes":3529,"sha256":"040079c2be08a49abb6a7b1be38ffd9834aa06594c9da532d1f0a451918e5090"} -->
~~~~python
"""Finite provenance accounting: every nonempty subset of the 2..14 already saved original words on each R/8 graph.
No new job orders within a block, no contest solver or replay; a closure only avoids evaluating identical support repeatedly.
All 25,264 original donor masks are explicitly visited, never accepts arbitrary input graphs."""
import sys,itertools,collections,math
from verify_T676_two_crossings_to_record import blob
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T662_real_strict_dominance_mix import wordsha
def one(k,T,D):
 src=next(x for x in T if x['case']==k);words=sorted(D[k]);n=len(words[0]);N=len(words);assert 2<=N<=14;g=graph(k[5:-len(str(n))],n);assert src['input']==g[-1];B=g[2];P=[]
 for w in words:
  s=0;v=[0]
  for x in w:s|=1<<x;v.append(s)
  P.append(v)
 pair=[[sum(1<<j for j in range(n+1) if v[j]==u[j])for u in P]for v in P];M=1<<N;cuts=[0]*M;full=(1<<(n+1))-1;cl={}
 for m in range(1,M):
  i=(m&-m).bit_length()-1;j=m.bit_length()-1;cuts[m]=full if i==j else cuts[m^(1<<j)]&pair[i][j]
  K=cuts[m];co=sum(1<<h for h in range(N)if pair[i][h]&K==K)
  assert m&co==m and cl.setdefault(co,K)==K
 for c,K in cl.items():assert cuts[c]==K
 def domain(mask):
  J=[i for i in range(N)if mask>>i&1];bs=[j for j in range(n+1)if cuts[mask]>>j&1];a=words[J[0]];vars=[]
  for u,v in zip(bs,bs[1:]):
   options=sorted(set(words[h][u:v]for h in J))
   if len(options)>1:vars.append((u,v,options))
  vol=math.prod(len(v)for u,b,v in vars);assert vol<=10000;Z=set()
  for segs in itertools.product(*(v for a,b,v in vars)):
   z=list(a)
   for (u,v,_),s in zip(vars,segs):z[u:v]=s
   Z.add(tuple(z))
  assert len(Z)==vol and all(words[j]in Z for j in J);return Z
 def sign(x,y):
  c,t,e=x[:3];d,v,r=y[:3]
  if t==v and 500000*(c-d)+B*(e-r)==0:return 0
  lo,hi=sign_bounds(t,e,c,v,r,d,B,7);assert lo>0 or hi<0;return 1 if lo>0 else -1
 Z=set();A2=set();A3=set();vol=0
 for m in cl:
  zz=domain(m);Z.update(zz);vol+=len(zz)
 for m in range(1,M):
  if m.bit_count()>3:continue
  z=domain(m);A3.update(z)
  if m.bit_count()<=2:A2.update(z)
 assert A2<=A3<=Z;new=Z-A3
 ev={w:evaluate(g,w)for w in Z};assert all(all(x==0 for x in v[3:6])for v in ev.values())
 key=lambda w:ev[w][-1];old=max(words,key=key);top=max(Z,key=key);best=max(new,key=key)if new else None
 assert all(sign(ev[top],ev[w])>=0 for w in Z)
 better=[w for w in Z if sign(ev[w],ev[old])>0];extra=[w for w in new if sign(ev[w],ev[old])>0];fullset=domain(M-1)
 C={'subsets':M-1,'closed':len(cl),'multi':vol,'U2':len(A2),'U3':len(A3),'all':len(Z),'fourplus':len(new),'any_aboveold':len(better),'fourplus_aboveold':len(extra),'all_parents_face':len(fullset)}
 print(k,C,'old→all-donor max',key(old),key(top),wordsha(top),'best4+ vs original champion',None if best is None else(key(best)-key(old),wordsha(best)))
 return C
def run(fs):
 for p,h in zip(fs,['256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92']):blob(p,h)
 T,D=original(fs);C=collections.Counter()
 for k in sorted(D):C.update(one(k,T,D))
 assert tuple(C[k]for k in('subsets','closed','multi','U2','U3','all','fourplus','any_aboveold','fourplus_aboveold','all_parents_face'))==(25264,215,8168,1687,3722,3992,270,1,0,1088);print('all eight finite graphs',dict(C))
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T683_recursive_archived_splice_words.py

<!-- EXACT_SOURCE {"name":"verify_T683_recursive_archived_splice_words.py","bytes":4087,"sha256":"7c1331279c45b2903e9db3b2bf946bd52cf77841ab472094d711ef4b323ec768"} -->
~~~~python
"""Finite audit of ONLY original R eight graphs and word set. Recursively splicing at equal actual
prefix-member sets never creates a new transition set->set+job; here every path in the fixed 56-word
union graph is explicitly billed. No generalized search/production solver. Optional --receipts prints only fixed hashes."""
import sys,itertools,collections,math,hashlib
from verify_T676_two_crossings_to_record import blob
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T662_real_strict_dominance_mix import wordsha
def one(k,T,D,receipts):
 src=next(x for x in T if x['case']==k);ws=sorted(D[k]);n=len(ws[0]);N=len(ws);g=graph(k[5:-len(str(n))],n);B=g[2];assert src['input']==g[-1]and N<=14
 orig={w:evaluate(g,w)for w in ws};old=max(ws,key=lambda w:orig[w][-1]);edges=[{}for _ in range(n)]
 for ix,w in enumerate(ws):
  s=0
  for i,x in enumerate(w):
   if s not in edges[i]:edges[i][s]={}
   edges[i][s][x]=edges[i][s].get(x,0)|(1<<ix);s|=1<<x
 states={0:1};ns=1
 for i,level in enumerate(edges):
  V=collections.Counter()
  for s,hops in level.items():
   assert s in states
   for x in hops:V[s|1<<x]+=states[s]
  states=V;ns+=len(V)
 count=sum(states.values());assert count<=10402 and len(states)==1
 def comp(a,b):
  c,t,e=a[:3];d,v,r=b[:3]
  if t==v and 500000*(c-d)+B*(e-r)==0:return 0
  lo,hi=sign_bounds(t,e,c,v,r,d,B,7);assert lo>0 or hi<0;return 1 if lo>0 else -1
 def ndp(v): # independent minimum-source-run check on a single named word
  ss=0;sc=[0]*N
  for i,x in enumerate(v):
   u=edges[i][ss][x];m=min(sc);sc=[min(m+1,sc[j]or 1)if u>>j&1 else 10**4 for j in range(N)];ss|=1<<x
  return min(sc)
 hist=collections.Counter();seen=set();positive={};S=collections.Counter();holder=[orig[old],old,1];maxc=0;minc=B
 path=[]
 def rec(i,ss,inter,h):
  nonlocal maxc,minc
  if i==n:
   w=tuple(path);wh=wordsha(w);assert wh not in seen;seen.add(wh);v=evaluate(g,w)
   assert v[3:6]==(0,0,0);maxc=max(maxc,v[0]);minc=min(minc,v[0]);hist[h]+=1;S['leaves']+=1
   if w in orig:assert h==1 and v==orig[w]
   if h==1:assert w in orig
   a=comp(v,orig[old]);
   if a>0:positive[wh]=(v,h)
   if a>0 or len(seen)%191==0:assert ndp(w)==h
   if comp(v,holder[0])>0:holder[:]=[v,w,h]
   return
  for x,u in edges[i][ss].items():
   common=inter&u;path.append(x);rec(i+1,ss|1<<x,common if common else u,h+int(not common));path.pop()
 rec(0,0,(1<<N)-1,1);assert len(seen)==count and hist[1]==N and ndp(holder[1])==holder[2]
 origbest=orig[old][-1];e,w,h=holder;S.update({'parents':N,'prefixes':ns,'positive':len(positive),'outside_orig':count-N});G=collections.Counter()
 for u,v in hist.items():G[(u-1).bit_length()]+=v
 print(k,'orig paths',N,'all closure words',count,'max cost/budget',maxc,B,'source runs',dict(sorted(hist.items())),'parallel single-cut generations',dict(sorted(G.items())),'above ORIGINAL local record',len(positive),'original/new/Δ, min donorslices, word SHA:',format(origbest,'.12f'),format(e[-1],'.12f'),format(e[-1]-origbest,'.12f'),h,wordsha(w))
 if receipts:
  for u,(v,h)in sorted(positive.items(),key=lambda p:-p[1][0][-1]):print('positive',u,'C,Tm,Rm,raw,segments',v[:3],format(v[-1],'.12f'),h)
 return S,hist,G
def run(fs,receipts=False):
 for p,h in zip(fs,['256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92']):blob(p,h)
 T,D=original(fs);C=collections.Counter();H=collections.Counter();G=collections.Counter()
 for k in sorted(D):
  c,h,u=one(k,T,D,receipts);C.update(c);H.update(h);G.update(u)
 assert C['leaves']==11803 and C['parents']==H[1]==56 and C['positive']==1 and C['outside_orig']==11747 and dict(G)=={0:56,1:256,2:2819,3:8546,4:126};print('8 named original graphs, no solver',dict(C),'minimum source runs',dict(sorted(H.items())),'minimum single-cut generations',dict(sorted(G.items())))
if __name__=='__main__':run(sys.argv[1:5],'--receipts' in sys.argv[5:])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T684_existing_prefix_nodes_different_edges.py

<!-- EXACT_SOURCE {"name":"verify_T684_existing_prefix_nodes_different_edges.py","bytes":3961,"sha256":"de344f5a4269d9a18c126e1fa9826ecd84fb04f76c06d52edba2e944502c7f8a"} -->
~~~~python
"""Archived fixed-state certificate, NOT a contest solver. R/8 originals only. Count paths that add
one task between any two actually stored nested prefix sets; prove true min/max budget by complete scalar path bounds."""
import sys,collections,itertools
from verify_T676_two_crossings_to_record import blob
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
from verify_T662_real_strict_dominance_mix import wordsha
OIDS=['256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92']
def originals(fs):
 for p,h in zip(fs,OIDS):blob(p,h)
 return original(fs)
def prepare(k,T,D):
 rr=next(q for q in T if q['case']==k);n=len(rr['root']);W=sorted(D[k]);assert k.startswith('dev3-')and n<=500 and len(W)<=14;g=graph(k[5:-len(str(n))],n);ix,L,B,o,p,q,Q,S,R,w,dag,gh=g;assert gh==rr['input']
 jobs={j:(int(o[a]),int(p[a]),int(q[a]),int(w[a][0]),int(w[a][1]))for j,a in enumerate(ix,1)};P=[{}for _ in range(n+1)];old=[set()for _ in range(n)]
 ids={int(a):j for j,a in enumerate(ix,1)};pred=[0]*(n+1)
 for a,b in dag:pred[ids[b]]|=1<<ids[a]
 for j,z in enumerate(W):
  e=evaluate(g,z);assert e[3:6]==(0,0,0);s=0;l=int(L);P[0].setdefault(0,[l,0])[1]|=1<<j
  for i,x in enumerate(z):
   ss=s|1<<x;old[i].add((s,ss));l+=jobs[x][0];v=P[i+1].setdefault(ss,[l,0]);assert l==v[0];v[1]|=1<<j;s=ss
 arcs=[collections.defaultdict(list)for _ in range(n)];badW=0;new=0
 for i in range(n):
  for s,(l,I) in P[i].items():
   for ss,(ll,J)in P[i+1].items():
    if s&ss!=s:continue
    x=(ss^s).bit_length()-1;assert 1<<x==ss^s and pred[x]&s==pred[x];o0,p0,q0,low,hi=jobs[x];assert ll==l+o0
    if not low<=i<=hi:badW+=1;continue
    isnew=int((s,ss)not in old[i]);new+=isnew;arcs[i][s].append((ss,x,l*p0+q0*o0,isnew))
 assert badW==0;return g,W,P,arcs,new
def tally(g,P,A):
 B=g[2];cur={0:([1],0,0)}
 for i,layer in enumerate(A):
  nx={}
  for s,(H,lo,hi)in cur.items():
   for t,x,fee,new in layer[s]:
    Z,mn,mx=nx.get(t,([],None,None));a,b=lo+fee,hi+fee
    nx[t]=(Z,a if mn is None else min(a,mn),b if mx is None else max(b,mx))
    while len(Z)<len(H)+new:Z.append(0)
    for j,v in enumerate(H):Z[j+new]+=v
  assert set(nx)==set(P[i+1]);cur=nx
 assert len(cur)==1;H,lo,hi=next(iter(cur.values()));assert hi<=B;return H,lo,hi
def compare(a,b,B):
 c,t,e=a[:3];d,v,r=b[:3]
 if t==v and 500000*(c-d)+B*(e-r)==0:return 0
 lo,hi=sign_bounds(t,e,c,v,r,d,B,7);assert lo>0 or hi<0;return 1 if lo>0 else -1
def run(fs):
 T,D=originals(fs);C=collections.Counter();weakest=None
 for k in sorted(D):
  g,W,P,A,new=prepare(k,T,D);B=g[2];H,lo,hi=tally(g,P,A);old=max((evaluate(g,w)for w in W),key=lambda x:x[-1]);raw=0;direct=set()
  for i,layer in enumerate(A):
   for s,hops in layer.items():
    I=P[i][s][1]
    for ss,x,_,u in hops:
     if not u:continue
     J=P[i+1][ss][1];raw+=I.bit_count()*J.bit_count()
     for a in range(len(W)):
      if I>>a&1:
       for b in range(len(W)):
        if J>>b&1:direct.add(W[a][:i]+(x,)+W[b][i+1:])
  ev=[evaluate(g,w)for w in direct];assert all(z[3:6]==(0,0,0)for z in ev);up=sum(compare(z,old,B)>0 for z in ev);top=max(z[-1]for z in ev)
  row={'missing_edges':new,'zero':H[0],'one':H[1],'all':sum(H),'direct_labels':raw,'direct_words':len(ev),'direct_top_beats':up};C.update(row);y=(1-hi/B,k,hi,B);weakest=min(weakest,y)if weakest is not None else y
  print(k,'fixed positions:',row,'most unobserved moves on any word',len(H)-1,'exact min/max C/B',lo,hi,B,'direct best vs original',round(top-old[-1],12))
 assert(C['missing_edges'],C['zero'],C['one'],C['all'],C['direct_labels'],C['direct_words'])==(1185,11803,1163017,231880421743943,4459,3122)
 print('all 8 R charts',dict(C),'tightest certified headroom at largest true cost',weakest)
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T685_fixed_state_score_ceiling.py

<!-- EXACT_SOURCE {"name":"verify_T685_fixed_state_score_ceiling.py","bytes":2740,"sha256":"161682f74a5f15f8dc7e830ac1011e5712410bd7bd0b87b8ec28bd84045e5103"} -->
~~~~python
"""A posteriori score audit for the eight EXACT original R prefix graphs of T684; this is a certificate on
archived finite inputs with independently bounded costs, not general-input search or a contest candidate.
Uses the same log tangent inequality from earlier M/T576 and T652, and elementary path-label sums."""
import sys,collections,hashlib
from fractions import Fraction as F
from verify_T684_existing_prefix_nodes_different_edges import originals,prepare,tally,compare
from verify_T537_sibling_components import evaluate
from verify_T662_real_strict_dominance_mix import wordsha
def fixed_linear(k,g,P,A,tref):
 n=len(A);ix,L,B,O,p,q,Q,S,R,win,ds,gh=g;gq=int(Q.sum());ids={j:int(i)for j,i in enumerate(ix,1)}
 coeff1=500000*B;coeff2=tref*B;coeff3=tref*500000;root={0:{0:(gq*coeff1,1)}};prev={}
 for i,lay in enumerate(A):
  nx=collections.defaultdict(dict)
  for s,ed in lay.items():
   for z,x,fee,wasnew in ed:
    b=ids[x];best=None;nc=0;px=None
    for y,(val,count)in root[s].items():
     gain=err=0
     if y:gain=int(S[ids[y],b]);err=int(R[ids[y],b])
     sc=val+gain*coeff1-err*coeff2-fee*coeff3
     if best is None or sc>best:best,nc,px=sc,count,y
     elif sc==best:nc+=count;px=min(px,y)
    assert best is not None and x not in nx[z];nx[z][x]=(best,nc);prev[z,x]=px
  root=nx
 assert len(root)==1;z,dd=next(iter(root.items()));u=max(v[0]for v in dd.values());k0=min(x for x,v in dd.items()if v[0]==u);nc=sum(v[1]for v in dd.values()if v[0]==u)
 rev=[]
 while z:rev.append(k0);z,k0=z^(1<<k0),prev[z,k0]
 W=tuple(reversed(rev));V=evaluate(g,W);c,t,r=V[:3];assert (V[3:6],t*coeff1-r*coeff2-c*coeff3)==((0,0,0),u)
 return W,V,nc,len(prev),u
def run(fs,show=False):
 T,D=originals(fs);out=[]
 for k in sorted(D):
  g,W,P,A,ne=prepare(k,T,D);B=g[2];hs,lo,hi=tally(g,P,A);v={w:evaluate(g,w)for w in W};old=max(W,key=lambda w:v[w][-1]);e=v[old];oref=e[1]
  w1,a,N1,ns,b1=fixed_linear(k,g,P,A,oref);w2,b,N2,ns2,b2=fixed_linear(k,g,P,A,a[1]);assert ns==ns2
  dd=b2-(a[1]*500000*B-a[2]*a[1]*B-a[0]*a[1]*500000);ub=F(dd,a[1]*500000*B);assert ub>=0
  # If zero, the first word exactly attains its own log-tangent upper. A unique linear winner then implies unique true winner.
  if ub==0 and N2==1:assert w1==w2
  novel=[];s=0
  for i,x in enumerate(w1):
   z=s|1<<x;matches=[q for q in A[i][s]if q[0]==z and q[1]==x];assert len(matches)==1
   if matches[0][3]:novel.append((i+1,x))
   s=z
  row=(k,ns,N1,N2,format(e[-1],'.12f'),format(a[-1],'.12f'),format(b[-1],'.12f'),format(a[-1]-e[-1],'.12f'),str(ub),wordsha(w1),wordsha(w2),novel)
  out.append(row);print(*row)
 assert len(out)==8 and all(row[2]==row[3]==1 and row[8]=='0'and row[9]==row[10]and not row[11]for row in out)
 return out
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T686_independent_cluster_suffix.py

<!-- EXACT_SOURCE {"name":"verify_T686_independent_cluster_suffix.py","bytes":5985,"sha256":"7047a69875230e9ea83cd82ffeedd5d4e4fa39cb15bd8ac3dd924bacb02b4e92"} -->
~~~~python
"""Independent reverse-direction verifier of only the stored 14-word R cluster470 panel.
Python standard library only. Reads original cluster470.in and R: T59, T43-final, T100-wins, T61-out.
Uses raw task/arc numbers, old SUFFIX membership stored as frozensets, and whole suffix-native fees.
No arbitrary input, no external calls, no writes, no contest runner."""
from pathlib import Path
from decimal import Decimal as D,localcontext
from fractions import Fraction as F
import hashlib,io,csv,json,sys
GH='2c2b80cd1d4e89159b979748d17d9a4215e2dee4edf0a67f1e77323b4b010a93'
HH='1186837ccf70a35575fbbc69ae83d82fb2bf8e14f1a2016d6d8c146446e7e5d8';QQ='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88'
oids=('256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','bc608acaf970f35923a55493f46266d0842ba636','38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03','70d9215ee95fa0180f7882c0c8e6e0cec17d8d92')
ws=lambda w:hashlib.sha256((' '.join(map(str,w))+'\n').encode()).hexdigest()
def read(gf,fs):
 b=Path(gf).read_bytes();assert hashlib.sha256(b).hexdigest()==GH;x=iter(b.splitlines());n,L,B=map(int,next(x).split());assert n==470
 def h(t):
  a,_,r=t.partition(b'.');assert len(r)<=3;return 1000*int(a)+int((r+b'000')[:3])
 J=[None]
 for j in range(n):
  q,o,p,z=next(x).split();J.append((h(q),int(o),int(p),int(z)))
 def matrix():return [[0]*(n+1)]+[[0]+[h(v)for v in next(x).split()]for i in range(n)]
 S=matrix();R=matrix();E=[tuple(map(int,next(x).split()))for _ in range(int(next(x)))];W=[None]+[tuple(map(int,next(x).split()))for _ in range(n)];assert list(x)==[]
 T=[]
 for p,oid in zip(fs,oids):
  raw=Path(p).read_bytes();assert hashlib.sha1(('blob %d\0'%len(raw)).encode()+raw).hexdigest()==oid;T.append(raw.decode('utf-8-sig'))
 t=[v for v in map(json.loads,T[0].splitlines())if v['case']=='dev3-cluster470'];O={tuple(v['root'])for v in t}|{tuple(v['target'])for v in t}
 for i in range(1,4):
  for v in csv.DictReader(io.StringIO(T[i])):
   if v['case']=='dev3-cluster470'and ('width'not in v or v['width']=='4'):assert v['input_sha']==GH;O.add(tuple(map(int,v['order'].split())))
 assert len(O)==14;p,={tuple(v['root'])for v in t};q=next(w for w in O if ws(w)==QQ);h0=p[:41]+q[41:];assert ws(h0)==HH
 return(n,L,B,J,S,R,E,W),O,q,h0
def note(g,z):
 n,L,B,J,S,R,E,W=g;pos={u:i for i,u in enumerate(z,1)};assert sorted(z)==list(range(1,n+1))and all(pos[a]<pos[b]for a,b in E)and all(lo<=pos[u]<=hi for u,(lo,hi)in enumerate(W[1:],1))
 c=L*sum(x[2]for x in J[1:])+sum(o*q for _,o,p,q in J[1:])+sum(J[a][1]*J[b][2]for i,a in enumerate(z)for b in z[i+1:])
 t=sum(x[0]for x in J[1:])+sum(S[a][b]for a,b in zip(z,z[1:]));r=sum(R[a][b]for a,b in zip(z,z[1:]));assert c<=B
 with localcontext()as ctx:
  ctx.prec=50;s=D(100*t)/(sum(x[0]for x in J[1:])+100000*(n-1))*(-D(c)/B-D(r)/500000).exp()
 return c,t,r,s
def prepare(g,donors):
 n,L,B,J,S,R,E,W=g;suffix=[set()for _ in range(n+1)];observed=[set()for _ in range(n)];empty=frozenset();suffix[0].add(empty);succ=[set()for _ in range(n+1)]
 for a,b in E:succ[a].add(b)
 for w in donors:
  note(g,w);z=empty
  for i,v in enumerate(reversed(w)):
   observed[i].add((z,v));z=z|{v};suffix[i+1].add(z)
 total=L+sum(x[1]for x in J[1:]);A=[];cnt={empty:(1,0)};added=0
 for i in range(n):
  arcs={};nx={}
  for z in suffix[i]:
   ways,peak=cnt[z];ln=total-sum(J[u][1]for u in z)
   for v in suffix[i+1]:
    if not z<v:continue
    x,=(v-z);lo,hi=W[x];assert lo<=n-i<=hi and succ[x]<=z;_,o,p,q=J[x];fee=(ln-o)*p+q*o;new=((z,x)not in observed[i]);added+=new
    arcs.setdefault(z,[]).append((x,v,fee,new));a,b=nx.get(v,(0,0));nx[v]=(a+ways,max(b,peak+fee))
  A.append(arcs);cnt=nx
 totalpaths,peak=next(iter(cnt.values()));assert(totalpaths,peak,added)==(231880304895410,12498378564218,645)and peak<B
 return A
def certificate(g,A,href,h,mode):
 n,L,B,J,G,R,E,W=g;den=500000*B*href;bb=500000*B;rr=href*B;cc=500000*href;empty=frozenset()
 # Key includes right neighbor and qualifying flag. Each entry stores best integer linear bill, its multiplicity, number of all structural paths.
 dp={empty:{(0,False):(sum(t[0]for t in J[1:])*bb,1,1)}};back={}
 for i,layer in enumerate(A):
  nxt={}
  for s,cells in dp.items():
   for x,t,fee,unused in layer[s]:
    new_flag=(mode=='distinct'and x!=h[n-1-i])or(mode=='new'and unused);nv=nxt.setdefault(t,{})
    for (y,flag),(val,nwin,nall)in cells.items():
     f=flag or new_flag;d=val+G[x][y]*bb-R[x][y]*rr-fee*cc
     if(x,f)not in nv:nv[x,f]=(d,nwin,nall);back[t,x,f]=y,flag
     else:
      best,ww,aa=nv[x,f]
      if d>best:nv[x,f]=(d,nwin,aa+nall);back[t,x,f]=y,flag
      elif d==best:nv[x,f]=(best,ww+nwin,aa+nall)
      else:nv[x,f]=(best,ww,aa+nall)
  dp=nxt
 z,top=next(iter(dp.items()));flag=(mode!='all');cand={a:v for a,v in top.items()if a[1]==flag};vmax=max(v[0]for v in cand.values());nwin=sum(v[1]for v in cand.values()if v[0]==vmax);nall=sum(v[2]for v in cand.values());x,f=next(k for k,v in cand.items()if v[0]==vmax);word=[]
 while z:
  word.append(x);y,ff=back[z,x,f];z=z-{x};x,f=y,ff
 word=tuple(word);native=note(g,word);assert native[1]*bb-native[2]*rr-native[0]*cc==vmax
 return word,native,nwin,nall,vmax
def run(gf,fs):
 g,O,Q,H=read(gf,fs);A=prepare(g,O);B=g[2];qs=note(g,Q);hs=note(g,H)
 for mode,ref in [('all',H),('distinct',Q),('new',Q)]:
  t=note(g,ref)[1];w,a,n,c,u=certificate(g,A,t,H,mode);w2,b,nn,allc,mx=certificate(g,A,a[1],H,mode);assert c==allc=={'all':231880304895410,'distinct':231880304895409,'new':231880304885008}[mode]
  gap=F(mx-(a[1]*500000*B-a[2]*a[1]*B-a[0]*a[1]*500000),a[1]*500000*B);assert gap>=0
  assert gap==0 and nn==1 and w==w2;assert ws(w)=={'all':HH,'distinct':QQ,'new':'f1070de3b5da1acffa2258eac09fe1d47a86086092f68cb4f299b65758ead137'}[mode]
  print('independent reverse fixed class',mode,'complete words',c,'native and raw',a[:3],format(a[3],'.15f'),'vs old high/H',format(a[3]-qs[3],'.15f'),format(a[3]-hs[3],'.15f'),'winner SHA',ws(w),'self tangent exact gap / multiplicity',str(gap),nn)
if __name__=='__main__':run(sys.argv[1],sys.argv[2:6])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T687_whole_winner_holdout.py

<!-- EXACT_SOURCE {"name":"verify_T687_whole_winner_holdout.py","bytes":2384,"sha256":"636a0970978a2d88eff2dae51df38aae646ba172d54a916e2160c2aaabc7e422"} -->
~~~~python
"""Remove the unique old recorded winner (all appearances across four stores) on each of the 8 named R fixtures.
Only the frozen membership categories of the remaining words are considered. Test an already established
T685 integer tangent certificate, not a new solver. No network, search outside the corpus, writes, or contest run."""
import sys,collections,itertools
from verify_T684_existing_prefix_nodes_different_edges import originals,prepare,tally,compare
from verify_T685_fixed_state_score_ceiling import fixed_linear
from verify_T537_sibling_components import evaluate
from verify_T662_real_strict_dominance_mix import wordsha
def miss(w,P): 
 s=0;a=[]
 for i,x in enumerate(w,1):
  s|=1<<x
  if s not in P[i]:a.append(i)
 return a
def runs(a):
 return [(g[0],g[-1]) for g in (list(v for _,v in t)for _,t in itertools.groupby(enumerate(a),lambda q:q[1]-q[0]))]
def audit(k,T,D):
 # Use graph data only to identify the old champion. Then exclude that word, wherever duplicated, from donors.
 g,orig,_,_,_=prepare(k,T,D);B=g[2];vals={w:evaluate(g,w)for w in orig};rank=sorted(orig,key=lambda w:vals[w][-1],reverse=True);h,q=rank[:2];p=next(tuple(a['root'])for a in T if a['case']==k)
 assert all(compare(vals[h],vals[w],B)>0 for w in rank[1:]);D1={k:set(rank[1:])};g,donors,P,A,edges=prepare(k,T,D1);assert h not in donors
 paths,cmin,cmax=tally(g,P,A);w1,v,n1,ns,u=fixed_linear(k,g,P,A,vals[q][1]);w2,v2,n2,ns2,u2=fixed_linear(k,g,P,A,v[1])
 gap=u2-(v[1]*500000*B-v[2]*v[1]*B-v[0]*v[1]*500000);assert gap>=0
 m=miss(h,P);mh=miss(p[:41]+h[41:],P)if k=='dev3-cluster470'else None
 if not gap and n2==1:assert w1==w2
 out=(k,len(donors),sum(paths),len(m),len(runs(m)),max([b-a+1 for a,b in runs(m)]or[0]),None if mh is None else(len(mh),len(runs(mh))),gap,n2,w1==h,w1==q,w1 in donors,wordsha(w1),format(v[-1],'.15f'),format(vals[q][-1],'.15f'),format(vals[h][-1],'.15f'),format(v[-1]-vals[q][-1],'.15f'),format(v[-1]-vals[h][-1],'.15f'))
 assert (not m)==(w1==h) if gap==0 and n2==1 else True  # a reachable archive-high is not generally a larger pool's global optimum; here check the actual fixed panel
 return out
def run(fs):
 T,D=originals(fs);out=[]
 for k in sorted(D):
  z=audit(k,T,D);out.append(z);print(*z)
 assert len(out)==8 and all(z[7]==0 and z[8]==1 and(z[9]or z[10])for z in out)and sum(z[9]for z in out)==2
 return out
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T688_existing_set_distance.py

<!-- EXACT_SOURCE {"name":"verify_T688_existing_set_distance.py","bytes":2320,"sha256":"8cc5ec61bb09e17beedf5a8f8e63decd82b90225cc1ee5ab44da3e64417cc336"} -->
~~~~python
"""Read-only geometry of eight fixed known held-out R words and one fixed T641; never enumerates improved solutions.
Metric: in an equal-cardinality prefix member-set, number of target labels absent from a named source.
All source duplicates of held winner removed by whole-word byte equality. No arbitrary-input optimization."""
import sys,itertools,collections
from verify_T684_existing_prefix_nodes_different_edges import originals,prepare
from verify_T537_sibling_components import evaluate
from verify_T662_real_strict_dominance_mix import wordsha
def bits(s):
 while s:
  b=s&-s;yield b.bit_length()-1;s-=b
def profile(W,z):
 n=len(z);a=0;ss=[0]*len(W);hist=collections.Counter();balls=[];bestcount=collections.Counter();pair_where=collections.defaultdict(list);line=[]
 for i,x in enumerate(z[:-1],1):
  a|=1<<x
  for j,w in enumerate(W):ss[j]|=1<<w[i-1]
  ds=[(a^s).bit_count()//2 for s in ss];m=min(ds);assert m==min((a&~s).bit_count()for s in ss);hist[m]+=1
  near=tuple(j for j in range(len(W))if ds[j]==m);bestcount[len(near)]+=1
  if m:
   line.append((i,m,near))
   if m==1:
    keys=set((next(bits(a&~ss[j])),next(bits(ss[j]&~a)))for j in near)
    for key in keys:pair_where[key].append(i)
 def blocks(ij):return [(z[0],z[-1])for z in (list(t for _,t in v)for _,v in itertools.groupby(enumerate(ij),lambda q:q[1]-q[0]))]
 missing=[v[0]for v in line];peak=max(hist);area=sum(j*c for j,c in hist.items());one=hist[1];num=len(pair_where);most=max((len(y),k,blocks(y))for k,y in pair_where.items())if pair_where else None
 return (len(missing),peak,area,dict(sorted(hist.items())),blocks(missing),one,num,most,dict(sorted(bestcount.items())))
def run(fs):
 T,D=originals(fs);res=[]
 for k in sorted(D):
  g,W,P,A,_=prepare(k,T,D);h=max(W,key=lambda z:evaluate(g,z)[-1]);pool=sorted(set(W)-{h});v=profile(pool,h);res.append((k,'held',v));print(k,'held-R',v[:8])
  if k=='dev3-cluster470':
   p=next(tuple(t['root'])for t in T if t['case']==k);combo=p[:41]+h[41:];assert wordsha(combo).startswith('1186837c');v=profile(pool,combo);res.append((k,'T641',v));print(k,'T641',v[:8])
 assert len(res)==9 and tuple(v[1]for k,tag,v in res)==(4,0,3,3,9,20,9,0,10);c=next(v for k,t,v in res if t=='T641');assert c[:5]==(218,3,236,{0:251,1:205,2:8,3:5},[(231,448)])
 return res
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T689_exact_raw_single_fixture.py

<!-- EXACT_SOURCE {"name":"verify_T689_exact_raw_single_fixture.py","bytes":3689,"sha256":"8987a24f8f1258792675f553ede6d6e05613b4d86ab9fb64c8f411150101e10e"} -->
~~~~python
"""Two exact extremal *original single-instance score* fixtures in sharply restricted switch grammars.
All scoring from physical jobs/arcs; equality proved algebraically, not by searching arbitrary CF instances.
No external files, contest, optimizer, or third party sources."""
from decimal import Decimal as D,localcontext
import itertools,collections
M=10**15
def cap(n,k,du,dr):
 # du,dr are in native thousandths of quality/risk. Q=0 maximizes the envelope; denominator in thousandths.
 with localcontext()as c:
  c.prec=75;return D(100)*(-D(n+k*(k+1))/M).exp()*(1-(1-D(du)/(100000*(n-1)))*(D(k)/M-D(dr)/500000).exp())
def model(n,m,kind):
 a=n-2*m;assert n<=500 and a>=0 and m>=2;O=[0]*(n+1);arcs={};win={t:(t,t)for t in range(1,a+1)}
 def edge(x,y,s,r):
  assert x!=y and 0<=s<=100000 and 0<=r<=1000
  if(x,y)in arcs:assert arcs[x,y]==(s,r)
  arcs[x,y]=s,r
 for x in range(1,a):edge(x,x+1,100000,0)
 for i in range(m):
  u,v=a+2*i+1,a+2*i+2;win[u]=win[v]=(u,v);O[v]=int(kind=='adj' or i>=m-2)
  if kind=='adj':edge(u,v,*((1,999)if i in(0,m-1)else(100000,0)));edge(v,u,100000,0)
  else:edge(u,v,0,1000);edge(v,u,100000,0)
  if i==0 and a:
   for x in(u,v):edge(a,x,100000,0)
  if i+1<m:
   if kind=='adj':edge(v,u+2,100000,0)
   else:
    assert m==250 and a==0
    edge(v,u+2,*((100000,0)if i<125 else(1,999)if i==125 else(0,1000)))
   edge(u,v+2,100000,0);edge(u,u+2,0,1000);edge(v,v+2,0,1000)
 def score(flags):
  w=tuple(range(1,a+1))+tuple(x for i in range(m)for x in((a+2*i+2,a+2*i+1)if flags[i]else(a+2*i+1,a+2*i+2)))
  assert sorted(w)==list(range(1,n+1))and all(win[x][0]<=i<=win[x][1] for i,x in enumerate(w,1))
  c=n+sum(O)+sum(O[x]*(n-i)for i,x in enumerate(w,1));length=1;c2=0
  for x in w:c2+=length+O[x];length+=O[x]
  assert c==c2<=M
  pairs=[arcs[x,y]for x,y in zip(w,w[1:])];t=sum(s for s,r in pairs);e=sum(r for s,r in pairs)
  with localcontext()as ctx:
   ctx.prec=75;raw=D(t)/(1000*(n-1))*(-D(c)/M-D(e)/500000).exp()
  return c,t,e,raw
 return score
def test(n,m,kind):
 k=m if kind=='adj'else 2;nval=model(n,m,kind);P=nval([0]*m);H=nval([1]*m);du,dr=(199998,1998)if kind=='adj'else(37399999,373999)
 assert H[:3]==(n+k*(k+1),100000*(n-1),0)and(H[0]-P[0],H[1]-P[1],P[2]-H[2])==(k,du,dr)
 with localcontext()as ctx:
  ctx.prec=75;gain=H[3]-P[3];ub=cap(n,k,du,dr);assert abs(gain-ub)<D('1e-70')
 if kind=='adj':
  ff=itertools.product((0,1),repeat=m)if m<10 else([1]*(m-1)+[0],[0]+[1]*(m-2)+[0],[int(i%2)for i in range(m)])
 else:ff=([int(i%2)for i in range(m)],[1-int(i%2)for i in range(m)])
 for bits in ff:
  if 0<sum(bits)<m:
   c,t,e,r=nval(bits);assert c>P[0]and t<P[1]and e>P[2]and r<P[3]
 print(kind,'n/groups/switches',n,m,k,'end C,Tm,Em',P[:3],H[:3],'P/H/raw difference',*(format(x,'.15f')for x in(P[3],H[3],gain)))
def tiny_lower():
 # Separate lower-bound check on every 4/5-job O,p chart on grids {0,1,2} x {1,2}, all possible nonoverlapping pair slots and two absolute directions. q=L=1 minimizes cost.
 both=0;eq=0
 for n in(4,5):
  for O in itertools.product(range(3),repeat=n):
   for p in itertools.product((1,2),repeat=n):
    for i in range(n-1):
     for j in range(i+2,n-1):
      step=[O[x]*p[x+1]-O[x+1]*p[x]for x in(i,j)]
      if not all(step):continue
      wor=list(range(n))
      for x,z in zip((i,j),step):
       if z<0:wor[x],wor[x+1]=wor[x+1],wor[x]
      c=sum(p)+sum(O)+sum(O[a]*p[b]for pos,a in enumerate(wor)for b in wor[pos+1:])
      assert c>=n+6;both+=1;eq+=(c==n+6)
 assert eq>0;print('independent 4/5-job positive-cost switch fixtures',both,'attain cost floor',eq)
if __name__=='__main__':
 tiny_lower()
 for n,k in((4,2),(5,2),(9,3),(12,6),(25,9),(500,2),(500,125),(500,250)):test(n,k,'adj')
 test(500,250,'scattered')

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T690_fixed_cyclic_macro_bounds.py

<!-- EXACT_SOURCE {"name":"verify_T690_fixed_cyclic_macro_bounds.py","bytes":3491,"sha256":"b8a212aa9ecdfaabf413bebdad4f20d602782438f99fe4b663924f15db8a0bd9"} -->
~~~~python
"""Extremal fixed cyclic color-schedule fixtures ONLY. n<=500; no solver or external data.
Physical internal job gains and neighboring true arcs are separately reassembled before billing."""
from decimal import Decimal as D,localcontext
from itertools import product
from verify_T689_exact_raw_single_fixture import cap,M
def aggregate(k,d,L):
 sm=(2*k*d*L-k)//(k-1);base,rem=divmod(sm,k);u=[base+(i<rem)for i in range(k)];assert max(u)<=d*L and sm-min(u)<=2*d*L-1 and(sm+1)*(k-1)>k*(2*d*L-1);return sm,u
def cyc(n,k,d):
 m=k*d+1;off=n-2*m;assert k>=3 and d>=1 and off in(0,1)and n<=500;col=[i%k for i in range(m)];dg,U=aggregate(k,d,100000);dr,V=aggregate(k,d,1000);rg=U[:];rr=V[:];A={};W={};O=[0]*(n+1)
 for x in range(1,off+1):W[x]=(x,x)
 def put(x,y,s,r):assert x!=y and(x,y)not in A and 0<=s<=100000 and 0<=r<=1000;A[x,y]=(s,r)
 for i,z in enumerate(col):
  a,b=off+2*i+1,off+2*i+2;W[a]=W[b]=(a,b);O[b]=int(i>=m-k);s=min(100000,rg[z]);r=min(1000,rr[z]);rg[z]-=s;rr[z]-=r
  put(a,b,100000-s,r);put(b,a,100000,0)
  if i==0 and off:put(off,a,100000,0);put(off,b,100000,0)
  if i+1<m:
   put(b,a+2,100000,0);put(a,b+2,100000,0);put(a,a+2,0,1000);put(b,b+2,0,1000)
 assert not any(rg+rr)
 def physical(mask):
  w=tuple(range(1,off+1))+tuple(x for i,z in enumerate(col)for x in((off+2*i+2,off+2*i+1)if mask>>z&1 else(off+2*i+1,off+2*i+2)));assert sorted(w)==list(range(1,n+1))and all(W[x][0]<=i<=W[x][1] for i,x in enumerate(w,1))
  fee=n+sum(O)+sum(O[x]*(n-i)for i,x in enumerate(w,1));edges=[A[a,b]for a,b in zip(w,w[1:])];t=sum(s for s,r in edges);e=sum(r for s,r in edges)
  bdy=sum(((mask>>z)^(mask>>((z+1)%k)))&1 for z in range(k));active=[i for i in range(k)if mask>>i&1]
  assert fee==n+k*k+len(active)and t==100000*(n-1)-dg+sum(U[i]for i in active)-100000*d*bdy and e==dr-sum(V[i]for i in active)+1000*d*bdy
  with localcontext()as c:
   c.prec=75;v=D(t)/(1000*(n-1))*(-D(fee)/M-D(e)/500000).exp()
  return fee,t,e,v
 full=(1<<k)-1;p=physical(0);h=physical(full);assert h[:3]==(n+k*(k+1),100000*(n-1),0)and(h[1]-p[1],p[2]-h[2])==(dg,dr)
 ss=range(1,full)if k<=10 else set([1<<i for i in range(k)]+[full^(1<<i)for i in range(k)]+[sum(1<<i for i in range(k)if i%q==0)for q in (2,3,5)])
 for mask in ss:
  v=physical(mask);assert v[0]>p[0]and v[1]<p[1]and v[2]>p[2]and v[3]<p[3]
 with localcontext()as c:
  c.prec=75;j=h[3]-p[3];assert abs(j-cap(n,k,dg,dr))<D('1e-69')
 print('fixed cycle n,k,traversals',n,k,d,'largest native Gm,Em saved',dg,dr,'tested proper flags',len(ss),'P,H,raw gain',*(format(x,'.15f')for x in(p[3],h[3],j)))
def corner():
 # Independent enumeration: every 4-entry L=2 edge table on each of the three real physical seams on the three interfaces of a fixed cyclic 3-group labeling.
 # Native integer identity holds even WITHOUT strict subset assumptions. Test multiple alphabets/cyclic placements in addition to the structured extremizers.
 k=3;edges=[(0,1),(1,2),(2,0)];trials=0
 for t in product(range(3),repeat=4):
  for u in product(range(3),repeat=4):
   v=(u[3],t[1],u[0],t[2]);ts=[t,u,v]
   def f(m):return (1 if m&1 else -2)+sum(tab[2*((m>>a)&1)+((m>>b)&1)]for(a,b),tab in zip(edges,ts))
   joint=f(7)-f(0);s=sum(f(7^(1<<i))-f(0)for i in range(3));corn=sum(g[0]+g[3]-g[1]-g[2]for g in ts);assert s==2*joint-corn;trials+=1
 print('6,561 independent small raw four-corner table identities',trials)
if __name__=='__main__':
 corner()
 for k,d in((3,1),(3,2),(4,3),(5,2),(7,4),(10,4),(3,83),(83,3),(249,1)):
  nn=2*(k*d+1);cyc(nn,k,d)
  if k==4:cyc(nn+1,k,d)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T691_hard_budget_score_brackets.py

<!-- EXACT_SOURCE {"name":"verify_T691_hard_budget_score_brackets.py","bytes":2342,"sha256":"04782193b1b87ca0a216ffd15ebb3c5289484c8d6b825eab3f2bab5afb0607cb"} -->
~~~~python
"""A posteriori original-point enclosure on EXACT-budget versions of six explicit 500-job witnesses.
No general problem solving; decimal display checked against and bounded by rational Taylor sums."""
from decimal import Decimal as D,localcontext
from fractions import Fraction as F
from verify_T690_fixed_cyclic_macro_bounds import aggregate
def exp_neg(x,N=32):
 assert 0<=x<=1 and N%2==0;term=F(1);s=term
 for i in range(1,N+1):term*=-x/i;s+=term
 return s+term*(-x)/(N+1),s
def B_values(n,k):
 # Two job types in each of the last k disjoint pairs, all other jobs maximize input fields. The true length-order bill is independently summed directly and from rank components.
 L=200000;up=10000;default=(50000,up,up);a=(49994,9999,up);b=(49999,10000,up);assert b[0]*a[1]-a[0]*b[1]==1
 pre=[default]*(n-2*k);h=pre+[t for i in range(k)for t in[b,a]];p=pre+[t for i in range(k)for t in[a,b]]
 def fee(w):
  l=L;c=0
  for o,p,q in w:c+=p*l+q*o;l+=o
  cc=L*sum(p for o,p,q in w)+sum(o*q for o,p,q in w)+sum(w[j][0]*w[i][1]for i in range(len(w))for j in range(i));assert cc==c;return c
 C=fee(h);P=fee(p);M=fee([default]*n);mx=L*up*n+n*50000*10000+50000*10000*n*(n-1)//2;assert M==mx and C-P==k and C<=M<=10**15;return C,M
def rng(n,k,du,dr,cc):
 t=1-F(du,100000*(n-1));g=F(dr,500000)-F(k,cc);a,b=exp_neg(F(1));x,y=exp_neg(g)
 assert t>=0 and 1-t*y>0
 return 100*a*(1-t*y),100*b*(1-t*x)
def dec(v):
 with localcontext()as c:c.prec=65;return D(v.numerator)/v.denominator
def test(k,du,dr):
 n=500;C,M=B_values(n,k);a,b=rng(n,k,du,dr,C);lo,hi=rng(n,k,du,dr,M);assert a<=b<=lo<=hi
 # Derivative with respect to k/C is at most 100 on our interval (exact budget supplies exp(-1), both penalty exponents nonpositive).
 coarse=100*F(k*(M-C),M*C);assert hi-a<coarse+F(1,10**33) and hi-a<F(1,10**12)
 floor=lambda f:f.numerator//f.denominator;digits=next(z for z in range(12,5,-1)if floor(10**z*a+F(1,2))==floor(10**z*hi+F(1,2)));assert digits>=11
 print('exact B witness vs full-input C bound',k,du,dr,C,M,'raw bracket',format(dec(a),'.18f'),format(dec(hi),'.18f'),'certified width',format(dec(hi-a),'.4g'),'guaranteed rounding digits',digits,format(dec(a),'.%df'%digits))
if __name__=='__main__':
 test(2,199998,1998);test(250,199998,1998);test(2,37399999,373999)
 for k,d in((3,83),(83,3),(249,1)):test(k,aggregate(k,d,100000)[0],aggregate(k,d,1000)[0])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T692_named_regrouped_old_controls.py

<!-- EXACT_SOURCE {"name":"verify_T692_named_regrouped_old_controls.py","bytes":4353,"sha256":"b432267dceb875314226ced1a826dc77e0f3102478afc76f47e5c3b952fe0450"} -->
~~~~python
"""All partitions of each of the 244 fixed R pairs' at most nine pre-existing literal flags.
No new permutations beyond the 1,687 words already billed in T680. This classifies archived parents, not generic unknown data."""
import sys,itertools,collections
from functools import lru_cache
from verify_T684_existing_prefix_nodes_different_edges import originals,prepare,compare
from verify_T537_sibling_components import evaluate
from verify_T662_real_strict_dominance_mix import wordsha
@lru_cache(None)
def groups(b):
 assert 1<=b<=9
 def go(j,a):
  if j==b:yield tuple(a);return
  for i in range(len(a)):a[i]+=1<<j;yield from go(j+1,a);a[i]-=1<<j
  a.append(1<<j);yield from go(j+1,a);a.pop()
 return list(go(0,[]))
def partition_flags(p,h):
 l=a=b=0;bl=[]
 for i,(x,y)in enumerate(zip(p,h),1):
  a|=1<<x;b|=1<<y
  if a==b:
   if p[l:i]!=h[l:i]:bl.append((l,i))
   l=i
 return bl
def run(fs,capture=None):
 T,D=originals(fs);allhist=collections.Counter();pairs=collections.defaultdict(set);examples={};total=0;nu=0;rawflags=0;pars=collections.Counter()
 for k in sorted(D):
  g,W,P,A,n0=prepare(k,T,D);B=g[2];V={}
  def ev(w):
   if w not in V:V[w]=evaluate(g,w);assert V[w][3:6]==(0,0,0)
   return V[w]
  for a,b in itertools.combinations(W,2):
   p,h=sorted((a,b),key=lambda w:ev(w)[-1]);bl=partition_flags(p,h);n=len(bl);rawflags+=1<<n
   if n<2:continue
   y0=ev(p);h0=ev(h);v=[];xbit=0;ybit=0;mask=[]
   for base in range(1<<n):
    w=list(p)
    for j,(l,r)in enumerate(bl):
     if base>>j&1:w[l:r]=h[l:r]
    row=ev(tuple(w));v.append(row);raw=compare(row,y0,B);three=row[0]>y0[0]and row[1]<y0[1]and row[2]>y0[2]
    if raw<0:xbit|=1<<base
    if three:ybit|=1<<base
    assert not three or raw<0
   full=(1<<n)-1;key=(k,wordsha(p),wordsha(h));safe=[False]*(1<<n);strict=[False]*(1<<n);safe[0]=strict[0]=True
   for m in range(1,full+1):
    prev=[m^(1<<j)for j in range(n)if m>>j&1];safe[m]=not(xbit>>m&1)and any(safe[t]for t in prev);strict[m]=any(strict[t]and compare(v[m],v[t],B)>=0 for t in prev)
   for gr in groups(n):
    r=len(gr)
    if r<2:continue
    # Test the stronger property on all subgroup masks, not just individual or complement switches.
    allhist[('partitions',r)]+=1;total+=1;scat=any(x//(x&-x)&(1+x//(x&-x)) for x in gr);allhist[('scatter',r)]+=bool(scat)
    if any((not(xbit>>x&1))or(not(xbit>>(full^x)&1))for x in gr):continue
    bits=[0]
    for x in gr:bits.extend(q|x for q in bits[:])
    control=bits[1:-1];assert len(bits)==1<<r and bits[-1]==full and len(set(bits))==len(bits)
    if any(not(xbit>>x&1)for x in control):continue
    typ='score-all';allhist[typ,r]+=1;pairs[typ,r].add(key)
    if all(ybit>>x&1 for x in control):typ='all3';allhist[typ,r]+=1;pairs[typ,r].add(key)
    else:typ='score-only'
    if typ=='all3' and capture is not None:capture.append((k,p,h,bl,gr,tuple(v[m]for m in (0,*gr,full))))
    if scat:allhist[typ+'-scattered',r]+=1;pairs[typ+'-scattered',r].add(key)
    if safe[-1]:allhist[typ+'-safe-primitive',r]+=1;pairs[typ+'-safe-primitive',r].add(key)
    if strict[-1]:allhist[typ+'-monotone-primitive',r]+=1;pairs[typ+'-monotone-primitive',r].add(key)
    record=(h0[-1]-y0[-1],key,gr,n,bool(scat),safe[-1],strict[-1],round(min(v[m][-1]-y0[-1] for m in control),12),round(max(v[m][-1]-y0[-1] for m in control),12))
    for tag in [typ,typ+('-safe'if safe[-1]else'-valley'),typ+('-scattered'if scat else'-contiguous')]:
     if (tag,r)not in examples or record>examples[tag,r]:examples[tag,r]=record
  nu+=len(V)
 assert total==36207 and rawflags==2810 and allhist['all3',2]==40 and len(pairs['all3',2])==7 and all(allhist['all3',r]==0 for r in range(3,10));print('groupings',total,'physical mask rows',rawflags);print('all groupings by macro count',[allhist['partitions',r]for r in range(2,10)])
 for typ in('score-all','all3','all3-scattered','all3-safe-primitive','all3-monotone-primitive','score-only-scattered','score-only-safe-primitive','score-only-monotone-primitive'):
  vals=[(r,allhist[typ,r],len(pairs[typ,r]))for r in range(2,10)if allhist[typ,r]];print(typ,vals,'distinct target pairs union',len(set().union(*(pairs[typ,r]for r in range(2,10)))))
 for (tag,r),record in sorted(examples.items()):
  if tag.startswith('all3')or tag=='score-only-safe' and r>=3:print('example',tag,r,record)
 return allhist,pairs,examples
if __name__=='__main__':run(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T693_missing_seams_on_40_fixed_witnesses.py

<!-- EXACT_SOURCE {"name":"verify_T693_missing_seams_on_40_fixed_witnesses.py","bytes":3473,"sha256":"fa660016cae09863d79d7e3166cc252ad0ff8ee9c6bc2fd4d26a571e4c082a2e"} -->
~~~~python
"""Missing-cell evidence for exactly forty previously verified two-macro R witnesses. No search over paths.
Boundaries are known locations of already-given physical words; candidate unknowns are distinct actual DAG-independent S/R entries."""
import sys,io,contextlib,itertools,collections
from decimal import Decimal as D,localcontext
from verify_T692_named_regrouped_old_controls import run as catalog
from verify_T684_existing_prefix_nodes_different_edges import originals,prepare,compare
from verify_T662_real_strict_dominance_mix import wordsha
def panel(fs):
 cap=[];T,D0=originals(fs)
 with contextlib.redirect_stdout(io.StringIO()):catalog(fs,cap)
 assert len(cap)==40;gmap={s:prepare(s,T,D0)[0]for s in {row[0]for row in cap}};C=collections.Counter();uniq=set();rows=[]
 for k,p,h,bl,gr,V in cap:
  n=len(h);g=gmap[k];ids={i+1:int(j)for i,j in enumerate(g[0])};B=g[2];words=[]
  for m in(0,*gr,(1<<len(bl))-1):
   w=list(p)
   for j,(a,b)in enumerate(bl):
    if m>>j&1:w[a:b]=h[a:b]
   words.append(tuple(w))
  fixed=set().union(*(set(zip(w,w[1:]))for w in words[:3]));seen=set();I=[];p0,x,y,hh=V;assert hh[0]==x[0]+y[0]-p0[0]
  for i in range(n-1):
   arcs=[w[i:i+2]for w in words];vals=tuple(tuple(int(g[z][ids[a],ids[b]])for a,b in arcs)for z in(7,8))
   # Native adjacency matrix indices are seven (quality) and eight (risk); the aggregated bills are independently checked below.
   q,r=vals
   if len(set(arcs))==4:
    assert arcs[3]not in fixed and arcs[3]not in seen;seen.add(arcs[3]);I.append((i+1,q,r,arcs[3]))
   else:assert q[0]+q[3]-q[1]-q[2]==0 and r[0]+r[3]-r[1]-r[2]==0
  nc=len(I);assert nc>=1
  t=x[1]+y[1]-p0[1]+sum(q[0]-q[1]-q[2]for i,q,r,ab in I);e=x[2]+y[2]-p0[2]+sum(r[0]-r[1]-r[2]for i,q,r,ab in I)
  assert t+sum(q[3]for i,q,r,ab in I)==hh[1]and e+sum(r[3]for i,q,r,ab in I)==hh[2] and t>=0 and e>=0
  lo=(hh[0],t,e+1000*nc);hi=(hh[0],t+100000*nc,e);assert compare(hi,hh,B)>=0 and compare(hh,lo,B)>=0
  robust=compare(lo,p0,B)>0;by=collections.Counter();allmask=(1<<nc)-1
  for mask in range(allmask+1):
   has=[z for j,z in enumerate(I)if mask>>j&1];lost=nc-len(has);new=(hh[0],t+sum(q[3]for i,q,r,ab in has),e+sum(r[3]for i,q,r,ab in has)+lost*1000)
   if compare(new,p0,B)>0:by[len(has)]+=1
  assert by[nc]==1;m=min(by);forcedG=sum(1 for i,q,r,ab in I if q[0]>q[1]+q[2]);forcedR=sum(1 for i,q,r,ab in I if r[1]+r[2]-r[0]>1000)
  rr=lambda v:D(100*v[1])/(int(g[6].sum())+100000*(n-1))*(-D(v[0])/B-D(v[2])/500000).exp()
  with localcontext()as ctx:
   ctx.prec=50;actual=rr(hh)-rr(p0);los=rr(lo)-rr(p0);his=rr(hi)-rr(p0)
  rows.append((k,wordsha(p),wordsha(h),gr,nc,m,dict(by),forcedG,forcedR,format(los,'.15f'),format(actual,'.15f'),format(his,'.15f'),I));C[nc,m,robust]+=1;uniq|={(k,ab)for i,q,r,ab in I}
 assert C=={(1,1,False):4,(2,2,False):8,(3,3,False):6,(4,4,False):13,(5,5,False):8,(6,6,False):1}and len(uniq)==15
 print('40 groupings, histogram (actual distinct cross-seam count, fewest real hidden entries needed to certify the already-known positive)',dict(sorted(C.items())),'physical input-label edges across all',len(uniq));print('any inherently positive quality corner, any inherently positive risk saving corner, both on same seam',sum(x[7]>0 for x in rows),sum(x[8]>0 for x in rows),sum(any(q[0]>q[1]+q[2]and r[1]+r[2]-r[0]>1000 for i,q,r,ab in x[12])for x in rows))
 for x in rows:
  if x[1].startswith('ef557619')and x[3]==(431,80):print('named cluster',*x)
 return rows,C
if __name__=='__main__':panel(sys.argv[1:5])

~~~~
<!-- END_EXACT_SOURCE -->
