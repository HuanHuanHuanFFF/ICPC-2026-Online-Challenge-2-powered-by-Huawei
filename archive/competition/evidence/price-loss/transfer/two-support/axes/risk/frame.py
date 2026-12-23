from pathlib import Path
from fractions import Fraction as F
import sys
import itertools
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]))
from support import H,L,M,D,P,W,G0,eta,beta,alpha,nexp,show
from menus import range_at

HOT=(8,7,9,6,11,10,3,2,5,13,4,12,14,1)
STATIC=[16,18]+[x for x in range(21,486,2) if x not in (55,89,441)]
free=[x for x in range(1,501) if x not in STATIC]
cold=free[:-14]
SLOTS=(9,90,*range(356,377,2),441)
U_POS=(20,487,*range(489,501))
U_ORD=(1,3,5,4,7,6,9,8,11,10,13,12,2,14)
FIXED=(15177460,480793)


def labels():
    def place(positions,hot,recs):
        p=dict(zip(positions,[486+i for i in hot],strict=True))
        it=iter(recs)
        return [i if i in STATIC else p[i] if i in p else next(it)for i in range(1,501)]
    l=list(range(1,501))
    h=place(range(1,15),HOT,[1,3,5,7,2,4,6,8,*cold[8:]])
    mid=[*cold[:9],*[i for i in cold if 10<i<89],10,*[i for i in cold if i>=89]]
    j,k=mid.index(55),mid.index(10)
    mid[j],mid[k]=10,55

    
    m=place(SLOTS,[1,2]+[z for z in HOT if z>2],mid)
    u=[*range(1,20),487,*[j for i in range(20,486,2) for j in (i+1,i)],489,486,*[486+x for x in U_ORD[2:]]]
    return l,h,m,u


def at(i):
    return ((10000 if i<=487 else 1)-(i in (1,2,3,21,487)),
            50000*(i>486)-87*(i==487)-2*(i==488))


def bill(q):
    c=0
    y=1
    for i in q:
        price,o=at(i)
        c+=y*price+o
        y+=o
    return c


def masks():
    return [set(zip(q,q[1:]))for q in labels()]


def rails():
    loc=[{t:i for i,t in enumerate(q,1)}for q in labels()]
    windows=[(0,0)]+[(min(c[t] for c in loc),max(c[t]for c in loc)) for t in range(1,501)]
    # Use all comparisons among the small flexible groups and group-to-group links.
    groups=[list(range(1,9)),[9,10,*[i for i in cold if 10<i<=92]]]
    group=[]
    for t in cold:
        if t<93:continue
        if group and all(c[group[-1]]<c[t] for c in loc):
            groups.append(group)
            group=[]
        group.append(t)
    groups.append(group)
    arrows=[]
    for left,right in zip(groups,groups[1:]):
        arrows.extend(itertools.product(left,right))
    for grp in groups+[list(range(487,501))]:
        for u,v in itertools.combinations(grp,2):
            if all(c[u]<c[v] for c in loc):
                arrows.append((u,v))
    for c in loc:
        assert all(c[i]<c[j] for i,j in arrows)
    return windows,arrows


if __name__=="__main__":
    q=labels()
    a=masks()
    print("slots",len(cold),len(rails()[1]))
    for i,v in enumerate(q):
        assert sorted(v)==q[0]
        print(i,bill(v),[(k,len(a[i]&a[k]),sorted(a[i]&a[k])[:8]) for k in range(4)if k!=i])
        print([(k,w)for k,w in enumerate(v,1)if w>486 or w==10])
    print("rate",range_at(bill(q[3])-L,FIXED[1]))
    for i,j in itertools.combinations(range(4),2):
        p,t=q[i],q[j]
        cuts=[]
        for k in range(1,500):
            if set(p[:k])==set(t[:k]) and (p[k-1]==t[k-1] or p[k]==t[k]) and p[:k]!=t[:k] and p[k:]!=t[k:]:
                cuts.append(k)
        print("divisible",i,j,cuts[:10])
