"""Fixed heat-tail patterns of the bottom-cost equality row."""
from pathlib import Path
import sys
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
sys.path.insert(0,str(HERE.parent/"risk"))
import frame

BASE=frame.labels
BASE_RAILS=frame.rails
HEAT=(8,5,10,6,11,7,3,2,9,13,4,12,14,1)
ORIG=tuple(frame.HOT)
END=(9,6,11,7,13,8,3,2,14,5,10,4,12,1)
HIGH=(3,7,11,4,8,12,6,2,14,5,9,13,10,1)
ALT=(3,7,12,4,8,11,13,2,14,5,9,6,10,1)


def blocks(i=3,allow=True):
    if i==14:
        yield ()
        return
    if allow:
        for tail in blocks(i+1,i==3):
            yield (i,)+tail
    if i<=12:
        for tail in blocks(i+2,True):
            yield (i+1,i)+tail


PATTERNS=tuple(blocks())
assert len(PATTERNS)==len(set(PATTERNS))==21


def assign(j,order):
    assert 0<=j<21
    frame.HOT=order
    frame.FIXED=(15177460,480793)
    pat=PATTERNS[j]
    def words():
        l,h,m,u=BASE()
        if order not in (HEAT,ORIG):
            for row in (h,m):
                assert row[-1]==486
                row.insert(487,row.pop())
        u[486:]=[486+pat[0],486,*[486+x for x in pat[1:]],488,500]
        assert all(sorted(q)==l for q in (h,m,u))
        assert frame.bill(u)==233603778873
        assert all(u.index(i)+1<=i for i in range(489,501))
        return l,h,m,u
    frame.labels=words
    def constrained():
        loc=[{v:i for i,v in enumerate(q,1)} for q in words()]
        windows=[(0,0)]+[(min(c[t]for c in loc),max(c[t]for c in loc)) for t in range(1,501)]
        import itertools
        chain=[i for i in range(1,487) if i not in frame.STATIC]
        groups=[list(range(1,9)),[i for i in chain if 9<=i<=92]]
        for i in chain:
            if 92<i<486:
                groups.append([i])
        arrows=[]
        for a,b in zip(groups,groups[1:]):
            arrows.extend(itertools.product(a,b))
        for group in groups[:2]+[list(range(487,501))]:
            arrows.extend(itertools.combinations(group,2))
        arrows.extend((i,486) for i in chain if i<486)
        return windows,[(u,v)for u,v in arrows if all(q[u]<q[v]for q in loc)]
    frame.rails=BASE_RAILS if order in (HEAT,ORIG) else constrained
    return frame
