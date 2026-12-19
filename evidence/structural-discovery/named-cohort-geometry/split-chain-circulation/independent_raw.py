"""Replay from literal public-format raw input and retained primal words and node prices.
Does not import solver, subset formula, generator, or its flow implementation.
"""
import json,gzip,hashlib
from pathlib import Path
from fractions import Fraction
from math import exp
from heapq import heappop,heappush
from collections import Counter
Z=json.loads(Path('native-split-certificates.json').read_text());raw=gzip.decompress(Path('native-split-500.in.gz').read_bytes());assert hashlib.sha256(raw).hexdigest()==Z['native_raw_sha256'];it=iter(raw.decode().splitlines())
n,L0,B=map(int,next(it).split());V=[tuple(map(int,next(it).split()))for _ in range(n)];Q=sum(z[0]for z in V)*1000
O=[x[1]for x in V];p=[x[2]for x in V];q=[x[3]for x in V]
G=[[int(Fraction(x)*1000)for x in next(it).split()]for _ in range(n)];R=[[int(Fraction(x)*1000)for x in next(it).split()]for _ in range(n)]
D={tuple(int(x)-1 for x in next(it).split())for _ in range(int(next(it)))};W=[tuple(int(x)-1 for x in next(it).split())for _ in range(n)];assert next(it,None) is None
candidates=[i for i,(a,b)in enumerate(W)if a==b];assert len(candidates)==2;marker,tail=sorted(candidates,key=lambda i:W[i]);assert W[tail]==(n-1,n-1)
pairs=sorted((u,v)for u,v in D if marker not in(u,v) and tail not in(u,v));k=len(pairs);s=n-2-W[marker][0]
assert n==2*k+2 and set(sum(([a,b]for a,b in pairs),[]))==set(range(n))-{marker,tail} and len(D)==3*k+1
assert all((a,marker)in D and (b,tail)in D for a,b in pairs)and (marker,tail)in D and all(W[v]==(0,n-1)for v in range(n)if v not in (marker,tail))
ratios=set(Fraction(O[a]+O[b],p[a]+p[b])for a,b in pairs);assert len(ratios)==1;rho=ratios.pop();assert rho.denominator==1;rho=int(rho)
expo=set(O[a]-rho*p[a]for a,b in pairs);assert len(expo)==1;h=expo.pop();assert h>0 and all(rho*p[b]-O[b]==h for _,b in pairs)
g0=G[marker][tail];r0=R[marker][tail];pp=set(pairs);assert all(G[x][y]==g0 and R[x][y]==r0 for x in range(n)for y in range(n)if x!=y and (x,y)not in pp)
g=[G[a][b]-g0 for a,b in pairs];d=[r0-R[a][b]for a,b in pairs];assert min(g)>=0 and min(d)>=0
def bill(word):
 assert len(word)==n and set(word)==set(range(n));start=L0;C=0;Gm=Rm=0
 for j,v in enumerate(word):
  C+=start*p[v]+q[v]*O[v];start+=O[v]
  if j:Gm+=G[word[j-1]][v];Rm+=R[word[j-1]][v]
 return C,Gm,Rm
def sched(word):
 time={u:i for i,u in enumerate(word)}
 assert all(W[u][0]<=i<=W[u][1]for u,i in time.items()) and all(time[u]<time[v]for u,v in D)
 return tuple(i for i,(a,b)in enumerate(pairs)if time[a]<time[marker]<time[b]),bill(word)
def score(tr,B):
 c,g,r=tr
 return 100*(Q+g)/(Q+100000*(n-1))*exp(-c/B-r/500000)
tr0=bill([v for pair in pairs for v in pair]+[marker,tail]);Al=sorted(set(p[a]for a,b in pairs));Bl=sorted(set(p[b]for a,b in pairs));NA=len(Al);NB=len(Bl)
def verify(rec,all_toggle=False):
 ac,mg,ar=rec['prices'];assert ac>=0 and mg<=0 and ar>=0
 t,tr=sched(rec['word']);assert t==tuple(rec['selected']) and tr==tuple(rec['tr']);T=set(t);assert len(T)==s
 phi=rec['node_potential'];assert len(phi)==2+NA+NB
 # Reconstruct all link counts from the literal proposed permutation, not a flow file.
 E=[];src=0;dst=1+NA
 for j,x in enumerate(Al):E.append((j,j+1,s,0,ac*h*(x-(Al[j-1] if j else 0)),sum(p[pairs[i][0]]>=x for i in T)))
 for j,x in enumerate(Bl):E.append((dst+1+j,dst+j,s,0,ac*h*(x-(Bl[j-1] if j else 0)),sum(p[pairs[i][1]]>=x for i in T)))
 items=[]
 for i,(a,b)in enumerate(pairs):
  u=1+Al.index(p[a]);v=2+NA+Bl.index(p[b]);unary=h*p[marker]+(O[marker]-rho*p[marker])*p[b]
  items.append(len(E));E.append((u,v,1,ac*unary-mg*g[i]+ar*d[i],0,int(i in T)))
 bal=Counter();obj=sum(x*y for x,y in zip((ac,mg,ar),tr0));adj=[[]for _ in phi]
 for u,v,c,l,z,f in E:
  assert 0<=f<=c and z>=0;obj+=f*l+z*f*(f-1)//2;bal[u]-=f;bal[v]+=f
  if f<c:
   w=l+z*f+phi[u]-phi[v];assert w>=0;adj[u].append((v,w))
  if f:
   w=-l-z*(f-1)+phi[v]-phi[u];assert w>=0;adj[v].append((u,w))
 assert bal[src]==-s and bal[dst]==s and all(f==0 for u,f in bal.items()if u not in(src,dst))
 assert obj==sum(a*b for a,b in zip((ac,mg,ar),tr))==rec['value'];gaps=[]
 if all_toggle:
  for i,idx in enumerate(items):
   u,v,c,l,z,f=E[idx]
   if f:u,v,l=v,u,-l
   reduced=l+phi[u]-phi[v];dist={v:0};front=[(0,v)]
   while front:
    cost,x=heappop(front)
    if cost!=dist[x]:continue
    if x==u:break
    for y,length in adj[x]:
     nd=cost+length
     if y not in dist or nd<dist[y]:dist[y]=nd;heappush(front,(nd,y))
   gaps.append(None if u not in dist else reduced+dist[u])
 return tr,t,gaps,len(E),sum(map(len,adj))
f,st,dd,sz,rs=verify(Z['cmin_cert'],True);Cmin=f[0]
for j,(split,whole)in enumerate(Z['split_whole_fee_by_pair']):
 assert min(split,whole)==Cmin and split==Cmin+(0 if j in st else dd[j]) and whole==Cmin+(dd[j]if j in st else 0)
a,t,adt,_,ars=verify(Z['active_certificate'],True);H=Q+a[1];ss=12;assert Z['active_certificate']['prices']==[500000,-500000*ss,ss*H]and a[0]==B and ss*H<=B
mid=Z['midpoint'];ub=Z['mid_upper_example'];zz,sel,_,_,_=verify(ub['primal_dual']);mu=ub['mu'];anchor=ub['tangent_anchor'];hh=Q+anchor[1];pr=ub['primal_dual']['prices'];assert pr==[500000*hh+mu,-500000*mid,mid*hh]and mu>=0
gap=Fraction(sum(x*y for x,y in zip(pr,anchor))-ub['primal_dual']['value']+mu*(mid-anchor[0]),500000*mid*hh);assert gap>=0;upp=score(anchor,mid)*exp(float(gap))
mb=Z['mid_best'];tm,mtr=sched(mb['word']);assert tuple(mb['selected'])==tm and tuple(mb['tr'])==mtr and mtr[0]<=mid
assert abs(upp-Z['mid_upper_score'])<1e-12 and abs(score(mtr,mid)-mb['score'])<1e-12
print(json.dumps(dict(source='literal raw and independently reconstructed primal flow plus dual potentials',n=n,actual_edges=len(D),all_nonself_native_arcs=n*(n-1),num_network_arcs=sz,num_residual_arcs_minfee=rs,num_residual_arcs_active=ars,checked_all_split_or_closed_C=2*k,true_min_fee=Cmin,active_B=B,active_priced_optimum_is_unique_split_subset=all(z and z>0 for z in adt),min_alternate_splitset_tangent_price_excess=min(z for z in adt if z is not None),true_active_score=score(a,B),mid_B=mid,mid_lower=score(mtr,mid),mid_upper=upp,mid_score_enclosure_width=upp-score(mtr,mid),mid_true_score_global_certified=(gap==0 and mb['tr']==anchor),minfee_possible_intrinsic_contacts=sum(y==Cmin for x,y in Z['split_whole_fee_by_pair']),minfee_possible_split_chains=sum(x==Cmin for x,y in Z['split_whole_fee_by_pair']),positive_increase_all_minimum_toggles=min(z for z in dd if z is not None),exposure=h,rho=rho),indent=2))
