"""Exploratory linear inequalities for four fixed factors only. Not an exact certificate."""
import os
for variable in ("OMP_NUM_THREADS","OPENBLAS_NUM_THREADS","MKL_NUM_THREADS"):
    os.environ[variable]="1"
from itertools import product,combinations
from math import prod
import warnings
from scipy.optimize import linprog, OptimizeWarning
from scipy.sparse import coo_matrix


def classes(sign):
    # Each entry is (weight, gain offset, strict successors).
    if sign==0:
        return ((2,-1,{1,2}),(4,0,{2}),(2,1,set()))
    entries=((3,-1,{1,2,3}),(3,0,{3}),(1,0,set()),(1,3,set()))
    if sign==1:
        return entries
    return tuple((n,-d,{i for i,(_,_,other) in enumerate(entries) if j in other})
                 for j,(n,d,_) in enumerate(entries))


def test(signs,mode,inspect=False):
    data=list(map(classes,signs))
    tuples=list(product(*(range(len(row)) for row in data)))
    n=len(tuples)
    ids={row:i for i,row in enumerate(tuples)}
    w=[prod(row[j][0] for j,row in zip(t,data)) for t in tuples]
    ii,jj,vv,y=[],[],[],[]
    conflict=[set() for v in tuples]
    def add(rhs,*entries):
        for col,val in entries:
            ii.append(len(y));jj.append(col);vv.append(val)
        y.append(rhs)
    for i in range(n):
        add(1,(i,1),(i+n,1))
    for i,j in combinations(range(n),2):
        a,b=tuples[i],tuples[j]
        rel=[(1 if v in data[l][u][2] else -1 if u in data[l][v][2] else 0)
             for l,(u,v) in enumerate(zip(a,b))]
        dif=[l for l in range(4) if a[l]!=b[l]]
        if all(rel[l]==1 for l in dif):
            conflict[i].add(j)
            if len(dif)==1: add(0,(i,1),(i+n,1),(j+n,-1))
        elif all(rel[l]==-1 for l in dif):
            conflict[i].add(j)
            if len(dif)==1: add(0,(j,1),(j+n,1),(i+n,-1))
        elif mode:
            dq=[row[v][1]-row[u][1] for u,v,row in zip(a,b,data)]
            if any(rel[l] and rel[l]*(sum(dq)-dq[l])>=0 for l in dif):
                conflict[i].add(j)
                if mode==1:
                    add(1,(i,1),(j,1))
                else:
                    entries=[(i,1),(j,1)]
                    rhs=1
                    if all(rel[l] for l in dif):
                        low=ids[tuple(v if r<0 else u for u,v,r in zip(a,b,rel))]
                        high=ids[tuple(v if r>0 else u for u,v,r in zip(a,b,rel))]
                        entries+=[(low,1),(low+n,1),(high+n,-1)]
                        rhs=0
                    add(rhs,*entries)
    for passes in range(50):
        mat=coo_matrix((vv,(ii,jj)),shape=(len(y),2*n))
        with warnings.catch_warnings():
            warnings.simplefilter("ignore",OptimizeWarning)
            sol=linprog([-v for v in w]+[0]*n,A_ub=mat,b_ub=y,options={"threads":1})
        if mode<3 or -sol.fun<=1120+1.e-6:break
        support={i for i,x in enumerate(sol.x[:n]) if x>1.e-7}
        before=len(y)
        for i in support:
            for j in conflict[i]&support:
                for k in conflict[j]&conflict[i]&support:
                    if sol.x[i]+sol.x[j]+sol.x[k]>1+1.e-7:
                        add(1,(i,1),(j,1),(k,1))
        if before==len(y):break
    assert sol.success
    if inspect:
        for i,x in enumerate(sol.x[:n]):
            if x>1.e-8:
                print(''.join(('HEDL' if sign else '012')[j] for sign,j in zip(signs,tuples[i])),
                      w[i],round(x,4))
    return round(-sol.fun,5)


if __name__=="__main__":
    for s in range(2,5):
        for a in range(s//2+1):
            signs=[1]*(s-a)+[-1]*a+[0]*(4-s)
            print(signs,*(test(signs,t) for t in [0,1,2]))
