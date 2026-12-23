"""Independent finite side conditions for the R=4 proof."""
from collections import Counter
from itertools import permutations, product
from pathlib import Path
from hashlib import sha256
import json
import argparse

BASE=Path(__file__).resolve().parent
ORDERS=list(permutations(range(4)))


class Square:
    def __init__(self,order):
        self.bits=order
        self.distance=lambda i,j:(self.bits[i]^self.bits[j]).bit_count()
        self.checker=self.distance(0,1)==2
        self.rep=(0,3) if self.checker else (0,1,2,3)
        self.price=(0,1,1,2)
        self.faces=[{i for i,w in enumerate(order) if w>>b&1==v} for b,v in product((0,1),repeat=2)]
        self.lower=[{j for j in range(i) if self.distance(i,j)==1} for i in range(4)]
        assert self.distance(0,3)==1 or not self.checker
        if self.checker:
            assert {0,3} in self.faces and self.distance(1,3)==1
        else:
            assert {0,1} in self.faces and {2,3} in self.faces
        for i in (1,2):
            assert (not self.lower[i])==(self.checker and i==1)
            if self.lower[i]:
                below=0 if 0 in self.lower[i] else 1
                assert {i,below} in self.faces
                assert all(j>=below and j<=i for j in range(below,i+1))
                if below:
                    assert any(min(f)>=1 for f in self.faces)
            if self.lower[i] and self.distance(i,0)==2:
                assert i==2 and not self.checker


def legal_groups(terms):
    # A term is the signed quality increment of one indivisible variable
    # and its actual number of changed bits. Test every partition into steps.
    def visit(terms,direction):
        if not terms:
            return True
        for mask in range(1,1<<len(terms),2):
            if sum(n for j,(x,n) in enumerate(terms) if mask>>j&1)>3:
                continue
            if sum(direction*x for j,(x,n) in enumerate(terms) if mask>>j&1)<0:
                continue
            if visit([term for j,term in enumerate(terms) if not mask>>j&1],direction):
                return True
        return False
    return visit([t for t in terms if t[0]],1) or visit([t for t in terms if t[0]],-1)


def ordered_levels():
    profiles=[Square(order) for order in ORDERS]
    c=Counter()
    for p,q in product(profiles,repeat=2):
        c["ordered_pairs"]+=1
        for s,t in product((1,2),repeat=2):
            if q.lower[t] and p.distance(s,0)+1>=3 and p.lower[s] and q.distance(t,0)+1>=3:
                assert s in p.rep and t in q.rep
        if not p.checker and not q.checker:
            assert max(p.distance(i,1)+q.distance(0,1) for i in (0,1))==2
        for d in range(4,126):
            m=2*d-5
            for s,t in product(p.rep,q.rep):
                h=d-1-p.price[s]-q.price[t]
                if not 0<=h<h+1<=m:
                    assert d==4 and ((s==t==0 and h==m) or (s==t==3 and h<0))
                    c["clipped"]+=1
                else:
                    c["two_levels"]+=1
                assert 4-p.price[s]-q.price[t]+m-h==d
                assert p.price[s]+q.price[t]+h+1==d
            assert 4+(d-4)==d and 3+(m-(d-2))==d
            assert (m-(d-2))==d-3
    return dict(c)


def quantities():
    c=Counter()
    for g in range(1,5):
        for a,b,x,y in product(range(1,8),repeat=4):
            if min(x,y)<g:
                continue
            for tail in (-g,0,g):
                light=[(tail,1)]
                if min(a,b)<g and max(a,b)>=g:
                    assert legal_groups([(a,2),(b,2),*light])
                    c["large_comparison"]+=1
                if a>=g and a<x+g and a<y+g and (tail<=0 or a<min(x,y)):
                    assert legal_groups([(a,1),(-x,1),(-y,1),*light])
                    c["first_opposite"]+=1
                if max(a,b)<g and tail<=0:
                    assert legal_groups([(a,1),(b,1),(-x,1),(-y,1),*light])
                    c["middle_pair"]+=1
                if a>x and b<g:
                    # One rise and one smaller drop, plus a second ordinary rise.
                    assert legal_groups([(a,1),(-b,1),(-x,1),(y,1)])
                    c["one_lower_neighbor"]+=1
                if min(a,b)>max(x,y) and (tail>=0 or min(a,b)>x+y):
                    assert legal_groups([(a,1),(b,1),(-x,1),(-y,1),*light])
                    c["two_lower_absent"]+=1
    return dict(c)


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    misplaced=[3,3,-5,-5,4]
    assert not legal_groups([(x,1) for x in misplaced])
    data=dict(levels=ordered_levels(),increments=quantities(),invalid_positive_tail=misplaced)
    blob=(json.dumps(data,indent=2)+"\n").encode()
    path=BASE/"four.json"
    if args.create and not path.exists():
        with path.open("xb") as f:f.write(blob)
    assert path.read_bytes()==blob
    print(data,sha256(blob).hexdigest())
