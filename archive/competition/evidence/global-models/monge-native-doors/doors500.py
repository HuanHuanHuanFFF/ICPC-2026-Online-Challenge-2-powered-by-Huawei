"""Positive actual native hard-cost recognition on two tariff modes with
nonredundant real label-specific dates. SciPy proposes finite matchings only;
saved integer LP duals + literal legal words certify every claimed minimum.
"""
from pathlib import Path
from random import Random
from itertools import combinations
from hashlib import sha256
from struct import pack
from collections import Counter
import gzip,json
import numpy as np
from scipy.optimize import linear_sum_assignment
from order_monge import propagated,uncross
from rank_tariff import truepair,det
def make():
 n=500;S=[1]*30+[32]+[1]*24+[2]+[1]*16+[41]+[1]*39+[28]+[1]*38;assert sum(S)==250;r=Random(671194);A=[];V=[]
 for k,h in enumerate(S):
  i=len(V);A.append(list(range(i,i+h)));v=(18007-5*k,1000+k%2);V+=[v]*h
  if h==2:
   x,y=A[-1];V[x]=(v[0]+4,1000);V[y]=(v[0]-4,1001)
 B=list(range(250,500));V.extend((1000+120*j,500)for j in range(250));E=[(u,v)for s,t in zip(A,A[1:])for u in s for v in t]+list(zip(B,B[1:]))+[(0,499)]
 X=[u for s in A for u in(s if len(s)==2 else r.sample(s,len(s)))];p=[]
 for b in range(10):
  group=[0]*25+[1]*25;r.shuffle(group);ia=ib=25*b
  for s in group:
   if s:p.append(B[ib]);ib+=1
   else:p.append(X[ia]);ia+=1
 pos={v:i for i,v in enumerate(p)};W=[]
 for u in range(500):
  l,r0=(r.randrange(1,4),r.randrange(1,4))if u%19==0 else(r.randrange(14,51),r.randrange(12,46));W.append((max(0,pos[u]-l),min(n-1,pos[u]+r0)))
 W[x]=W[y]=(min(pos[x],pos[y])-22,max(pos[x],pos[y])+22)
 wide={u for s in A if len(s)>=30 for u in s}
 t=next(t for t in range(196,298)if p[t]in wide and p[t+1]>=250)
 t3=next(t for t in range(223,319)if p[t]>=250 and p[t+1]in wide and p[t+2]>=250)
 return V,A,B,E,W,x,y,p,{'none':[], 'edge-on-clock':[(p[t],t),(p[t+1],t+1)],'three-on-clock':[(p[q],q)for q in range(t3,t3+3)],'edge-plus-2':[(p[t],t+2),(p[t+1],t+3)]}
def tables(V,A,B,rev):
 n=len(V);XX=[u for s in A for u in(s[::-1]if rev and len(s)==2 else s)];BS=len(B);AS=len(XX);T=[[0]*n for i in range(n)]
 for j,u in enumerate(B):
  for t in range(n-2,-1,-1):
   a=XX[min(max(t-j,0),AS-1)];T[u][t]=T[u][t+1]-det(V[a],V[u])
 for j in range(BS-1):
  for t in range(n-1):assert T[B[j]][t]-T[B[j]][t+1]<=T[B[j+1]][t]-T[B[j+1]][t+1]
 assert all(0<=T[B[-1]][t]-T[B[-1]][t+1]for t in range(n-1));c0=sum(7*p+(1+i%7)*o for i,(o,p)in enumerate(V));word=XX+B
 offset=c0+truepair(word,V)-sum(T[u][t]for t,u in enumerate(word));return T,offset,XX
def propose(T,D):
 n=len(T);BIG=10**14;A=np.full((n,n),BIG,dtype=np.int64);cols=[]
 for u,(l,r)in enumerate(D):
  ds=list(range(l,r+1));cols.append(ds);A[u,l:r+1]=T[u][l:r+1]
 rows,at=linear_sum_assignment(A);assert list(rows)==list(range(n));at=list(map(int,at))
 if any(at[u]not in cols[u]for u in rows):return None
 # Derive integer assignment duals on item allowed-edge graph, independent of
 # SciPy's floating-point internal implementation. Check strict optimality certificate.
 beta=[0]*n
 for step in range(n):
  changed=False
  for u,s in enumerate(at):
   base=beta[s]-T[u][s]
   for t in cols[u]:
    rhs=base+T[u][t]
    if beta[t]>rhs:beta[t]=rhs;changed=True
  if not changed:break
 else:raise ValueError('no finite exact dual; proposed primal was not optimal')
 alpha=[T[u][s]-beta[s]for u,s in enumerate(at)];assert all(alpha[u]+beta[t]<=T[u][t]for u in range(n)for t in cols[u])
 # Among the primary-optimal full matchings, explicitly encourage wrong A-band
 # order; this is a control of the legal uncrossing theorem, not a score metric.
 B=np.full((n,n),BIG,dtype=np.int64)
 for u in range(n):
  for t in cols[u]:
   if alpha[u]+beta[t]==T[u][t]:B[u,t]=u*t if u<250 else 0
 rows,at=linear_sum_assignment(B);assert all(B[u,t]<BIG for u,t in zip(rows,at));pi=[0]*n
 for u,t in zip(rows,at):pi[t]=int(u)
 return pi,alpha,beta
def nativelegal(pi,E,W):
 ix={u:t for t,u in enumerate(pi)}
 return all(W[u][0]<=t<=W[u][1]for u,t in ix.items())and all(ix[u]<ix[v]for u,v in E)
def main():
 V,A,B,E,W,x,y,temp,Q=make();n=len(V);c0=sum(7*p+(1+i%7)*o for i,(o,p)in enumerate(V));res={};refs={};reg={}
 for rev in (False,True):
  tag=str(int(rev));T,offset,XX=tables(V,A,B,rev);out={};e=E+([(y,x)]if rev else[(x,y)]);rr=b''.join(pack('<q',k)for row in T for k in row);refs[tag]=dict(uncompressed_sha256=sha256(rr).hexdigest(),offset=offset);Path('doors-mode-'+tag+'-table-i64le.gz').write_bytes(gzip.compress(rr,mtime=0))
  for name,ui in Q.items():
   w=W[:]
   for u,t in ui:
    a,b=w[u];w[u]=(max(t,a),min(t,b))
   pp=propagated(n,e,w)
   if pp is None:out[name]=None;continue
   D,ord0=pp;solution=propose(T,D)
   if not solution:out[name]=None;continue
   pi,alpha,beta=solution;ix={u:t for t,u in enumerate(pi)};viol=[(u,v)for u,v in e if ix[u]>ix[v]]
   word,steps=uncross(pi,e);C=c0+truepair(word,V);assert nativelegal(word,e,w);assert all(word[t]==u for u,t in ui)
   assert C==offset+sum(alpha)+sum(beta)==offset+sum(T[u][t]for t,u in enumerate(pi))==offset+sum(T[u][t]for t,u in enumerate(word));assert all(alpha[u]+beta[t]==T[u][t]for t,u in enumerate(word))
   out[name]=dict(true_min_C=C,actual_word=word,pre_uncross_primary_optimal_assignment=pi,violated_native_arrows_in_adversarial_primary_tie=len(viol),legal_uncross_exchange_count=len(steps),alpha=alpha,beta=beta,allowed_assignment_edges=sum(b-a+1 for a,b in D))
  res[tag]=out
 a=res['0']['edge-on-clock']['true_min_C'];b=res['1']['edge-on-clock']['true_min_C'];assert a!=b;budget=(a+b)//2
 rows=[f'{n} 7 {budget}']+[f'{3+i%23} {o} {p} {1+i%7}'for i,(o,p)in enumerate(V)]
 for i in range(n):rows.append(' '.join(str(0 if i==j else 1+(13*i+7*j+(i%11)*(j%9))%99)for j in range(n)))
 for i in range(n):rows.append(' '.join('0'if i==j else '0.%03d'%((i*17+j*31)%997)for j in range(n)))
 rows +=[str(len(E))]+[f'{u+1} {v+1}'for u,v in E]+[f'{l+1} {r+1}'for l,r in W];rr=('\n'.join(rows)+'\n').encode();Path('binding-doors-native-500.in.gz').write_bytes(gzip.compress(rr,mtime=0))
 # A valid P extension definitely excluded only by the supplied original dates.
 sorted_p=[u for s in A for u in s]+B;assert not nativelegal(sorted_p,E,W)and nativelegal(temp,E,W);assert max(len(s)for s in A)+1==42
 summary=dict(n=n,raw_arrows=len(E),width=42,num_native_profiles=len(set(V)),special_one_bit=[x,y],raw_dates_all_nontrivial=all(r-l<n-1 for l,r in W),post_repairable_original_P_word_rejected_by_W=True,template=temp,preselected_by_physical_template_positions=Q,hard_B=budget,raw_sha256=sha256(rr).hexdigest(),table_index=refs,branch_results=res,important='Books native conditional hard fee only. Budget chosen as arithmetic midpoint of two true branch minima at the preregistered contact on its original clock; not an ordinary score claim.')
 Path('doors500.json').write_text(json.dumps(summary,separators=(',',':'))+'\n')
 print(n,len(E),len(set(V)),x,y,Q,budget)
 for tag,z in res.items():print(tag,{k:(c['true_min_C'],c['violated_native_arrows_in_adversarial_primary_tie'],c['legal_uncross_exchange_count'])if c else None for k,c in z.items()})
if __name__=='__main__':main()
