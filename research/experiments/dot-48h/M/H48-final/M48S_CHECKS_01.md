# H48 source-preserving CHECKS 1 | private R/self-made references only

## verify_T629_true_single_swap_panel.py

<!-- EXACT_SOURCE {"name":"verify_T629_true_single_swap_panel.py","bytes":5302,"sha256":"7f6885d0cc21aa4de1d3d9e50c8951516a278aa4db4dc267134ebca605b5628a"} -->
~~~~python
"""One exact transposition at each FIXED, named old R endpoint. No chaining, no global solver, no CF. Only archived fixtures and existing outputs.
Use original t59-proof.jsonl and t43-final.csv. Reconstructs full physical words for representative checks."""
import json,csv,sys,math,collections,hashlib
import numpy as np
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def load16graph(key,n):
 k=key[5:-len(str(n))]
 if k in ('chains','geom','local','mixedScale','risk','sparse','swap','tight'):
  try:from CHECK_H42_16_ORIGINAL_INPUTS import extra
  except ModuleNotFoundError:from M42_PRIVATE_AUDIT16 import extra
  return extra(k,n)
 return graph(k,n)
def certified(t,e,c,t0,e0,c0,B):
 tau=500000*(c-c0)+B*(e-e0);dt=t-t0;m=500000*B*dt
 if dt==0 and tau==0:return 0
 if m-t0*tau<=0:return -1
 if m-t*tau>=0:return 1
 for k in (3,6,10,15):
  lo,hi=sign_bounds(t,e,c,t0,e0,c0,B,k)
  if hi<0:return -1
  if lo>0:return 1
 raise ValueError(('sign unresolved',t,e,c,t0,e0,c0))
def panel(w,g,check=True):
 w=tuple(w);ix,L,B,O,p,q,Q,S,R,W,dag,sha=g;n=len(w);root=evaluate(g,w);assert root[3:6]==(0,0,0);C0,T0,E0=root[:3];A=np.array([ix[v-1]for v in w]);rank=np.argsort(A);aft=np.full(n,n);bef=np.full(n,-1);checks={}
 for x,y in dag:aft[x]=min(aft[x],rank[y]);bef[y]=max(bef[y],rank[x])
 ii,jj=np.triu_indices(n,1);a,b=A[ii],A[jj];okW=(W[a,1]>=jj)&(W[b,0]<=ii);okD=(aft[a]>jj)&(bef[b]<ii);mask=okW&okD
 if check:
  # Alternative forbidden-mask proof: an old ordered arc s<t is newly violated only when
  # its tail s is moved to or past t, or its head t is moved to or before s.
  da=np.ones((n,n),dtype=bool)
  for x0,y0 in dag:
   s0,t0=rank[x0],rank[y0];da[s0,t0:]=False;da[:s0+1,t0]=False
  assert np.array_equal(okD,da[ii,jj])
  assert np.array_equal(okW,(W[a,0]<=jj)&(jj<=W[a,1])&(W[b,0]<=ii)&(ii<=W[b,1]))
 sub=np.nonzero(mask)[0];i=ii[sub];j=jj[sub];x,y=A[i],A[j];po=np.r_[0,np.cumsum(O[A])];pp=np.r_[0,np.cumsum(p[A])]
 c=C0+O[y]*p[x]-O[x]*p[y]+(O[y]-O[x])*(pp[j]-pp[i+1])+(p[x]-p[y])*(po[j]-po[i+1]);slots=np.nonzero(c<=B)[0];i=i[slots];j=j[slots];c=c[slots];d=(j>i+1);Aoff=np.r_[A,n]
 def delta(mat):
  # Real labels are 0...n-1; dummy label n has zero in/out by the true objective.
  F=np.zeros((n+1,n+1),dtype=np.int64);F[:n,:n]=mat;x,y=A[i],A[j];u,v,r,s=Aoff[(i-1)%(n+1)],Aoff[i+1],Aoff[j-1],Aoff[j+1]
  four=F[u,y]+F[y,v]+F[r,x]+F[x,s]-F[u,x]-F[x,v]-F[r,y]-F[y,s]
  three=F[u,y]+F[y,x]+F[x,s]-F[u,x]-F[x,y]-F[y,s]
  return np.where(d,four,three)
 t=T0+delta(S);e=E0+delta(R);counts=collections.Counter();raw=[];peak=None;ex=[]
 for a1,b1,c1,t1,e1 in zip(i,j,c,t,e):
  a1,b1,c1,t1,e1=map(int,(a1,b1,c1,t1,e1));direction=certified(t1,e1,c1,T0,E0,C0,B);span=b1-a1
  counts['pos'if direction>0 else'eq'if direction==0 else'neg']+=1
  lg=math.log1p((t1-T0)/T0)-(c1-C0)/B-(e1-E0)/500000;r=root[-1]*math.expm1(lg);raw.append((r,a1,b1,c1,t1,e1,direction))
  if direction>0:ex.append((a1+1,b1+1,w[a1],w[b1],r))
 raw.sort(reverse=True);best=raw[0]if raw else None
 if check and raw:
  # Certify ordering of the claimed best against every legal entry, and independently rescore the top, bottom, and sampled positions.
  r,a1,b1,cc,tt,ee,dr=best
  assert all(certified(tt,ee,cc,z[4],z[5],z[3],B)>=0 for z in raw[1:])
  for id0 in set([0,len(raw)-1,*range(0,len(raw),max(1,len(raw)//20))]):
   r,a1,b1,cc,tt,ee,dr=raw[id0];v=list(w);v[a1],v[b1]=v[b1],v[a1];f=evaluate(g,v)
   assert f[:6]==(cc,tt,ee,0,0,0)and abs((f[-1]-root[-1])-r)<1e-10
  for row in raw:
   if row[-1]<=0:continue
   rr,u,v,ct,qt,rt,_=row;tst=list(w);tst[u],tst[v]=tst[v],tst[u];assert evaluate(g,tst)[:6]==(ct,qt,rt,0,0,0)
 assert sum(counts.values())==len(slots)
 nearest=None if best is None else (best[1]+1,best[2]+1,w[best[1]],w[best[2]],round(best[0],12))
 return dict(n=n,raw=root[-1],all=len(ii),win=int(okW.sum()),dag=int(okD.sum()),both=int(mask.sum()),valid=len(slots),pos=counts['pos'],eq=counts['eq'],neg=counts['neg'],best=nearest,ex=ex)
def run(t59,t43):
 with open(t59,encoding='utf-8-sig')as z:T=[json.loads(t)for t in z if t.strip()]
 with open(t43,encoding='utf-8-sig',newline='')as z:F=[r for r in csv.DictReader(z)if r['version']=='T43_2']
 history={};a0=collections.Counter();b0=collections.Counter()
 for u in F:
  key=u['case'];h=tuple(map(int,u['order'].split()));n=len(h);g=load16graph(key,n);assert g[-1]==u['input_sha'];ws=[('F16',h)];ps={tuple(v['root'])for v in T if v['case']==key};assert len(ps)<=1
  if ps:ws.insert(0,('P8',ps.pop()))
  for tag,w in ws:
   k=key,w
   if k not in history:history[k]=panel(w,g)
   s=history[k];t=a0 if tag=='P8'else b0;t.update({k:v for k,v in s.items()if k in ('all','both','valid','pos','eq','neg')})
   print(tag,key,'root',round(s['raw'],9),'all/struct/true/pos/tie',*[s[x]for x in ('all','both','valid','pos','eq')],'best',s['best'],flush=True)
 print('P8 TOTAL',dict(a0));print('F16 TOTAL',dict(b0));print('distinct graph/word cases tested',len(history))
 assert len(history)==22 and [a0[k]for k in ('all','both','valid','pos','eq')]==[892275,170533,170533,0,0]
 assert [b0[k]for k in ('all','both','valid','pos','eq')]==[1687580,288137,288137,0,0]
 assert sum(x['valid']for x in history.values())==435893
 return history
if __name__=='__main__':run(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T630_true_single_insert_panel.py

<!-- EXACT_SOURCE {"name":"verify_T630_true_single_insert_panel.py","bytes":3329,"sha256":"5df08e5f04f4f8e2e06c54d5734efb0889178ffa1cb26aff0714745a352af7b2"} -->
~~~~python
"""Single-token insertion in both directions on fixed historical words. Not chained; no optimization."""
import json,csv,sys,math
import numpy as np
from verify_T629_true_single_swap_panel import load16graph,certified
from verify_T537_sibling_components import evaluate
def ins(w,g):
 w=tuple(w);ix,L,B,O,p,q,Q,S,R,W,E,sha=g;n=len(w);w0=evaluate(g,w);c0,t0,e0=w0[:3];A=np.array([ix[v-1]for v in w]);loc=np.argsort(A);i0=np.arange(n);O0=O[A];p0=p[A];oo=np.r_[0,np.cumsum(O0)];pp=np.r_[0,np.cumsum(p0)];tightLo=np.r_[0,np.cumsum(W[A,0]==i0)];tightHi=np.r_[0,np.cumsum(W[A,1]==i0)]
 aft=np.full(n,n);bef=np.full(n,-1)
 for a,b in E:aft[loc[a]]=min(aft[loc[a]],loc[b]);bef[loc[b]]=max(bef[loc[b]],loc[a])
 ii,jj=np.triu_indices(n,1);zA=np.r_[A,n];N=np.zeros((n+1,n+1),dtype=np.int64);S0=N.copy();R0=N.copy();S0[:n,:n]=S;R0[:n,:n]=R;tot=[];res=[];countv=[];rise=0
 for rev in (False,True):
  # ii < jj; rev=False moves ii down to jj; rev=True moves jj up to ii. Adjacent direction duplicates removed.
  i,j=ii,jj
  if not rev:
   wd=(W[A[i],1]>=j)&(tightLo[j+1]==tightLo[i+1])&(aft[i]>j);C=c0+(oo[j+1]-oo[i+1])*p0[i]-O0[i]*(pp[j+1]-pp[i+1])
  else:
   wd=(i+1<j)&(W[A[j],0]<=i)&(tightHi[j]==tightHi[i])&(bef[j]<i);C=c0+O0[j]*(pp[j]-pp[i])-(oo[j]-oo[i])*p0[j]
  m=wd&(C<=B);countv.append((int(wd.sum()),int(m.sum())));c=C[m];i,j=ii[m],jj[m]
  def adj(F):
   if not rev:
    u,x,y,z,h=zA[(i-1)%(n+1)],zA[i],zA[i+1],zA[j],zA[j+1]
    return F[u,y]+F[z,x]+F[x,h]-F[u,x]-F[x,y]-F[z,h]
   u,x,y,z,h=zA[(i-1)%(n+1)],zA[i],zA[j-1],zA[j],zA[j+1]
   return F[u,z]+F[z,x]+F[y,h]-F[u,x]-F[y,z]-F[z,h]
  t=t0+adj(S0);e=e0+adj(R0)
  for a,b,c1,t1,e1 in zip(i,j,c,t,e):
   a,b,c1,t1,e1=map(int,(a,b,c1,t1,e1));s=certified(t1,e1,c1,t0,e0,c0,B);lg=math.log1p((t1-t0)/t0)-(c1-c0)/B-(e1-e0)/500000;res.append((w0[-1]*math.expm1(lg),b if rev else a,a if rev else b,s,c1,t1,e1))
 if res:
  res.sort(reverse=True);z=res[0]
  assert all(certified(z[5],z[6],z[4],x[5],x[6],x[4],B)>=0 for x in res[1:])
  ids=set([0,len(res)-1,*range(0,len(res),max(1,len(res)//20))]);ids.update(k for k,x in enumerate(res) if x[3]>0)
  for z0 in ids:
   rr,a,b,ss,cc,tt,ee=res[z0];word=list(w);v=word.pop(a);word.insert(b,v);val=evaluate(g,word)
   assert val[:6]==(cc,tt,ee,0,0,0) and abs(val[-1]-w0[-1]-rr)<1e-10
 return sum(i for i,j in countv),len(res),sum(z[3]>0 for z in res),sum(z[3]==0 for z in res),[z[:4]for z in res[:2]]
def go(file1,file2):
 with open(file1,encoding='utf-8-sig') as f:T=[json.loads(x)for x in f if x.strip()]
 with open(file2,encoding='utf-8-sig',newline='')as f:F=[r for r in csv.DictReader(f)if r['version']=='T43_2'];M={};pool={'P8':[],'F16':[]}
 for r in F:
  key=r['case'];H=tuple(map(int,r['order'].split()));n=len(H);g=load16graph(key,n);assert r['input_sha']==g[-1];ps={tuple(u['root'])for u in T if u['case']==key}
  for tag,w in ([('P8',ps.pop())]if ps else[])+[('F16',H)]:
   if (key,w)not in M:M[key,w]=ins(w,g)
   s=M[key,w];pool[tag].append(s);print(tag,key,s[:4],[(round(v,10),a+1,b+1)for v,a,b,t in s[-1]],flush=True)
 for k,expected in [('P8',315191),('F16',613239)]:
  a=pool[k];assert [sum(z[i]for z in a)for i in range(4)]==[expected,expected,0,0]
 assert len(M)==22 and sum(z[1]for z in M.values())==902004
 print('P8/F16/distinct true one-insert loss counts 315191/613239/902004')
if __name__=='__main__':go(*sys.argv[1:3])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T631_free_threecut_certificate.py

<!-- EXACT_SOURCE {"name":"verify_T631_free_threecut_certificate.py","bytes":3231,"sha256":"6f359f1c01b59d19ea857c4e0ef9b4e6d3cf02a7e23eca5de19c9125a9d55336"} -->
~~~~python
"""Exact fixed-word certificate for R's public dev generator/free400 and preexisting archived P.
Complete one physical-word change that breaks exactly 3 of P's successor arcs, endpoints included.
No contest submission, no solver invocation, no local search iteration. Integer concavity tangent tests."""
import sys,json,math
import numpy as np
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
def original(path,kind='free',n=400):
 with open(path,encoding='utf-8-sig')as f:rows=[json.loads(x)for x in f if x.strip()]
 rows=[x for x in rows if x['case']=='dev3-'+kind+str(n)];assert rows and all(r['root']==rows[0]['root']and r['input']==rows[0]['input']for r in rows)
 w=rows[0]['root'];g=graph(kind,n);assert g[-1]==rows[0]['input'];return g,w
def tables(g,w):
 ix,L,B,O,p,q,Q,S,R,W,E,sha=g;n=len(w);A=np.array([ix[x-1]for x in w],dtype=np.int64);o=np.r_[0,np.cumsum(O[A])];p=np.r_[0,np.cumsum(p[A])]
 u=np.r_[n,A];v=np.r_[A,n]
 def seams(m):
  f=np.zeros((n+1,n+1),dtype=np.int64);f[:n,:n]=m;return f[u[:,None],v[None,:]]
 return o,p,seams(S),seams(R)
def trueword(w,a,b,c):return w[:a]+w[b:c]+w[a:b]+w[c:]
def run(path):
 g,w=original(path);n=len(w);assert n==400 and np.all(g[9]==np.tile([0,399],(400,1)))and not g[10]
 B=g[2];C0,T0,E0,*z=evaluate(g,w);assert z[:3]==[0,0,0]
 o,p,S,R=tables(g,w);ga,gb,gc=127,269,270;C1,T1,E1,*z1=evaluate(g,trueword(w,ga,gb,gc));assert (C1-C0,T1-T0,E1-E0)==(-3780357917,-2306,190)
 touched=valid=againstParent=againstBest=0;unique=0;worstA=worstB=None
 for b in range(1,n):
  a=np.arange(b)[:,None];c=np.arange(b+1,n+1)[None,:]
  def adj(F):return F[a,b]+F[c,a]+F[b,c]-F[a,a]-F[b,b]-F[c,c]
  dc=(o[c]-o[b])*(p[b]-p[a])-(o[b]-o[a])*(p[c]-p[b]);dt=adj(S);de=adj(R);mask=C0+dc<=B;touched+=mask.size;valid+=int(mask.sum())
  # Python bigint, no product of potentially large objective factors retained in int64.
  ct=dc[mask].astype(object);qt=dt[mask].astype(object);rt=de[mask].astype(object)
  h=500000*B*qt-(500000*ct+B*rt)*T0;againstParent+=int((h<0).sum());assert np.all(h<0);v0=int(max(h));worstA=v0 if worstA is None else max(worstA,v0)
  h=500000*B*(qt+T0-T1)-(500000*(ct+C0-C1)+B*(rt+E0-E1))*T1;againstBest+=int((h<0).sum());unique+=int((h==0).sum());assert np.all(h<=0)
  if b==gb:assert (h==0).sum()==1 and mask[ga,gc-b-1] and (dc[ga,gc-b-1],dt[ga,gc-b-1],de[ga,gc-b-1])==(C1-C0,T1-T0,E1-E0)
  else:assert not np.any(h==0)
  if (h<0).any():
   v1=int(max(h[h<0]));worstB=v1 if worstB is None else max(worstB,v1)
  if b in (1,2,7,28,51,99,127,198,239,269,341,375,398,399):
   for aa,cc in {(0,b+1),(b-1,n),(b//2,(n+b+1)//2)}:
    cmp=evaluate(g,trueword(w,aa,b,cc));assert cmp[:3]==(C0+dc[aa,cc-b-1],T0+dt[aa,cc-b-1],E0+de[aa,cc-b-1]) and cmp[3:6]==(0,0,int(not mask[aa,cc-b-1]))
 assert (touched,valid,againstParent,againstBest,unique)==(10666600,10583224,10583224,10583223,1)
 print('n,input,base,C0,T0,E0,B',n,g[-1],z[-1],C0,T0,E0,B)
 print('all,legal,strictly inferior,strictly below best,unique best',touched,valid,againstParent,againstBest,unique,'best 0-based cuts',ga,gb,gc,'difference',z1[-1]-z[-1])
 print('maximum strict rational tangents',worstA,'/',500000*B*T0,worstB,'/',500000*B*T1)
if __name__=='__main__':run(sys.argv[1])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T632_free_fourcut_invoice.py

<!-- EXACT_SOURCE {"name":"verify_T632_free_fourcut_invoice.py","bytes":3559,"sha256":"c292695a6591067c3c85785ecc6b6f530cefbc796740f7cd5406fc30cfd5a201"} -->
~~~~python
"""Named historical free400 origin. Verify all unrestricted four-successor changes in that one physical word.
No calls to contest solver or optimization iterations. The exact row bounds certify whole groups that lose.
Permitted interval [0,n] for cuts; sentinels and unequal lengths retained."""
import json,sys,math
import numpy as np
from verify_T631_free_threecut_certificate import original,tables
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def exchanged(w,a,b,c,d):return w[:a]+w[c:d]+w[b:c]+w[a:b]+w[d:]
def invoice(o,p,a,b,c,d):
 def vec(i,j):return (int(o[j]-o[i]),int(p[j]-p[i]))
 def det(U,V):return U[0]*V[1]-U[1]*V[0]
 A,M,B=vec(a,b),vec(b,c),vec(c,d)
 x=-(det(A,M)+det(A,B)+det(M,B));y=-det(vec(a,c),vec(b,d));assert x==y
 return x
def audit(path):
 g,w=original(path);n=len(w);assert n==400 and np.all(g[9]==np.tile([0,n-1],(n,1)))and not g[10]
 B=int(g[2]);C,T,E,*z=evaluate(g,w);o,p,S0,R0=tables(g,w)
 def D(F):return F+F.T-np.diag(F)[:,None]-np.diag(F)[None,:]
 S,R=D(S0),D(R0);G=500000*S-T*R;K=500000*T;N=n+1
 f=np.array((G.astype(object)*B)//K,dtype=np.int64);suffix=np.maximum.accumulate(f[:,::-1],axis=1)[:,::-1]
 full=slots=groups=implied=pairs=direct=positive=tie=over=ambig=0;amb=[];visit=[];near=None
 for c in range(2,n):
  aa=np.arange(c-1);bb=np.arange(1,c);X=(o[c]-o[aa])[:,None];Y=(p[c]-p[aa])[:,None]
  J=X*p[None,:]-Y*o[None,:];counts=(c-aa-1)*(n-c);full+=int(counts.sum())
  # q=(b,d); d>c; every true log change ≤ first-order concavity bound at its OLD positive T.
  # The two exact rounded contributions lose <2 in total on the scale of integer fee.
  ub=f[aa,c,None]+suffix[bb,c+1][None,:]+np.max(J[:,c+1:],axis=1)[:,None]-J[:,bb]
  I,J2=np.nonzero((ub>=-1)&(bb[None,:]>aa[:,None]))
  groups+=int(len(aa)*(len(aa)+1)//2);pairs+=len(I);implied+=int(counts.sum())-len(I)*(n-c)
  for ai,bi in zip(I,J2):
   a=int(aa[ai]);b=int(bb[bi]);dbase=f[a,c]+f[b,c+1:]+J[ai,c+1:]-J[ai,b]
   ds=np.flatnonzero(dbase>=-1)+c+1;slots+=n-c;direct+=len(ds)
   for d0 in ds:
    d=int(d0);dc=-(int(J[ai,d])-int(J[ai,b]));assert dc==invoice(o,p,a,b,c,d)
    dt=int(S[a,c]+S[b,d]);de=int(R[a,c]+R[b,d]);h=500000*B*dt-(500000*dc+B*de)*T
    if h<0:continue
    ambig+=1;res=certified(T+dt,E+de,C+dc,T,E,C,B);ok=C+dc<=B;positive+=int(ok and res>0);tie+=int(ok and res==0);over+=int(not ok)
    lg=math.log1p(dt/T)-de/500000-dc/B;rr=z[-1]*math.expm1(lg)
    zz=evaluate(g,exchanged(w,a,b,c,d));assert zz[:6]==(C+dc,T+dt,E+de,0,0,int(not ok)) and abs(zz[-2]-z[-1]-rr)<1e-10
    if ok and (near is None or rr>near[0]):near=(rr,(a,b,c,d),dc,dt,de,res,h)
    if ok and res>=0:amb.append((a,b,c,d,dc,dt,de,rr))
  if c in (2,7,16,99,184,275,398,399):
   for a,b,d in ((0,c-1,c+1),(c//4,c//2,n),(c-2,c-1,n)):
    dc=invoice(o,p,a,b,c,d);dt=int(S[a,c]+S[b,d]);de=int(R[a,c]+R[b,d]);sub=evaluate(g,exchanged(w,a,b,c,d))
    assert sub[:3]==(C+dc,T+dt,E+de) and sub[3:6]==(0,0,int(C+dc>B))
 assert full==math.comb(401,4)==implied+slots
 print('root',z[-1],g[-1],'all-unrestricted-fourcuts',full,'range-groups',groups,'not excluded grouped',pairs,'group-discarded',implied,'exact-spots-screened',slots,'integer-transfers',direct,'tangent >=0',ambig,'true survivors positives/ties/over',positive,tie,over,flush=True)
 print('top from nonnegative tangent',near,'legal positives first 15',amb[:15],flush=True)
 assert (full,groups,pairs,implied,slots,direct,ambig,positive,tie,over)==(1061326700,10586800,19,1061321303,5397,0,0,0,0,0)
 return near,amb
if __name__=='__main__':audit(sys.argv[1])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T633_free_fourcut_runnerup.py

<!-- EXACT_SOURCE {"name":"verify_T633_free_fourcut_runnerup.py","bytes":4102,"sha256":"0c7c44ae59b499d44f36be6aff2fd4a228094c906ae17dc0df28fd6ec2d8bd1d"} -->
~~~~python
"""Independent finite width-4 diagnostic for the one archived free400 P.
Groups by d, instead of b: upper round each separate seam UP and screen the entire -0.001 tangent tail.
Recover the actual best true word and isolate disagreement with three partial objectives, without chaining outputs."""
import sys,math
from fractions import Fraction
import numpy as np
from verify_T632_free_fourcut_invoice import exchanged,invoice
from verify_T631_free_threecut_certificate import original,tables
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def run(path):
 g,w=original(path);C,T,E,_,_,_,raw,_=evaluate(g,w);B=int(g[2]);o,p,Z,Y=tables(g,w);n=len(w)
 succ=lambda f:f+np.transpose(f)-np.diagonal(f)[:,None]-np.diagonal(f)[None,:]
 S,R=succ(Z),succ(Y);G=500000*S-T*R;K=500000*T
 ceil=np.array(-((-G.astype(object)*B)//K),dtype=np.int64);cut=-(B//1000)-1
 candidates=[];n0=g1=g2=0;topfee=topadj=toprisk=topG=None;deltaMin=None;tmp=None
 for c in range(2,n):
  A=np.arange(c-1);D=np.arange(c+1,n+1)
  # For each d>c, exact max of the rounded seam over a<b<c via backward cumulative max in b.
  m=np.maximum.accumulate(ceil[c-1:0:-1,c+1:],axis=0)[::-1]
  V=(o[c]-o[A])[:,None]*p[None,:]-(p[c]-p[A])[:,None]*o[None,:]
  # Exact minimum of V over b in (a,c), *different* for each a. Pick min position to exhibit max fee-only.
  masked=np.where(np.arange(1,c)[None,:]>A[:,None],V[:,1:c],np.iinfo(np.int64).max);ib=np.argmin(masked,axis=1)+1;low=V[A,ib]
  iv=np.argmax(V[:,D],axis=1)+c+1;dd=V[A,iv]-low;al=int(np.argmax(dd));q=(int(dd[al]),(al,int(ib[al]),c,int(iv[al])))
  if topfee is None or q[0]>topfee[0]:topfee=q
  for F,name in ((S,'s'),(-R,'r'),(G,'g')):
   # Identify best additive adjacency-only, risk-only, and linearized adjacency+risk witnesses without any fee.
   rightrow=F[1:c,c+1:];darg=np.argmax(rightrow,axis=1)+c+1;rows=np.arange(1,c);val=F[rows,darg];rev=np.maximum.accumulate(val[::-1])[::-1];tot=F[A,c]+rev
   a=int(np.argmax(tot));b=int(np.argmax(val[a:]))+a+1;q=(int(tot[a]),(a,b,c,int(darg[b-1])))
   if name=='s'and(topadj is None or q[0]>topadj[0]):topadj=q
   if name=='r'and(toprisk is None or q[0]>toprisk[0]):toprisk=q
   if name=='g'and(topG is None or q[0]>topG[0]):topG=q
  U=ceil[A,c,None]+m+V[:,D]-low[:,None]
  ii,jj=np.nonzero(U>=cut);g1+=len(ii)
  for ak,dk in zip(ii,jj):
   a=int(A[ak]);d=int(D[dk]);bs=np.arange(a+1,c);u=ceil[a,c]+ceil[bs,d]+V[ak,d]-V[ak,bs]
   filt=bs[u>=cut];g2+=len(filt)
   for b0 in filt:
    b=int(b0);dc=invoice(o,p,a,b,c,d);dt=int(S[a,c]+S[b,d]);de=int(R[a,c]+R[b,d]);h=500000*B*dt-(500000*dc+B*de)*T
    if 1000*h< -500000*B*T:continue
    n0+=1;sc=evaluate(g,exchanged(w,a,b,c,d));tup=(C+dc,T+dt,E+de,0,0,int(C+dc>B));assert sc[:6]==tup
    if C+dc<=B:candidates.append((sc[-1],(a,b,c,d),dc,dt,de))
 cand=sorted(candidates,reverse=True);assert cand
 sc,cut4,dc1,dt1,de1=cand[0];lb,ub=sign_bounds(T+dt1,E+de1,C+dc1,T,E,C,B,3);assert lb>Fraction(-1,1000)
 assert all(certified(T+dt1,E+de1,C+dc1,T+dt2,E+de2,C+dc2,B)>0 for _,_,dc2,dt2,de2 in cand[1:])
 b3=(127,269,270);w3=w[:b3[0]]+w[b3[1]:b3[2]]+w[b3[0]:b3[1]]+w[b3[2]:];c3,t3,e3,*_=evaluate(g,w3)
 split=certified(t3,e3,c3,T+dt1,E+de1,C+dc1,B)
 print('groups,individual,past-1e-3-tangent,legal',g1,g2,n0,len(cand),'best4',cand[:4],'raw delta',sc-raw,'vs best3 sign for best3',split)
 print('structural one-coordinate maxima') 
 for title,z0 in [('fee saving',topfee),('quality',topadj),('risk saving',toprisk),('linearized fee-free',topG)]:
  u,cutz=z0;a,b,c,d=cutz;true=evaluate(g,exchanged(w,*cutz));dc,dt,de=(true[0]-C,true[1]-T,true[2]-E);assert dc==invoice(o,p,a,b,c,d) and dt==S[a,c]+S[b,d]and de==R[a,c]+R[b,d]
  if title=='fee saving':assert u==-dc
  if title=='quality':assert u==dt
  if title=='risk saving':assert u==-de
  if title=='linearized fee-free':assert u==500000*dt-T*de
  print(title,u,cutz,'dc/dt/de',dc,dt,de,'scoreDelta',true[-2]-raw,'budgetOver',true[5],'feeFreeLogDelta',math.log1p(dt/T)-de/500000)
 return cand,split
if __name__=='__main__':run(sys.argv[1])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T634_free_five_donor_overlap.py

<!-- EXACT_SOURCE {"name":"verify_T634_free_five_donor_overlap.py","bytes":4034,"sha256":"a454de0b4ae27c68b76c9a7474210a128c741ac1ab64fdbc52e30aa872cbea18"} -->
~~~~python
"""Finite five-old-cut diagnosis on the fixed free400 P with explicitly named better historical teachers,
no chained moves. Exhausts joint 5-cycles sharing at least three NEW directed successor arcs with that single teacher."""
import json,csv,sys,math,collections,hashlib,itertools
import numpy as np
from verify_T629_true_single_swap_panel import certified
from verify_T631_free_threecut_certificate import original,tables
from verify_T537_sibling_components import evaluate
def teacher_map(w,q):
 z=[0]+list(w);r=[0]+list(q);n=len(z);by={v:i for i,v in enumerate(z)};s={v:r[(i+1)%n]for i,v in enumerate(r)}
 tau=[(by[s[v]]-1)%n for v in z];assert sorted(tau)==list(range(n));return tau
def five(tau):
 N=len(tau);v=[i for i in range(N)if tau[i]!=i];out=set()
 def add(z):
  j=z.index(min(z));out.add(tuple(z[j:]+z[:j]))
 for a in v:
  b=tau[a];c=tau[b];d=tau[c]
  if len({a,b,c})<3:continue
  if d not in (a,b,c):
   for t in range(N):
    if t not in (a,b,c,d):add([a,b,c,d,t])
  for t in v:
   h=tau[t]
   if len({a,b,c,t,h})==5:add([a,b,c,t,h])
 return out
def order(cyc):
 K=sorted(cyc);pi=dict(zip(cyc,cyc[1:]+cyc[:1]));prefix=K[0];rank={v:i for i,v in enumerate(K)};order=[]
 for i in range(5):
  t=rank[pi[prefix]]
  if t==4:return (K,order)if len(order)==4 else(None,None)
  order.append(t);prefix=K[t+1]
 return None,None
def build(w,K,t):return w[:K[0]]+sum((w[K[z]:K[z+1]]for z in t),[])+w[K[-1]:]
def audit(path59,path43,path61):
 g,w=original(path59);n=len(w);B=g[2];c0,t0,e0,*z=evaluate(g,w);o,p,S,R=tables(g,w)
 with open(path59,encoding='utf-8-sig')as f:rr=[json.loads(x)for x in f if x.strip()]
 qs={}
 for u in rr:
  if u['case']=='dev3-free400':qs.setdefault(tuple(u['target']),set()).add('t59:'+u['tag'])
 for file,tag in ((path43,'t43'),(path61,'t61')):
  with open(file,encoding='utf-8-sig',newline='')as f:rr=list(csv.DictReader(f))
  for u in rr:
   if u['case']=='dev3-free400' and u.get('order'):
    word=tuple(map(int,u['order'].split()))
    if word!=tuple(w):qs.setdefault(word,set()).add(tag+':'+u.get('version',u.get('source','?')))
 assert len(qs)==4
 archive=[]
 for q,names in qs.items():
  tau=teacher_map(w,q);cc=five(tau);res=[];geomet=struct=ok=rise=eq=audits=0;keep=collections.Counter();ex=[];qb=evaluate(g,q);assert certified(qb[1],qb[2],qb[0],t0,e0,c0,B)>0
  for seq in sorted(cc):
   K,od=order(seq)
   if K is None:continue
   geomet+=1;assert len(set(od))==4
   vv=seq[1:]+seq[:1];dt=sum(int(S[a,b]-S[a,a])for a,b in zip(seq,vv));de=sum(int(R[a,b]-R[a,a])for a,b in zip(seq,vv))
   vO=[int(o[K[i+1]]-o[K[i]])for i in range(4)];vP=[int(p[K[i+1]]-p[K[i]])for i in range(4)]
   dc=sum(vO[i]*vP[j]-vO[j]*vP[i]for ki,i in enumerate(od)for j in od[ki+1:]if i>j)
   if geomet in (1,13,42,197,1000) or geomet%3001==0:
    bword=build(w,K,od);m=teacher_map(w,bword);assert {a:m[a]for a in range(n+1)if m[a]!=a}==dict(zip(seq,vv))
    assert evaluate(g,bword)[:6]==(c0+dc,t0+dt,e0+de,0,0,int(c0+dc>B));audits+=1
   if c0+dc>B:continue
   ok+=1;cnt=sum(tau[a]==b for a,b in zip(seq,vv));assert cnt>=3;keep[cnt]+=1
   sg=certified(t0+dt,e0+de,c0+dc,t0,e0,c0,B);rise+=int(sg>0);eq+=int(sg==0)
   lg=math.log1p(dt/t0)-dc/B-de/500000;delta=z[-1]*math.expm1(lg);res.append((delta,seq,tuple(od),dc,dt,de,cnt,sg))
   if sg>0:ex.append(res[-1])
  res.sort(reverse=True);best=res[0];assert all(certified(t0+best[4],e0+best[5],c0+best[3],t0+x[4],e0+x[5],c0+x[3],B)>=0 for x in res[1:])
  for x in [best]+ex:
   K,od=order(x[1]);assert list(od)==list(x[2]);v=build(w,K,od);zz=evaluate(g,v);assert zz[:6]==(c0+x[3],t0+x[4],e0+x[5],0,0,0)and abs((zz[-1]-z[-1])-x[0])<1e-10
  print('old teacher',sorted(names),'cuts',sum(i!=a for i,a in enumerate(tau)),'teacher score',qb[-1],'proposed 5cycles/physical/legal',len(cc),geomet,ok,'gain/tie',rise,eq,'overlap3/4/5',keep,'best',best,flush=True)
  archive.append((tuple(sorted(names)),ok,rise,eq,best))
 assert sorted((z[1],z[2],z[3])for z in archive)==[(19466,0,0),(20016,0,0),(20344,0,0),(28309,0,0)]
 return archive
if __name__=='__main__':audit(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T635_free_teacher_single_strip.py

<!-- EXACT_SOURCE {"name":"verify_T635_free_teacher_single_strip.py","bytes":4262,"sha256":"f134d80f7be3698ca5ac5cd9126953bcde2f70650124f7954eb61610f69ce3c2"} -->
~~~~python
"""Fixed retrospective contiguous P-slot transplant of four archived better free400 words.
One designated order per P interval: keep precisely those labels, stably read them in Q, keep original exterior. No chaining or solver."""
import json,csv,sys,math,collections,bisect
import numpy as np
from verify_T631_free_threecut_certificate import original
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def words(p59,p43,p61,key):
 with open(p59,encoding='utf-8-sig')as f:r=[json.loads(t)for t in f if t.strip()]
 x=[t for t in r if t['case']==key];w=tuple(x[0]['root']);assert all(tuple(t['root'])==w for t in x)
 qs={}
 for t in x:qs.setdefault(tuple(t['target']),set()).add('t59:'+t['tag'])
 for file,tag in ((p43,'t43'),(p61,'t61')):
  with open(file,encoding='utf-8-sig',newline='')as f:r=list(csv.DictReader(f))
  for u in r:
   if u['case']==key and u.get('order'):
    v=tuple(map(int,u['order'].split()))
    if v!=w:qs.setdefault(v,set()).add(tag+':'+u.get('version',u.get('source','?')))
 return w,qs
def point(g,w,q,names,emit=False):
 ix,L,B,o,p,h,Q,S,R,W,edges,sha=g;assert not edges and np.all(W==[0,len(w)-1])
 n=len(w);C,T,E,*z=evaluate(g,w);r00=z[-1];qrank={x:i for i,x in enumerate(q)};v=np.array([qrank[x]for x in w]);P=np.array([ix[x-1]for x in w]);idP=np.arange(n)
 M=(v[:,None]>v[None,:])&(idP[:,None]<idP[None,:]);O,p=o[P],p[P];weights=(p[:,None]*O[None,:]-O[:,None]*p[None,:])*M;CS=np.zeros((n+1,n+1),dtype=np.int64);CS[1:,1:]=weights.cumsum(axis=0).cumsum(axis=1)
 def cdel(a,k):return int(CS[k,k]-CS[a,k]-CS[k,a]+CS[a,a])
 def mat(F):
  ans=np.zeros((n+1,n+1),dtype=np.int64);ans[:n,:n]=F[P[:,None],P[None,:]];return ans.tolist()
 S,R=mat(S),mat(R);U=[[int(j==(i+1)%(n+1))for j in range(n+1)]for i in range(n+1)]
 state={};winners={};hists=collections.Counter();best=None;minw=None;keep={};low=None
 for a in range(n):
  qs=[];ids=[];dt=de=0;darc=0
  for b in range(a,n):
   k=bisect.bisect_left(qs,v[b]);after=b+1 if b<n-1 else n
   if k<len(qs):
    l=ids[k-1]if k else(a-1 if a else n);m=ids[k];t=ids[-1];x=b
    def delta(G):return G[l][x]+G[x][m]+G[t][after]-G[l][m]-G[t][x]-G[x][after]
    dt+=delta(S);de+=delta(R);darc-=delta(U)
   qs.insert(k,int(v[b]));ids.insert(k,b);dc=cdel(a,b+1);hists['tot']+=1
   if emit:state[a,b+1]=(dc,dt,de,darc)
   if darc==0:assert dc==dt==de==0;continue
   hists['changed']+=1;ok=C+dc<=B
   if not ok:continue
   hists['legal']+=1;sg=certified(T+dt,E+de,C+dc,T,E,C,B);hists['gain']+=int(sg>0);hists['tie']+=int(sg==0)
   lg=math.log1p(dt/T)-dc/B-de/500000;rr=r00*math.expm1(lg);entry=(rr,a,b+1,darc,dc,dt,de,sg)
   if best is None or certified(T+dt,E+de,C+dc,T+best[5],E+best[6],C+best[4],B)>0:best=entry
   if sg>0:
    pv=tuple(w[:a])+tuple(w[i]for i in ids)+tuple(w[b+1:]);winners.setdefault(pv,[]).append((a,b+1));testing=evaluate(g,pv)
    assert testing[:6]==(C+dc,T+dt,E+de,0,0,0)
   if sg>0 and(minw is None or darc<minw[3]or(darc==minw[3]and rr>minw[0])):minw=entry
   if sg>0 and(darc not in keep or rr>keep[darc][0]):keep[darc]=entry
   if (a==0 and b==n-1)or((a+11)*(b+97))%1027==0:
    u=list(w[:a])+[w[i]for i in ids]+list(w[b+1:]);val=evaluate(g,u)
    sim=sum(x!=y for x,y in zip(_succ(u),_succ(w)));assert val[:6]==(C+dc,T+dt,E+de,0,0,0) and sim==darc
 for ee in [u for u in (minw,best)if u]:
  rr,a,b,darc,dc,dt,de,sg=ee;u=list(w[:a])+sorted(w[a:b],key=qrank.__getitem__)+list(w[b:]);val=evaluate(g,u);assert val[:6]==(C+dc,T+dt,E+de,0,0,0) and abs(val[-1]-r00-rr)<1e-10 and sum(x!=y for x,y in zip(_succ(u),_succ(w)))==darc
 print('old teacher',sorted(names),'root score',r00,'teacher score',evaluate(g,q)[-1],'all interval params/nonidentity/legal/rise/tie',[hists[x]for x in ('tot','changed','legal','gain','tie')],'min true improving change',minw,'best',best,flush=True)
 print('distinct true improving outputs',[(v==q, len(xs), min(b-a for a,b in xs),xs[:4])for v,xs in winners.items()],flush=True)
 return state if emit else (minw,best,keep,winners)
def _succ(w):
 t=[0]* (len(w)+1)
 for a,b in zip((0,*w),(*w,0)):t[a]=b
 return t
def run(a,b,c):
 g,w=original(a);w,qs=words(a,b,c,'dev3-free400');assert len(qs)==4
 return [point(g,w,q,names)for q,names in qs.items()]
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T636_free_interval_barrier.py

<!-- EXACT_SOURCE {"name":"verify_T636_free_interval_barrier.py","bytes":3371,"sha256":"0029b166b334087aa87a1a360e8d046b8711ffa1c4b3bbebaaa69f0e9d65f0c9"} -->
~~~~python
"""Exact maximin on all connected growing intervals of P jobs, whose internal order is restricted from ONE known higher Q.
Tests only the four named R/free400 historical old endpoints; no candidate iteration or competition solver."""
import sys,collections,math
import numpy as np
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import point,words,_succ
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def pathone(g,w,q,names):
 st=point(g,w,q,names,True);B=g[2];C,T,E,*z=evaluate(g,w);n=len(w);raw=z[-1];qrank={v:i for i,v in enumerate(q)}
 def sig(u,v):
  c,t,e,k=st[u];c1,t1,e1,k1=st[v]
  return certified(T+t,E+e,C+c,T+t1,E+e1,C+c1,B)
 def rr(s):
  c,t,e,k=st[s];return raw*math.expm1(math.log1p(t/T)-c/B-e/500000)
 def worse(u,v):return u if sig(u,v)<=0 else v
 F={};parent={};cnt=0
 for l in range(1,n+1):
  for a in range(n-l+1):
   b=a+l;u=(a,b);dc,dt,de,k=st[u]
   if C+dc>B:continue
   if l==1:F[u]=u;parent[u]=None;continue
   pred=[x for x in ((a+1,b),(a,b-1))if x in F]
   if not pred:continue
   pp=pred[0]
   if len(pred)==2 and sig(F[pred[1]],F[pp])>0:pp=pred[1]
   F[u]=worse(u,F[pp]);parent[u]=pp
 end=(0,n);floor=F[end];lo=rr(floor);best=F[end]
 # Independently test graph reach using threshold only; store no best-floor values on this pass.
 active=[set(),set()]
 for l in range(1,n+1):
  for a in range(n-l+1):
   b=a+l;u=(a,b);ok=C+st[u][0]<=B;sg=sig(u,floor)
   for k in range(2):
    if ok and(sg>0 if k else sg>=0)and(l==1 or (a+1,b)in active[k]or(a,b-1)in active[k]):active[k].add(u)
 assert end in active[0]and end not in active[1]
 rt=[end]
 while parent[rt[-1]]is not None:rt.append(parent[rt[-1]])
 rt=rt[::-1];assert len(rt)==n and all(s in active[0]for s in rt)
 # Full native rescoring on the actual maximin witness, and true one-job-insertion property by order comparison.
 prev=tuple(w);inv=0;changed=0;kstart=kfinish=0;cross=0
 for lo0,hi in rt:
  cur=tuple(w[:lo0])+tuple(sorted(w[lo0:hi],key=qrank.__getitem__))+tuple(w[hi:]);v=evaluate(g,cur);dc,dt,de,k=st[lo0,hi]
  assert v[:6]==(C+dc,T+dt,E+de,0,0,0)
  if cur!=prev:
   # Newly included single exterior token; delete it from consecutive words => same word.
   prevI=rt[rt.index((lo0,hi))-1];x=w[lo0]if lo0<prevI[0]else w[hi-1];a0=prev.index(x);b0=cur.index(x)
   assert prev[:a0]+prev[a0+1:]==cur[:b0]+cur[b0+1:];inv+=abs(a0-b0);changed+=1
  prev=cur
 assert prev==q
 kd=sum(qrank[w[i]]>qrank[w[j]]for i in range(n)for j in range(i+1,n));assert kd==inv
 outs=[(a,b)for (a,b)in F if certified(T+st[a,b][1],E+st[a,b][2],C+st[a,b][0],T,E,C,B)>0];early=outs[0]
 for x in outs[1:]:
  if sig(F[x],F[early])>0:early=x
 left=min((rr((0,j)),j)for j in range(1,n+1));right=min((rr((i,n)),i)for i in range(n));lowv=st[floor]
 print('maximin old teacher',sorted(names),'best complete maximin raw loss',lo,'attained interval 0-based',floor,'dc/dt/de/cuts',lowv,'gates > vs >=',len(active[1]),len(active[0]),'R-only/L-only losses',left,right,'first any better maximin',rr(F[early]),'best witness single-job changes/adjacent count',changed,inv,flush=True)
 return lo,floor,st[floor],left,right,changed,inv
def run(p59,p43,p61):
 g,w=original(p59);w,qs=words(p59,p43,p61,'dev3-free400');return [pathone(g,w,q,nm)for q,nm in qs.items()]
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T637_free_separated_strips.py

<!-- EXACT_SOURCE {"name":"verify_T637_free_separated_strips.py","bytes":1863,"sha256":"02604fe2042a55ab7bb1a3a4c38dd532efd475dd2ca5b5cb4f017c3b5f1979e2"} -->
~~~~python
"""Static exact ledger for every separated interval replacement on one R/free400 P from its four archived better teachers.
No search outside previously named donor columns. Separate strips may take DIFFERENT teachers."""
import sys,io,contextlib,collections
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import point,words
from verify_T537_sibling_components import evaluate
def run(p59,p43,p61):
 g,w=original(p59);w,qs=words(p59,p43,p61,'dev3-free400');B=g[2];C,T,E,*_=evaluate(g,w);n=len(w);den=500000*B*T
 hh=lambda v:500000*B*v[1]-(500000*v[0]+B*v[2])*T
 neg=None;bestTeacher=0;minlen=n;results=[]
 for q,nm in qs.items():
  qr={x:i for i,x in enumerate(q)};true=evaluate(g,q);db=(true[0]-C,true[1]-T,true[2]-E);bestTeacher=max(bestTeacher,hh(db))
  with contextlib.redirect_stdout(io.StringIO()):st=point(g,w,q,nm,True)
  pos=[];small=None;arg=None
  for (a,b),(dc,dt,de,k)in st.items():
   if not k:continue
   H=hh((dc,dt,de))
   if H>=0:
    u=tuple(w[:a])+tuple(sorted(w[a:b],key=qr.__getitem__))+tuple(w[b:]);assert u==q and(db==(dc,dt,de));pos.append((a,b));assert H>0
   elif small is None or H>small:small=H;arg=(a,b)
  assert pos and small<0;minlen=min(minlen,min(b-a for a,b in pos));neg=small if neg is None else max(neg,small);results.append((len(pos),min(b-a for a,b in pos),arg,small))
  print('source',sorted(nm),'only full teacher positive tangent, multiplicity',len(pos),'minimum length',min(b-a for a,b in pos),'proper best H numerator',small,arg)
 assert sorted(x[0]for x in results)==[1,2,2,10]and minlen==395 and bestTeacher+neg<0
 print('denomination',den,'all proper tangent ceiling',neg,'max teacher tangent',bestTeacher,'sum still negative',neg+bestTeacher,'full teacher min length',minlen,'P length',n)
 return neg,bestTeacher,den
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T638_free_touching_tilings.py

<!-- EXACT_SOURCE {"name":"verify_T638_free_touching_tilings.py","bytes":3778,"sha256":"6a0ae2d0f8efe621c717f5c7dc35978ec1dea7743fdd61a0767dd1b3e6314403"} -->
~~~~python
"""Exact instance-bound certificate for paths that tile the frozen original P slots by the FOUR previously archived Q restriction-orders.
No permutations generated outside this fixed restricted family. Computes an upper tangent to their true scores with exact integers, and checks recorded winners explicitly."""
import sys,io,contextlib,collections,bisect,hashlib,math
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import point,words,_succ
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def family(p59,p43,p61):
 g,w=original(p59);w,qs=words(p59,p43,p61,'dev3-free400');qq=list(qs);n=len(w);C,T,E,*_=evaluate(g,w);P=[int(g[0][u-1])for u in w]
 def native(F):return [[int(F[x,y])for y in P]+[0]for x in P]+[[0]*(n+1)]
 S,R=native(g[7]),native(g[8]);col=[{}for _ in range(n)]
 for qi,(q,nm)in enumerate(qs.items()):
  qr={v:i for i,v in enumerate(q)};v=[qr[x]for x in w]
  with contextlib.redirect_stdout(io.StringIO()):st=point(g,w,q,nm,True)
  for a in range(n):
   u0=a-1 if a else n;lo=hi=a
   for b in range(a+1,n+1):
    end=b if b<n else n;j=b-1
    if v[j]<v[lo]:lo=j
    if v[j]>v[hi]:hi=j
    dc,dt,de,k=st[a,b];incS=S[u0][lo]-S[u0][a];outS=S[hi][end]-S[j][end];incR=R[u0][lo]-R[u0][a];outR=R[hi][end]-R[j][end]
    # Identical additive columns (and endpoints) are sufficient for objective; keep one representative.
    key=(b,lo,hi,dc,dt-incS-outS,de-incR-outR);col[a].setdefault(key,qi)
 return g,w,qq,S,R,col
def solve(tab,ref,output=True):
 g,w,qq,S,R,col=tab;B=g[2];n=len(w);C0,T0,E0,*_=evaluate(g,w);Cr,Tr,Er,*_=evaluate(g,ref);K=500000*Tr
 W=[[B*(500000*s-Tr*r)for s,r in zip(row,ry)]for row,ry in zip(S,R)]
 values=[{}for _ in range(n+1)];prev=[{}for _ in range(n+1)];values[0][n]=0;count=0;boundaries=0;nat=0
 for a in range(n):
  old=a-1 if a else n;cache={}
  for (b,first,last,dc,dt,de),qi in col[a].items():
   if first not in cache:
    cache[first]=max((u+W[t][first]-W[old][a],t)for t,u in values[a].items());boundaries+=len(values[a])
   v,pt=cache[first];x=v+B*(500000*dt-Tr*de)-K*dc;count+=1
   if last not in values[b]or x>values[b][last]:
    values[b][last]=x;prev[b][last]=(a,pt,qi)
 top,s=max((a,k)for k,a in values[n].items());ch=[];b=n
 while b:
  a,t,i=prev[b][s];ch.append((a,b,i));b,s=a,t
 ch=ch[::-1];order=[];lookup=[{v:i for i,v in enumerate(q)}for q in qq];blocks=[]
 for a,b,qi in ch:
  part=sorted(w[a:b],key=lookup[qi].__getitem__);order.extend(part)
  if tuple(part)!=tuple(w[a:b]):blocks.append((a,b,qi))
 val=evaluate(g,order);C,T,E=val[:3];assert val[3:6]==(0,0,0)and top==B*(500000*(T-T0)-Tr*(E-E0))-K*(C-C0)
 Href=top-(B*(500000*(Tr-T0)-Tr*(Er-E0))-K*(Cr-C0));diff=certified(T,E,C,Tr,Er,Cr,B)
 # If Href==0, no tiled word can beat ref, whether or not it respects the budget. This is NOT a proof of global CF optimality.
 assert Href>=0
 if output:print('tangent at',Tr,'all additive columns',count,'cross seam comparisons',boundaries,'retained states',sum(map(len,values)),'max derivative vs ref',Href,'/',500000*B*Tr,'new score',val[-1],'raw gain from root',val[-1]-evaluate(g,w)[-1],'delta from ref',val[-1]-evaluate(g,ref)[-1],'different from every source',all(tuple(order)!=tuple(q)for q in qq),'truth cuts',sum(x!=y for x,y in zip(_succ(order),_succ(w))),'nonidentity blocks',blocks,'sha',hashlib.sha256((' '.join(map(str,order))+'\n').encode()).hexdigest(),flush=True)
 return tuple(order),Href,blocks,top
def run(p59,p43,p61):
 tab=family(p59,p43,p61);g,w,qs=tab[:3];ref=w;seen=set();res=[]
 for k in range(6):
  if tuple(ref)in seen:break
  seen.add(tuple(ref));y,H,blocks,top=solve(tab,ref);res.append((y,H,blocks,top))
  if H==0:break
  ref=y
 return res
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T639_free_minimum_oracle_span.py

<!-- EXACT_SOURCE {"name":"verify_T639_free_minimum_oracle_span.py","bytes":1782,"sha256":"b8aefad85d60d6a71c49439306ea4325a4f79b4af1372c3f6e720b4f2b1a3d8f"} -->
~~~~python
"""Maximum required INDIVIDUAL span for first true gain in the finite free400 four-donor tiling class.
Verifies its two sides independently, including a reverse complete boundary dynamic certificate."""
import sys
from verify_T638_free_touching_tilings import family,solve
from verify_T629_true_single_swap_panel import certified
from verify_T537_sibling_components import evaluate
def reverse(tab,ref,L):
 g,w,qs,S,R,col=tab;n=len(w);B=g[2];C0,T0,E0,*_=evaluate(g,w);Cr,Tr,Er,*_=evaluate(g,ref);K=500000*Tr
 W=[[B*(500000*s-Tr*r)for s,r in zip(z,t)]for z,t in zip(S,R)]
 tail=[{}for _ in range(n+1)];tail[n][n]=0;tested=0
 for a in range(n-1,-1,-1):
  byend={}
  for (b,f,l,dc,ds,dr),qi in col[a].items():
   if b-a>L:continue
   pair=(b,l)
   if pair not in byend:
    x=max(v+W[l][next0]for next0,v in tail[b].items())-W[b-1][b];byend[pair]=x
   val=byend[pair]+B*(500000*ds-Tr*dr)-K*dc;tested+=1
   if f not in tail[a]or val>tail[a][f]:tail[a][f]=val
 return max(tail[0].values())-(B*(500000*(Tr-T0)-Tr*(Er-E0))-K*(Cr-C0)),tested
def run(p59,p43,p61):
 tab=family(p59,p43,p61);g,w,qs,S,R,col=tab;B=g[2];C,T,E,*z=evaluate(g,w);bestq=max(qs,key=lambda q:evaluate(g,q)[-1])
 for L,ref,v0 in ((394,w,0),(395,w,21831278003118563837920),(400,bestq,0)):
  c0=[{k:qi for k,qi in row.items()if k[0]-a<=L}for a,row in enumerate(col)]
  y,H,b,top=solve((g,w,qs,S,R,c0),ref,False);rev,ct=reverse(tab,ref,L);r=evaluate(g,y);s=certified(r[1],r[2],r[0],T,E,C,B)
  assert H==rev==v0 and s==int(L!=394)
  if L==395:
   assert b==[(1,396,1)]and tuple(y)==qs[1]and abs(r[-1]-z[-1]-.00388556771211)<1e-10
  print('L',L,'two exact directions H',H,rev,'tested additive distinct columns',ct,'change vs original P',r[-1]-z[-1],'actual nonidentity blocks',b)
if __name__=='__main__':run(*sys.argv[1:4])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T640_real_window_donor_tilings.py

<!-- EXACT_SOURCE {"name":"verify_T640_real_window_donor_tilings.py","bytes":4289,"sha256":"982e75edd6583f5047af625b706168c039ba55ebe354fa0e817666092bf1cb21"} -->
~~~~python
"""Two fixed second-family checks (R/cluster470 and R/mix500 only), exact true position windows and original DAG; no new generator seeds, contest evaluation or optimizer runs.
The input donor columns are archived original words. The window filter is independent of the old estimated score."""
import sys,csv,json,bisect,collections,math,io,contextlib
import numpy as np
from verify_T631_free_threecut_certificate import original
from verify_T635_free_teacher_single_strip import words
from verify_T638_free_touching_tilings import solve
from verify_T639_free_minimum_oracle_span import reverse
from verify_T537_sibling_components import evaluate
from verify_T629_true_single_swap_panel import certified
def windows(r,W):
 n=len(r);C=np.c_[np.zeros(n,dtype=np.int32),np.cumsum((r[None,:]<r[:,None]),axis=1,dtype=np.int32)];diff=np.zeros((n,n+2),dtype=np.int32)
 for i in range(n):
  a=np.arange(i+1);L=W[i,0]-a+C[i,a];H=W[i,1]-a+C[i,a]
  x=np.maximum(i+1,np.searchsorted(C[i],L,side='left'));y=np.maximum(i+1,np.searchsorted(C[i],H,side='right'))
  assert np.all(x<=y);diff[a,i+1]+=1;diff[a,x]-=1;diff[a,y]+=1;diff[a,n+1]-=1
 v=np.cumsum(diff,axis=1);assert np.all(v>=0);return v
def donated(p59,p43,p61,kind,n,broader=False,override=None):
 assert(kind,n)in [('cluster',470),('mix',500),('free',400),('blocky',480),('chains8',480),('dense',480),('gain',500),('window',465)]
 g,w=original(p59,kind,n);w,qdict=words(p59,p43,p61,'dev3-'+kind+str(n));qdict={q:nm for q,nm in qdict.items()if broader or any(s.startswith(('t59:','t43:'))for s in nm)}
 if override is not None:w,qdict=override
 qs=list(qdict);C,T,E,*_=evaluate(g,w);B=g[2];P=np.array([int(g[0][x-1])for x in w]);O=g[3][P];p=g[4][P];W=g[9][P]
 def native(F):
  z=np.zeros((n+1,n+1),dtype=np.int64);z[:n,:n]=F[P[:,None],P[None,:]];return z.tolist()
 S,R=native(g[7]),native(g[8]);col=[{}for _ in range(n)];validate=0;cases=[]
 for si,q in enumerate(qs):
  vx=evaluate(g,q);assert vx[3:6]==(0,0,0)
  qr={x:i for i,x in enumerate(q)};v=np.array([qr[x]for x in w]);bad=windows(v,W)
  ids0=np.arange(n);M=(v[:,None]>v[None,:])&(ids0[:,None]<ids0[None,:]);delta=(p[:,None]*O[None,:]-O[:,None]*p[None,:])*M;sums=np.zeros((n+1,n+1),dtype=np.int64);sums[1:,1:]=delta.cumsum(axis=0).cumsum(axis=1)
  valid=0;cnt=0;forbid=0
  for a in range(n):
   Z=[];order=[];dt=de=0;left=a-1 if a else n
   for x in range(a,n):
    end=x+1;after=end if end<n else n;k=bisect.bisect_left(Z,v[x]);cnt+=1
    if k<len(Z):
     u=order[k-1]if k else left;m=order[k];tail=order[-1]
     def ch(F):return F[u][x]+F[x][m]+F[tail][after]-F[u][m]-F[tail][x]-F[x][after]
     dt+=ch(S);de+=ch(R)
    Z.insert(k,int(v[x]));order.insert(k,x);f,l=order[0],order[-1];dc=int(sums[end,end]-sums[a,end]-sums[end,a]+sums[a,a]);nw=int(bad[a,end])
    if ((a+17)*(x+73))%2699==0 or(a==0 and end==n)or(a+1==end and a%101==0)or(nw>0 and forbid in (0,2,30,500)):
     word=list(w[:a])+[w[i]for i in order]+list(w[end:]);vz=evaluate(g,word);assert vz[:6]==(C+dc,T+dt,E+de,0,nw,int(C+dc>B));validate+=1
    if nw:forbid+=1;continue
    valid+=1
    iS=dt-S[left][f]+S[left][a]-S[l][after]+S[x][after];iR=de-R[left][f]+R[left][a]-R[l][after]+R[x][after]
    col[a].setdefault((end,f,l,dc,iS,iR),si)
  cases.append((tuple(sorted(qdict[q])),cnt,valid,forbid))
 print('real graph',kind,n,g[-1],'old Q',len(qs),'distinct columns',sum(map(len,col)),'direct whole-word interval replays',validate,'params/actual true windows',[(a[1],a[2])for a in cases],flush=True)
 return (g,w,qs,S,R,col),cases
def run(p59,p43,p61,kind,n,wide):
 tab,rc=donated(p59,p43,p61,kind,n,wide);g,w,qq,S,R,col=tab;n=len(w);best=max(qq,key=lambda q:evaluate(g,q)[-1]);base=evaluate(g,w)[-1];before=evaluate(g,best)[-1];ref=best;seen=set();history=[]
 for i in range(5):
  if ref in seen:break
  seen.add(ref);y,H,b,top=solve(tab,ref,False);rev,ct=reverse(tab,ref,n);assert rev==H
  sc=evaluate(g,y);assert sc[3:6]==(0,0,0);history.append((sc[-1],H,b,y));print('slope',i,'best donor baseline',before,'old P',base,'new true',sc[-1],'improvement vs donor',sc[-1]-before,'vs P',sc[-1]-base,'tangent proof',H,'new whole order',all(y!=q for q in qq),'nonidentity blocks',b,flush=True)
  if H==0:break
  ref=y
 return tab,rc,history
if __name__=='__main__':run(*sys.argv[1:5],int(sys.argv[5]),sys.argv[6:] == ['all'])

~~~~
<!-- END_EXACT_SOURCE -->
