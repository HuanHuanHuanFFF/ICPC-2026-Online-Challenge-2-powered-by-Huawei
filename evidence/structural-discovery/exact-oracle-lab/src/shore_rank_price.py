"""Exact score-component tests for one given finite, stable exterior, fixed word & phase."""
from itertools import combinations
import math

def det(a,b):return a[0]*b[1]-a[1]*b[0]
def minus(a,b):return (a[0]-b[0],a[1]-b[1])
def vsum(a):return (sum(v[0]for v in a),sum(v[1]for v in a))
def dot(a,b):return a[0]*b[0]+a[1]*b[1]
def choose(z):return z*(z-1)//2
def positions(word):
 ret=[0]*len(word)
 for j,u in enumerate(word):ret[u]=j
 return ret

class RankFee:
 def __init__(self,d,out,w,A,opt,t):
  self.d=d;self.out=out;self.w=w;self.t=t;self.opt=opt;self.m=m=len(opt);self.A=set(A);assert 0<=t<=m
  self.v=v=[(d.o[x],d.p[x])for x in opt];ix=set(opt);indices={z:i for i,z in enumerate(out)}
  assert not self.A&ix and opt==sorted(opt,key=indices.get)
  self.K=d.raw(self.word(())).c
  so=sp=feo=fep=0;oa=sum(d.o[u] for u in A);pa=sum(d.p[u] for u in A);wo=sum(d.o[u]for u in w);wp=sum(d.p[u]for u in w);self.a=[]
  for u in out:
   o,p=d.o[u],d.p[u]
   if u in ix:self.a.append(o*wp-p*wo-(so*p-sp*o)+(feo*p-fep*o)+(o*(pa-fep)-p*(oa-feo)))
   elif u in A:feo+=o;fep+=p
   so+=o;sp+=p
  self.b=[[det(v[i],v[j])for j in range(m)]for i in range(m)]
  self.dd=dd=[minus(y,x)for x,y in zip(v,v[1:])]
  self.curl=tuple((i,j,z)for i in range(m-1)for j in range(i+2,m-1)if(z:=det(dd[i],dd[j])))
  self.separable=t<=1 or t>=m-1 or not self.curl
  self.geom=self.geometric()
 def word(self,S):
  s=self.A|{self.opt[i]for i in S};return [v for v in self.out if v in s]+self.w+[v for v in self.out if v not in s]
 def fee(self,S):
  return self.K+sum(self.a[i]for i in S)+sum(self.b[i][j]for i,j in combinations(S,2))
 def geometric(self):
  d=self.dd;ix=[i for i,x in enumerate(d)if x!=(0,0)]
  if not ix or all(not det(d[ix[0]],d[i]) for i in ix):return 'affine-line'
  i,j=ix[0],ix[-1]
  if j-i<=1 or (j-i==2 and not det(d[i],d[j])):return 'localized-turn'
  return 'coupled'
 def rank_base(self,S):
  b=self.b;m=self.m;h=len(S)
  return self.K+sum(self.a[u]+(h-1-r)*b[u][m-1]+r*(b[0][u]-b[0][m-1])for r,u in enumerate(S))
 def residual(self,S):
  m=self.m;t=self.t;k=0;pref=[0];Z=set(S)
  for i in range(m):pref.append(pref[-1]+(i in Z))
  rem=secant4=bound4=0
  for i,j,v in self.curl:
   z=pref[j+1]-pref[i+1];d=j-i;l=max(0,t-(m-d));u=min(t,d);assert l<=z<=u
   e=(u-l)**2//4;rem-=v*choose(z)
   secant4-=v*(4*choose(l)+2*(l+u-1)*(z-l)-e);bound4+=abs(v)*e
  return rem,secant4,bound4
 def feature_count(self):
  return dict(nonzero_curls=len(self.curl),total_curls=max(0,(self.m-3)*(self.m-2)//2)if self.m>=3 else 0,
   largest_adjacent_rectangle=max([abs(c)for i,j,c in self.curl]+[0]),secant_bound_times4=sum(abs(v)*((min(self.t,j-i)-max(0,self.t-(self.m-(j-i))))**2//4)for i,j,v in self.curl))

DIRS=[(1,0),(0,1),(1,1),(1,-1),(2,1),(2,-1),(1,2),(1,-2)]
def extremes(v,ix,k):
 return sorted({tuple(sorted(sorted(ix,key=lambda i:(sg*dot(v[i],dr),i))[:k]))for dr in DIRS for sg in [-1,1]})
def field_corners(kf,valid,verifyfee=True):
 m=kf.m;cut=m//2;t=kf.t;tL=max(0,t-(m-cut),min(t//2,cut,t));tR=t-tL
 if min(tL,cut-tL,tR,m-cut-tR)<=0:return None
 left=extremes(kf.v,range(cut),tL);right=extremes(kf.v,range(cut,m),tR)
 if len(left)<=1 or len(right)<=1:return None
 a=[vsum([kf.v[i]for i in q])for q in left];b=[vsum([kf.v[i]for i in q])for q in right];C=[];G=[];H=[]
 for A in left:
  cs=[];gs=[];hs=[]
  for B in right:
   s=A+B;w=kf.word(s);c=kf.fee(s)
   if verifyfee:assert kf.d.raw(w).c==c
   good=valid(kf.d,w);cs.append(c);gs.append(good);hs.append(good and c<=kf.d.B)
  C.append(cs);G.append(gs);H.append(hs)
 peak=[0]*3;count=[0]*3;nonzero=[0]*3;wins=[None]*3
 for i,j in combinations(range(len(left)),2):
  x=minus(a[j],a[i])
  for k,l in combinations(range(len(right)),2):
   delta=det(x,minus(b[l],b[k]));assert delta==C[j][l]+C[i][k]-C[i][l]-C[j][k]
   for g,ok in enumerate([True,G[i][k]and G[i][l]and G[j][k]and G[j][l],H[i][k]and H[i][l]and H[j][k]and H[j][l]]):
    if ok:
     count[g]+=1;nonzero[g]+=delta!=0
     if abs(delta)>peak[g]:
      peak[g]=abs(delta);wins[g]=dict(indices=[*map(list,[left[i],left[j],right[k],right[l]])],native=[C[i][k],C[i][l],C[j][k],C[j][l]],delta=delta)
 return dict(raw_words=len(left)*len(right),raw_rectangles=count[0],counts=count,nonzero_counts=nonzero,peak=peak,witnesses=wins)
