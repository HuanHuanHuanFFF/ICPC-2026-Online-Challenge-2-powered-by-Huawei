"""Diagnostics for the remaining four-factor scalar profiles only."""
import os
for key in ("OMP_NUM_THREADS","MKL_NUM_THREADS","OPENBLAS_NUM_THREADS"):
    os.environ[key]="1"
from itertools import product, permutations, combinations
from time import perf_counter
import numpy as np
from scipy.sparse import coo_matrix
from scipy.optimize import linprog,OptimizeWarning
import warnings
from ranks import cover


class Table:
    def __init__(self,signs):
        self.signs=signs
        w,h,arcs=cover(signs)
        keys=sorted(w)
        index={v:i for i,v in enumerate(keys)}
        m=self.m=len(w)
        self.obj=[-w[v] for v in keys]+[0]*m
        self.base=[(1,((i,1),(m+i,1))) for i in range(m)]
        self.base.extend((0,((index[u],1),(m+index[u],1),(m+index[v],-1))) for u,v in arcs)
        profile=np.array([[([-1,0,0,3] if sign!="0" else [-1,0,1])[int(label)]*
                           (-1 if sign=="-" else 1) for label,sign in zip(k,signs)]
                          for k in keys])
        self.i,self.j=np.triu_indices(m,1)
        self.dq=profile[self.j]-profile[self.i]
        allowed=np.array([[(sign=="0" or {x,y}!={"2","3"})
                           for x,y,sign in zip(keys[u],keys[v],signs)]
                          for u,v in zip(self.i,self.j)])
        self.order=np.sign(self.dq)*allowed
        self.mixed=(self.order.max(axis=1)>0)&(self.order.min(axis=1)<0)
        self.distinct_zero=np.array([[(x!=y) for x,y in zip(keys[u],keys[v])]
                                     for u,v in zip(self.i,self.j)],dtype=int)*(self.dq==0)

    def conflicts(self,rays):
        if rays is None:
            # Physical single-step gaps between 1 and 1.5.
            net=self.order*(self.dq.sum(axis=1,keepdims=True)-self.dq)
            delta=np.abs(self.dq)+2*self.distinct_zero
            return ((self.order!=0)&(5*net>=delta.sum(axis=1,keepdims=True)-delta)).any(axis=1)
        assert rays.shape[1]==4
        active=self.order!=0
        for ray in rays:
            unit=self.dq*ray
            active&=(self.order*(unit.sum(axis=1,keepdims=True)-unit)>=0)
        return active.any(axis=1)

    def bound(self,rays,limit=1120,rounds=3,explain=False,anchor=None):
        hit=self.conflicts(rays)
        m=self.m
        used=hit & self.mixed
        # Include incomparable D-L moves in the exterior.
        used|=hit & ((self.dq!=0)&(self.order==0)).any(axis=1)
        extra=[(1,((i,1),(j,1))) for i,j in zip(self.i[used],self.j[used])]
        rows=self.base+extra
        if anchor is not None:
            assert self.signs=="+++-"
            rows.append((-1,((85,-1),)) if anchor else (0,((85,1),)))
        for run in range(rounds):
            ii,jj,x=zip(*((k,a,c) for k,(_,row) in enumerate(rows) for a,c in row))
            mat=coo_matrix((x,(ii,jj)),shape=(len(rows),2*m))
            with warnings.catch_warnings():
                warnings.simplefilter("ignore",OptimizeWarning)
                front=linprog(self.obj,A_ub=mat,b_ub=[b for b,_ in rows],
                              method="highs-ds",options={"threads":1})
            assert front.success
            if run+1==rounds or -front.fun<=limit+1.e-7:break
            p=front.x[:m]
            support=np.nonzero(p>1.e-6)[0]
            graph=np.zeros((m,m),dtype=bool)
            graph[self.i[hit],self.j[hit]]=True
            before=len(rows)
            for i in support:
                nbs=support[graph[i,support]]
                for j in nbs:
                    for k in nbs[graph[j,nbs] & (p[nbs]>1-p[i]-p[j]+1.e-6)]:
                        rows.append((1,((i,1),(j,1),(k,1))))
            if len(rows)==before:break
        if explain:
            return front,rows
        return round(-front.fun,6)


def sorted_rays(order):
    return np.array([[int(order.index(i)>=k) for i in range(4)] for k in range(4)])


def split(rays,form):
    values=rays@np.array(form)
    both=[]
    for i,x in enumerate(values):
        for j,y in enumerate(values):
            if x>0>y:
                r=x*rays[j]-y*rays[i]
                both.append(r//np.gcd.reduce(r))
    return [np.unique(np.array(list(rays[sign*values>=0])+both),axis=0) for sign in (1,-1)]


def distinct(signs):
    seen=set()
    for order in permutations(range(4)):
        kind="".join(signs[i] for i in order)
        if kind not in seen:
            seen.add(kind)
            if signs.count("+")==signs.count("-"):
                seen.add(kind.translate(str.maketrans("+-","-+")))
            yield order,kind


if __name__=="__main__":
    import sys
    start=perf_counter()
    for signs in sys.argv[1:]:
        table=Table(signs)
        for order,kind in distinct(signs):
            val=table.bound(sorted_rays(order))
            print(signs,kind,val,round(perf_counter()-start,2),flush=True)
