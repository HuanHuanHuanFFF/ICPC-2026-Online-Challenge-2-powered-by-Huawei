"""Independent-scope audit: first R/T43_2 archived 120s final on ALL 16 pre-registered dev3 generators vs the generator's original feasible witness, including zero-event cases. Never executes a solver.
Usage: after extracting H42-before, put this module alongside its verify_T*.py and pass R's t43-final.csv."""
import sys,math,hashlib,itertools,csv,collections
import numpy as np
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T619_true_kendall_envelopes import audit
from verify_T628_all_real_adjacent_reach import Fixed
def extra(k,n):
 assert (k,n) in [('chains',450),('geom',425),('local',450),('mixedScale',440),('risk',410),('sparse',500),('swap',425),('tight',465)]
 rd=np.random.default_rng(1140611+int(hashlib.sha256(k.encode()).hexdigest()[:7],16)+n*238);i=np.arange(n);L=int(rd.integers(1,200001));o=rd.integers(0,50001,n);p=rd.integers(1,10001,n);q=rd.integers(1,10001,n);Q=rd.integers(0,100001,n);S=rd.integers(0,100001,(n,n));R=rd.integers(0,1001,(n,n));ids=rd.permutation(n);W=np.column_stack((i*0,i*0+n-1));E=set();margin=.035
 def dag(m,span=n):
  for _ in range(m):
   a=int(rd.integers(n-1));b=int(rd.integers(a+1,min(a+span+1,n)));E.add((a,b))
 def chains(width):
  last=[None]*width
  for j in range(n):
   c=int(rd.integers(width))
   if last[c]is not None:E.add((last[c],j))
   last[c]=j
 def windows(r,f=1):
  sel=rd.random(n)<f;W[sel,0]=np.maximum(0,i-rd.integers(0,r+1,n))[sel];W[sel,1]=np.minimum(n-1,i+rd.integers(0,max(1,r)+1,n))[sel]
 if k=='chains':chains(max(4,n//27));windows(n//3,.65)
 elif k=='geom':
  co=rd.normal(size=(n,3));dist=np.linalg.norm(co[:,None,:]-co[None,:,:],axis=2);S[:]=np.clip(92000-24000*dist+S*.08,0,100000);R[:]=np.clip(140*dist+R*.12,0,1000);dag(n//2)
 elif k=='local':dag(3*n,max(10,n//8));windows(n//5,.43);margin=.003
 elif k=='mixedScale':chains(max(4,n//25));windows(n//3,.6);S[:]=S//3+45000;R[:]=R//5+250
 elif k=='risk':S[:]=S//10+75000;windows(n//3,.6);dag(n)
 elif k=='sparse':dag(n);margin=.005
 elif k=='swap':dag(n//4);windows(n//2,.8);windows(0,.21);margin=.01
 elif k=='tight':windows(max(3,n//19));dag(2*n,max(3,n//8));windows(0,.05)
 np.fill_diagonal(S,0);np.fill_diagonal(R,0);B=min(10**15,math.ceil(int(np.dot(L+np.cumsum(o)-o,p)+np.dot(o,q))*(1+margin)));ix=np.argsort(ids)
 def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
 def lines():
  yield f'{n} {L} {B}'
  for t in ix:yield f'{fp(Q[t])} {o[t]} {p[t]} {q[t]}'
  for mat in (S,R):
   for t in ix:yield ' '.join(map(fp,mat[t,ix].tolist()))
  yield str(len(E))
  for a,b in sorted(E):yield f'{ids[a]+1} {ids[b]+1}'
  for t in ix:yield f'{W[t,0]+1} {W[t,1]+1}'
 sha=hashlib.sha256(('\n'.join(lines())+'\n').encode()).hexdigest()
 return ix,L,B,o,p,q,Q,S,R,W,E,sha
def main(path):
 with open(path,encoding='utf-8-sig',newline='')as f:allrows=list(csv.DictReader(f))
 assert len(allrows)==32;rows=[v for v in allrows if v['version']=='T43_2'];assert len(rows)==16
 tot=collections.Counter();details=[]
 for z in sorted(rows,key=lambda x:x['case']):
  key=z['case'];H=tuple(map(int,z['order'].split()));n=len(H);k=key[5:-len(str(n))];g=(extra if k in {'chains','geom','local','mixedScale','risk','sparse','swap','tight'} else graph)(k,n);assert g[-1]==z['input_sha'],(key,g[-1],z['input_sha'])
  P=tuple(map(int,np.argsort(g[0])+1));ev,eh=evaluate(g,P),evaluate(g,H);assert ev[3:6]==eh[3:6]==(0,0,0)and abs(eh[-1]-float(z['score']))<1e-9 and ev[-1]<eh[-1]
  f=Fixed(g);pins=[(v,f.lo[v])for v in range(1,n+1)if 0<f.lo[v]==f.hi[v]<n-1];diffs=[(v,j,len(set(P[:j])-set(H[:j])))for v,j in pins if set(P[:j])!=set(H[:j])]
  d=audit(P,H,g,ev,eh);succeeded=None;wtrials=0;budgetfail=0
  if not diffs:
   for rule,rev in itertools.product(range(5),range(2)):
    a,b=(H,P)if rev else(P,H);ops=f.path(a,b,rule)
    if ops is None:continue
    c=evaluate(g,a)[0];hi=c;cv=list(a);wtrials+=1
    for x in ops:
     u,v=cv[x:x+2];c+=f.o[v]*f.p[u]-f.o[u]*f.p[v];hi=max(hi,c);cv[x],cv[x+1]=v,u
    assert c==evaluate(g,b)[0]and cv==list(b)
    if hi>g[2]:budgetfail+=1;continue
    nswap,hi2,lo,hh,sh=f.certify(a,b,ops);assert hi==hi2;succeeded=(rule,rev,nswap,hi,sh);break
  s='wall'if diffs else 'path'if succeeded else'undecided';tot[s]+=1;tot['fee-ever-safe']+=int(d['allFeeCert']);tot['has-pin']+=bool(pins)
  details.append((key,tuple(int(v['events'])for v in allrows if v['case']==key),round(ev[-1],8),round(eh[-1],8),len(pins),len(diffs),max([q for v,pos,q in diffs]or[0]),d['kendall'],d['anyFeeUB'],s,succeeded,tuple(diffs)))
 for key,evt,p0,h,n0,nd,ds,ki,ub,s,z,dr in details:print(key,evt,p0,h,'pins/separating/most net across any',n0,nd,ds,'inversions/feeUbMinusB',ki,ub,'verified',s,'canonical-path',z,'first separating pins',dr[:3])
 print('PRESPECIFIED FIRST ARM ALL 16',dict(tot))
 return details,tot
if __name__=='__main__':main(sys.argv[1])
