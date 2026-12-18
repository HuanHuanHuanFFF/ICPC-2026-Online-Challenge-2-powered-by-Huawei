from pathlib import Path
import sys,subprocess,math
from fractions import Fraction as F
here=Path(__file__).resolve().parent;sys.path.insert(0,str(here.parent));from valley import TP,MP,P
sys.path.insert(0,str(TP));from coder import fit
RADII=((0,1),(1,0),(1,1),(2,2),(4,4),(8,8),(16,16),(32,32),(64,64),(0,8),(8,0),(0,32),(32,0))
cutoffs=(F(0),F(1,1000),F(1,100),F(1,20));MACRO=(1,4,8,16,32,64,128,256,512)
rational=lambda x:[str(x.numerator),str(x.denominator)]
revert=lambda a:F(int(a[0]),int(a[1]))
def chain(ep,e):
 N=ep.N;children=[[]for _ in range(N)]
 for f,pa in enumerate(ep.parents):
  for p in pa:children[p].append(f)
 def best(itr,pa):
  ptr=[-1]*N;length=[0]*N
  for i in itr:
   if pa[i]:v=max(pa[i],key=lambda f:(length[f],-f));ptr[i]=v;length[i]=length[v]+1
  return ptr
 a=best(range(N),ep.parents);b=best(range(N-1,-1,-1),children);L=[e];R=[e]
 while a[L[-1]]>=0:L.append(a[L[-1]])
 while b[R[-1]]>=0:R.append(b[R[-1]])
 return L,R
class Family:
 def __init__(self,n,E,rt,A,B,start):
  self.E=E;self.rt=rt;self.base=tuple(start);N=len(E);fresh=list(range(N));self.m=fit(n,E,fresh,sorted(fresh,key=rt.__getitem__),A,B)
 def sub(self,on,off):
  E=self.E;rt=self.rt;N=len(E);L,R,_,B,G,_=self.m
  keep=[i for i in range(N)if not (on>>i&1 or off>>i&1)];ix={v:j for j,v in enumerate(keep)};iy={v:j for j,v in enumerate(sorted(keep,key=lambda x:rt[x]))};st=list(self.base);edges=[]
  for i,ev in enumerate(E):
   if on>>i&1:
    st[0]+=ev[4];st[1]+=G[i][0];st[2]+=G[i][1]
    if R[i]>=0 and on>>R[i]&1:st[1]+=B[i][0];st[2]+=B[i][1]
  for i in keep:
   s,r=G[i];l=L[i];j=R[i]
   if l>=0 and on>>l&1:s+=B[l][0];r+=B[l][1]
   if j>=0 and on>>j&1:s+=B[i][0];r+=B[i][1]
   edges.append([iy[i],ix.get(l,-1),ix.get(j,-1),E[i][4],s,r,*(B[i]if j in ix else(0,0))])
  return tuple(st),keep,edges
def cond(fam,ep,d,a,b,cb,ref,extra=3,small=False):
 from driver import word,sha
 N=ep.N;rt=fam.rt;on=ep.anc[a];off=sum(1<<p for p in range(b,N)if rt[p]>=rt[b]);area=sum(1 for p in range(a,b+1)if rt[a]<=rt[p]<=rt[b]);assert a<b and rt[a]<rt[b] and not on&off and area>=2;minimum=area-1;maximum=N-on.bit_count()-off.bit_count()+1;assert minimum<=maximum
 st,keep,edges=fam.sub(on,off);Ioffs=(1<<N)-1;fe=''.join(' '.join(map(str,row))+'\n'for row in edges);p=subprocess.Popen(['/tmp/cfpr-staircase'],text=True,stdin=subprocess.PIPE,stdout=subprocess.PIPE);p.stdin.write(f'{len(edges)} {cb}\n'+fe);p.stdin.flush();ways=int(p.stdout.readline());seen={};U=None;best=-1;wk=None;closed=False;J0=ref;Cw,Gw,Rw=tuple(J0[k]for k in('cost','quality_milli','risk_milli'));out=[]
 g=Gw
 for _ in range(extra+1):
  if g in seen:break
  p.stdin.write(str(g)+'\n');p.stdin.flush();v,tr,cpu,kk,*mx=map(int,p.stdout.readline().split());assert len(mx)==kk
  I=on;t=-1;old=len(keep)
  for j in mx:
   assert edges[j][0]<old;I|=sum(1<<keep[z]for z in range(t+1,j+1)if edges[z][0]<=edges[j][0]);t=j;old=edges[j][0]
  assert I&off==0 and I&on==on;w=ep.lift(I);J=d.judge(word(w));assert J['valid'];C,G,R=(J[k]for k in('cost','quality_milli','risk_milli'));val=lambda c,s,r:cb*(500000*s-g*r)-500000*g*c;assert val(C,G,R)-val(*st)==v;delta=F(val(C,G,R)-val(Cw,Gw,Rw),500000*cb*g);lip=F((Gw-g)**2,2*min(Gw,g)**2);z=delta+lip
  if U is None or z<U:U=z
  if J['score']>best:best=J['score'];wk=sha(word(w))
  out.append(dict(g=g,support_G=G,physical=[C,G,R],tangent_h=str(v),small_face_maxima=mx,physical_sha=sha(word(w)),rigorous_log_vs_weak_upper=rational(z),cpu_us=cpu));seen[g]=G
  if G==g:closed=True;break
  g=G
 p.stdin.close();p.stdout.close();assert p.wait()==0;assert best<=ref['score']*math.exp(float(U))+1e-8
 return dict(a=a,b=b,fixed_on=on.bit_count(),fixed_off=off.bit_count(),free=len(keep),ways=str(ways),minimum_contiguous_states=minimum,maximum_possible_contiguous_states=maximum,physical_best=best,physical_best_sha=wk,whole_face_closed_nonlinear=closed,log_ceil_vs_weak=rational(U),proof_drop=ref['score']*max(0,-math.expm1(float(U))),support=out)
def cases(fam,ep,d,weak,e):
 A,B=chain(ep,e);seen={};res=[]
 for x,y in RADII:
  a=A[min(len(A)-1,x)];b=B[min(len(B)-1,y)]
  if a==b or(a,b)in seen:continue
  t=cond(fam,ep,d,a,b,d.B,weak);t['chain_radius']=[x,y];res.append(t);seen[a,b]=1
 return res
def describe(rows):
 windows=[]
 for frac in cutoffs:
  good=[r for r in rows if revert(r['log_ceil_vs_weak']) < -frac];best=max(good,key=lambda r:r['minimum_contiguous_states'],default=None);windows.append(dict(log=str(frac),length=best['minimum_contiguous_states']if best else 0,ab=[best['a'],best['b']]if best else None))
 macro=[]
 for k in MACRO:
  z=max([r['proof_drop']for r in rows if r['minimum_contiguous_states']>=k],default=0);macro.append([k,z])
 return windows,macro
