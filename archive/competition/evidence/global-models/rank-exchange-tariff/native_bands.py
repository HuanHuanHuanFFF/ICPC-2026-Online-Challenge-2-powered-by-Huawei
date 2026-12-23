"""Original n=500 two-track banded poset. Tracks contain genuine antichain
bands with identical native (O,p) within a band except the deliberately split
special pair. Native cost analysis only; arbitrary S/R do not get conflated
with a minimum-fee objective.
"""
from rank_tariff import *
from collections import Counter
from random import Random
from hashlib import sha256
from pathlib import Path
from math import factorial,comb
import json,gzip
def native():
 r=Random(2927701);n=500
 def sizes(rect,interval,total):
  w=[]
  for q in rect:w+=([1]*interval+[q]+[1]*interval)
  assert sum(w)<total;return [1]*((total-sum(w))//2)+w+[1]*(total-sum(w)-(total-sum(w))//2)
 A=sizes([42,31,2,39],4,250);B=sizes([35,44,35],5,250);assert A.count(2)==1
 bands=[];arrows=[];V=[];tracks=[]
 for sizes0 in (A,B):
  T=[]
  for h in sizes0:
   k=len(V);node=list(range(k,k+h));a=(r.randrange(10,49000),r.randrange(5,9500));V.extend([a]*h)
   if T:arrows.extend((u,v)for u in T[-1]for v in node)
   T.append(node);bands.append(node)
  tracks.append(T)
 x,y=next(k for k in tracks[0]if len(k)==2);V[x]=(48000,11);V[y]=(10,9300)
 astart=tracks[0][0][0];bend=tracks[1][-1][0];assert len(tracks[0][0])==len(tracks[1][-1])==1
 arrows.append((astart,bend));D=arrowsFromV(V);pre,suc=closure(n,arrows);window=[(p.bit_count(),n-1-s.bit_count())for p,s in zip(pre,suc)]
 return V,tracks,bands,arrows,window,x,y,astart,bend
def raw(V,arcs,W,budget):
 n=len(V);v=[f'{n} 7 {budget}']+[f'{5+(i%17)} {o} {p} {1+(i%9)}'for i,(o,p)in enumerate(V)]
 for i in range(n):v.append(' '.join(str(0 if j==i else 1+(i*7+19*j+(i%5)*(j%13))%100)for j in range(n)))
 for i in range(n):v.append(' '.join('0'if j==i else '0.%03d'%((i+3*j+i*j)%997)for j in range(n)))
 v +=[str(len(arcs))]+[f'{i+1} {j+1}'for i,j in arcs]+[f'{l+1} {r+1}'for l,r in W]
 return ('\n'.join(v)+'\n').encode()
def calendar(pi,edges,w):
 p={x:i for i,x in enumerate(pi)};return len(p)==len(w)and all(p[x]<p[y]for x,y in edges)and all(w[x][0]<=p[x]<=w[x][1]for x in p)
def tpaths(V,T,bands,reverse=False):
 # canonical numeric occurrences (bands share native vectors); for x,y use the
 # selected orientation. x and y are DIFFERENT vectors, so distinct singleton types.
 X,Y=[[v for S in tr for v in (S[::-1]if reverse and len(S)==2 else S)]for tr in T]
 classid={v:(v if len(S)==2 else S[0])for S in bands for v in S}
 m=len(X);n=len(Y);C0=sum(7*p+(1+i%9)*o for i,(o,p)in enumerate(V));IO=[0];JO=[0]
 for k in X:IO.append(IO[-1]+V[k][0])
 for k in Y:JO.append(JO[-1]+V[k][0])
 BIG=10**30;w=n+1;N=(m+1)*w
 # edge a_first -> b_last forbids only the all-B-before-all-A state (0,n).
 pred=[BIG]*N;suf=[BIG]*N;pred[0]=C0;suf[-1]=0
 def jump(i,j):
  O=IO[i]+JO[j]
  if i<m:yield (i+1,j,X[i],O*V[X[i]][1])
  if j<n and not(i==0 and j+1==n):yield(i,j+1,Y[j],O*V[Y[j]][1])
 for i in range(m+1):
  for j in range(n+1):
   k=i*w+j
   if pred[k]==BIG:continue
   for I,J,x,e in jump(i,j):
    h=I*w+J;c=pred[k]+e
    if c<pred[h]:pred[h]=c
 for i in range(m,-1,-1):
  for j in range(n,-1,-1):
   k=i*w+j
   if k!=N-1 and not(i==0 and j==n):suf[k]=min(e+suf[I*w+J]for I,J,x,e in jump(i,j))
 assert pred[-1]==C0+suf[0]
 # Every track occurrence slot may choose any remaining label of its own raw
 # band except the special oriented slots, whose identities are fixed.
 C={};geo={};best={};capture={}
 for i in range(m+1):
  for j in range(n+1):
   w0=i*w+j
   if pred[w0]==BIG:continue
   for I,J,x,e in jump(i,j):
    for K,L,y,f in jump(I,J):
     u,v=classid[x],classid[y];c=pred[w0]+e+f+suf[K*w+L];key=(u,v);rank=i+j
     if u==v and x==y:continue
     if key not in C:C[key]=c
     elif c<C[key]:C[key]=c
     geo[key]=geo.get(key,0)|(1<<rank)
     if key not in best or c<best[key][0]:best[key]=c,i,j,x,y,K,L
 def reconstruct(key):
  c,i,j,x,y,K,L=best[key];left=[];right=[]
  while i or j:
   tx=(i>0 and pred[(i-1)*w+j]+(IO[i-1]+JO[j])*V[X[i-1]][1]==pred[i*w+j])
   if tx:i-=1;left.append(X[i])
   else:
    j-=1;assert pred[i*w+j]+(IO[i]+JO[j])*V[Y[j]][1]==pred[i*w+j+1];left.append(Y[j])
  i,j=K,L
  while i<m or j<n:
   for I,J,z,e in jump(i,j):
    if e+suf[I*w+J]==suf[i*w+j]:right.append(z);i,j=I,J;break
   else:assert False
  return left[::-1]+[x,y]+right,c
 return pred[-1],C,geo,reconstruct,classid
def main():
 V,T,bands,E,W,x,y,aa,bb=native();n=len(V);U=E+[(x,y)];D=arrowsFromV(V);g0=RankTariff(n,E,D);g1=RankTariff(n,U,D)
 assert g0.g>0 and g1.g==0
 # Both soft oriented internal orderings; new compared with original P alone.
 p,ca,ga,ra,cl=tpaths(V,T,bands,False);q,cb,gb,rb,_=tpaths(V,T,bands,True)
 pb=min(p,q);bound=p+(abs(p-q)//9 if p!=q else 1);assert pb<=p<=bound
 Cpre={k:min(ca.get(k,10**30),cb.get(k,10**30))for k in ca.keys()|cb.keys()};Gpre={k:ga.get(k,0)|gb.get(k,0)for k in ga.keys()|gb.keys()}
 nn=Counter(cl.values());lost=[];lostgoods=[];kept=[]
 def hist(C,G):
  aa=Counter()
  for (u,v),mask in G.items():
   mult=nn[u]*nn[v]-(nn[u]if u==v else 0);assert mult>0
   aa['true_geometric_named_directed_contacts']+=mult
   if C[u,v]<=bound:aa['true_affordable_named_directed_contacts']+=mult
  return dict(aa)
 pre,post=hist(Cpre,Gpre),hist(ca,ga)
 for k,c in Cpre.items():
  if c<=bound and ca.get(k,10**30)>bound:
   lost.append(k)
   if x not in k and y not in k and k in ca and Gpre[k]==ga[k]:lostgoods.append(k)
 chosen=sorted(lostgoods,key=lambda k:-(ca[k]-bound))[:2]
 choices={}
 for k in chosen:
  c0=Cpre[k];r0=ra if ca.get(k,10**30)==c0 else rb
  w0,cw0=r0(k);w1,cw1=ra(k)
  assert cw0==c0 and cw1==ca[k] and calendar(w0,E,W)and calendar(w1,U,W)
  a,b=next((i,j)for i,j in zip(w0,w0[1:])if(cl[i],cl[j])==k)
  # Relabel in equal bands so the same chosen identities are adjacent in both.
  cc,dd=next((i,j)for i,j in zip(w1,w1[1:])if(cl[i],cl[j])==k)
  if a!=cc:
   tmp={a:cc,cc:a};w1=[tmp.get(i,i)for i in w1];dd=tmp.get(dd,dd)
  if b!=dd:
   assert b!=a and dd!=a
   tmp={b:dd,dd:b};w1=[tmp.get(i,i)for i in w1]
  C0=sum(7*p+(1+i%9)*o for i,(o,p)in enumerate(V))
  assert calendar(w1,U,W)and truepair(w1,V)+C0==cw1 and(a,b)in zip(w1,w1[1:])
  choices[str((a,b))]=dict(named_contact=[a,b],same_unbudgeted_start_bitmask=str(Gpre[k]),before_min=cw0,after_min=cw1,before_full_word=w0,after_full_word=w1)
 # Six native before words placing the two special A jobs and a third middle B
 # task immediately after their ancestor union.
 P,S=closure(n,E);z=next(j for band in T[1]for j in band if D[min(x,j),max(x,j)]+D[min(j,y),max(j,y)]!=0 and not(P[x]>>j&1 or S[x]>>j&1 or P[y]>>j&1 or S[y]>>j&1))
 tri=det((V[y][0]-V[x][0],V[y][1]-V[x][1]),(V[z][0]-V[x][0],V[z][1]-V[x][1]));assert tri
 I=P[x]|P[y]|P[z];left=[i for i in range(n)if I>>i&1];tail=[i for i in range(n)if i not in{x,y,z}and not I>>i&1]
 six=[left+list(raw3)+tail for raw3 in ((x,y,z),(y,z,x),(z,x,y),(x,z,y),(z,y,x),(y,x,z))]
 assert all(calendar(w,E,W)for w in six)
 C0=sum(7*p+(1+i%9)*o for i,(o,p)in enumerate(V));sixc=[C0+truepair(w,V)for w in six];assert sum(sixc[:3])-sum(sixc[3:])==tri
 r=Random(416587);ref=T[0][0]+[];aa0=[]
 for h in range(72):
  a,b=[[x for s in tr for x in (r.sample(s,len(s))if len(s)!=2 else s)]for tr in T]
  pi=[];i=j=0
  while i<len(a)or j<len(b):
   if i<len(a)and(j==len(b)or(j==len(b)-1 and not i)or r.randrange(len(a)-i+len(b)-j)<len(a)-i):pi.append(a[i]);i+=1
   else:pi.append(b[j]);j+=1
  assert calendar(pi,U,W);true=C0+truepair(pi,V);aa0.append((pi,true,g1.val(pi)))
 intercept=aa0[0][1]-aa0[0][2];assert all(cc==v+intercept for pi,cc,v in aa0)
 count=(comb(500,250)-1)
 for band in bands:count*=factorial(len(band))
 costs=dict(before_Cmin=pb,after_Cmin=p,reverse_special_order_Cmin=q,common_B=bound,before=pre,after=post,old_only_cohort_contacts=len(lost),old_only_cohort_contacts_both_geometrically_possible_with_identical_entire_start_domain=len(lostgoods),examples=choices)
 raws={}
 for name,edge in [('before',E),('after',U)]:
  rr=raw(V,edge,W,bound);fq='one-arrow-'+name+'-500.in.gz';Path(fq).write_bytes(gzip.compress(rr,mtime=0));raws[name]=sha256(rr).hexdigest()
 import struct
 rawtab=b''.join(struct.pack('<q',a)for row in g1.table for a in row);Path('exact-after-slot-tariff-i64le.gz').write_bytes(gzip.compress(rawtab,mtime=0))
 data=dict(n=n,physical_zero_based=True,arcs_before=len(E),arcs_after=len(U),one_added_arrow=[x,y],distinct_native_O_p=len(set(V)),width_before=max(map(len,T[0]))+max(map(len,T[1])),width_after=max(map(len,T[0]))+max(map(len,T[1])),broad_original_dates_redundant_before_and_after=True,band_sizes_by_track=[[len(s)for s in tr]for tr in T],geometry_before_orders=str(count),geometry_after_orders=str(count//2),before_tariff_modulus=g0.g,after_tariff_modulus=g1.g,unions_in_rank_tariff_after=g1.pulls,zero_based_original_arcs_input_sha256=raws,post_i64le_row_major_slot_table_uncompressed_sha256=sha256(rawtab).hexdigest(),post_table_total_invoice_intercept=intercept,post_direct_random_tariff_vs_true_orders=72,pre_six_seat_witness_ids=[x,y,z],pre_six_raw_intercept_inclusive_costs=sixc,pre_six_actual_words=six,pre_three_vs_three_fee_contrast=tri,all_contact_support=costs,one_post_sample=aa0[0][:2])
 Path('one-arrow-native-500.json').write_text(json.dumps(data,separators=(',',':'))+'\n')
 print({k:data[k]for k in('arcs_before','arcs_after','width_before','distinct_native_O_p','before_tariff_modulus','after_tariff_modulus','pre_three_vs_three_fee_contrast')});print({k:v for k,v in costs.items()if k!='examples'});print([(k,v['before_min'],v['after_min'])for k,v in choices.items()])
if __name__=='__main__':main()
