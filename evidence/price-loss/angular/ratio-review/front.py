"""Fixed graph. Bounds when all 14 hot jobs occur among the first 249 free seats."""
from hashlib import sha256
from itertools import permutations

from input_audit import ALL,D,G0,U,W,X,chord,move487


def exceptions(a):
    # At z=14 the first seven labels are forced by release times.
    rows=[]
    for more in permutations(X[7:]):
        head=list(X[:7])+list(more)
        if any(i<a.win[v][0] for i,v in enumerate(head,1)):
            continue
        if any(head.index(i)>head.index(j) for i,j in a.dag if i in X):
            continue
        bill=a.bill(head+a.H[14:])
        if head==a.H[:14]:
            continue
        r,c=chord(bill)
        rows.append((r,c,head,bill))
    assert len(rows)==25
    r0,c0=chord(a.bills['P'])
    near=[(h,bill) for r,c,h,bill in rows if r==r0]
    assert sorted(h for h,bill in near)==sorted(move487(list(X),p) for p in range(8,14))
    assert len({bill for h,bill in near})==6
    assert all(c>c0 for r,c,h,bill in rows if r==r0 and bill!=a.bills['P'])
    assert all(r>12000 and c>280000 for r,c,h,bill in rows if r!=r0)
    # At z=197 with one hot front job and all 13 designated matches, only
    # the location of 487 can vary. The order of the other jobs is forced.
    moved=[a.bill(move487(a.M,p)) for p in range(8,15)]
    assert moved[0]==a.bills['M'] and moved[-1]==a.bills['N']
    for bill in moved[1:-1]:
        r,c=chord(bill)
        assert r>41600 and c>62000
    return dict(legal_heads=len(rows)+1,risk_ties=near,seven_middle_words=moved)


def estimate(a,cost):
    d=D if cost else 499000
    scale=W if cost else 0
    risk=0 if cost else W
    step=500000000*scale
    deduction=(89*486*10000+14*4*50000)*scale
    base=G0*d+step*sum(486+i for i in range(1,15))-deduction
    high=100000*d-1000*risk
    mark=23500*d-235*risk
    special=170000*d-1300*risk
    rewards={p:g*d-risk*r for p,(g,r) in a.special.items()}
    v={p:step*U[p]+rewards.get(p,0) for p in range(15,250)}
    assert min(high,mark,special,*rewards.values())>0
    first=lambda p:max(0,min(60,p-14))
    second=lambda p:max(0,min(109,p-75))
    rows={}
    digest=sha256()
    entries=0
    def check(x,z,k,hole,head,body):
        nonlocal entries
        penalty=base-(513-2*z)*high-v[z]-head-body
        floor=(62000 if cost else 41600) if x<3 else (280000 if cost else 12000)
        assert penalty>floor*d,(x,z,k,hole,penalty)
        entries+=1
        digest.update(f'{x},{z},{k},{hole},{penalty}\n'.encode())
        row=[penalty,z,k,hole]
        if x not in rows or row<rows[x]:
            rows[x]=row

    for z in range(15,250):
        for x in range(2,14):
            if 13-x>z-15:
                continue
            head=x*high+special*(x<=7)+step*sum(range(15-x,15))
            if (x,z)==(13,15):
                # At most 11 front high edges, or 12 with at least 12 hot
                # inversions against task 487. Use the less expensive bound.
                head-=min(2*high,high+scale*12*(49998*9999-49913))
            body=sum(sorted((v[p] for p in range(15,z)),reverse=True)[:13-x])
            if x==2:
                body+=mark*second(z-12)
            check(x,z,0,0,head,body)
        for k in range(15,z-11):
            lead=mark*(first(k-1)+second(z-12)-second(k))+v[k]
            top=sum(sorted((v[p] for p in range(k+1,z)),reverse=True)[:11])
            if k>15:
                head=max(v[p]-mark*first(p) for p in range(15,k))
                check(0,z,k,0,head,lead+top)
            head=max(high+step*14,special+step*8)
            if (k,z)!=(75,197):
                check(1,z,k,0,head,lead+top)
            else:
                for hole in ALL:
                    if hole==k or hole==z:
                        reduced=top-rewards[hole]
                    else:
                        reduced=sum(sorted((v[p]-rewards[hole]*(p==hole)
                                            for p in range(k+1,z)),reverse=True)[:11])
                    check(1,z,k,hole,head,lead+reduced)
    assert set(rows)==set(range(14))
    return dict(denominator=d,entries=entries,minima_by_x=rows,sha256=digest.hexdigest())
