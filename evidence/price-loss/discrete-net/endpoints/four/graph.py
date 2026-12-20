"""The single 500-job witness for an additional low-ratio direction."""
from itertools import pairwise


L=list(range(1,501))
U=[None,*range(1,15),*range(16,487,2),*range(487,501)]
X=[494,492,495,491,496,490,497,489,498,488,493,500,499,487]
Y=[472,474,470,476,468,478,466,480,464,482,462,484,460,486]
SLOTS=[6,145,*range(180,192)]
ORDER=[487]+[x for x in X if x>=489]+[488]


def word(sp,hs):
    seq=iter(U[1:237]+Y)
    fixed=dict(zip(sp,hs,strict=True))
    w=L.copy()
    for p,x in enumerate(U[1:],1):
        w[x-1]=fixed[p] if p in fixed else next(seq)
    return w


H=word(list(range(1,15)),X)
M=word(SLOTS,ORDER)


def number(i):
    return f'{i//1000}.{i%1000:03d}'.rstrip('0').rstrip('.')


def data():
    header=['500 1 3408079660317']
    for x in L:
        price=1 if x>=488 else 10000-int(x in [401,403,405])
        output=49915 if x==487 else 49997 if x==488 else 50000 if x>=489 else 0
        header.append(f'{number(12163+(x<=115))} {output} {price} 1')
    arcs={}
    def put(i,j,g,r):
        assert i!=j and (i,j) not in arcs
        arcs[i,j]=(g,r)
    for i,j in pairwise(H):
        put(i,j,100000,1000)
    for j in U[237:252]:
        put(j-1,j,100000,0)
    put(460,461,9863,0)
    put(5,487,85000,650)
    put(487,6,85000,650)
    def pair(p,x,g,r):
        i=U[p]
        put(i-1,x,g//2,r//2)
        put(x,i+1,(g+1)//2,(r+1)//2)
    for p in range(15,145):
        pair(p,U[p-1],17000,170)
    for p in range(146,180):
        pair(p,U[p-2],17000,170)
    pair(145,494,170000,1300)
    for p,x in zip(SLOTS[2:],ORDER[2:],strict=True):
        pair(p,x,159145+(p<182),832+(p<183))
    for k in range(2):
        for i in L:
            header.append(' '.join(number(arcs.get((i,j),(0,0))[k]) for j in L))
    dag=[*pairwise(U[1:237]),*((458,v) for v in Y)]
    for group in [X,Y]:
        dag.extend((a,b) for j,a in enumerate(group) for b in group[j+1:] if a<b and M.index(a)<M.index(b))
    header.append(str(len(dag)))
    header.extend(f'{a} {b}' for a,b in dag)
    for i in L:
        places=[v.index(i)+1 for v in [L,H,M]]
        header.append(f'{min(places)} {max(places)}')
    return ('\n'.join(header)+'\n').encode()
