from fractions import Fraction as F
from itertools import permutations,combinations,product
from collections import Counter,defaultdict
from math import comb,factorial,sqrt
from bisect import bisect_left
from random import Random
from pathlib import Path
import json
def det(a,b):return a[0]*b[1]-a[1]*b[0]
def signsum(v):
 x=y=p=0
 for a,b in v:p+=x*b-y*a;x+=a;y+=b
 return p
def cash(v):
 x=p=0
 for a,b in v:p+=x*b;x+=a
 return p
def frac(x):return [x.numerator,x.denominator]
class Typed:
 def __init__(self,V,ty,word):
  self.V=tuple(V);self.ty=tuple(ty);self.word=tuple(word);self.col=sorted(set(ty));assert Counter(ty)==Counter(word)
  P=self.pos={t:[i for i,x in enumerate(word)if x==t]for t in self.col};I=self.ids={t:[i for i,x in enumerate(ty)if x==t]for t in self.col};self.mu=mu={t:(F(sum(V[i][0]for i in I[t]),len(I[t])),F(sum(V[i][1]for i in I[t]),len(I[t])))for t in self.col}
  self.w=tuple((v[0]-mu[t][0],v[1]-mu[t][1])for v,t in zip(V,ty));SC={}
  self.vin=F();cross=F();pairs={}
  for t,X in I.items():
   sx=sum(self.w[i][0]**2 for i in X);sy=sum(self.w[i][1]**2 for i in X);sxy=sum(self.w[i][0]*self.w[i][1]for i in X);SC[t]=sx,sy,sxy;self.vin+=(sx*sy-sxy*sxy)/12
  for s,t in combinations(self.col,2):
   a,b=len(P[s]),len(P[t])
   if min(a,b)<2:continue
   X,Y=(P[s],P[t])if a<=b else (P[t],P[s]);pfx=[bisect_left(Y,j)for j in X];alt=sum((pfx[j]-pfx[i])*(len(Y)-(pfx[j]-pfx[i]))for i,j in combinations(range(len(X)),2))
   prob=F(alt,comb(a,2)*comb(b,2));xx,yy,xy=SC[s];u,v,w=SC[t];D=xx*v+yy*u-2*xy*w;val=prob*D/4;cross+=val;pairs[s,t]=dict(alt=alt,prob=prob,det_energy=D,variance=val)
  self.pairs=pairs;self.vcross=cross;self.vtotal=self.vin+cross;SX=sum(o for o,p in V);SY=sum(p for o,p in V)
  self.constant=F(SX*SY-sum(o*p for o,p in V)+signsum([mu[t]for t in word]),2);self.unary={}
  for j,t in enumerate(word):
   for i in I[t]:
    x=self.w[i];self.unary[i,j]=F(sum(det(x,mu[r])for r in word[j+1:])+sum(det(mu[r],x)for r in word[:j]),2)
 def tariff(self,pi):return self.constant+sum(self.unary[i,j]for j,i in enumerate(pi))
 def residual(self,pi):return F(signsum([self.w[i]for i in pi]),2)
 def enum(self):
  for perms in product(*(permutations(self.ids[t])for t in self.col)):
   it={t:iter(z)for t,z in zip(self.col,perms)};yield tuple(next(it[t])for t in self.word)
def tiny():
 r=Random(23887);cnt=Counter()
 for rep in range(185):
  n=r.randrange(3,9);q=r.randrange(1,min(4,n)+1);ty=list(range(q))+[r.randrange(q)for _ in range(n-q)]
  if len(ty)>6 and len(set(ty))==1:ty[-1]=1
  word=ty[:];r.shuffle(word);pars={t:(r.randrange(-2,4),r.randrange(0,5),r.randrange(4),r.randrange(1,6))for t in set(ty)};V=[]
  for t in ty:
   if rep%3:
    a,b,x,y=pars[t];z=r.randrange(4);V.append((10+x+a*z,y+b*z))
   else:V.append((r.randrange(18),r.randrange(1,15)))
  T=Typed(V,ty,word);ss=F(0);cnt0=0;cs=Counter();rs=[]
  for pi in T.enum():
   c=cash([V[i]for i in pi]);res=T.residual(pi);assert c==T.tariff(pi)+res;ss+=res*res;cnt0+=1;rs.append(res)
   for j,i in enumerate(pi):cs[i,j]+=res
  assert not any(cs.values())and ss/cnt0==T.vtotal;assert (max(rs)==min(rs)==0)==(T.vtotal==0)
  for (A,B),key in T.pairs.items():
   nums=sum(z in ((A,B,A,B),(B,A,B,A)) for c in combinations(range(n),4) if (z:=tuple(word[t]for t in c)).count(A)==2 and z.count(B)==2);assert nums==key['alt']
   for u,v in list(combinations(T.pos[A],2))[:2]:
    for x,y in list(combinations(T.pos[B],2))[:2]:
     pi=list(next(T.enum()));a,b,c,d=(pi[j]for j in(u,v,x,y));cc=[]
     for i,j in ((0,0),(1,0),(0,1),(1,1)):
      curr=pi[:]
      if i:curr[u],curr[v]=curr[v],curr[u]
      if j:curr[x],curr[y]=curr[y],curr[x]
      cc.append(cash([V[z]for z in curr]))
     eta=int(u<x<v<y)-int(x<u<y<v);dv=(V[a][0]-V[b][0],V[a][1]-V[b][1]);dw=(V[c][0]-V[d][0],V[c][1]-V[d][1]);assert cc[0]-cc[1]-cc[2]+cc[3]==eta*det(dv,dw);cnt['four_order_mixed_differences']+=1
  cnt['instances']+=1;cnt['labeled_permutations']+=cnt0;cnt['zero_variance_instances']+=T.vtotal==0;cnt['active_crossing_terms']+=sum(x['variance']!=0 for x in T.pairs.values())
 return dict(cnt)
def macro():
 h=125;m=2*h;a,b=25000,4999
 raw=[(25000+a,5000)]*h+[(25000-a,5000)]*h+[(25000,5000+b)]*h+[(25000,5000-b)]*h
 edges=tuple((s*h+i,s*h+i+1)for s in range(4)for i in range(h-1));B=500*(0)+sum(x+y for x,y in raw)+cash(sorted(raw,key=lambda v:F(v[0],v[1]),reverse=True))
 def sched(word,X,Y):
  c=Counter();order=[];it=[iter(X),iter(Y)]
  for t in word:
   z=next(it[t]);s=2*t+(z<0);order.append(h*s+c[s]);c[s]+=1
  assert c=={0:h,1:h,2:h,3:h};pos={v:i for i,v in enumerate(order)};assert all(pos[u]<pos[v]for u,v in edges)
  C=sum(x+y for x,y in raw)+cash([raw[u]for u in order]);assert C<=B;return tuple(order),C
 ans=[]
 for label in ('nested','four alternating runs','strictly interlaced'):
  if label=='nested':word=[0]*h+[1]*m+[0]*h;X=Y=[1]*h+[-1]*h;exact=0;prob=F(0)
  elif label=='four alternating runs':word=([0]*h+[1]*h)*2;X=Y=[1]*h+[-1]*h;exact=h*h*a*b;prob=F(h*h,(2*h-1)**2)
  else:
   word=[0,1]*m;t=(h+1)//2;bundle=[(1,1)]*t+[(-1,1)]*(h-t)+[(-1,-1)]*t+[(1,-1)]*(h-t);X,Y=zip(*bundle);exact=((h*h+1)//2)*a*b;prob=F(m+1,3*(m-1))
  cs=[];pos=Counter()
  for x,y,sgn in ((1,1,1),(-1,-1,1),(-1,1,-1),(1,-1,-1)):
   pi,C=sched(word,[x*t for t in X],[y*t for t in Y]);cs.append(C)
   for u,j in enumerate(pi):pos[u,j]+=sgn
  assert not any(pos.values())and F(cs[0]+cs[1]-cs[2]-cs[3],4)==exact
  variance=prob*(m*a*b)**2/4
  ans.append(dict(colorword=label,exact_minimax_any_seat_table=exact,uniform_type_signword_optimal_MSE=frac(variance),uniform_RMS=sqrt(variance),sup_over_B=exact/B,prob_alternates=frac(prob),four_true_invoices=cs,all_four_assignments_fit_original_chain_DAG_and_B=True))
 return dict(n=4*h,actual_edges=len(edges),all_original_seat_windows_open=True,original_B_max_over_all_untyped= B,h=h,native_vector_types=[raw[i*h]for i in range(4)],three_prescribed_type_words=ans,scope='Conditioning on the displayed type word is a research domain; original raw arrows do not require that type pattern. The four sign-chain DAG preserves every balanced pair of sign strings; all bounds checked on labeled native words, not on arbitrary directed neighbor prices.')
if __name__=='__main__':
 T=dict(tiny=tiny(),native500=macro());Path('weave-audit.json').write_text(json.dumps(T,indent=1)+'\n');print(T)
