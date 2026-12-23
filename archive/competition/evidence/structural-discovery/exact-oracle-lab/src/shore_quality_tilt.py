"""Integer rechecked square-feature pricing in one bounded native two-shore dictionary."""
import hashlib,math
from functools import lru_cache

def cross(a,b):return a[0]*b[1]-b[0]*a[1]
def joint(a,b):
 p,n=a;u,v=b
 return None if p&v or n&u else(p|u,n|v)

class Tilt:
 def __init__(self,pop):
  self.p=pop;self.D=pop.d.B*500000
  parent=pop.moments();self.totH=parent['H'];self.totHU=500000*parent['HC']+pop.d.B*parent['HR'];self.all=(0,0)
  self.A=parent['N'];self.k=100/pop.den*(math.exp(-self.totHU/(self.D*self.totH))/(self.D*self.totH)if self.totH else 0)
  self.calls=0
  @lru_cache(maxsize=None)
  def val(s):
   self.calls+=1
   if s is None or not pop._count(*s):return 0,0
   v=parent if s==(0,0)else pop.moments(*s);yy=(self.D*self.totH+self.totHU)*v['H']-self.totH*(500000*v['HC']+pop.d.B*v['HR'])
   return yy,v['N']
  self.val=val
 def subsets(self,key):
  p=self.p;N=self.A;Y=self.val(self.all)[0]
  # The weak default has no lookahead: nearest eight ranks to the canonical boundary. 
  sel=sorted(range(p.m),key=lambda i:(abs(2*i+1-2*p.t),i))[:8];base=[(0,0)]+[(1<<i,0)for i in sorted(sel)]
  cov=[];size={}
  for m in p.events:
   if m in base:continue
   y,n=self.val(m)
   if not 0<n<N:continue
   size[m]=min(n,N-n).bit_length();cov.append((abs(y*N-Y*n),m))
  cov.sort(key=lambda q:(-q[0],q[1]))
  avail=set(size);strong=[];control=[]
  for _,c in cov:
   if c not in avail:continue
   opts=[x for x in avail if x!=c and size[x]==size[c]]
   if not opts:continue
   z=min(opts,key=lambda x:hashlib.sha256((key+':'+str(x[0])+':'+str(x[1])).encode()).digest())
   strong.append(c);control.append(z);avail.remove(c);avail.remove(z)
   if len(strong)==4:break
  return dict(uniform=[(0,0)],admission=base,geometry=base+strong,frequency_matched=base+control)
 @staticmethod
 def powers(feat,b):
  result={}
  for i,m in enumerate(feat):
   if not b[i]:continue
   for j in range(i+1):
    if not b[j]:continue
    x=joint(m,feat[j])
    if x is not None:result[x]=result.get(x,0)+(1 if i==j else 2)*b[i]*b[j]
  return{m:g for m,g in result.items()if g}
 def weighted(self,f,s):
  y=cnt=0
  for a,v in f.items():
   z,n=self.val(joint(a,s));y+=v*z;cnt+=v*n
  assert cnt>=0 and (cnt!=0 or y==0)
  return y,cnt
 def propose(self,feat):
  import numpy as np
  N=self.A;Y=self.val(self.all)[0];d=len(feat);x=np.empty((d,d));z=np.empty((d,d))
  for i in range(d):
   for j in range(i+1):
    yy,nn=self.val(joint(feat[i],feat[j]));x[i,j]=x[j,i]=nn/N
    z[i,j]=z[j,i]=(yy*N-Y*nn)*self.k/(N*N)
  eig,v=np.linalg.eigh(x);ii=eig>max(eig)*1e-11;dim=int(ii.sum());assert dim>0
  white=v[:,ii]/np.sqrt(eig[ii]);lam,vec=np.linalg.eigh(white.T@z@white)
  r=white@vec[:,-1];r/=np.max(np.abs(r));r*=1 if r[np.argmax(np.abs(r)>1e-10)]>=0 else -1;b=[round(float(c)*1000000)for c in r]
  f=self.powers(feat,b);ans=self.weighted(f,self.all)
  if not ans[1] or cross(ans,(Y,N))<0:b=[1]+[0]*(d-1);f=self.powers(feat,b);ans=self.weighted(f,self.all)
  assert ans[1] and cross(ans,(Y,N))>=0
  return b,f,ans,dim
 def arm(self,feat,inc,whole=None):
  if len(feat)==1:b=[1];f={self.all:1};parent=self.val(self.all);dim=1
  else:b,f,parent,dim=self.propose(feat)
  if whole and cross(parent,whole['parent'])<0:
   # Numerical direction first; a previous exact valid certificate is retained if stronger.
   feat=whole['feat'];b=whole['b'];f=self.powers(feat,b);parent=whole['parent'];dim=whole['dim']
  y0,n0=parent;start=self.k*(y0/n0);prev=parent;s=self.all;steps=[]
  for i in range(self.p.m):
   bit=1<<i;yes=(s[0]|bit,s[1]);no=(s[0],s[1]|bit);a=self.weighted(f,yes);c=self.weighted(f,no)
   assert a[0]+c[0]==prev[0] and a[1]+c[1]==prev[1]
   choose=not c[1] or(a[1] and (cross(a,c)>0 or(cross(a,c)==0 and inc&bit)))
   s,prev=(yes,a)if choose else(no,c);assert prev[1]>0 and cross(prev,parent)>=0;steps.append(self.k*prev[0]/prev[1])
  word=self.p.word(s[0]);v=self.p.d.raw(word);points=self.p.d.score(v);assert points>=steps[-1]-1e-8 if steps else points>=start-1e-8
  return dict(feat=feat,b=b,parent=parent,dim=dim,lower=start,leaf_bound=self.k*prev[0]/prev[1],mask=s[0],C_H_R=list(v),points=points,valid=self.p.d.legit(word,v),all_nonnegative_differences=all(y+1e-9>=x for x,y in zip([start]+steps,steps)))
 def allarms(self,key):
  fs=self.subsets(key);inc=(1<<self.p.t)-1;out={}
  for k,feat in fs.items():
   arm=self.arm(feat,inc,out.get('admission') if k in ['geometry','frequency_matched']else None);out[k]=arm
  for k,v in out.items():
   for a in ['parent']:v[a]=[str(z)for z in v[a]]
  return out
