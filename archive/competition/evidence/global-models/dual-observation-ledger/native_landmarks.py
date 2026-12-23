"""Two entirely original legal-range n=500 geometries. No official data.
One compiles a real hard budget to geometry; one falsifies any unusually small
universal dictionary of named order quotes. No solver benchmarking.
"""
from itertools import combinations
from math import gcd,isqrt
from random import Random
from pathlib import Path
import collections,gzip,hashlib,json
def slopes(points):
 v=set()
 for (x,y),(X,Y)in combinations(points,2):
  dx,dy=x-X,y-Y;g=gcd(abs(dx),abs(dy));assert g
  if dx<0 or dx==0 and dy<0:dx,dy=-dx,-dy
  v.add((dx//g,dy//g))
 return v
def generic():
 r=Random(772012);V=[];ds=set();attempts=0
 while len(V)<500:
  attempts+=1;pt=(r.randrange(50001),r.randrange(1,10001));new=set()
  if pt in V:continue
  for x,y in V:
   dx,dy=pt[0]-x,pt[1]-y;g=gcd(abs(dx),abs(dy))
   if dx<0 or dx==0 and dy<0:dx,dy=-dx,-dy
   e=(dx//g,dy//g)
   if e in ds or e in new:break
   new.add(e)
  else:ds.update(new);V.append(pt)
 n=len(V);assert len(ds)==n*(n-1)//2 and ds==slopes(V);moore=isqrt(n*n*(n-1))//2
 # Native bounds, all-permutations-affordable B, no rank restrictions for the impossibility statement.
 cmax=n*(max(p for o,p in V)+max(o for o,p in V))+n*(n-1)//2*max(o for o,p in V)*max(p for o,p in V)
 assert cmax<=10**15
 return V,dict(all_vectors_distinct=True,different_unoriented_chord_directions=len(ds),tried_candidates=attempts,omittable_named_pairs_at_most=moore,necessary_quoted_named_pairs_at_least=len(ds)-moore,raw_B_conservative_upper=cmax,directed_native_DAG_edges=0)
def native_raw(V,B,window,arcs,synt):
 n=len(V);rows=[f'{n} 1 {B}']+[f'{1+(i%43)} {o} {p} 1'for i,(o,p)in enumerate(V)]
 for a in range(n):
  rows.append(' '.join(str(0 if a==b else 1+(a*7+13*b+3*(a%7)*(b%11))%100 if synt else 1)for b in range(n)))
 for a in range(n):
  rows.append(' '.join('0'if a==b else (f'0.{(a+b*7+(a%9)*(b%7))%1000:03}'if synt else '0')for b in range(n)))
 rows += [str(len(arcs))]+[f'{i+1} {j+1}'for i,j in arcs]+[f'{l+1} {r+1}'for l,r in window]
 return ('\n'.join(rows)+'\n').encode()
def main():
 n=500;A=498;B=499;V=[(0,1)]*498+[(50000,1),(0,10000)];win=[(i,i+2)for i in range(498)]+[(99,400)]*2
 arcs=[(i,i+6)for i in range(492)]
 C0=sum(o+p for o,p in V);low=C0+25000000;mid=C0+499950000+50000*249;vals=collections.Counter();W=[]
 for a in range(99,401):
  for b in range(99,401):
   if a==b:continue
   c=C0+50000*(499-a)+499950000*(a<b)
   assert (c<=low)==(b<a);assert(c<=mid)==(b<a or a>=250)
   vals['geometric_joint_seats']+=1;vals['affordable_low']+=c<=low;vals['affordable_mid']+=c<=mid
   if b==a+1:vals['forward_contact_geometry']+=1;vals['forward_contact_low']+=c<=low;vals['forward_contact_mid']+=c<=mid
   if a==b+1:vals['backward_contact_geometry']+=1;vals['backward_contact_low']+=c<=low;vals['backward_contact_mid']+=c<=mid
   if a in (99,100,249,250,251,352,399,400)and (b in(99,249,250,352,399,400)or abs(a-b)==1):
    normal=iter(range(498));pi=[A if t==a else B if t==b else next(normal)for t in range(n)];W.append(dict(a=a,b=b,C=c,pi=pi))
 raw=native_raw(V,low,win,arcs,True);Path('two-landmarks-native-500.in.gz').write_bytes(gzip.compress(raw,mtime=0))
 G,gi=generic();R=native_raw(G,gi['raw_B_conservative_upper'],[(0,n-1)]*n,[],False);Path('generic-directions-native-500.in.gz').write_bytes(gzip.compress(R,mtime=0))
 ret=dict(two_landmarks=dict(n=n,window_index_base=0,normal_slots='own normal index i, inclusive [i,i+2]',a=498,b=499,exceptions_window=[99,400],raw_arrows=len(arcs),B_low=low,B_mid=mid,C0=C0,formula='C0 + 50000*(499-rank(A)) + 499950000*I[A before B]',B_low_exact_geometry='B-task before A-task',B_mid_exact_geometry='B-task before A-task OR rank(A)>=250 (0-based)',counts=dict(vals),input_sha256=hashlib.sha256(raw).hexdigest(),selected_raw_orders=W),generic=dict(n=n,input_sha256=hashlib.sha256(R).hexdigest(),**gi))
 Path('two-native-500.json').write_text(json.dumps(ret,separators=(',',':'))+'\n');print(vals);print(gi)
if __name__=='__main__':main()
