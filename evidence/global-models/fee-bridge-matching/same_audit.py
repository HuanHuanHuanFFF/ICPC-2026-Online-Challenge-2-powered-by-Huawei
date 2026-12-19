from pathlib import Path
import functools,itertools,json,random,subprocess as sp,sys,tempfile
from fractions import Fraction as F
from audit import tiny,apply,bill,score,write
from hinge_check import call
def handcrafted(n,seed):
 r=random.Random(seed);pi=list(range(n));r.shuffle(pi);l=n//8;a=n//3;b=7*n//8;rpos=2*n//3;u=a-1;v=a+1;moves=[(a,b),(l,u),(v,rpos)];active={a,b,l,u,v,rpos}
 J=[(10000,0,1,1)]*n;W=[(0,0)]*n;S=[[0]*n for _ in pi];R=[[0]*n for _ in pi]
 for i,x in enumerate(pi):W[x]=(i,i)
 for h,k in moves:W[pi[h]]=W[pi[k]]=(h,k)
 for i in range(n-1):
  if i not in active and i+1 not in active:S[pi[i]][pi[i+1]]=90000
 S[pi[b-1]][pi[b]]=75000;S[pi[l-1]][pi[l]]=40000;S[pi[rpos]][pi[rpos+1]]=40000
 S[pi[l]][pi[b]]=100000;S[pi[b]][pi[rpos]]=100000
 return pi,J,1,n,S,R,[],W
def brute(data):
 pi,J,L,B,S,R,E,W=data;n=len(pi);base=bill(pi,J,L,S,R,E,W);Q=sum(t[0]for t in J);X=Q+base[2];orig=score(base,Q,n,B)
 @functools.lru_cache(None)
 def st(ms):
  z=bill(apply(pi,ms),J,L,S,R,E,W);t=B*500000*(z[2]-base[2])-X*(500000*(z[1]-base[1])+B*(z[3]-base[3]));return z[0],t,z[1]<=B,score(z,Q,n,B)-orig
 ps=list(itertools.combinations(range(n),2));hist=[0]*6;rp=F(0);pos=pa=ge=0;best=0
 for x in ps:
  q=st((x,))
  if not q[0]or q[1]>0:continue
  if q[1]==0:hist[5]+=1;continue
  groups={};cap={}
  for y in ps:
   if set(x)&set(y):continue
   cuts=[(t,u)for t in x for u in y if abs(t-u)==1]
   if len(cuts)!=1:continue
   p=st((y,));s=st(tuple(sorted((x,y))))
   if p[0]and p[1]<=0 and s[0]and q[1]<s[1]<=0:
    key=cuts[0];groups.setdefault(key,[]).append(y);cap[key]=max(cap.get(key,0),s[1]-q[1])
  rp=max(rp,F(sum(cap.values()),-q[1]));v=q[1];least=5
  for h,u in enumerate(sorted(cap.values(),reverse=True),1):
   v+=u
   if v>0:least=h;break
  hist[least]+=1
  for a in x:
   for y,z in itertools.product(groups.get((a,a-1),()),groups.get((a,a+1),())):
    if set(y)&set(z)or any(abs(i-j)==1 for i in y for j in z):continue
    c,d=y;e,f=z
    if c<e<d<f or e<c<f<d:continue
    k=st(tuple(sorted((x,y,z))))
    if not k[0]or k[1]<=0:continue
    ge+=1
    if k[2]:pa+=1;pos+=k[3]>1e-11;best=max(best,k[3])
 return pos,pa,ge,best,hist[1:],float(rp)
if __name__=='__main__':
 ex=sys.argv[1];res={'cases':0,'random_positive':0,'random_tangent':0,'constructed':[]}
 with tempfile.TemporaryDirectory(prefix='cf-same-')as td:
  d=Path(td)
  for s in range(150):
   n=6+s%7;dat=tiny(n,14830000+s);p,J,L,B,S,R,E,W=dat
   if not(sum(j[0]for j in J)+sum(S[x][y]for x,y in zip(p,p[1:]))):J[0]=(1000,*J[0][1:])
   r,_,_=call(ex,d,dat);one,pa,ge,be,hi,ra=brute(dat)
   assert r['positive']==one and abs(r['gain']-be)<1e-10 and r['paid_positive_tangent']==pa and r['geometry_positive_tangent']==ge and r['least_independent_spokes_hist_1_2_3_4_impossible']==hi and abs(r['max_four_port_optimistic_fraction']-ra)<1e-12
   res['cases']+=1;res['random_positive']+=one;res['random_tangent']+=pa
  for n in (32,120,500):
   dat=handcrafted(n,8100+n);r,ih,oh=call(ex,d,dat);assert r['positive']==1 and r['gain']>0 and r['max_four_port_optimistic_fraction']>1
   res['constructed'].append(dict(n=n,input_sha256=ih,root_sha256=oh,results=r))
 Path(sys.argv[2]).write_text(json.dumps(res,sort_keys=True,indent=2)+'\n');print(res['cases'],res['random_positive'],[r['results']['gain'] for r in res['constructed']])
