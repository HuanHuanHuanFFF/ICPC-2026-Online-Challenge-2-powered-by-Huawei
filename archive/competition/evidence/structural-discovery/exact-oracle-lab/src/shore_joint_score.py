"""Exact one-name transfer support in the finite, fixed-parent/exterior dictionary."""
import math,collections,itertools
from fractions import Fraction as F
from shore_rank_price import RankFee
def bits(x):
 while x:
  y=x&-x;yield y.bit_length()-1;x^=y
def comb(n,k):return math.comb(n,k) if 0<=k<=n else 0
def logbounds(h,dx):
 # Relative log with h>0, h+dx>0. Endpoints are exact rationals.
 if dx==0:return F(0),F(0)
 assert h>0 and h+dx>0
 z=F(dx,2*h+dx);eps=2*abs(z)**5/(5*(1-z*z));v=2*(z+z**3/3)
 return (v,v+eps) if z>=0 else (v-eps,v)
def logmon(d,hlo,hhi,dh,dr,dl,du):
 # Each source positive H. With H=0, a zero->nonnegative movement
 # cannot violate weak improvement but a positive target can violate loss.
 if hhi==0:
  assert dh>=0;return True,dh==0
 lo=max(1,hlo,-dh)
 if lo>hhi:raise AssertionError([lo,hhi,dh])
 def signat(h,lower,bound):
  if h+dh==0:return not lower
  L,U=logbounds(h,dh);v=F(bound,d.B)+F(dr,500000)
  return L>=v if lower else U<=v
 ab=signat(hhi if dh>0 else lo,True,du);ba=signat(lo if dh>0 else hhi,False,dl)
 if hlo==0 and dh>0:ba=False
 return ab,ba
def addbit(p,n,tg,side):
 b,yes=tg
 if not b:return(p,n) if side==yes else None
 if side:return (p|b,n)if not(n&b)else None
 return(p,n|b)if not(p&b)else None
class Ports:
 def __init__(self,k,phase):
  self.m=k.m;self.phase=phase;self.d=d=k.d;ws=k.w;out=k.out;Q=sum(d.qual);ix={u:1<<i for i,u in enumerate(k.opt)};self.tg=tg=[(ix.get(u,0),u in k.A)for u in out];self.q=Q;self.full=(1<<k.m)-1
  pro=collections.defaultdict(list)
  def put(a,b,cc):
   if cc is not None and self.exists(*cc):pro[a,b].append(cc)
  for side in (0,1):
   for i,u in enumerate(out):
    cur=addbit(0,0,tg[i],side)
    if cur is None or not self.exists(*cur):continue
    for j in range(i+1,len(out)):
     put(u,out[j],addbit(*cur,tg[j],side))
     cur=addbit(*cur,tg[j],not side)
     if cur is None or not self.exists(*cur):break
  for a,b in zip(ws,ws[1:]):put(a,b,(0,0))
  # Actual first/last on each color. Equal colors across the word never join directly.
  for side in (0,1):
   for reverse in (0,1):
    cur=(0,0);idxs=range(len(out)-1,-1,-1)if reverse else range(len(out));fallback=None
    for i in idxs:
     v=out[i];pair=(v,ws[0])if(side and reverse)else((-1,v)if side else((v,-1)if reverse else(ws[-1],v)))
     put(*pair,addbit(*cur,tg[i],side));cur=addbit(*cur,tg[i],not side)
     if cur is None or not self.exists(*cur):break
    # If no early or no late, W is physically first or last respectively.
    if side and not reverse:put(-1,ws[0],cur)
    if not side and reverse:put(ws[-1],-1,cur)
  outb=collections.defaultdict(list);inb=collections.defaultdict(list)
  for (a,b),clauses in pro.items():
   s=d.S[a][b]if a>=0 and b>=0 else 0
   if a>=0:outb[a].append((s,clauses))
   if b>=0:inb[b].append((s,clauses))
  self.tab=[]
  for g in [outb,inb]:
   base_lo=base_hi=0;free=[]
   for i in range(d.n):
    opts=sorted(g[i],key=lambda q:q[0]);assert opts
    if opts[0][0]==opts[-1][0]:base_lo+=opts[0][0];base_hi+=opts[-1][0]
    else:free.append(opts)
   self.tab.append((base_lo,base_hi,free))
 def exists(self,p,n):return not(p&n)and p.bit_count()<=self.phase and n.bit_count()<=self.m-self.phase
 def bounds(self,p,n):
  assert self.exists(p,n)
  L=[];U=[]
  for lo,hi,rows in self.tab:
   for opts in rows:
    def first(vs):
     return next(s for s,cs in vs if any(self.exists(p|a,n|b)for a,b in cs))
    lo+=first(opts);hi+=first(reversed(opts))
   L.append(lo);U.append(hi)
  return self.q+max(L),self.q+min(U)
def absolute(k,t,p,n):
 a=list(bits(p));free=list(bits(((1<<k.m)-1)^(p|n)));r=t-len(a);assert r>=0 and r<=len(free)
 K=k.fee(a)
 if r==0:return K,K
 if r==len(free):
  v=k.fee(sorted(a+free));return v,v
 sc=[k.a[i]+sum(k.b[j][i]if j<i else k.b[i][j]for j in a) for i in free]
 def bv(x,y):return k.b[x][y]if x<y else k.b[y][x]
 ed=[bv(x,y)for x,y in itertools.combinations(free,2)];ind=r*(r-1)//2;items=[];bot=[];ss=sorted(sc);ed.sort()
 def top(q,r):return sum(q[len(q)-r:])if r else 0
 for z,x in enumerate(free):
  g=sorted(bv(x,y)for y in free if y!=x);items.append(2*sc[z]+top(g,r-1));bot.append(2*sc[z]+sum(g[:r-1]))
 L=max(sum(ss[:r])+sum(ed[:ind]),(sum(sorted(bot)[:r])+1)//2)
 U=min(top(ss,r)+top(ed,ind),top(sorted(items),r)//2)
 return K+L,K+U
class Changes:
 def __init__(self,rank,h,up):
  # y phase h lacks the moved atom; z phase h+1 has it. up: y->z, else z->y.
  self.k=k=rank;self.h=h;self.up=up;self.src=h if up else h+1;self.target=h+1 if up else h
  self.port=Ports(k,self.src);self.pix={u:i for i,u in enumerate(k.out)};self.full=(1<<k.m)-1;self.tg=self.port.tg
 def viable(self,p,n):return not(p&n)and p.bit_count()<=self.h and n.bit_count()<=self.k.m-self.h
 def allcells(self):
  k=self.k;h=self.h;out=k.out;w=k.w;sg=1 if self.up else -1;full=self.full;d=k.d
  def val(mat,a,b):return mat[a][b]if a is not None and b is not None else 0
  def gather(seq,cc):
   todo=[(0,None,None,*cc)]
   while todo:
    ii,f1,f0,p,n=todo.pop()
    if (f1 is not None and f0 is not None)or ii==len(seq):
     yield p,n,f1,f0;continue
    j=seq[ii];tg=self.tg[j]
    for b in (0,1):
     z=addbit(p,n,tg,b)
     if z and self.viable(*z):todo.append((ii+1,out[j]if b and f1 is None else f1,out[j]if not b and f0 is None else f0,*z))
  for i,u in enumerate(k.opt):
   phy=self.pix[u];bit=1<<i;pre=bit-1;suf=full^(pre|bit)
   p0,n0=(pre,bit)if self.up else(0,suf|bit)
   if not self.viable(p0,n0):continue
   for p0,n0,a,c0 in gather(range(phy-1,-1,-1),(p0,n0)):
    for p,n,b0,dd in gather(range(phy+1,len(out)),(p0,n0)):
     b=b0 if b0 is not None else w[0];c=c0 if c0 is not None else w[-1]
     def six(M):return sg*(val(M,a,u)+val(M,u,b)+val(M,c,dd)-val(M,a,b)-val(M,c,u)-val(M,u,dd))
     Bv=lambda j:k.b[min(i,j)][max(i,j)]
     delta=k.a[i]+sum(Bv(j)for j in bits(p));free=list(bits(full^(p|n)));r=h-p.bit_count();s=sorted(free,key=lambda j:(Bv(j),j));low=tuple(s[:r]);high=tuple(s[len(s)-r:])if r else ();lo=delta+sum(Bv(j)for j in low);hi=delta+sum(Bv(j)for j in high);cnt=comb(len(s),r)
     p1,n1=p|bit,n^bit;sp,sn,tp,tn=(p,n,p1,n1)if self.up else(p1,n1,p,n)
     ll,uu=self.port.bounds(sp,sn);sl,su=absolute(k,self.src,sp,sn);tl,tu=absolute(k,self.target,tp,tn)
     if not self.up:lo,hi=-hi,-lo
     yield dict(i=i,contacts=[a,b,c,dd],sp=sp,sn=sn,tp=tp,tn=tn,N=cnt,Clo=lo,Chi=hi,dh=six(d.S),dr=six(d.R),Hlo=ll,Hhi=uu,sourceL=sl,sourceU=su,targetL=tl,targetU=tu)
