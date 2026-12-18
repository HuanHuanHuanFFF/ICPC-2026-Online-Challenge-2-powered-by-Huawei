"""Pure combinatorial recheck of the finite M/H48 cut radii, independent of the graph, scoring code and NumPy. A sanity check on denominator, not on score signs."""
from math import comb,factorial
from itertools import permutations
from collections import Counter
def E(m):
 return sum((-1)**r*comb(m+1,r)*factorial(m-r)for r in range(m+1))+(-1)**(m+1)
def parts(m):
 return [x for x in permutations(range(m)) if all(b!=a+1 for a,b in zip((-1,*x),(*x,m)))]
def cumul(n,m,H):
 if H<m:return 0
 return E(m)*((n+1)*comb(H,m)-m*comb(H+1,m+1))
def run():
 for m in range(1,9):assert E(m)==len(parts(m))
 for n in range(2,9):
  old=tuple(range(n));d0=dict(zip((n,*old),(*old,n)));ct=Counter()
  for w in permutations(old):
   d=dict(zip((n,*w),(*w,n)));cuts=sorted(0 if u==n else u+1 for u,v in d0.items()if d[u]!=v)
   if cuts:ct[len(cuts)-1,cuts[-1]-cuts[0]]+=1
  for m in range(1,n+1):
   for H in range(m,n+1):
    assert sum(ct[m,h]for h in range(m,H+1))==cumul(n,m,H)
  assert sum(ct.values())+1==factorial(n)
 stats={m:(E(m),cumul(470,m,18),cumul(470,m,470))for m in (2,3,4,5)}
 assert stats[4][1]==11157984 and stats[5][1]==140395248 and stats[3][2]==2024539335
 print('k internal blocks / different reconnects per cut set / fixed radius18 / full span (including sentinels):',stats)
if __name__=='__main__':run()
