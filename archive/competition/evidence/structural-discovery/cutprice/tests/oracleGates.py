"""Known-target representation only. Generator never imports or opens this script's outputs."""
from pathlib import Path
import csv,functools,collections,itertools
base=Path(__file__).resolve().parents[1]; art=base.parent/'artifact'
def cover(p,q,new=False,detail=False):
 pos={v:i for i,v in enumerate(p)};old=set(zip(p,p[1:]));d=[i for i in range(len(p)-1) if pos[q[i]]>pos[q[i+1]]]
 @functools.cache
 def dp(z,pend):
  if z==len(d): return (0,())
  e=d[z];ans=(1000000,())
  for a in range(max(pend,e-1),min(len(q),e+2)):
   for h in (1,2):
    if new and (h==1 or (q[a:a+h] and (len(q[a:a+h])!=2 or tuple(q[a:a+h]) in old))): continue
    if a+h>len(q) or not a-1<=e<a+h:continue
    k=z
    while k<len(d) and d[k]<=a+h-1:k+=1
    v,t=dp(k,a+h); ans=min(ans,(v+1,((a,h),)+t))
  return ans
 n,gg=dp(0,0)
 if n<1000000:
  a=0
  for s,h in gg+((len(q),0),):
   assert all(pos[q[i]]<pos[q[i+1]] for i in range(a,s-1))
   a=s+h
 return (n,len(d),gg) if detail else (n,len(d))
def brute(p,q,new=False):
 n=len(q);old=set(zip(p,p[1:]));ix={x:i for i,x in enumerate(p)}
 def rec(i,seg,g):
  if i==n:return g
  ans=n+1
  if seg==0 or ix[q[i]]>ix[q[i-1]]:ans=min(ans,rec(i+1,seg+1,g))
  for h in (1,2):
   if i+h<=n and (not new or h==2 and tuple(q[i:i+h])not in old):ans=min(ans,rec(i+h,0,g+1))
  return ans
 return rec(0,0,0)
def main():
 for q in itertools.permutations(range(5)):
  for flags in (False,True):
   assert cover(list(range(5)),q,flags)[0]==brute(list(range(5)),q,flags),(q,flags)
 f=csv.DictWriter((base/'raw/oracle-gates.csv').open('w'),fieldnames='graph transition n desc min_gates min_novel_gates'.split());f.writeheader();counts=collections.Counter();nc=collections.Counter()
 for gid in range(10):
  paths=[list(map(int,x.split()[2:])) for x in (art/'recdata'/f'{gid}.log').read_text().splitlines() if x.startswith('REC ')]
  end=list(map(int,(art/'recdata'/f'{gid}.out').read_text().split()))
  if end!=paths[-1]:paths.append(end)
  for t,(p,q) in enumerate(zip(paths,paths[1:])):
   v,d=cover(p,q);v2,_=cover(p,q,True);f.writerow(dict(graph=gid,transition=t,n=len(p),desc=d,min_gates=v,min_novel_gates=v2));counts[v]+=1;nc[v2]+=1
 print('oracle general',dict(sorted(counts.items())));print('novel-only',dict(sorted(nc.items())))
if __name__=='__main__':main()
