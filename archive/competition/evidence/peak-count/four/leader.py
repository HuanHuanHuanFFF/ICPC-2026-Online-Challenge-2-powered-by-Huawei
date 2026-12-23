"""Diagnostic: four signed special groups, one distinguished largest local span."""
import os
for name in ("OMP_NUM_THREADS","OPENBLAS_NUM_THREADS","MKL_NUM_THREADS"):
    os.environ[name]="1"
from collections import Counter,defaultdict
from itertools import product,combinations_with_replacement
from time import perf_counter
from math import prod
from scipy.optimize import linprog,OptimizeWarning
from scipy.sparse import coo_matrix
import warnings
from moment_rows import rays,rotate,point,group,marked,unmarked,arrows,level


class Leader:
    def __init__(self,k):
        self.k=k
        assert k in (2,4)
        self.leaves=[0,1,2] if k==2 else [0,1]
        self.sym=(2,3) if k==2 else (1,2,3)
        self.ids={}
        self.arcs=set()
        self.profile=defaultdict(Counter)
        for j in self.leaves:
            for row in product(*(range(6 if a==j else 4) for a in range(4))):
                idx=self.index(j,row)
                self.profile[j][idx]+=prod(((1,2,1,2,1,1) if j==i else (3,3,1,1))[x]
                                            for i,x in enumerate(row))
                for i in range(4):
                    for a,b in marked if i==j else unmarked:
                        if row[i]==a:
                            v=self.index(j,row[:i]+(b,)+row[i+1:])
                            self.arcs.add((idx,v) if i<k else (v,idx))
        self.n=len(self.ids)
        self.length=8*self.n+4*len(self.leaves)

    def parent(self,j):
        if not j:return j
        return min(j,self.sym[0])

    def index(self,j,row):
        pos=self.parent(j)
        if j==0: key=(0,*row[:self.sym[0]],*sorted(row[self.sym[0]:]))
        elif j not in self.sym: key=(j,*row[:self.sym[0]],*sorted(row[self.sym[0]:]))
        else:
            key=(pos,*row[:self.sym[0]],row[j],*sorted(row[i] for i in self.sym if i!=j))
        return self.ids.setdefault(key,len(self.ids))

    def var(self,u,j,r):
        return self.index(j,tuple(point[rotate(x,r)] if i==j else group[x]
                                  for i,x in enumerate(u)))

    def c(self,j,t):
        return 8*self.n+4*self.parent(j)+t

    def base(self,target):
        n=self.n
        for t in range(4):
            for j in self.leaves:
                c=self.c(j,t)
                for i in self.profile[j]:
                    yield {n*t+i:1,n*(4+t)+i:1,c:-1}
                yield {c:target,**{n*t+i:-w for i,w in self.profile[j].items()}}
            for x,y in self.arcs:
                yield {x+t*n:1,x+n*(4+t):1,y+n*(4+t):-1}
        # A maximal R_0 = q_0(L)-max_H q_0(H) dominates each R_j.
        for j in self.leaves[1:]:
            delta=Counter()
            for t in range(4):
                delta[self.c(0,t)]+=1
                delta[self.c(j,t)]-=1
            yield {l:-x for l,x in delta.items()}
            for u in product([0,3,6,7],repeat=4):
                if not self.iscentral(u):continue
                gap=Counter()
                for t in range(4):
                    for r in range(3):
                        gap[self.var(u,0,r)+n*t]+=1
                        gap[self.var(u,j,r)+n*t]-=1
                yield {l:-x for l,x in gap.items()}
                for l,x in delta.items(): gap[l]-=3*x
                yield gap

    def iscentral(self,z):
        return sum(level[v] if j<self.k else 2-level[v] for j,v in enumerate(z))==(4 if self.k==2 else 3)

    def terms(self,pair,move):
        u,v=pair
        for j in range(4):
            if j==move: continue
            for r in range(3):
                i,h=self.var(u,j,r),self.var(v,j,r)
                for t,values in enumerate(rays):
                    d=(values[rotate(v[j],r)]-values[rotate(u[j],r)])*(1 if j<self.k else -1)
                    if d: yield d,i+t*self.n,h+t*self.n,self.c(j,t)

    def tests(self):
        part=list(product([0,3,6,7],repeat=2))+[(0,1),(0,4),(3,1),(3,4)]
        for move in self.leaves:
            fixed=[i for i in range(self.sym[0]) if i!=move]
            rest=[i for i in self.sym if i!=move]
            for same in combinations_with_replacement(part,len(rest)):
                for other in product(part,repeat=len(fixed)):
                    columns=dict(zip(fixed+rest,other+same))
                    for arc in arrows:
                        columns[move]=arc if move<self.k else arc[::-1]
                        pair=tuple(zip(*(columns[i] for i in range(4))))
                        if all(self.iscentral(v) for v in pair):
                            yield list(self.terms(pair,move))


def run(k,target,passes):
    start=perf_counter()
    table=Leader(k)
    rows=list(table.base(target))
    tests=list(table.tests())
    print("variables",table.length,"inequalities",len(rows),"pair tests",len(tests),flush=True)
    obj=[0.]*table.length
    for j in table.leaves:
        for t in range(4):
            for i,w in table.profile[j].items():
                obj[i+table.n*t]=-w
    normalize={table.c(j,t):1 for j in table.leaves for t in range(4)}
    for step in range(passes):
        e=[(i,j,v) for i,row in enumerate(rows+[normalize]) for j,v in row.items() if v]
        ii,jj,vv=zip(*e)
        mat=coo_matrix((vv,(ii,jj)),shape=(len(rows)+1,len(obj)))
        with warnings.catch_warnings():
            warnings.simplefilter("ignore",OptimizeWarning)
            sol=linprog(obj,A_ub=mat,b_ub=[0]*len(rows)+[1],method="highs-ds",options={"threads":1})
        x=sol.x
        before=len(rows)
        for test in tests:
            row=Counter()
            for d,u,v,c in test:
                if d<0: row[u if x[u]<x[v] else v]+=d
                elif x[u]+x[v]>x[c]+1.e-10:
                    row[u]+=d;row[v]+=d;row[c]-=d
            if sum(x[i]*v for i,v in row.items())>1.e-8:
                rows.append(row)
        print(step,-sol.fun,len(rows),x[8*table.n:],round(perf_counter()-start,2),flush=True)
        if before==len(rows) or sol.fun>-.1:break


if __name__=="__main__":
    run(4,1150,5)
