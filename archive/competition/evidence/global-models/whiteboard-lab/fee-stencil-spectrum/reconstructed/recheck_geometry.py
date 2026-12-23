#!/usr/bin/env python3
"""Independent post-reset recheck of the native two-shift-calendar theorem. Python standard library; no network, hidden inputs, or contestant code."""
import argparse,gzip,hashlib,itertools,json,math,random,sys
from fractions import Fraction as F
from pathlib import Path
from collections import Counter
W=Path(__file__).resolve().parent
def det(a):
 a=[list(x)for x in a];n=len(a)
 if not n:return 1
 den=1;sgn=1
 for k in range(n-1):
  if not a[k][k]:
   p=next((z for z in range(k+1,n)if a[z][k]),None)
   if p is None:return 0
   a[k],a[p]=a[p],a[k];sgn=-sgn
  D=a[k][k]
  for i in range(k+1,n):
   v=a[i][k]
   for j in range(k+1,n):
    q=D*a[i][j]-v*a[k][j];assert q%den==0;a[i][j]=q//den
  den=D
 return sgn*a[-1][-1]
def matrix(n,u,v,w):
 g=math.gcd(u,v);l=(u+v)//g
 return [[w.get((i,j),0)*(-1 if i!=j and (i//g)%l==0 and l%2==0 else 1)for j in range(n)]for i in range(n)]
def full_weights(n,u,v):return {(i,j):1 for i in range(n)for j in (i,i+u,i-v)if 0<=j<n}
def open_lane(m,a,b):
 L=a+b
 if m<L:return 1
 if a==b==1:
  x,y=1,1
  for _ in range(2,m+1):x,y=y,x+y
  return y
 groups=[list(range(r,m,L))for r in range(L)];r=min(range(L),key=lambda t:len(groups[t]));lay=[groups[(r+t*a)%L]for t in range(L)];h=len(lay[0]);curr=[[int(i==j)for j in range(h)]for i in range(h)]
 for t,sources in enumerate(lay):
  dst=lay[(t+1)%L];ix={x:k for k,x in enumerate(dst)};out=[[0]*len(dst)for _ in range(h)]
  for j,x in enumerate(sources):
   for q in (x+a,x-b):
    if q in ix:
     k=ix[q]
     for i in range(h):out[i][k]+=curr[i][j]
  curr=out
 for i in range(h):curr[i][i]+=1
 return det(curr)
def geom(n,u,v):
 g=math.gcd(u,v);q,r=divmod(n,g)
 return open_lane(q,u//g,v//g)**(g-r)*(open_lane(q+1,u//g,v//g)**r if r else 1)
def literal(n):
 counts=Counter()
 for w in itertools.permutations(range(n)):
  d={j-i for i,j in enumerate(w)}-{0}
  if len(d)==2:counts[max(d),-min(d)]+=1
 allcards=0
 for u in range(1,n):
  for v in range(1,n):
   x=det(matrix(n,u,v,full_weights(n,u,v)));assert x==geom(n,u,v)==counts[u,v]+1;allcards+=x-1
 return allcards+1
def micro_native():
 rng=random.Random(805729);q=0;marg=0;vectors=[]
 for t in range(12):
  n=5+t%3;u,v=((1,1),(1,2),(2,3),(2,2))[t%4];P=[rng.randrange(1,25)for _ in range(n)];O=[rng.randrange(90)for _ in range(n)];Q=[rng.randrange(1,90)for _ in range(n)];G=[[rng.randrange(101)for _ in range(n)]for _ in range(n)];R=[[rng.randrange(1001)for _ in range(n)]for _ in range(n)];edges=[(i,j)for i in range(n)for j in range(i+1,n)if rng.random()<.15];win=[(rng.randrange(i+1),rng.randrange(i,n))if t%4==1 else(0,n-1)for i in range(n)];A={(i,j):rng.randrange(1,4)for i,j in full_weights(n,u,v)if win[i][0]<=j<=win[i][1]};M=matrix(n,u,v,A);Z=det(M);one={};pair={};truth=Counter();tW=0;C=H=RR=Vi=0
  def ban(es):
   b=[r[:]for r in M]
   for i,j in es:b[i][j]=0
   return det(b)
  for e in A:one[e]=Z-ban([e])
  for e,f in itertools.combinations_with_replacement(A,2):
   pair[e,f]=pair[f,e]=one[e]if e==f else Z-ban([e])-ban([f])+ban([e,f]);marg+=1
  for dst in itertools.permutations(range(n)):
   es=list(enumerate(dst))
   if any(e not in A for e in es):continue
   mult=math.prod(A[e]for e in es);tW+=mult
   for e,f in itertools.combinations_with_replacement(es,2):truth[e,f]+=mult
   w=sorted(range(n),key=dst.__getitem__);c=sum(O[i]*P[j]for t1,i in enumerate(w)for j in w[t1+1:]);h=sum(Q)+sum(G[i][j]for i,j in zip(w,w[1:]));rr=sum(R[i][j]for i,j in zip(w,w[1:]));vi=sum(dst[i]>=dst[j]for i,j in edges);C+=mult*c;H+=mult*h;RR+=mult*rr;Vi+=mult*vi
  assert Z==tW
  for e,f in itertools.combinations_with_replacement(sorted(A),2):assert pair[e,f]==truth[e,f]
  c=h=rr=vi=0
  for (i,j),a in A.items():
   for (k,l),b in A.items():
    mass=pair[(i,j),(k,l)]
    if j<l:c+=mass*O[i]*P[k]
    if j+1==l:h+=mass*G[i][k];rr+=mass*R[i][k]
    if(i,k)in edges and j>=l:vi+=mass
  assert(C,H,RR,Vi)==(c,h+sum(Q)*Z,rr,vi);vectors.append([n,u,v,Z,C,H,RR,Vi]);q+=math.factorial(n)
 return dict(actual_permutations=q,weighted_cell_pairs=marg,native_C_H_R_DAG_vectors=vectors)
def fib_bounds():
 assert 3**33*2**17*1000**100<1617**100
 assert 167**225*9**29*1000**508<75**225*1617**508
 assert 1617**2-1617*1000-1000**2<0
 p=F(29,254);t=F(167,75);assert (1-p)*t+p*9==3 and(1-p)*(t-3)**2+p*36==F(116,25)
 return True
def verified_raw_census():
 path=W/'signed-census-n500.csv.gz';compressed=path.read_bytes();raw=gzip.decompress(compressed);dig=hashlib.sha256(compressed).hexdigest()
 assert dig=='ebca16299284edaf3240018da38b3b7c5a0ec58dcc1150616152d04c8d8f395c'
 rows=[tuple(map(int,r.split(b',')))for r in raw.splitlines()[1:]]
 n=500;assert [(i,j)for i,j,x in rows]==[(i,j)for i in range(1,n)for j in range(i,n)]
 assert min(x for i,j,x in rows)>=1
 S=1+sum(x-1 for i,j,x in rows if i==j);U=sum(2*(x-1)for i,j,x in rows if i!=j)
 return dict(rows=len(rows),sha256=dig,symmetric_including_identity=str(S),asymmetric_nonidentity=str(U),union=str(S+U))
def measured_finite(old,tab):
 # Only read the already restored byte-identical compressed archive; this never starts a new census.

 n=500;A=[1,1];K=[0,0]
 for i in range(2,n+1):A.append(A[-1]+A[-2]);K.append(K[-1]+K[-2]+A[i-2])
 sumN=1;sumM=sumD=sumI=0
 for d in range(1,n):
  size=[len(range(r,n,d))for r in range(d)];N=math.prod(A[m]for m in size);swaps=sum(K[m]*(N//A[m])for m in size);pe=[F(A[i//d]*A[size[i%d]-i//d-2],A[size[i%d]])for i in range(n-d)];assert sum(pe,F(0))*N==swaps;C=0;s=0
  for i,p in enumerate(pe):
   if i>=d:s-=pe[i-d]
   C+=p*s;s+=p
  crossing=C*N;assert F(crossing).denominator==1;sumN+=N-1;sumM+=2*swaps;sumD+=2*d*swaps;sumI+=(2*d-1)*swaps-2*int(crossing)
 uneq=int(tab['asymmetric_nonidentity']);V=sumN+uneq;assert (str(sumN),str(uneq),str(V))==(tab['symmetric_including_identity'],old['all_unequal_nonidentity'],old['all_distinct_words']);out={}
 for lab,S,maximum in [('mover_fraction',sumM,n),('mean_abs_shift',sumD,n*(n-1)),('inversions_per_task',sumI,n*(n-1)//2)]:
  L=F(S,n*V);width=F(uneq*maximum,n*V);out[lab]=[float(L),float(width)]
 return dict(symmetric_distinct_including_identity=str(sumN),intervals_from_restored_integer_census=out)
def run(big_tiny=False):
 prev=json.loads((W/'pre-reset-receipts.json').read_text())['completed']['signed_census'];counts=[literal(n)for n in range(2,10 if big_tiny else 9)];ref=[2,6,15,33,64,119,207,345];assert counts==ref[:len(counts)]
 native=geom(500,7,9);assert native==425594550189497561796178606103316110190298531701695116859809392165344
 fib=geom(500,1,1);assert fib==int(prev['largest'])
 tab=verified_raw_census()
 return {'post_reset_independent_verifier':True,'verified_present_census':tab,'tiny_family':counts,'tiny_n_max':len(counts)+1,'integer_spectral_comparisons':fib_bounds(),'physical_weighted_checks':micro_native(),'500_open_7_9':str(native),'500_open_1_1':str(fib),'symmetric_finite':measured_finite(prev,tab)}
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('--n9',action='store_true');ap.add_argument('--save',action='store_true');o=run(ap.parse_args().n9);s=json.dumps(o,indent=2)+'\n';print(s,end='')
 if '--save'in sys.argv:(W/'rechecked-geometry.json').write_text(s)
