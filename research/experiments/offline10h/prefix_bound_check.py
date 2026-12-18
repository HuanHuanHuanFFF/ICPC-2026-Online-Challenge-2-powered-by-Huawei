"""Independent checks of the exact irreversible fee and two admissible potential families."""
from fractions import Fraction
from itertools import permutations
import random
import csv
from pathlib import Path
def one(rng,n,k):
    p=[rng.randint(1,31) for j in range(n)]
    o=[rng.randrange(77) for j in range(n)]
    if k==1:o=[0]*n
    if k==2:p=[5]*n
    if k==3:o=[2*x for x in p]
    if k==4:p=[10000]*n;o=[50000]*n
    ids=list(range(n));s=sorted(ids,key=lambda i:Fraction(o[i],p[i]))
    cost=lambda b:sum(o[i]*p[j] for w,i in enumerate(b) for j in b[w+1:])
    def prod(a,b):return sum(min(o[i]*p[j],o[j]*p[i]) for i in a for j in b)
    def exposure(i):return sum(max(0,o[i]*p[j]-p[i]*o[j]) for j in ids)
    full=cost(s)
    mass=states=gapF=gapK=0
    cache={}
    for perm in permutations(ids):
        score=cost(perm)-full;states+=1
        for h in range(n+1):
            a=perm[:h];key=tuple(sorted(a))
            area=2*cost(a)+sum(o[i]*p[i] for i in a)
            if key not in cache:
                outside=[i for i in s if i not in a];inside=[i for i in s if i in a]
                x=sum(o[i] for i in a);u=sum(p[i] for i in a)
                C=sum(exposure(i) for i in a)
                exact=2*C-2*x*u+prod(inside,inside)
                q=s[:];probes=[q[:i] for i in range(n+1)]
                byF=max(2*x*sum(p[j] for j in f)-prod(f,f) for f in probes)-2*x*u
                byK=2*C-2*x*u+max(2*prod(a,f)-prod(f,f) for f in probes)
                assert byF<=exact and byK<=exact
                assert 2*(cost(inside+outside)-full)==2*cost(inside)+sum(o[i]*p[i] for i in inside)+exact
                gapF+=exact>byF;gapK+=exact>byK
                cache[key]=(exact,byF,byK)
            t,b1,b2=cache[key];assert 0<=area+t<=2*score
            assert area+max(b1,b2)<=area+t
            mass+=1
    return n,k,states,mass,len(cache),gapF,gapK
if __name__=='__main__':
    r=random.Random(857114)
    a=[one(r,n,k) for n in range(2,9) for k in range(10 if n<8 else 6)]
    print('raw checks',len(a),[sum(y) for y in list(zip(*a))[2:]])
    with Path(__file__).with_name('evidence').joinpath('prefix-bound.csv').open('w',newline='') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow('n trial permutations prefixes sets slack_F slack_K'.split());w.writerows(a)
