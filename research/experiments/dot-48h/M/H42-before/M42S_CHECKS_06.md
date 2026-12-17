# CHECKS 06 | source-preserving private CF2291A research record


## verify_T598_two_ended_debt.py

<!-- EXACT_SOURCE {"name":"verify_T598_two_ended_debt.py","bytes":7025,"sha256":"895177d86bd61b62f3908dda4478fe14c235195010b55a7ab06430da0d64e56b"} -->
~~~~python
"""Static sensitivity of already-given score-change receipts to all incident ends of their common runs. No route is generated."""
import sys,itertools,math,collections,statistics
import numpy as np
from fractions import Fraction as F
from verify_T596_fixed_exchange_debt import cached,original,graph,evaluate,single,sign_bounds
from verify_T591_protected_consensus import succ
def solve_base(base,fee):
 # first node ids are groups. For every group-set mask H, fee[H]=(savings,charge), exact nonnegative scaled integers.
 m=len(base);z=m+2*len(fee);s,t=z,z+1;b=[[]for _ in range(t+1)]
 D=sum(-v for v in base if v<0)+sum(c for _,c in fee.values());inf=1+D+sum(v for v in base if v>0)+sum(a for a,_ in fee.values())
 def add(u,v,c):
  if c:
   a=[v,len(b[v]),c];e=[u,len(b[u]),0];b[u].append(a);b[v].append(e)
 for i,d in enumerate(base):
  if d>0:add(s,i,d)
  if d<0:add(i,t,-d)
 for k1,(mask,(a,c))in enumerate(fee.items()):
  u=m+2*k1;v=u+1;add(s,u,a);add(v,t,c)
  for i in range(m):
   if (mask>>i)&1:
    if a:add(u,i,inf)
    if c:add(i,v,inf)
 flow=0
 while True:
  lev=[-1]*len(b);lev[s]=0;q=collections.deque([s])
  while q:
   u=q.popleft()
   for v,rv,c in b[u]:
    if c and lev[v]<0:lev[v]=lev[u]+1;q.append(v)
  if lev[t]<0:break
  ids=[0]*len(b)
  def aug(u,f):
   if u==t:return f
   while ids[u]<len(b[u]):
    e=b[u][ids[u]];v,rv,c=e
    if c and lev[v]==lev[u]+1:
     l=aug(v,min(f,c))
     if l:e[2]-=l;b[v][rv][2]+=l;return l
    ids[u]+=1
   return 0
  while (f:=aug(s,inf)):flow+=f
 X=sum(1<<i for i in range(m)if lev[i]<0);cut=deficit(base,fee,X)
 assert cut==D-flow;return cut,X
def deficit(base,fee,X):
 return -sum(v for i,v in enumerate(base)if X>>i&1)-sum(a for H,(a,c)in fee.items()if H&X)+sum(c for H,(a,c)in fee.items()if (X&H)==H)
def evaluate_pair(z,P,H,p0,p1,receipt=False):
 ar,rr,sp,sh=single(z,P,H,p0,p1);ip=[None]*len(sp);ih=[None]*len(sp)
 for u,(v,w)in enumerate(zip(sp,sh)):ip[v]=u;ih[w]=u
 ll={};n=len(P);m=len(ar);assert 0<m<62
 for v in range(n+1):
  u=v;p=[]
  while u not in ll and ip[u]==ih[u]:p.append(u);u=ip[u]
  if u not in ll:
   assert rr[ip[u]]==rr[ih[u]];ll[u]=rr[ip[u]]
  for i in [v]+p:ll[i]=ll[u]
 DD=10**24;B=z[2];scale=DD*500000*B;lam=sorted(f/(p1[1]-p0[1])for f in sign_bounds(p1[1],0,0,p0[1],0,0,1,6)) if p1[1]!=p0[1] else [F(1,p0[1])]*2
 L,R=math.floor(DD*lam[0]),math.ceil(DD*lam[1]);base=[[],[]]
 for a in ar:
  lower,upper=sorted(s0*a[1]for s0 in(L,R));fixed=a[2]*DD*B
  base[0].append(lower*500000*B-fixed);base[1].append(upper*500000*B-fixed)
 i,j=np.triu_indices(n,1);pos=dict(zip(H,range(n)));v=np.array([pos[k]for k in P]);f=v[i]>v[j];i,j=i[f],j[f];ix=np.array([z[0][p-1]for p in P]);o,pp=z[3:5];u,v=ix[i],ix[j];delta=o[v]*pp[u]-o[u]*pp[v]
 r=np.array([1<<rr[v]for v in P],np.int64);l=np.array([1<<ll[v]for v in P],np.int64);result=[]
 for which,ms in enumerate([r,l,r|l]):
  ed,inv=np.unique(ms[i]|ms[j],return_inverse=True);neg=np.zeros(len(ed),dtype=np.int64);positive=np.zeros(len(ed),dtype=np.int64);np.add.at(neg,inv,np.maximum(0,-delta));np.add.at(positive,inv,np.maximum(0,delta));fee={int(h):(int(x)*DD*500000,int(y)*DD*500000)for h,x,y in zip(ed,neg,positive)if x or y}
  low,X=solve_base(base[1],fee);upper,Y=solve_base(base[0],fee);assert low<=upper and (low>0)==(upper>0)
  if m<=8:assert low==max(deficit(base[1],fee,mask)for mask in range(1<<m))
  single_wit=sum(deficit(base[1],fee,1<<i)>0 for i in range(m))
  result.append((F(low,scale),F(upper,scale),X.bit_count(),X,single_wit,tuple(a[6][0]for i,a in enumerate(ar)if X>>i&1)))
 assert result[2][0]<=min(result[0][1],result[1][1])
 if receipt:return result,base,fee,scale,ar
 return result,(len(set(rr[v]for v in P)),sum(rr[v]!=ll[v]for v in P),n)
def run(T,D):
 all0=[];adj=[];pa=[];by=collections.defaultdict(list)
 for k,raw in sorted(D.items()):
  ts=[x for x in T if x['case']==k];n=len(ts[0]['root']);z=graph(k[5:-len(str(n))],n);assert z[-1]==ts[0]['input']
  ev={tuple(w):evaluate(z,w)for w in raw};W=sorted(ev,key=lambda w:ev[w][-1],reverse=True)
  for i,H in enumerate(W):
   for j,P in enumerate(W[i+1:],i+1):
    qq,desc=evaluate_pair(z,P,H,ev[P],ev[H]);r=k,i+1,j+1,qq,desc;all0.append(r);by[k].append(r)
    if i+1==j:adj.append(r)
    for t in ts:
     if tuple(t['root'])==P and tuple(t['target'])==H:pa.append((t['tag'],r))
 def show(A):
  states=collections.Counter(tuple(int(row[0]>0)for row in r[3])for r in A)
  print('N/signatures tail,head,both',len(A),dict(sorted(states.items())), 'both-end robust single/coalitional-only',sum(bool(r[3][2][4])for r in A),sum(r[3][2][0]>0 and r[3][2][4]==0 for r in A),'median D★ both',float(statistics.median(r[3][2][0]for r in A)))
  return states
 show(all0);show(adj);show([r for t,r in pa])
 for t,r in pa:print('preplanned',t,r[0],r[4],[(round(float(v[0]),9),v[4],v[5])for v in r[3]])
 for k,m in sorted(by.items()):print('graph',k,len(m),sum(r[3][2][0]>0 for r in m))
 print('max n-endpoint dependence relaxed/strict pairs',max(float(r[3][2][1]-r[3][2][0])for r in all0),sum(bool(r[4][1])for r in all0), 'among any robust examples (median affected labels)',statistics.median(r[4][1]for r in all0 if r[3][2][0]))
 return all0,adj,pa

def strong_witness(T):
 tt=next(u for u in T if u['case']=='dev3-cluster470'and u['tag']=='T43_2');z=graph('cluster',470);assert z[-1]==tt['input']
 P,H=tuple(tt['root']),tuple(tt['target']);p0,p1=evaluate(z,P),evaluate(z,H)
 r,base,fee,S,ar=evaluate_pair(z,P,H,p0,p1,True);m=len(ar);N=1<<m
 assert m==14 and len(fee)==50
 sa=[0]*N;ch=[0]*N;bb=[0]*N;ba=[0]*N
 for h,(a,c)in fee.items():sa[h]+=a;ch[h]+=c
 total=sum(sa)
 # Two separate inclusive subset sums, no network or max-flow in this direct pass.
 for i in range(m):
  for j in range(N):
   if j>>i&1:sa[j]+=sa[j^(1<<i)];ch[j]+=ch[j^(1<<i)]
 for j in range(1,N):
  low=j&-j;i=low.bit_length()-1;ba[j]=ba[j^low]+base[1][i];bb[j]=bb[j^low]+base[0][i]
 lo=[-ba[j]-total+sa[N-1-j]+ch[j]for j in range(N)];hi=[-bb[j]-total+sa[N-1-j]+ch[j]for j in range(N)]
 assert all((x>0)==(y>0)for x,y in zip(lo,hi))
 positive=[i for i in range(N)if lo[i]>0];masks=collections.Counter(i.bit_count()for i in positive)
 assert dict(masks)=={10:1,11:3,12:3,13:1} and max(lo)==r[-1][0]*S
 j=next(i for i in positive if i.bit_count()==10);assert j==6847 and max(range(N),key=lo.__getitem__)==8127
 print('cluster actual preplanned first',p0[-1],p1[-1],'; exact counts of strictly certified coalitions for every size',sorted(masks.items()),'; single 10-group loss bracket',float(F(lo[j],S)),float(F(hi[j],S)),'; strong 13 deficit',float(r[-1][0]))
def validate(T,D):
 a,b,p=run(T,D);assert (len(a),sum(r[3][2][0]>0 for r in a),sum(r[3][2][4]>0 for r in a))==(244,136,105)
 assert (len(b),sum(r[3][2][0]>0 for r in b),sum(r[3][2][4]>0 for r in b))==(48,24,21)
 assert (len(p),sum(r[3][2][0]>0 for _,r in p),sum(r[3][2][4]>0 for _,r in p))==(12,5,4)
 assert next(r for t,r in p if t=='T43_2'and r[0]=='dev3-mix500')[3][2][1]==0
 strong_witness(T)
if __name__=='__main__':validate(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T599_full_macroscopic_curve.py

<!-- EXACT_SOURCE {"name":"verify_T599_full_macroscopic_curve.py","bytes":2923,"sha256":"c9c8f85de03904b8ee05a612271669000d9d39c95a274e538737dba767ae1f7f"} -->
~~~~python
"""Pure continuum mask statistic. No contest words or store. Rational enclosures for analytic coefficients, logarithms and the final value."""
from fractions import Fraction as Q
import math
def pair(x):return (Q(x),Q(x))
def add(X,Y):return X[0]+Y[0],X[1]+Y[1]
def mul(X,Y):
 z=[a*b for a in X for b in Y];return min(z),max(z)
def scale(X,f):return mul(X,pair(f))
def div(X,Y):
 assert not(Y[0]<=0<=Y[1]);return mul(X,(1/Y[1],1/Y[0]))
def logunit(y,K=72):
 x=(y-1)/(y+1);assert 0<=x<=Q(1,3)
 q=2*sum((x**(2*k+1)/(2*k+1)for k in range(K)),Q(0));r=2*x**(2*K+1)/((2*K+1)*(1-x*x));return q,q+r
def logpos(y):
 k=0
 while y>=2:y/=2;k+=1
 return add(logunit(y),scale(logunit(Q(2)),k))
def state(d,K=77):
 a=(1-d)/2;b=(1+d)/2;q=Q(1);A=Q(1);Z=Q(0)
 for j in range(1,K+1):
  k=2*j-2;q*=((k*(k-1)*d*d-d)/((k+1)*(k+2)));A+=q;Z+=2*j*q
 r=d*d+d/2;e0=abs(q)*r/(1-r);e1=2*abs(q)*(K*r/(1-r)+r/(1-r)**2)
 V=(A-e0,A+e0);F=(Z-e1,Z+e1);P=div(scale(add(scale(V,d),scale(F,1-d)),3*b),add(V,scale(F,-2)))
 log=logpos(a/d);inv=add(pair(1),scale(mul(P,log),1/(3*b*b)));rho=div(P,inv);assert rho[0]>0 and rho[1]-rho[0]<Q(1,10**45)
 return rho,P,(A,Z,q)
def poly():
 K=7
 zero=lambda:[Q(0)]*K
 def plus(x,y):return [a+b for a,b in zip(x,y)]
 def scal(x,q):return [q*a for a in x]
 def shift(x,k):return ([Q(0)]*k+x)[:K]
 def divide(n,den):
  out=zero()
  for i in range(K):out[i]=(n[i]-sum(out[j]*den[i-j]for j in range(i)))/den[0]
  return out
 h=zero();h[0]=1;A=h.copy();f=zero()
 for j in range(1,K):
  k=2*j-2;h=scal(plus(scal(shift(h,2),k*(k-1)),scal(shift(h,1),-1)),Q(1,(k+2)*(k+1)));A=plus(A,h);f=plus(f,scal(h,2*j))
 n=plus(shift(A,1),plus(f,scal(shift(f,1),-1)));n=scal(plus(n,shift(n,1)),Q(3,2));p=divide(n,plus(A,scal(f,-2)))
 assert p[:6]==[0,0,1,-Q(6,5),Q(41,21),-Q(3568,945)];print('analytic prefactor coefficients',p[:6])
def run():
 poly()
 for m in (3,5,7,9):
  d=Q(1,m*(m+1));a=(1-d)/2;b=1-a;rho,P,(A,F,last)=state(d);assert last==0;B=-2*F/d;C=b*(A/d+B)/(A-a*B)
  print('polynomial m, a, rational numerator and denominator term, rho',m,a,3*b*b,C,round(float(rho[0]),13))
 for d in (Q(1,4),Q(1,6),Q(1,8),Q(1,12),Q(1,32),Q(1,100),Q(1,1000),Q(1,10000)):
  rho,_,_=state(d);d0=float(d);L=math.log(1/(2*d0));approx=d0*d0-1.2*d0**3+(41/21-4*L/3)*d0**4+(-2308/945+88*L/15)*d0**5
  print('d, rho, expansion5, abs error',d,format(float(rho[0]),'.15g'),format(approx,'.15g'),format(abs(float(rho[0])-approx),'.3g'))
 # Independent T581 finite integer certificate; not used to fit or derive the limiting formula.
 from verify_T581_all_window_fee_projection import interval
 for d,n1,n2 in ((Q(1,4),96,384),(Q(1,6),120,480),(Q(1,8),128,384)):
  a=(1-d)/2;t=state(d)[0][0];vals=[]
  for n in (n1,n2):
   w=a*n;assert w.denominator==1;l,h=interval(n,int(w));vals.append((l+h)/2)
  assert abs(vals[1]-t)<abs(vals[0]-t);print('finite sizes vs continuum',a,n1,n2,*[round(float(x),12)for x in vals],round(float(t),12))
if __name__=='__main__':run()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T600_reference_sensitivity.py

<!-- EXACT_SOURCE {"name":"verify_T600_reference_sensitivity.py","bytes":3708,"sha256":"910878b006b541990d4af03c26487194e1966acddc6c3bcbbc44b6778571c787"} -->
~~~~python
"""Compare only already-recorded raw R words and their compartmental ledgers, no experiment rerun."""
import csv,collections,hashlib,io,contextlib,sys
from fractions import Fraction as F
from verify_T598_two_ended_debt import cached,original,graph,evaluate,evaluate_pair,run
FINALS=[["dev3-blocky480","T43_2",9,"74f3fb8b2529869a9f572254f7e44f07c1fea22228318f6d8e8d1ee856351ea8"],["dev3-blocky480","T43_8",5,"fb40751162db428ec7e7c05f7bcb444967b20fbf9479704413c2bbd140125eef"],["dev3-chains8480","T43_8",6,"665f4cd04ee88b5edff517ccbce6040503a47b4b52d37d0c7ba78c0d55e69d8f"],["dev3-cluster470","T43_2",10,"d77db494cad5a0bc3ea1be8c5278ea14392bde19140356cff53f0ad599a2d7ac"],["dev3-cluster470","T43_8",10,"83335fe9a1a9b1465425318de9214d17e5509dc5da79dca1110a81aa85c81c3a"],["dev3-dense480","T43_2",1,"6f04e17b949b7a948fcbae64631d9dbdb5edfff194620cc294051f25aa7dbae1"],["dev3-free400","T43_2",1,"30780a8ac984af92a251d10d7fa92de8d0d251972da7b9ab9ea82ccf2bde9d3a"],["dev3-free400","T43_8",2,"44376e51641c8c97c14fac4fba7e05e47f011cfc389b1b107e97dc67385d561d"],["dev3-gain500","T43_8",17,"f9e47ddfb0a8953f1426949fb752f937bb0e341bdc07f1a96c8e7442ab75a712"],["dev3-mix500","T43_2",5,"1883681bb28d6d9c1a4fdbf8284bf49abe3bf04c85e8d7a29870125d85252b68"],["dev3-mix500","T43_8",5,"9e5d5d8816988412d5eaae352df39784acc232a58a8148e4ecad0a39d45cd3e4"],["dev3-window465","T43_2",1,"aa866df56ed4fb1d389c4a784ef3afbc493e224330917361122c5a85795276e3"]]
def key(w):return hashlib.sha256((' '.join(map(str,w))+'\n').encode()).hexdigest()
def main(T,D):
 with contextlib.redirect_stdout(io.StringIO()):rows,adj,initial=run(T,D)
 grp=collections.defaultdict(list);W={};Z={}
 for g,i,j,controls,_ in rows:grp[g,i].append((j,controls[2][0],controls[2][1]))
 def freqs(minparents):
  pool=[r for r in grp.values()if len(r)>=minparents];all1=sum(all(w[1]>0 for w in r)for r in pool);none=sum(all(w[2]==0 for w in r)for r in pool)
  return len(pool),all1,len(pool)-all1-none,none
 assert [freqs(i)for i in (1,2,3,5,8)]==[(48,11,26,11),(40,8,26,6),(34,6,25,3),(23,4,19,0),(12,1,11,0)]
 print('minimum weaker count: targets, every weaker origin obliges net loss / some / none',[(v,freqs(v))for v in (1,2,3,5,8)])
 for k,v in sorted(D.items()):
  n=len(v[0]);z=graph(k[5:-len(str(n))],n);assert z[-1]==next(t['input']for t in T if t['case']==k);Z[k]=z;w=sorted(v,key=lambda p:evaluate(z,p)[-1],reverse=True);W[k]=w
  q=grp[k,1];print('graph champion origins',k,len(q),sum(b>0 for _,b,_ in q),float(min(x[1]for x in q)))
 data={}
 for k,t,events,sha in FINALS:
  z=Z[k];t0=next(u for u in T if u['case']==k and u['tag']==t);P,A=tuple(t0['root']),tuple(t0['target']);H=next(w for w in W[k] if key(w)==sha)
  def value(a,b):
   if a==b:return F(0),F(0)
   i,j=W[k].index(b)+1,W[k].index(a)+1;assert i<j
   return next(d for l,*v in grp[k,i]if l==j for d in [tuple(v)])
  L=[value(a,b)for a,b in [(P,A),(A,H),(P,H)]];data[k,t]=L;print('trajectory',k,t,events,[round(evaluate(z,w)[-1],9)for w in(P,A,H)],'D(minimal inevitable loss) bracket mid',*[round(float((a+b)/2),12)for a,b in L])
 k='dev3-cluster470';p=data[k,'T43_2'];assert p[0][0]>F(1933,10**7)and p[1][0]>F(32,10**5)and p[2][1]==0
 for t in ('T43_2','T43_8'):
  p=data['dev3-mix500',t];assert p[0][1]==p[1][1]==0 and p[2][0]>0
 assert sum((q[2][0]>q[0][1]+q[1][1])for q in data.values())==2 and sum(q[2][1]<q[0][0]+q[1][0] for q in data.values())==6
if __name__=='__main__':
 if sys.argv[1]=='--cache':main(*cached(sys.argv[2]))
 else:
  with open(sys.argv[2],encoding='utf-8-sig')as f:rec=[[r['case'],r['version'],int(r['events']),key(tuple(map(int,r['order'].split())))]for r in csv.DictReader(f) if int(r['events'])>0]
  assert sorted(rec)==sorted(FINALS);main(*original(sys.argv[1:]))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T601_independent_fractional_receipt.py

<!-- EXACT_SOURCE {"name":"verify_T601_independent_fractional_receipt.py","bytes":4618,"sha256":"c09cd9427cebc0c863c50307b8ebab6c2dcba9bcd95a503383f06e09d026287d"} -->
~~~~python
"""A second implementation for ONE fixed R root/first, no max-flow, no log evaluation, no new permutation. 
The graph reconstruction and known words are the only shared inputs to T598; cut groups/blocks/bills/ranking checked anew."""
import sys,json,collections
from fractions import Fraction as F
from verify_T565_long_endpoints import graph
from verify_T591_protected_consensus import cached
def audit(T):
 t=next(r for r in T if r['case']=='dev3-cluster470'and r['tag']=='T43_2');P,H=[(0,)+tuple(t[k])for k in('root','target')];n=len(P)-1;Z=graph('cluster',n);assert Z[-1]==t['input'];ix,L,B,O,p,q,Q,S,R,W,dag,sha=Z
 gP=dict(zip(P,P[1:]+P[:1]));gH=dict(zip(H,H[1:]+H[:1]));change=[u for u in P if gP[u]!=gH[u]];C=collections.defaultdict(set)
 for u in change:
  for v in(gP[u],gH[u]):C[(0,u)].add((1,v));C[(1,v)].add((0,u))
 assert all(len(o)==2 for o in C.values());seen=set();cc=[]
 for v in C:
  if v in seen:continue
  st=[v];part={v}
  while st:
   a=st.pop()
   for j in C[a]-part:part.add(j);st.append(j)
  seen|=part;cc.append(part)
 cc.sort(key=lambda z:min(v for k,v in z if k==0));m=len(cc);group={u:j for j,s in enumerate(cc)for u in s};assert m==14
 ppos=dict(zip(P,range(n+1)));hpos=dict(zip(H,range(n+1)));pieces=[]
 for u in change:
  block=[gP[u]]
  while block[-1]not in change:block.append(gP[block[-1]])
  left,right=group[1,block[0]],group[0,block[-1]];mask=(1<<left)|(1<<right)
  if 0 in block:
   i=block.index(0);bs=[block[:i],block[i+1:]]
  else:bs=[block]
  for b in bs:
   if b:
    i,j=ppos[b[0]],hpos[b[0]];assert tuple(b)==P[i:i+len(b)]==H[j:j+len(b)];pieces.append((i,j,b,mask))
 pieces.sort();assert [v for _,_,b,_ in pieces for v in b]==list(P[1:])
 ds=[0]*m;de=[0]*m;ip={v:u for u,v in gP.items()};ih={v:u for u,v in gH.items()}
 def val(A,u,v):return int(A[ix[u-1],ix[v-1]])if u and v else 0
 for k,v in C:
  if k!=1:continue
  j=group[k,v];ds[j]+=val(S,ih[v],v)-val(S,ip[v],v);de[j]+=val(R,ih[v],v)-val(R,ip[v],v)
 def scoreword(P0):
  t0=int(Q.sum());c=0;e=0;out=L
  for v in P0[1:]:
   j=ix[v-1];c+=out*int(p[j])+int(O[j])*int(q[j]);out+=int(O[j])
  for u,v in zip(P0,P0[1:]):t0+=val(S,u,v);e+=val(R,u,v)
  return t0,c,e
 T0,C0,R0=scoreword(P);T1,C1,R1=scoreword(H);assert sum(ds)==T1-T0 and sum(de)==R1-R0
 # Reversed physical pieces; sum each actual pair's positive/negative invoice separately rather than netting the piece.
 E=collections.defaultdict(lambda:[0,0]);o={v:int(O[ix[v-1]])for v in P[1:]};pr={v:int(p[ix[v-1]])for v in P[1:]};cross=0
 for a,(_,j,V,A)in enumerate(pieces):
  for _,k,U,AA in pieces[a+1:]:
   if j<k:continue
   acc=E[A|AA]
   for x in V:
    for y in U:
     v=o[y]*pr[x]-o[x]*pr[y];acc[0]+=max(-v,0);acc[1]+=max(v,0);cross+=1
 assert sum(c-s for s,c in E.values())==C1-C0
 theta=(min(F(1),F(T0,T1)),max(F(1),F(T0,T1)));info={};prices=[];wide=[];mid=(theta[0]+theta[1])/2;den=500000*B*T0
 for X in range(1<<m):
  g=sum(ds[j]for j in range(m)if X>>j&1);e=sum(de[j]for j in range(m)if X>>j&1);cost=sum(c for M,(s,c)in E.items()if M&X==M)-sum(s for M,(s,c)in E.items()if M&X)
  a=(e*B+500000*cost)*T0;b=g*500000*B;left,right=sorted(a-v*b for v in theta);info[X]=left/den,right/den
  if (left>0)!=(right>0):wide.append(X)
  if b:prices.append((F(a,b),X,b))
 lo=max((p for p in prices if p[0]<mid),default=(None,None,None));hi=min((p for p in prices if p[0]>mid),default=(None,None,None))
 positives=[i for i,(l,h)in info.items()if l>0]
 print('actual T,C,R per word', (T0,C0,R0),(T1,C1,R1),'B',B,'changed tails/pieces/changed task orders/bill domains',len(change),len(pieces),cross,len(E))
 print('mean-value theta elementary interval',*[float(x)for x in theta],'ambiguous sets',wide,'certified positive sizes',dict(collections.Counter(i.bit_count()for i in positives)))
 print('open weight interval covering this partition of all 16384 signs',lo[0],float(lo[0]),'at coalition size',lo[1].bit_count(),hi[0],float(hi[0]),'at coalition size',hi[1].bit_count())
 for X in (6847,8127):print('log-free rational bracket witness',X,float(info[X][0]),float(info[X][1]))
 assert not wide and dict(collections.Counter(i.bit_count()for i in positives))=={10:1,11:3,12:3,13:1}
 assert (len(change),len(pieces),cross,len(E))==(124,124,2699,50) and (T0,C0,R0,T1,C1,R1,B)==(60976287,12448321446100,80824,60939432,12469088392413,79767,15557150383800)
 assert lo[0]<theta[0]<=theta[1]<hi[0]and info[6847][0]>F(5887,10**8)and info[8127][0]>F(19298,10**8)
 return info,wide,theta,lo,hi
if __name__=='__main__':
 if sys.argv[1]=='--cache':T,_=cached(sys.argv[2])
 else:
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(l)for l in f if l.strip()]
 audit(T)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T602_sharp_coalition_order.py

<!-- EXACT_SOURCE {"name":"verify_T602_sharp_coalition_order.py","bytes":3448,"sha256":"01f44abe2dc914d62f561f8df943c61fd62c559a6dbbf1cdddfca58801252cdf"} -->
~~~~python
"""Explicit legal words only; no solver and no new search. 
Verifies that the minimal loss-witness coalition is ALL BUT ONE of the changed-seam components, up to k=124/n=499."""
from fractions import Fraction as F
from collections import defaultdict
import itertools
def make(k):
 assert 2<=k<=124
 block=lambda i:tuple(4*(i-1)+j for j in (1,2,3,4))
 v,x,y=4*k+1,4*k+2,4*k+3
 P=tuple(z for i in range(1,k+1)for z in block(i))+(v,x,y)
 H=tuple(z for i in list(range(2,k+1))+[1] for z in [block(i)[j]for j in(0,2,1,3)])+(v,y,x)
 risk={(x,y):2,(block(1)[3],v):2}
 for i in range(1,k+1):l,a,b,r=block(i);risk[l,b]=(k-1 if i==1 else 30 if i==2 else 31)
 def value(w):
  c=len(w)+4+sum(len(w)-j-1 for j,t in enumerate(w)if t<=4);e=sum(risk.get((p,q),0)for p,q in zip(w,w[1:]));return c,e
 p0,p1=value(P),value(H);n=len(P);assert p0==(5*n-6,2) and p1==(n+22,32*(k-1)+1)
 assert F(p0[0]-p1[0],250000)+F(p0[1]-p1[1],500000)==F(1,500000)
 assert max(risk.values())<=1000 and max(p0[0],p1[0])<250000
 gp=dict(zip((0,)+P,P+(0,)));gh=dict(zip((0,)+H,H+(0,))); ip={u:v for v,u in gp.items()};ih={u:v for v,u in gh.items()};G={}
 core=set(range(k+1));sponsor=k+1;cuts={u for u in gp if gp[u]!=gh[u]}
 for i in range(1,k+1):
  l,a,b,r=block(i)
  for u in (l,a,b):G[u]=i
 for u in (0,block(1)[3],block(k)[3]):G[u]=0
 for u in (v,x,y):G[u]=sponsor
 assert set(G)==cuts
 for i in range(k+2):
  tails={u for u in G if G[u]==i};u=min(tails);cycle=[]
  while u not in cycle:cycle.append(u);u=ip[gh[u]]
  assert len(cycle)==3 and u==cycle[0]and set(cycle)==tails
 own={}
 for u in gp:
  t=u
  while t not in G:t=gp[t]
  h=u
  while ih[h]==ip[h]:h=ip[h]
  assert G[ih[h]]==G[ip[h]];own[u]={G[ip[h]],G[t]}
 rank={u:i for i,u in enumerate(H)};es=defaultdict(int);alloc={i:0 for i in range(k+2)};fund={}
 # Only cross-gadget1 pairs have nonzero reordering bill; independently check all actual inverted physical pairs.
 for ia,a in enumerate(P):
  for b in P[ia+1:]:
   if rank[a]<rank[b]:continue
   saved=int(a<=4)-int(b<=4)
   if not saved:continue
   assert saved==1 and a<=4<b<=4*k;i=(b-1)//4+1;dom=frozenset(own[a]|own[b]);assert i in dom and dom<=core
   es[dom]+=2
   if a==block(1)[1]and b==block(i)[1]:
    assert {1,i}<=dom;given={1:1,i:1};fund[a,b]=set(given)
   elif a==block(1)[3]and b==block(2)[1]:
    assert {0,2}<=dom;given={0:1,2:1};fund[a,b]=set(given)
   else:given={i:2}
   for h,q in given.items():alloc[h]+=q
 assert len(fund)==k and {frozenset(e)for e in fund.values()}=={frozenset((1,i))for i in range(2,k+1)}|{frozenset((0,2))}
 assert sum(es.values())==32*(k-1)and alloc[0]==1 and alloc[1]==k-1 and alloc[2]==30 and all(alloc[i]==31 for i in range(3,k+1))
 # sum actual old -> new local adjacency is entirely risk; 1 account unit is 1/500000 log.
 base=[0]*(k+2)
 for u in cuts:base[G[u]]+=risk.get((u,gp[u]),0)-risk.get((u,gh[u]),0)
 assert [v+alloc[i]for i,v in enumerate(base)]==[-1]+[0]*k+[2]
 def deficit(X):return -sum(base[i]for i in X)-sum(v for mask,v in es.items()if mask&X)
 assert deficit(core)==1 and deficit(core|{sponsor})==-1
 if k<=8:
  W=[]
  for X in itertools.chain.from_iterable(itertools.combinations(range(k+2),r)for r in range(k+3)):
   if deficit(set(X))>0:W.append((frozenset(X),deficit(set(X))))
  assert W==[(frozenset(core),1)]
 return n,len(G),p0,p1,len(es),len(fund)
if __name__=='__main__':
 for k in (2,3,4,5,7,8,12,24,60,124):print('k,n,changed tails, raw fees/risks, invoice domains,witness-tree size',k,make(k))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T603_material_margin.py

<!-- EXACT_SOURCE {"name":"verify_T603_material_margin.py","bytes":3492,"sha256":"db72c997a3a40762d26139644cfbb06760e8929877ee881a002370f30830a3c7"} -->
~~~~python
"""Reproducible second static construction. The sparse dictionaries denote full legal decimal input matrices. No search/solver/submission."""
from fractions import Fraction as F
import math,itertools
from collections import defaultdict
def material(k):
 assert 2<=k<=124;t=80;cap=3125
 x=lambda i,j:4*(i-1)+j
 v,d,e=4*k+1,4*k+2,4*k+3;n=e
 P=sum(([x(i,s)for s in (1,2,3,4)]for i in range(1,k+1)),[])+[v,d,e]
 H=sum(([x(i,s)for s in (1,3,2,4)]for i in list(range(2,k+1))+[1]),[])+[v,e,d]
 gp=dict(zip([0]+P,P+[0]));gh=dict(zip([0]+H,H+[0]));ip={d:u for u,d in gp.items()};ih={d:u for u,d in gh.items()};G={0:0,x(k,4):0,x(1,4):0,v:k+1,d:k+1,e:k+1}
 for i in range(1,k+1):
  for j in (1,2,3):G[x(i,j)]=i
 assert set(G)=={u for u in gp if gp[u]!=gh[u]}
 for i in range(k+2):
  K={u for u in G if G[u]==i};w=min(K);rr=[]
  while w not in rr:rr.append(w);w=ip[gh[w]]
  assert w==rr[0]and set(rr)==K and len(rr)==3
 owners={}
 for w in gp:
  l=r=w
  while r not in G:r=gp[r]
  while ip[l]==ih[l]:l=ip[l]
  assert G[ip[l]]==G[ih[l]];owners[w]={G[r],G[ip[l]]}
 credits=defaultdict(int);units=defaultdict(int);tree=[];hh={j:i for i,j in enumerate(H)}
 for a in P[:4]:
  for b in P[4:4*k]:
   assert hh[b]<hh[a];i=(b-1)//4+1;mask=frozenset(owners[a]|owners[b]);assert i in mask and max(mask)<=k
   credits[mask]+=2*t
   if (a,b)==(x(1,2),x(2,2)):ends=(1,2)
   elif (a,b)==(x(1,4),x(2,2)):ends=(0,2)
   elif a==x(1,2) and b==x(i,4) and 2<=i<k:ends=(i,i+1)
   else:ends=None
   if ends:
    assert set(ends)<=mask;tree.append(ends)
    for z in ends:units[z]+=t
   else:units[i]+=2*t
 assert set(tree)=={(1,2),(0,2)}|{(i,i+1)for i in range(2,k)} and len(tree)==k
 assert units[0]==units[1]==t and units[2]==(30 if k==2 else 29)*t
 if k>=3:assert units[k]==33*t and all(units[i]==32*t for i in range(3,k))
 R={(v,d):1000,(d,e):1000,(x(1,4),v):2*t};old_lost={(v,d),(d,e)}
 for i in range(1,k+1):
  bill=units[i]
  for a,b in ((1,3),(3,2),(2,4)):
   z=min(1000,bill);bill-=z;R[x(i,a),x(i,b)]=z
  assert bill==0
 assert min(R.values())>=0 and max(R.values())<=1000
 def score(w):
  C=0;L=1;Q=0;E=0
  for u in w:C+=L+int(u<=4);L+=int(u<=4)
  for a,b in zip(w,w[1:]):Q+=0 if (a,b)in old_lost else 100;E+=R.get((a,b),0)
  assert C<=cap
  return C,Q,E,100*Q/(100*(n-1))*math.exp(-C/cap-E/500000)
 p,h=score(P),score(H);assert p[:3]==(5*n-6,100*(n-3),2000) and h[:3]==(n+22,100*(n-1),(32*(k-1)+1)*t)
 for i in range(k+1):
  rr=units[i]+sum(R.get((u,gp[u]),0)-R.get((u,gh[u]),0)for u in G if G[u]==i)
  assert rr==(-t if i==0 else 0)
  # All core edge groups have zero gain change, including the dummy-start seam.
  s0=lambda u,v:(100 if u and v and (u,v)not in old_lost else 0)
  assert sum(s0(u,gh[u])-s0(u,gp[u])for u in G if G[u]==i)==0
 # In integer fee/risk units any core subset except the full set has no positive deficit, confirm all small k independently.
 if k<=8:
  for bits in range(1<<(k+1)):
   J={i for i in range(k+1)if bits>>i&1};a=-sum(units[i]+(t if i==0 else 0)for i in J)
   mx=a+sum(c for g,c in credits.items()if g&J);assert (mx<0)==(len(J)==k+1)
 donor_only=score(P[:-2]+[e,d]);assert donor_only[-1]>h[-1] and donor_only[0]==p[0]and donor_only[1]==h[1]and donor_only[2]==0
 assert F(h[0]-donor_only[0],cap)+F(h[2]-donor_only[2],500000)==F(t,500000)
 assert h[-1]>p[-1]and F(1,cap)==F(2*t,500000)
 return p,h,len(tree)
if __name__=='__main__':
 for k in (2,5,8,17,60,124):
  p,h,l=material(k);print(k,4*k+3,p,h,'raw gap',h[-1]-p[-1],'required core group size',k+1,'checked transfer edges',l)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T604_sharp_500.py

<!-- EXACT_SOURCE {"name":"verify_T604_sharp_500.py","bytes":5501,"sha256":"0da8efbe1e297ee6b2d043b132cdb49f77efb141104d4bc8881a35595e996cff"} -->
~~~~python
"""Static extremal example at the contest maximum n=500. Direct fixed paths, no optimization routine."""
from collections import defaultdict,Counter
from fractions import Fraction as F
import math,itertools
def audit(m,pad=0):
 assert m%2==0 and 2<=m<=250 and pad in (0,1,2);N=2*m;s=m-1;core=set(range(s));t=250 if m>=4 else 100;B=500000//(2*t);designated=1 if m>=4 else 0
 assert math.gcd(m+1,N)==1
 p0={u:(u+1)%N for u in range(N)};h0={u:(u+m+1)%N for u in range(N)}
 def walk(suc):
  w=[];u=suc[0]
  while u!=0:
   assert u not in w;w.append(u);u=suc[u]
  assert len(w)==N-1
  return w+list(range(N,N+pad))
 P,H=walk(p0),walk(h0);n=len(P);assert P==list(range(1,n+1));assert H.index(1)==m
 gp=dict(zip([0]+P,P+[0]));gh=dict(zip([0]+H,H+[0]));ip={v:u for u,v in gp.items()};ih={v:u for u,v in gh.items()}
 cuts={u for u in gp if gp[u]!=gh[u]};assert cuts==set(range(N))
 for u in cuts:assert ip[gh[u]]==(u+m)%N
 def own(u):
  a=b=u
  while a not in cuts:a=gp[a]
  while ip[b]==ih[b]:b=ip[b]
  assert ip[b]%m==ih[b]%m;return {a%m,ip[b]%m}
 for u in range(1,N):assert own(u)=={u%m,(u-1)%m}
 assert H[:m]==[(j*(m+1))%N for j in range(1,m+1)]
 credit=defaultdict(int);money=defaultdict(int);tree=[]
 for j,u in enumerate(H[:m],1):
  # All true nonzero bills involve task 1, P puts it first. Below is every one of H's m tasks before it.
  mask=frozenset(own(1)|own(u));assert u%m==j%m and {j%m,(j-1)%m}<=mask
  money[mask]+=2*t
  if j<=m-2:credit[j-1]+=t;credit[j]+=t;tree.append((j-1,j))
  else:credit[m-2 if j==m-1 else 0]+=2*t
 assert set(tree)=={(j-1,j)for j in range(1,m-1)} and sum(money.values())==2*t*m
 assert (m==2 and credit[0]==4*t)or(credit[0]==credit[m-2]==3*t and all(credit[i]==2*t for i in range(1,m-2)))
 risk={(s,m):1000};missing=(s,m)
 for i in core:
  a=m if i==0 else i;assert a and gh[a]and gp[a]!=gh[a]
  risk[a,gh[a]]=credit[i]+(t if i==designated else 0)
 assert max(risk.values())<=1000
 def score(w):
  g=0;e=0;C=n+1+n-(w.index(1)+1)
  for a,b in zip(w,w[1:]):g+=0 if (a,b)==missing else 100;e+=risk.get((a,b),0)
  assert C<=B
  return C,g,e,100*g/(100*(n-1))*math.exp(-C/B-e/500000)
 q,r=score(P),score(H);assert q[:3]==(2*n,100*(n-2),1000) and r[:3]==(2*n-m,100*(n-1),2*t*m+t)
 assert r[-1]>q[-1]and F(1,B)==F(2*t,500000)and F(q[0]-r[0],B)+F(q[2]-r[2],500000)==F(1000-t,500000)
 oldnew=[sum(risk.get((u,gp[u]),0)-risk.get((u,gh[u]),0)for u in cuts if u%m==i)for i in range(m)]
 for i in core:assert oldnew[i]+credit[i]==(-t if i==designated else 0)
 # For each proper subset, the spanning path can move its single t deficit to any absent core vertex. Exhaust all subsets when small.
 if m<=14:
  lose=[]
  for bits in range(1<<m):
   X={i for i in range(m)if bits>>i&1};v=sum(oldnew[i]for i in X)+sum(z for mask,z in money.items()if mask&X)
   # Sponsor also receives strictly positive QUALITY gain, while no gain changes belong to core.
   if v<0:lose.append(frozenset(X))
  assert lose==[frozenset(core)]
 # Independent small parental two-group interpolation: sponsor+one other group yields a genuine path (not an assertion of finding an optimizer).
 for i in list(range(s))if m<=14 else (0,1,m//2,m-2):
  word=walk({u:(h0[u]if u%m in(s,i)else p0[u])for u in range(N)});assert score(word)[-1]>q[-1]
 return n,m,len(core),q,r

def append_donor(m):
 assert m%2==0 and 2<=m<=248;N=2*m;v,x,y=N,N+1,N+2;t=250 if m>=4 else 100;B=500000//(2*t)
 P=list(range(1,N))+[v,x,y];H=[(j*(m+1))%N for j in range(1,N)]+[v,y,x];n=len(P)
 gp=dict(zip([0]+P,P+[0]));gh=dict(zip([0]+H,H+[0]));ip={v:u for u,v in gp.items()};ih={v:u for u,v in gh.items()};assert set(gp)==set(gh)
 for u in range(N):assert ip[gh[u]]==(u+m)%N
 assert {v,x,y}=={ip[gh[u]]for u in (v,x,y)}and all(ip[gh[u]]!=u for u in (v,x,y))
 grp=lambda a:a%m if a<N else m
 S={(x,y)};risk={(x,y):1000};credits=defaultdict(int);assigned=Counter()
 # No common successor arcs in this form; the two incident groups of each crossed task are determined directly by old/new predecessors.
 assert all(gp[u]!=gh[u]for u in gp)
 for j,u in enumerate(H[:m],1):
  dom=frozenset((grp(1),grp(ip[1]),grp(u),grp(ip[u])))
  assert grp(ip[u])==grp(ih[u])and grp(ip[1])==grp(ih[1]);ends=((j-1)%m,j%m);assert set(ends)<=dom and m not in dom
  assigned[ends[0]]+=t;assigned[ends[1]]+=t;credits[dom]+=2*t
 assert all(assigned[i]==2*t for i in range(m))
 for i in range(m):
  a=m if i==0 else i;assert a and gh[a];risk[a,gh[a]]=2*t+(t if i==1 else 0)
 assert max(risk.values())<=1000
 def score(w):
  c=n+1+n-w.index(1)-1;e=sum(risk.get((a,b),0)for a,b in zip(w,w[1:]));quality=sum(100*((a,b)not in S)for a,b in zip(w,w[1:]))
  return c,quality,e,100*quality/(100*(n-1))*math.exp(-c/B-e/500000)
 p,h=score(P),score(H);assert p[:3]==(2*n,100*(n-2),1000)and h[:3]==(2*n-m,100*(n-1),2*t*m+t)
 assert p[0]<=B and h[0]<=B and h[-1]>p[-1]
 if m<=12:
  losses=[]
  for bits in range(1<<(m+1)):
   X={i for i in range(m+1)if bits>>i&1};res=sum(1000 if i==m else -2*t-(t if i==1 else 0)for i in X)+sum(z for edge,z in credits.items()if edge&X)
   if res<0:losses.append(frozenset(X))
  assert losses==[frozenset(range(m))]
 return n,m+1,m,p,h
def optimum(n):
 N=n+1;M=N//2-int(N%4==2)
 if N%4==3:z=append_donor(M-1)
 else:z=audit(M,N-2*M)
 assert z[0]==n and z[1]==M and z[2]==M-1;return z
if __name__=='__main__':
 for n in [3,4,5,6,7,8,9,10,11,12,13,14,27,28,29,30,123,124,125,126,495,496,497,498,499,500]:
  n,m,k,p,h=optimum(n);print('n,groups,sharp minimum witness',n,m,k,'scores and gap',round(p[3],9),round(h[3],9),round(h[3]-p[3],9),'fees',p[0],h[0])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T605_conditioned_reassembly_null.py

<!-- EXACT_SOURCE {"name":"verify_T605_conditioned_reassembly_null.py","bytes":2981,"sha256":"2c56695de315512aba4c51d71eb193a15e57e2a0095775d61194252aa84a08c8"} -->
~~~~python
"""Reference ensemble on the cut positions of two fixed words. Counts Hamiltonian cycles with zero shared successor, not feasible contest paths or a search."""
from fractions import Fraction as F
import itertools,math,collections,statistics,sys
from verify_T591_protected_consensus import succ,cached
from verify_T596_fixed_exchange_debt import original
def prepare(T):
 c=[[1]]
 for n in range(1,T+2):
  prev=c[-1];c.append([(prev[j-1]if 0<j<=len(prev)else 0)+(n-1)*(prev[j]if j<len(prev)else 0)for j in range(n+1)])
 def A(n,m):
  if n==0:return int(m==0)
  if m<1 or m>n or (m-n)%2:return 0
  v=2*c[n+1][m];d=n*(n+1);assert v%d==0;return v//d
 def census(n):
  choose=[math.comb(n,j)*(-1)**j for j in range(n+1)]
  B=[sum(choose[j]*A(n-j,m-j)for j in range(m+1))for m in range(n+1)]
  assert all(v>=0 for v in B)and not any(B[n//2+1:])and sum(B)==sum(choose[j]*math.factorial(n-j-1)for j in range(n))+(-1)**n
  return B
 return census
def observed(p,h):
 pp=succ(p);hh=succ(h);inv={v:u for u,v in enumerate(pp)};f=[inv[v]for v in hh];s={i for i,v in enumerate(f)if i!=v};N=len(s);M=0
 while s:
  i=min(s);M+=1
  while i in s:s.remove(i);i=f[i]
 return N,M
def tiny(calc):
 for n in range(3,10):
  P=tuple(range(1,n));C=collections.Counter()
  for H in itertools.permutations(P):
   k,m=observed(P,H)
   if k==n:C[m]+=1
  B=calc(n);assert all(C[m]==v for m,v in enumerate(B))
def run(T,D):
 pairs=[];panel=[]
 for k,rs in sorted(D.items()):
  for a,b in itertools.combinations(sorted(tuple(u)for u in rs),2):pairs.append((k,*observed(a,b)))
 for u in T:panel.append((u['case'],u['tag'],*observed(tuple(u['root']),tuple(u['target']))))
 calc=prepare(max(a[1]for a in pairs));tiny(calc);data={}
 for k in sorted({r[-2]for r in pairs+panel}):
  B=calc(k);N=sum(B);mu=F(sum(i*v for i,v in enumerate(B)),N);mx=max(i for i,v in enumerate(B)if v);data[k]=(mu,mx,[F(sum(B[i:]),N)for i in range(len(B))])
 def stats(rows):
  vals=[(k,m,data[k][0],data[k][2][m])for *_,k,m in rows]
  print('N,positive/equal/negative to mean',len(vals),*[sum(fn(y-z)for x,y,z,p in vals)for fn in(lambda z:z>0,lambda z:z==0,lambda z:z<0)],'median observed/mean/ratio',statistics.median(y for x,y,z,p in vals),float(statistics.median(z for x,y,z,p in vals)),float(statistics.median(y/z for x,y,z,p in vals)),'inclusive tail fractions <=10%,1%,.1%,.01%',*[sum(p<=v for x,y,z,p in vals)for v in(F(1,10),F(1,100),F(1,1000),F(1,10000))])
 stats(pairs);stats(panel)
 for k,tag,c,m in panel:print('root-first',k,tag,'changed tails',c,'cycles',m,'null mean',round(float(data[c][0]),8),'upper-tail',float(data[c][2][m]))
 assert len(pairs)==244 and sum(data[c][2][m]<=F(1,100) for _,c,m in pairs)==119 and len(panel)==12
 assert sum(data[c][2][m]<=F(1,10000)for _,_,c,m in panel)==4
 assert F(83698,10**10)<data[124][2][14]<F(83699,10**10) and F(44099,10000)<data[124][0]<F(44101,10000)
 return pairs,panel,data
if __name__=='__main__':run(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T606_given_cycle_type_probability.py

<!-- EXACT_SOURCE {"name":"verify_T606_given_cycle_type_probability.py","bytes":2481,"sha256":"bdadb9261a6a50360738acbb76bc7d5b6f6752c5d95ab158f1daad23ea4268ea"} -->
~~~~python
"""Two probabilities, opposite conditioning. Exact class-relabeling one-route frequency for an observed sorted partition, not a scorer/constructor."""
from fractions import Fraction as F
import itertools,collections,math,sys
from verify_T591_protected_consensus import succ,cached
from verify_T605_conditioned_reassembly_null import prepare
def cycles(f):
 seen=set();lens=[]
 for u in range(len(f)):
  if u in seen:continue
  j=u;l=0
  while j not in seen:seen.add(j);l+=1;j=f[j]
  lens.append(l)
 return sorted(lens)
def prob(L):
 t=sum(L);m=len(L);assert min(L)>=2
 if (m-t)%2:return F()
 pp=[1]
 for l in L:
  q=[0]*(len(pp)+l)
  for j in range((l+1)%2,l+1,2):
   h=math.comb(l,j)
   for i,v in enumerate(pp):q[i+j]+=v*h
  pp=q
 return sum((F(a,j+1)for j,a in enumerate(pp)if a),F())/2**(t-m)
def J(r):return sum((F(math.comb(r,j)*3**j,2*j+1)for j in range(r+1)),F())/4**r
def bounds(t):
 r,v=divmod(t,3);return F(2,t+2),(J(r)*(3-v)+J(r+1)*v)/3
def exhaustive():
 for t in range(3,9):
  by=collections.defaultdict(lambda:[0,0]);p=list(range(1,t))+[0]
  for f in itertools.permutations(range(t)):
   if any(i==x for i,x in enumerate(f)):continue
   L=tuple(cycles(f));v=by[L];v[1]+=1
   if len(cycles([p[x]for x in f]))==1:v[0]+=1
  for l,(a,b)in by.items():
   assert F(a,b)==prob(l)
   if a:l0,h0=bounds(t);assert l0<=F(a,b)<=h0
def partitions(n,lo=2):
 if n==0:yield []
 for k in range(lo,n+1):
  for s in partitions(n-k,k):yield [k]+s
def cross():
 calc=prepare(15)
 for t in range(3,16):
  A=[F()for _ in range(t+1)]
  for l in partitions(t):
   h=math.prod(k**c*math.factorial(c)for k,c in collections.Counter(l).items())
   A[len(l)]+=math.factorial(t)//h*prob(l)
  assert A==calc(t)
def main(T):
 exhaustive();cross()
 for row in T:
  p,h=succ(row['root']),succ(row['target']);inv={g:i for i,g in enumerate(p)};L=[x for x in cycles([inv[g]for g in h])if x!=1];t=sum(L);rr=prob(L);lo,hi=bounds(t);assert lo<=rr<=hi
  print(row['case'],row['tag'],t,len(L),'single-cycle after uniform relabel, lower/actual/upper',*[round(float(x),10)for x in(lo,rr,hi)])
 for t in(12,50,100,124,200,500):
  lo,hi=bounds(t);print('all-even-sign profiles, t',t,'extreme relaxed bounds',float(lo),float(hi),'relative width',float(hi/lo-1))
 assert prob([2]*250)==F(1,251)and prob([3]*40)==J(40)
if __name__=='__main__':
 if sys.argv[1]=='--cache':T,_=cached(sys.argv[2])
 else:
  import json
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(q)for q in f if q.strip()]
 main(T)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T607_two_parent_bridge_probability.py

<!-- EXACT_SOURCE {"name":"verify_T607_two_parent_bridge_probability.py","bytes":2833,"sha256":"29a1f1b2739100ddc77a2eb10fc8761af0bcc04d2f9410732bcbfbfe0a2c4d7b"} -->
~~~~python
"""Endpoint-conditioned joint path counts for fixed abstract switch profiles, plus eight existing T570 counts. No candidate scoring/generation."""
from fractions import Fraction as F
from functools import lru_cache
import itertools,collections,math,sys
from verify_T606_given_cycle_type_probability import prob,cycles
from verify_T591_protected_consensus import succ,cached
@lru_cache(None)
def q(L):return prob(list(L)) if L else F(1)
def expected(L):
 L=tuple(sorted(L));tot=F();den=q(L)
 for bits in range(1<<len(L)):
  a=tuple(t for i,t in enumerate(L)if bits>>i&1);b=tuple(t for i,t in enumerate(L)if not bits>>i&1);tot+=q(a)*q(b)
 return tot/den
def brute(L):
 # Every physical p cycle; one fixed labeled f with these lengths. Count legal switches after conditioning both endpoints long.
 n=sum(L);cur=0;F0=[]
 for j in L:
  fy=list(range(n))
  for i in range(cur,cur+j):fy[i]=cur+(i-cur+1)%j
  F0.append(fy);cur+=j
 def walklen(f):
  u=0;k=0
  while True:
   k+=1;u=f[u]
   if not u:return k
 def get(p,sub):
  h=p[:]
  for i,f in enumerate(F0):
   if sub>>i&1:h=[h[v]for v in f]
  return h
 obs=collections.Counter();N=0;allm=(1<<len(L))-1
 for seq in itertools.permutations(range(1,n)):
  z=(0,)+seq;p=[0]*n
  for i,j in zip(z,z[1:]+z[:1]):p[i]=j
  if walklen(get(p,allm))<n:continue
  N+=1
  for bits in range(allm+1):
   if walklen(get(p,bits))==n:obs[bits]+=1
 for S in range(allm+1):
  ls=tuple(sorted(t for i,t in enumerate(L)if S>>i&1));rs=tuple(sorted(t for i,t in enumerate(L)if not S>>i&1));assert F(obs[S],N)==q(ls)*q(rs)/q(tuple(sorted(L)))
 assert F(sum(obs.values()),N)==expected(L)
def main(T):
 for l in ([2,2],[3,3],[2,2,3],[2,2,2,2]):brute(l)
 fixed={'dev3-blocky480':{},'dev3-cluster470':{},'dev3-chains8480':{'T43_8':12},'dev3-dense480':{'T43_2':3},'dev3-free400':{'T43_2':2,'T43_8':3},'dev3-gain500':{'T43_8':3},'dev3-mix500':{'T43_2':6,'T43_8':2},'dev3-window465':{'T43_2':5}}
 sum0=F()
 for t in T:
  G=fixed[t['case']]
  if t['tag']not in G:continue
  p,h=succ(t['root']),succ(t['target']);inv={u:i for i,u in enumerate(p)};L=tuple(i for i in cycles([inv[g]for g in h])if i>1);assert len(L)<=7;v=expected(L);sum0+=v
  print(t['case'],t['tag'],'lengths',L,'parent-conditioned expected vs fixed archived count',float(v),G[t['tag']])
 print('sum expected',float(sum0),'observed total',sum(sum(q1.values())for q1 in fixed.values()),'vs 350 total binary choices, not independent')
 for k in (2,4,6,8,10):assert expected([2]*k)==F(2**(k+1),k+2)
 m=250;ratio=F(m+2,4);chain=F(m+1,3**(m//2));print('250 pair case: actual all-even / mean',float(ratio),'fixed two-at-a-time chain all stays one path',float(chain))
if __name__=='__main__':
 if sys.argv[1]=='--cache':T,_=cached(sys.argv[2])
 else:
  import json
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(x)for x in f if x.strip()]
 main(T)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T608_sharp_pair_route_counts.py

<!-- EXACT_SOURCE {"name":"verify_T608_sharp_pair_route_counts.py","bytes":2828,"sha256":"6d7ea604172568d926e9865b4a2066445551a3f17ece275b4e3b9daa8928e638"} -->
~~~~python
"""Static circuit counts on specified endpoint pairs. No competition optimization or submissions."""
from itertools import combinations
from math import comb
from collections import Counter
import sys
from verify_T591_protected_consensus import succ,cached
from verify_T596_fixed_exchange_debt import original
def cycles(v):
 left=set(range(len(v)));ans=[]
 while left:
  a=min(left);b=a;cy=[]
  while b in left:cy.append(b);left.remove(b);b=v[b]
  assert b==a;ans.append(cy)
 return ans
def principal(A):
 # Pfaffian mod 2, valid for alternating matrices, via the matching expansion.
 r=[1]*2**len(A)
 for s in range(1,len(r)):
  i=(s&-s).bit_length()-1;rm=s^(1<<i);b=A[i]&rm;v=0
  while b:
   h=b&-b;v^=r[rm^h];b^=h
  r[s]=v
 return r
def finite():
 for m in (2,4,6):
  E=list(combinations(range(m),2));lo=[comb(m//2,j)for j in range(m//2+1)];up=[comb(m,j*2)for j in range(m//2+1)];full=under=over=0
  for bits in range(1<<len(E)):
   A=[0]*m
   for k,(x,y)in enumerate(E):
    if bits>>k&1:A[x]|=1<<y;A[y]|=1<<x
   r=principal(A)
   if not r[-1]:continue
   full+=1;C=Counter(i.bit_count()for i,v in enumerate(r)if v);c=[C[j*2]for j in range(m//2+1)]
   assert all(v<=w<=x for v,w,x in zip(lo,c,up))and sum(C.values())==sum(c)
   assert (c==lo)==all(v.bit_count()==1 for v in A)and(c==up)==all(v.bit_count()==m-1 for v in A)
   under+=c==lo;over+=c==up
  print('all nonsingular alternating adjacency tables',m,full,'extremal minimum/maximum',under,over)
def named(T,D):
 recap=Counter();rows=[]
 for k,words in sorted(D.items()):
  for w,v in combinations(sorted(words),2):
   A,B=succ(w),succ(v);inv={z:i for i,z in enumerate(A)};C=[s for s in cycles([inv[t]for t in B])if len(s)>1]
   if not all(len(z)==2 for z in C):continue
   m=len(C);r0={u:i for i,u in enumerate((0,)+w)};Z=[sorted((r0[a],r0[b]))for a,b in C];M=[0]*m
   for i,j in combinations(range(m),2):
    a,b=Z[i];x,y=Z[j]
    if (a<x<b)!=(a<y<b):M[i]|=1<<j;M[j]|=1<<i
   pf=principal(M);route=[]
   for s in range(1<<m):
    h=list(A)
    for i,c in enumerate(C):
     if s>>i&1:
      u,j=c;h[u],h[j]=h[j],h[u]
    single=len(cycles(h))==1;assert single==bool(pf[s])
    if single:route.append(s)
   assert 0 in route and (1<<m)-1 in route
   for s in route:
    for t in route:
     dx=s^t
     for i in range(m):
      if dx>>i&1:assert any(j!=i and dx>>j&1 and(s^(1<<i)^(1<<j))in route for j in range(m))
   lev=tuple(Counter(s.bit_count()for s in route)[j]for j in range(0,m+1,2));recap[(m,lev)]+=1;rows.append((k,C,lev));print(k,'exchange_pairs',C,'true_complete_route_counts_by_even_level',lev)
 assert len(rows)==5 and recap[(2,(1,1))]==4
 print('all-predefined-archive-pairs',244,'pure two-cycle pairs',len(rows),sorted(recap.items()))
if __name__=='__main__':finite();named(*(cached(sys.argv[2])if sys.argv[1]=='--cache'else original(sys.argv[1:])))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T609_one_bound_and_budget.py

<!-- EXACT_SOURCE {"name":"verify_T609_one_bound_and_budget.py","bytes":1219,"sha256":"696eb7dda0d05fa3e7789b264118a617b18e95286f366e55806dca81ab070e93"} -->
~~~~python
"""One predeclared seven-task witness, complete table of 16 masks. No optimization tasks."""
import itertools,math
def word(p,S):
 N=8;v=[(u+1)%N for u in range(N)]
 for i,(a,b)in enumerate(p):
  if S>>i&1:v[a],v[b]=v[b],v[a]
 seen={0};x=v[0];seq=[]
 while x:
  assert x not in seen;seen.add(x);seq.append(x);x=v[x]
 return tuple(seq)if len(seen)==N else None
def main():
 c=((0,3),(1,7),(2,5),(4,6));H=word(c,15);SCORE=set(zip(H,H[1:]));rec=[]
 for s in range(16):
  v=word(c,s)
  if v is None:continue
  rank=v.index(5)+1;cost=15-rank;d=v.index(2)<v.index(5) and v.index(4)<v.index(5)
  # Explicit original cost with q=p=L0=1, O5=1: follow true scheduling bill step by step.
  L=1;C=0
  for x in v:C+=L+(x==5);L+=(x==5)
  assert C==cost
  G=100*sum((a,b)in SCORE for a,b in zip(v,v[1:]));score=100*(7+G)/607*math.exp(-C/10) if C<=10 else 0
  rec.append((s,rank,C,d,score));print(s,v,rank,C,d,score)
 assert [(s,r,c,d)for s,r,c,d,_ in rec]==[(0,5,10,True),(3,2,13,False),(5,2,13,False),(12,4,11,False),(15,5,10,True)]
 assert sorted(s for s,r,c,d,y in rec if c<=10)==sorted(s for s,r,c,d,y in rec if d)==[0,15]
 print('true predeclared budget-only endpoint gain',rec[-1][-1]-rec[0][-1])
if __name__=='__main__':main()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T610_two_lap_dag_gate.py

<!-- EXACT_SOURCE {"name":"verify_T610_two_lap_dag_gate.py","bytes":2697,"sha256":"ebd39c683c76c9784fb628238e5a0091a3ddfed0ffe374234f532ba0c8c410cf"} -->
~~~~python
"""Named antipodal two-lap witnesses. Directly enumerates only the tiny illustrative cases, never the m=250 domain."""
from math import exp
from collections import Counter
def succ(m,s):
 N=2*m;v=[(x+1)%N for x in range(N)]
 for i in range(m):
  if s>>i&1:v[i],v[i+m]=v[i+m],v[i]
 return v
def word(v):
 seen={0};h=[];x=v[0]
 while x:
  assert x not in seen;seen.add(x);h.append(x);x=v[x]
 return tuple(h)if len(seen)==len(v)else None
def edges(m):
 return [(r,r+m) for r in range(2,m,2)]+[(r,r+2)for r in range(1,m-1,2)]+[(r+m,r+m+2)for r in range(1,m-1,2)]
def passes(w,E):
 p={x:i for i,x in enumerate(w,1)}
 return all(p[a]<p[b]for a,b in E)
def zword(m,s):
 z=[0]
 for i in range(m):z.append(z[-1]^((s>>i)&1))
 if z[m]:return None
 return tuple([r+m*z[r]for r in range(1,m)]+[m]+[r+m*(1-z[r])for r in range(1,m)])
def test(m):
 E=edges(m);k=m//2
 odd=list(range(1,m,2));third=list(range(2,2*m,2));cs=(odd,[x+m for x in odd],third)
 three=[pair for c in cs for pair in zip(c,c[1:])]
 assert sorted(x for c in cs for x in c)==list(range(1,2*m))
 C=Counter();omit=Counter();P=word(succ(m,0));H=word(succ(m,(1<<m)-1))
 for s in range(1<<m):
  w=word(succ(m,s));assert w==zword(m,s)
  if w is None:continue
  C['route']+=1;pos={x:i for i,x in enumerate(w,1)}
  window=all(min(a,H.index(a)+1)<=pos[a]<=max(a,H.index(a)+1)for a in P)
  C['window']+=window;bad=[(a,b)for a,b in E if pos[a]>=pos[b]]
  C['sparse']+=not bad;C['three']+=passes(w,three);assert bool(not bad)==(s in (0,(1<<m)-1))==passes(w,three)
  if len(bad)==1:omit[bad[0]]+=1
 assert C==dict(route=1<<(m-1),window=1<<k,sparse=2,three=2)
 assert all(omit[a,b]==(2 if a%2==0 else 1)for a,b in E)
 print('m',m,'#physical,#slot-hull,#sparse,#three',*(C[k]for k in ('route','window','sparse','three')),'plus from deleting one even/odd relation',sorted(set(omit.values())))
def large():
 m=250;n=2*m-1;P=word(succ(m,0));H=word(succ(m,(1<<m)-1));a=succ(m,0);b=succ(m,(1<<m)-1);assert P==tuple(range(1,2*m))and H==zword(m,(1<<m)-1)
 E=edges(m);odd=list(range(1,m,2));chains=[odd,[u+m for u in odd],list(range(2,2*m,2))];CE=[v for c in chains for v in zip(c,c[1:])]
 assert len(E)==372 and len(CE)==496 and passes(P,E)and passes(H,E)and passes(P,CE)and passes(H,CE)
 assert all(a[i]!=b[i]and a[i]==b[(i+m)%(2*m)]for i in range(2*m))
 good=set(zip(H,H[1:]));assert len(good)==n-1 and not(set(zip(P,P[1:]))&good)
 score=lambda v:100*(n+100*len(set(zip(v,v[1:]))&good))/(n+100*(n-1))*exp(-1)
 print('n/m, #edges sparse/three, physical, common position, full routes:',n,m,len(E),len(CE),1<<(m-1),1<<(m//2),2)
 print('P H scores and difference',score(P),score(H),score(H)-score(P))
if __name__=='__main__':
 for n in range(2,13,2):test(n)
 large()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T611_fixed_endpoint_bottlenecks.py

<!-- EXACT_SOURCE {"name":"verify_T611_fixed_endpoint_bottlenecks.py","bytes":3992,"sha256":"e92d8ca56a58d82da8cd6396baa7df71711b2f639c2829691d044daf0abcaf15"} -->
~~~~python
"""Re-read exactly the 350 fixed endpoint masks already counted by T570 and diagnose their Connectivity. No new competition solver or scoring search."""
from itertools import combinations
from fractions import Fraction as F
import json,sys
from verify_T591_protected_consensus import cached,succ
from verify_T608_sharp_pair_route_counts import cycles
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def bottleneck(V,FULL,steps,onedge,with_path=False):
 best={0:0};pred={};seen=set()
 while best:
  u,d=min(best.items(),key=lambda uv:uv[1])
  if u==FULL:
   if not with_path:return d
   out=[u]
   while u: u=pred[u];out.append(u)
   return d,tuple(reversed(out))
  del best[u]
  if u in seen:continue
  seen.add(u)
  for v in V:
   if v in seen or not onedge(u,v):continue
   w=max(d,steps[u^v])
   if v not in best or w<best[v]:best[v]=w;pred[v]=u
 raise ValueError('disconnected even at full step')
def one(t,g):
 w,v=t['root'],t['target'];P,H=succ(w),succ(v);inv={x:i for i,x in enumerate(P)};C=[u for u in cycles([inv[j]for j in H])if len(u)>1];m=len(C);Z=(1<<m)-1
 if m>7:return None
 vals={};physical=set();window=set();dag=set();Wd=set();legal=set()
 for s in range(Z+1):
  a=list(P)
  for i,cy in enumerate(C):
   if s>>i&1:
    for b in cy:a[b]=H[b]
  d=cycles(a)
  if len(d)!=1:continue
  ww=d[0][1:];ev=evaluate(g,ww);physical.add(s);vals[s]=ev
  if not ev[4]:window.add(s)
  if not ev[3]:dag.add(s)
  if not any(ev[3:5]):Wd.add(s)
  if not any(ev[3:6]):legal.add(s)
 assert 0 in legal and Z in legal
 # Use certified score order of the existing small set, not rounded floats.
 order=sorted(legal,key=lambda u:vals[u][-1]);rank={x:i for i,x in enumerate(order)}
 for i,j in zip(order,order[1:]):
  a,b=vals[i],vals[j];assert sign_bounds(b[1],b[2],b[0],a[1],a[2],a[0],g[2],3)[0]>0
 assert rank[0]<rank[Z]
 bits=[v.bit_count()for v in range(Z+1)];tails=[sum(len(c)for i,c in enumerate(C)if s>>i&1)for s in range(Z+1)]
 anyedge=lambda a,b:True;mono=lambda a,b:(a&b)==a;up=lambda a,b:rank[a]<rank[b]
 def get(V,step,rel,path=False):
  return bottleneck(V,Z,step,rel,path)
 route=[get(R,bits,anyedge)for R in(physical,window,dag,Wd,legal)]
 mon=[get(R,bits,mono)for R in (physical,window,dag,Wd,legal)]
 legalup=get(legal,bits,up);legalboth=get(legal,bits,lambda a,b:mono(a,b)and up(a,b));q=get(legal,tails,anyedge,True);qb=get(legal,tails,lambda a,b:mono(a,b)and up(a,b),True);x=(t['case'],t['tag'],tuple(len(x)for x in C),list(map(len,(physical,window,dag,Wd,legal))),route,mon,legalup,legalboth,q,qb)
 print(x)
 goal=[s for s in legal if rank[s]>=rank[Z]];between=[s for s in legal if rank[0]<rank[s]<rank[Z]];worse=[s for s in legal if rank[s]<rank[0]]
 def toAny(step):
  return min((bottleneck(legal,t,step,up,True)for t in goal),key=lambda tu:tu[0])
 first=[s for s in legal if rank[s]>rank[0]]
 print('target-or-better not exact target: worse/between/target-or-better',len(worse),len(between),len(goal),'min strictly improving route step (#groups and #physical tails)',toAny(bits),toAny(tails),'cheapest first strict improvement (direct)',min(bits[s]for s in first),min(tails[s]for s in first),'relative-to-target scores',[(s,round(vals[s][-1]-vals[Z][-1],8))for s in order])
 return x
def run(T):
 G={};out=[]
 for t in T:
  n=len(t['root']);k=t['case'][5:-len(str(n))]
  # Same 8 predetermined small domains as T570, no other masks.
  P,H=succ(t['root']),succ(t['target']);inv={x:i for i,x in enumerate(P)}
  if sum(len(c)>1 for c in cycles([inv[x]for x in H]))>7:continue
  if k not in G:G[k]=graph(k,n)
  assert G[k][-1]==t['input'];out.append(one(t,G[k]))
 assert len(out)==8 and sum(x[3][0]for x in out)==36 and sum(x[3][-1]for x in out)==24 and sum(2**len(x[2])for x in out)==350
 return out
if __name__=='__main__':
 if sys.argv[1]=='--cache':T,D=cached(sys.argv[2])
 else:
  with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(r)for r in f if r.strip()]
 run(T)

~~~~
<!-- END_EXACT_SOURCE -->
