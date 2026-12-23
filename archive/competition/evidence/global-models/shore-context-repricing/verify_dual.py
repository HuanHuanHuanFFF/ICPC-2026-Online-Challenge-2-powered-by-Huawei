"""Independent arbitrary-precision forward DP summing the raw true adjacency coefficients. No solver includes."""
import csv,sys,json,itertools,hashlib
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
def inspect(g,old,par,W,h,rs):
 n=g.n;u,v=W;e=[x for x in old if x not in W];m=len(e);X=g.Q+par['G_milli'];B=g.B;sN=500000*X;a={x:set()for x in old};db={x:[]for x in old}
 for i,j in g.D:db[j].append(i)
 for y in old:
  for x in db[y]:a[y].add(x);a[y].update(a[x])
 P=[x[2]for x in g.jobs];O=[x[1]for x in g.jobs];pw=P[u]+P[v];ow=O[u]+O[v]
 def arc(x,y):return 0 if x<0 or y<0 else 500000*g.S[x*n+y]-X*g.R[x*n+y]
 L=[];R=[]
 for i,x in enumerate(e):
  lo,hi=[t-1 for t in g.W[x]];L.append(x in a[u]or x in a[v]or max(lo,h+2+max(0,i-h))>min(hi,h+2+min(i,m-h-1)));R.append(u in a[x]or v in a[x]or max(lo,max(0,i-m+h))>min(hi,min(i,h-1)))
 if any(x and y for x,y in zip(L,R)):raise ArithmeticError
 L0={x for i,x in enumerate(e)if L[i]};R0={x for i,x in enumerate(e)if R[i]}
 for x in set(L0):L0.update(a[x])
 R0.update(x for x in e if a[x]&R0)
 tag=[0 if x in L0 else 1 if x in R0 else -1 for x in e];assert tag.count(-1)==int(rs[-1]['free'])
 best=rs[-1];den=int(best['den']);tt=int(best['toll']);masks=[list(map(int,r['anchor_right_mask']))for r in rs]
 assert den==2*len(masks)and all(len(x)==m for x in masks)
 user0=[den*(O[x]*pw-P[x]*ow)for x in e];user1=[0]*m
 for j,y in enumerate(e):
  for i in range(j):
   x=e[i];d=O[y]*P[x]-O[x]*P[y]
   if x in a[y]:continue
   if tag[i]!=-1:user0[j]+=den*d*tag[i]
   elif tag[j]!=-1:user1[i]+=den*d*(1-tag[j])
   elif d>=0:
    alpha=sum(1+r[i]-r[j]for r in masks);user1[i]+=alpha*d;user1[j]-=alpha*d
   else:
    alpha=sum(2-r[i]-r[j]for r in masks);user1[i]+=alpha*d;user0[j]+=(den-alpha)*d
 c0=0;length=g.L
 for x in [u,v]+e:
  c0+=length*P[x]+O[x]*g.jobs[x][3];length+=O[x]
 # State keyed by the last physical name seen on each side; run transitions forward. Initially empty left starts for free, right starts at the second word name.
 z={( -1,v):0};scale=den*B
 for i,x in enumerate(e):
  nz={};ul=tt-sN*user0[i];ur=-sN*user1[i]
  for (l,r),val in z.items():
   if tag[i]!=1:
    k=(x,r);p=val+ul+scale*arc(l,x)
    if k not in nz or p>nz[k]:nz[k]=p
   if tag[i]!=0:
    k=(l,x);p=val+ur+scale*arc(r,x)
    if k not in nz or p>nz[k]:nz[k]=p
  z=nz
 bestval=max(value+scale*arc(l,u)for (l,r),value in z.items())
 rel=bestval+scale*(arc(u,v)-(500000*par['G_milli']-X*par['R_milli']))-sN*den*(c0-par['C'])-tt*h
 assert rel==int(best['upper']),(rel,best)
 return dict(winner_bound=str(rel),den=den,free=tag.count(-1),required_word=[u+1,v+1],phase=h,rounds=len(rs))
def main():
 out=[]
 for fn in sorted((H/'proof-dual').glob('*.tsv')):
  ns=fn.stem;g=Instance.read(Path(sys.argv[1])/(ns+'.in'));pp=V/'runs/native-gale-dev'/ns/'b0-native.out';old=[int(x)-1 for x in pp.read_bytes().split()];par=g.judge(pp,True);assert par['legal']
  groups=itertools.groupby(csv.DictReader(fn.open(),delimiter='\t'),key=lambda r:(r['u'],r['v'],r['h']))
  for (u,v,h),rows in groups:
   rr=list(rows);w=min(range(len(rr)),key=lambda i:int(rr[i]['upper'])/int(rr[i]['den']))
   if int(rr[w]['upper'])<=0:out.append(dict(case=ns,parent=par['order_sha256'],**inspect(g,old,par,[int(u)-1,int(v)-1],int(h),rr[:w+1])))
 assert len(out)==54;print(json.dumps({'certificates':out},separators=(',',':')))
if __name__=='__main__':main()
