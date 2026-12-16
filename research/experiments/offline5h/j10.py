"""Independent whole-permutation checks of M J10 and the R23 threshold bound."""
from itertools import permutations
from random import Random
from collections import Counter
def cost(order,op):
    value=0;length=1
    for x in order:
        o,p=op[x]
        value+=length*p+o;length+=o
    return value
def seven():
    op=dict(X=(1,1),G=(0,3),A=(0,3),F=(4,1),B=(1,1),C=(7,6),Y=(1,1))
    bounds=dict(X=(1,5),G=(2,2),A=(3,7),F=(4,4),B=(3,6),C=(1,6),Y=(5,7))
    slots=[1,3,5,6,7];H=dict(X=0,A=-3,B=0,C=1,Y=0)
    dual={3:-12};row={'A':-3}
    def price(x,t):
        k=slots.index(t);o,p=op[x]
        L=4*int(t>4);R=3*int(t<2)+int(t<4)
        return (4-k)*H[x]+(p-1)*L+(o-1)*R-{'A':5,'C':21}.get(x,0)
    A={(x,t):price(x,t) for x in H for t in slots if bounds[x][0]<=t<=bounds[x][1]}
    assert all(v>=row.get(x,0)+dual.get(t,0) for (x,t),v in A.items())
    total=0;feasible={};relaxed={};diff=Counter()
    for order in permutations(op):
        total+=1
        if not all(bounds[x][0]<=k<=bounds[x][1] for k,x in enumerate(order,1)):continue
        val=cost(order,op);s=''.join(order)
        relaxed[s]=123+sum(A[s[t-1],t] for t in slots)
        if s.index('C')<s.index('A'):
            assert relaxed[s]==val
            feasible[s]=val
        else:diff[val-relaxed[s]]+=1
    assert total==5040 and min(relaxed.values())==min(feasible.values())==108
    assert sorted(s for s,v in relaxed.items() if v==108)==['XGAFBCY','XGCFABY']
    assert feasible['XGCFBAY']==111 and feasible['XGCFABY']==108 and set(diff)=={-17}
    assert feasible['CGAFXBY'] and feasible['XGBFYCA']
    print('J10.5',total,len(relaxed),len(feasible),min(feasible.values()),dict(diff))
def four():
    op=dict(A=(0,1),B=(1,3),C=(2,1),F=(3,1))
    orders=[''.join(q) for q in permutations(op) if q[1]=='F']
    best=min(cost(s,op) for s in orders)
    for hA in [0,-1]:
        h=dict(A=hA,B=0,C=0)
        arc=lambda i,j:op[i][0]*op[j][1]-h[i]
        K=sum(min(arc(i,j),arc(j,i)) for i in h for j in h if i<j)
        slots=[1,3,4]
        A={(x,t):(2-k)*h[x]+(op[x][0] if t==1 else 3*op[x][1]) for x in h for k,t in enumerate(slots)}
        if hA:
            assert all((2 if x=='A' else 5 if x=='B' else 3)+(-4 if t==1 else 0)<=v for (x,t),v in A.items())
        book={}
        for s in orders:
            order=s.replace('F','')
            debt=sum(max(0,arc(i,j)-arc(j,i)) for i in h for j in h if order.index(i)<order.index(j))
            book[s]=12+K+sum(A[s[t-1],t] for t in slots)
            assert cost(s,op)==book[s]+debt
        assert min(book.values())==20-hA and cost('BFAC',op)==best==21
        print('J10.6',len(book),hA,K,min(book.values()),best)
def threshold():
    # Arbitrary matrices and windows, independent of the special cost structure.
    r=Random(182248835);tot=Counter()
    for size in range(3,8):
        P=list(permutations(range(size)))
        for case in range(85):
            b=[[r.randint(-11,20) for k in range(size)] for i in range(size)]
            W=[(r.randrange(i+1),r.randrange(i,size)) for i in range(size)]
            pairs=[(sum(b[i][a] for i,a in enumerate(p)),p) for p in P if all(W[i][0]<=v<=W[i][1] for i,v in enumerate(p))]
            low,root=min(pairs)
            for x in range(size):
                for y in range(x+1,size):
                    if root[x]<root[y]:continue
                    optimum=min(u for u,p in pairs if p[x]<p[y])
                    a=[min((u for u,p in pairs if p[x]==t),default=10**7) for t in range(size)]
                    d=[min((u for u,p in pairs if p[y]==t),default=10**7) for t in range(size)]
                    L=max(min(a[:t]+d[t+1:]) for t in range(size))
                    R=min(max(a[i],d[j]) for i in range(size) for j in range(i+1,size))
                    assert L==R and low<=L<=optimum
                    tot['conflicts']+=1;tot['strict']+=L>low;tot['exact']+=L==optimum;tot['gap']+=L<optimum
    print('R23 minmax',dict(tot))
if __name__=='__main__':seven();four();threshold()
