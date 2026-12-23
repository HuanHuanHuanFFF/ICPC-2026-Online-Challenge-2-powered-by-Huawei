from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'rank-exchange-tariff'))
from native_bands import native,calendar
from rank_tariff import *
from collections import Counter
from itertools import permutations
from random import Random
from struct import pack
from hashlib import sha256
import gzip,json

def bundle():
 V,T,bands,E,W,x,y,first,last=native();n=len(V);D=arrowsFromV(V);X,Y=[[i for S in U for i in S]for U in T];k=X.index(x);assert X[k+1]==y
 omega={z:D[x,y]+D[y,z]-D[x,z]for z in Y};freq=Counter(omega.values());mode,nmode=freq.most_common(1)[0]
 assert len(omega)==250 and all(omega.values())
 required=min(len(omega),1+len(omega)-nmode);s={(x,y):mode} if mode else {}
 for z,v in omega.items():
  if v!=mode:s[y,z]=v-mode
 assert len(s)==required
 A0=RankTariff(n,E+[(x,y)],D);A1=RankTariff(n,E+[(y,x)],D);A2=RankTariff(n,E,{e:v-s.get(e,0)for e,v in D.items()});assert A0.g==A1.g==A2.g==0
 def slope(p):
  ix={v:i for i,v in enumerate(p)};return sum(h for(i,j),h in s.items()if ix[i]<ix[j])
 C0=sum(7*p+(1+i%9)*o for i,(o,p)in enumerate(V))
 intercept=[];sha={}
 for tag,tab,ed,scalar in [('x-before-y',A0,E+[(x,y)],False),('y-before-x',A1,E+[(y,x)],False),('scalar',A2,E,True)]:
  pi=next(alltop(n,ed));c=C0+truepair(pi,V);intercept.append(c-tab.val(pi)-(slope(pi)if scalar else 0));raw=b''.join(pack('<q',a)for row in tab.table for a in row);sha[tag]=sha256(raw).hexdigest()
  if tag!='x-before-y':Path('native-table-'+tag+'-i64le.gz').write_bytes(gzip.compress(raw,mtime=0))
 # Native two-track prefix/suffix paths, using the original special order
 # for the common exterior (outside the triple all six orientations agree).
 w=251;N=w*w;P=[0];Q=[0]
 for i in X:P.append(P[-1]+V[i][0])
 for i in Y:Q.append(Q[-1]+V[i][0])
 def nxt(i,j):
  if i<250:yield i+1,j,X[i],(P[i]+Q[j])*V[X[i]][1]
  if j<250 and (i>0 or j<249):yield i,j+1,Y[j],(P[i]+Q[j])*V[Y[j]][1]
 BIG=10**29;f=[BIG]*N;h=[BIG]*N;f[0]=C0;h[-1]=0;fp={};hp={};mx=[-BIG]*N;mx[0]=C0;mp={}
 for i in range(w):
  for j in range(w):
   q=i*w+j
   if f[q]==BIG:continue
   for I,J,v,zz in nxt(i,j):
    p=I*w+J
    if f[p]>f[q]+zz:f[p]=f[q]+zz;fp[p]=(q,v)
    if mx[p]<mx[q]+zz:mx[p]=mx[q]+zz;mp[p]=(q,v)
 for i in range(250,-1,-1):
  for j in range(250,-1,-1):
   q=i*w+j
   if q in (250,N-1):continue
   h[q],p,v=min((zz+h[I*w+J],I*w+J,v)for I,J,v,zz in nxt(i,j));hp[q]=(p,v)
 owners={}
 for S in T[1]:
  for v in S:owners[v]=S
 mask={}
 for j,v in enumerate(Y):
  oi=f[k*w+j]+h[(k+2)*w+j+1]+(P[k]+Q[j])*sum(V[s][1]for s in(x,y,v))
  cost=oi+max(truepair(pi,V)for pi in permutations((x,y,v)));g=owners[v][0]
  if g not in mask or cost<mask[g][0]:mask[g]=cost,j,v
 threshold=max(cost for cost,j,v in mask.values());witness=[]
 for target in Y:
  cost,j,old=mask[owners[target][0]];q=k*w+j;a=[]
  while q:q,v=fp[q];a.append(v)
  b=[];q=(k+2)*w+j+1
  while q!=N-1:q,v=hp[q];b.append(v)
  pp=a[::-1]+[x,y,old]+b
  if target!=old:
   sw={target:old,old:target};pp=[sw.get(v,v)for v in pp]
  st=k+j;assert pp[st:st+3]==[x,y,target]
  ws=[pp[:st]+list(perm)+pp[st+3:]for perm in ((x,y,target),(y,target,x),(target,x,y),(x,target,y),(target,y,x),(y,x,target))]
  cs=[C0+truepair(pi,V)for pi in ws];assert max(cs)==cost and cost<=threshold and sum(cs[:3])-sum(cs[3:])==omega[target]and all(calendar(pi,E,W)for pi in ws)
  witness.append(dict(z=target,actual_start=st,best_six_max_budget=cost,abc_word=pp,six_actual_C=cs))
 rr=gzip.compress(json.dumps(witness,separators=(',',':')).encode(),mtime=0);Path('all-250-original-triangles.json.gz').write_bytes(rr)
 q=N-1;bb=[]
 while q:q,v=mp[q];bb.append(v)
 larger=bb[::-1];assert calendar(larger,E,W)and C0+truepair(larger,V)==mx[-1]>threshold
 # Critical-budget lower envelope for these known physical consecutive triangles.
 phases=[]
 for B in sorted({row['best_six_max_budget']for row in witness}):
  eligible=[row['z']for row in witness if row['best_six_max_budget']<=B];fr=Counter(omega[z]for z in eligible);nonzero=sum(omega[z]!=0 for z in eligible);sub=min(nonzero,1+len(eligible)-max(fr.values()))
  if not phases or phases[-1]['lower_bound_on_scalar_queries']!=sub:phases.append(dict(B=B,certified_named_third_labels=len(eligible),lower_bound_on_scalar_queries=sub))
 rng=Random(627050);checks=0
 for rr in (False,True):
  for rep in range(40):
   xw,yw=[[i for S in tr for i in ((S[::-1]if rr else S)if set(S)=={x,y}else rng.sample(S,len(S)))]for tr in T];i=j=0;pi=[]
   while i<250 or j<250:
    if i<250 and(j==250 or(j==249 and i==0)or rng.randrange(500-i-j)<250-i):pi.append(xw[i]);i+=1
    else:pi.append(yw[j]);j+=1
   C=C0+truepair(pi,V);assert calendar(pi,E,W)and C==intercept[rr]+(A1 if rr else A0).val(pi)==intercept[2]+A2.val(pi)+slope(pi);checks+=1
 outcome=dict(n=n,x=x,y=y,native_triangles=len(omega),distinct_native_nonzero_triple_areas=len(freq),max_multiplicity=nmode,mode=mode,necessary_and_sufficient_scalar_queries=required,necessary_and_sufficient_table_switch_queries=1,true_hard_budget_for_all_lower_bound_witnesses=threshold,explicit_higher_native_C=mx[-1],explicit_higher_word=larger,live_lower_bound_under_smaller_B=phases,raw_query_scalars=[[i,j,v]for(i,j),v in sorted(s.items())],intercepts={'x-before-y':intercept[0],'y-before-x':intercept[1],'scalar':intercept[2]},table_raw_sha=sha,original_graph='sibling rank-exchange-tariff/one-arrow-before-500.in.gz; replace only B with stated alternative hard budget',independent_native_invoice_price_checks=checks)
 Path('native-switch-207.json').write_text(json.dumps(outcome,separators=(',',':'))+'\n');print({k:outcome[k]for k in('x','y','native_triangles','distinct_native_nonzero_triple_areas','max_multiplicity','necessary_and_sufficient_scalar_queries','true_hard_budget_for_all_lower_bound_witnesses','explicit_higher_native_C')});print('phase entries',len(phases))
if __name__=='__main__':bundle()
