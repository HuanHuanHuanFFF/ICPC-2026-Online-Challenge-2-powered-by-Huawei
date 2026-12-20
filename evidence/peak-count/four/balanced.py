"""Exploratory inequalities only for the two positive and two negative special triangles."""
import os
for env in ("OMP_NUM_THREADS","OPENBLAS_NUM_THREADS","MKL_NUM_THREADS"):
    os.environ[env]="1"
from collections import Counter
from itertools import product,combinations
from time import perf_counter
from scipy.optimize import linprog,OptimizeWarning
from scipy.sparse import coo_matrix
from math import prod
import warnings


# State labels 0..2 are H, 3..5 are E in complementary order, 6 is D, 7 is L.
rays=((-1,-1,-1,-1,-1,-1,0,0),(0,-1,-1,-1,0,0,0,1),
      (-1,0,0,0,0,0,0,1),(0,0,0,1,0,0,0,1))
level=(0,0,0,1,1,1,1,2)
group=(0,0,0,1,1,1,2,3)
point=(0,1,1,2,3,3,4,5)
adj=((0,3),(0,4),(1,2),(1,3),(1,4),(2,5),(3,5))
normal=((0,1),(0,2),(1,3))


def label(x,r):
    if x>=6:return x
    return 3*(x//3)+(x-r)%3


def central():
    # Fix pivot at site 0, orient the pair increasingly. Each symbol
    # represents one orbit under the joint permutation of H and E labels.
    contexts=[(i,j) for i in (0,3,6,7) for j in (0,3,6,7)]
    contexts+=[(i,j) for i in (0,3) for j in (1,4)]
    for arrow in [(0,4),(0,6),(0,7),(3,7)]:
        for a in contexts:
            for b,c in list(combinations(contexts,2))+[(r,r) for r in contexts]:
                left,right=zip(arrow,a,b,c)
                if any(level[x[0]]+level[x[1]]!=level[x[2]]+level[x[3]]
                       for x in (left,right)):continue
                yield left,right


def data():
    profiles=list(product(range(6),range(4),range(4),range(4)))
    keys=list(dict.fromkeys((a,b,min(c,d),max(c,d)) for a,b,c,d in profiles))
    ids={key:i for i,key in enumerate(keys)}
    n=len(keys)
    def ix(row):
        a,b,c,d=row
        return ids[a,b,min(c,d),max(c,d)]
    def var(state,j,r):
        a=point[label(state[j],r)]
        return ix((a,group[state[j^1]],group[state[j^2]],group[state[j^3]]))
    terms=[]
    for u,v in central():
        row=[]
        for j in range(1,4):
            for r in range(3):
                for t,values in enumerate(rays):
                    diff=(1 if j<2 else -1)*(values[label(v[j],r)]-values[label(u[j],r)])
                    if diff:
                        row.append((diff,t*n+var(u,j,r),t*n+var(v,j,r),8*n+t))
        terms.append(row)
    arcs=set()
    for row in profiles:
        for pos in range(4):
            for i,j in (adj if pos==0 else normal):
                if row[pos]!=i: continue
                a,b=ix(row),ix(row[:pos]+(j,)+row[pos+1:])
                arcs.add((a,b) if pos<2 else (b,a))
    weights=Counter()
    for row in profiles:
        weights[ix(row)]+=(1,2,1,2,1,1)[row[0]]*prod((3,3,1,1)[v] for v in row[1:])
    assert sum(weights.values())==4096
    return n,terms,arcs,weights


def examine(target,rounds=16):
    start=perf_counter()
    n,terms,arcs,weights=data()
    print("instances of fixed inequalities",n,len(terms),len(arcs),flush=True)
    ii,jj,val,rhs=[],[],[],[]
    def row(constant,cols):
        for j,w in cols:
            ii.append(len(rhs));jj.append(j);val.append(w)
        rhs.append(constant)
    for t in range(4):
        a=t*n
        for i in range(n):row(0,[(a+i,1),(a+i+4*n,1),(8*n+t,-1)])
        for i,j in sorted(arcs):row(0,[(a+i,1),(a+i+4*n,1),(a+j+4*n,-1)])
        row(0,[(8*n+t,target)]+[(a+i,-w) for i,w in weights.items()])
    row(1,[(8*n+t,1) for t in range(4)])
    objective=[-weights[i%n] if i<4*n else 0 for i in range(8*n+4)]
    for run in range(rounds):
        mat=coo_matrix((val,(ii,jj)),shape=(len(rhs),8*n+4))
        with warnings.catch_warnings():
            warnings.simplefilter("ignore",OptimizeWarning)
            sol=linprog(objective,A_ub=mat,b_ub=rhs,method="highs-ds",options={"threads":1})
        assert sol.success
        x=sol.x
        count=0
        for rel in terms:
            cols=Counter()
            for s,i,j,c in rel:
                if s>0:
                    if x[i]+x[j]>x[c]+1.e-10:
                        cols[i]+=s;cols[j]+=s;cols[c]-=s
                else:cols[i if x[i]<x[j] else j]+=s
            if sum(x[j]*v for j,v in cols.items())>1.e-8:
                row(0,cols.items());count+=1
        print(run,-sol.fun,len(rhs),x[-4:],count,round(perf_counter()-start,2),flush=True)
        if not count or -sol.fun<target-1.e-6:break


if __name__=="__main__":
    examine(1121,4)
