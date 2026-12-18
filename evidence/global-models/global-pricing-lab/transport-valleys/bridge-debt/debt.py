from pathlib import Path
from fractions import Fraction
import json,gzip,math,sys,collections
here=Path(__file__).resolve().parent
sys.path[:0]=[str(here.parent/'shared-bonds'),str(here.parent/'donor-relays')];from bonds import Features,Track,NAMES,topo,makepair,fit,prices,terms,word,sha,MP
H=[None,Fraction(0),Fraction(1,200),Fraction(1,100),Fraction(1,50),Fraction(1,20)]
K=('out','out_A','out_AB','below','below_25','below_50','both','out_AB_below','gross','net','out_AB_gross','out_AB_net')
class F:
 def __init__(self,d,U,T,A,B):
  self.base=f=Features(d,U,T);self.d=d;self.n=n=d.n;self.w=f.w;self.g=f.g;self.den=f.denom;self.off=d.Q;self.DEN=2*(n-1)*500000*self.g;arc=lambda w:[(a-1)*n+b-1 for a,b in zip(w,w[1:])];all0=arc(U)+arc(T);self.known=set(all0);self.A=self.known.union(*(arc(w)for w in A));self.B=self.A.union(*(arc(w)for w in B));self.L=len(all0);self.sm=sum(d.S[k]for k in all0);self.rm=sum(d.R[k]for k in all0);self.cache={}
 def arc(self,x,y):
  k=(x-1)*self.n+y-1;q=self.cache
  if k in q:return q[k]
  d=self.d;s=d.S[k];r=d.R[k];su=self.sm-self.L*s;ru=self.L*r-self.rm;de=500000*su+self.g*ru;g=max(0,de);o=k not in self.known;a=k not in self.A;b=k not in self.B;N=self.DEN
  z=(s,r,int(o),int(a),int(b),int(o and de>0),int(o and 4000*de>N),int(o and 2000*de>N),int(o and su>0 and ru>0),int(b and de>0),g*o,de*o,g*b,de*b);q[k]=z;return z
 def vec(self,w):return tuple(map(sum,zip(*(self.arc(a,b)for a,b in zip(w,w[1:])))))
 def H(self,c,g,r):return self.d.B*(500000*g-self.g*r)-500000*self.g*c
 def raw(self,c,s,r):return 100*s/(self.d.Q+100000*(self.n-1))*math.exp(-c/self.d.B-r/500000)
 def read(self,s,j):return s if j<8 else s/self.DEN
def read(f,tr,seq):
 ep=tr.ep;w=list(ep.P);v=list(f.vec(w));j=f.d.judge(word(w));c=j['cost'];ans=[None]*ep.N;peak=[[-10**25]*len(K)for _ in H];counts=[0]*len(H)
 def observe():
  z=f.raw(c,f.off+v[0],v[1]);s0=f.w[1]
  for i,h in enumerate(H):
   if h is None or z<s0*math.exp(-float(h))-1e-10:
    counts[i]+=1;peak[i]=list(map(max,peak[i],v[2:]))
 observe()
 for t,e in enumerate(seq,1):
  a,b,x,y,dd=ep.e[e];assert (w[a],w[b])==(x,y);ss=[k for k in {a-1,a,b-1,b}if 0<=k<f.n-1];old=[f.arc(w[k],w[k+1])for k in ss];w[a],w[b]=y,x;c+=dd;nv=[f.arc(w[k],w[k+1])for k in ss];g=tuple(sum(y)-sum(x)for x,y in zip(zip(*old),zip(*nv)));v=[x+y for x,y in zip(v,g)];ans[e]=g;observe()
  if t%339==87 or t==len(seq):
   j=f.d.judge(word(w));assert j['valid']and terms(j)==(c,f.off+v[0],v[1])and f.vec(w)==tuple(v)
 return ans,[[None]*len(K)if counts[i]==0 else p for i,p in enumerate(peak)]
def gate(f,tr):
 d=f.d;ep=tr.ep;E=ep.e;L=list(range(ep.N));R=topo(ep.parents,[-z[0]for z in E]);rt=[0]*ep.N
 for k,i in enumerate(R):rt[i]=k
 A,p=read(f,tr,L);B,q=read(f,tr,R);j0=terms(d.judge(word(ep.P)));w=f.H(*f.w[0])-f.H(*j0)
 def rr(z,sgn,kind):
  S=0 if kind!='GCR'else 1
  rd=lambda v:[(sgn*y[z],y[1]if S else 0)for y in v];mod=fit(d.n,E,L,R,rd(A),rd(B));return prices(d.n,rt,mod,E,d.B if S else 1,f.g if S else 1,kind)
 rows=rr(0,1,'GCR')
 # margins vs weaker tangent bound. Two separate maxima correspond to compulsory original event's before/after sides.
 score=[(w-r[3],w-r[4])for r in rows];cts=[]
 for k in range(len(K)):
  r2=rr(k+2,-1,'G');assert all(z[3]%500000==0 and z[4]%500000==0 for z in r2);cts.append([(-z[3]//500000,-z[4]//500000)for z in r2])
 return score,cts,[p,q]
def measure(d,U,T,wa=(),wb=(),sm=False):
 f=F(d,U,T,wa,wb);cat=[Track(d,U,T,s)for s in NAMES];tab=[gate(f,t)for t in cat];ks=sorted(cat[0].lab);tags=[0]*len(ks);layers={}
 for j in range(1,len(cat)):
  for i in range(j):
   ids=makepair(cat[i],cat[j])['tag'];co={};tags=[co.setdefault((g,ids[cat[i].lab[v]]),len(co))for g,v in zip(tags,ks)]
  if j not in(1,5):continue
  mem=[[]for _ in range(max(tags,default=-1)+1)]
  for k,g in zip(ks,tags):mem[g].append(k)
  lo=[[None]*len(K)for h in H];wi=[[None]*len(K)for h in H]
  for gi,g in enumerate(mem):
   lim=[[None]*len(K)for h in H];candidates=[]
   for t in range(j+1):
    es={cat[t].lab[k]for k in g};score,cts,_=tab[t];borders=[]
    for ih,h in enumerate(H):
     sides=[(e,s)for e in es for s in(0,1)if h is None or score[e][s]*h.denominator>f.den*h.numerator];borders.append(sides)
     if sides:
      points=[max(q[e][s]for e,s in sides)for q in cts]
      if t==0:lim[ih]=points
      elif lim[ih][0]is not None:lim[ih]=list(map(min,lim[ih],points))
     else:lim[ih]=[None]*len(K)
    candidates.append(borders)
   for ih in range(len(H)):
    if lim[ih][0]is None:continue
    for k,x in enumerate(lim[ih]):
     if lo[ih][k]is None or x>lo[ih][k]:
      lo[ih][k]=x;witness=[]
      for t,borders in enumerate(candidates):
       e,s=max(borders[ih],key=lambda u:tab[t][1][k][u[0]][u[1]])
       witness.append([e,s,str(tab[t][0][e][s]),str(tab[t][1][k][e][s])])
      wi[ih][k]=dict(group=gi,one_reversed_pair=list(divmod(g[0],d.n+1)),each_chart_named_event_side_and_margins=witness)
  up=[]
  for ih,hs in enumerate(H):
   row=[]
   for k in range(len(K)):
    ins=[s[ih][k]for _,_,pp in tab[:j+1]for s in pp]; val=None if None in ins else min(ins)
    a=lo[ih][k];assert a is None or (val is not None and a<=val),(j,hs,k,a,val)
    row.append(val)
   up.append(row)
  layers[str(j+1)]=dict(group_count=len(mem),lo=lo,up=up,gates=wi)
 rr=dict(U=sha(word(U)),T=sha(word(T)),n=d.n,N=cat[0].ep.N,metrics=K,thresholds=['all'if h is None else str(h)for h in H],unit_denominator_D=f.DEN,weak_score=f.w[1],weak_gain=f.g,tangent_den=str(f.den),known_counts=[len(f.known),len(f.A),len(f.B)],extra_words=[[sha(word(w))for w in l]for l in(wa,wb)],layers=layers)
 return(rr,cat,f)if sm else rr
