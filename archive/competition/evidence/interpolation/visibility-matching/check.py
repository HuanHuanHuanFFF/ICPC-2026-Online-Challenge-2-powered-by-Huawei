"""Symbolic rank and face checks; the two-pair model only, no arbitrary input."""
from collections import Counter
from itertools import combinations, product, permutations
from pathlib import Path
from hashlib import sha256
import argparse
import json

HOME=Path(__file__).resolve().parent
POINTS=range(4)


def square_types():
    faces=[(0,POINTS)]+[(1,(i,i^j)) for j in (1,2) for i in POINTS if not i&j]+[(2,(i,)) for i in POINTS]
    c=Counter()
    for order in permutations(POINTS):
        rank=[order.index(i) for i in POINTS]
        lower=tuple(min(k for k,f in faces if max(rank[x] for x in f)<=t) for t in POINTS)
        upper=tuple(min(k for k,f in faces if min(rank[x] for x in f)>=t) for t in POINTS)
        atypical=order[0]^order[1]==3
        if atypical:
            assert lower==(2,2,1,0) and upper==(0,1,2,2)
            assert all((order[i]^order[j]).bit_count()==1 for i,j in product((0,1),(2,3)))
        else:
            assert lower==(2,1,1,0) and upper==(0,1,1,2)
        c[(lower,upper,atypical)]+=1
    return c


def critical():
    profiles=square_types()
    records=Counter()
    for d in range(4,126):
        m=2*d-5
        for ls,us,first in profiles:
            for lt,ut,second in profiles:
                records["d_and_shapes"]+=1
                def band(a,b):
                    bottom=max(0,m+ls[a]+lt[b]-d)
                    top=min(m,d-us[a]-ut[b])
                    return set(range(bottom,top+1))
                def first_rep(i):
                    return (0 if i<2 else 3) if first else i
                def second_rep(i):
                    return (0 if i<2 else 3) if second else i
                for a,b in product(POINTS,repeat=2):
                    w=band(a,b)
                    A,B=first_rep(a),second_rep(b)
                    norm=band(A,B)
                    assert 1<=len(norm)<=2 and (len(norm)==2 or not norm.isdisjoint({0,m}))
                    if w:
                        assert w<=norm
                        if not first and a<3:
                            assert norm & band(a+1,B)
                        if not second and b<3:
                            assert norm & band(A,b+1)
                        records["regular_special_states"]+=1
                    else:
                        assert first and second and a in (1,2) and b in (1,2)
                        for z in range(m+1):
                            comparable=any((i<=a and j<=b and min(band(i,j))<=z)
                                           or (i>=a and j>=b and max(band(i,j))>=z)
                                           for i,j in product(POINTS,repeat=2) if band(i,j))
                            assert comparable==((a,b,z) not in ((1,1,d-2),(2,2,d-3)))
                            records["without_comparable_threshold"]+=int(not comparable)
    return dict(records)


def colorings():
    h=Counter()
    for mask in range(1,65535):
        edges=[0]*16
        for i in range(16):
            for j in range(4):
                if (mask>>i ^ mask>>(i^1<<j))&1:
                    edges[i]|=1<<(j//2)
        if 3 in edges:
            h["cross_in_two_blocks"]+=1
        else:
            used=set(edges)-{0}
            assert len(used)==1
            other=(2,3) if used=={1} else (0,1)
            assert all((mask>>i ^ mask>>(i^1<<j))&1==0 for i in range(16) for j in other)
            h["parallel"]+=1
    return dict(h)


def extras():
    count=cases=0
    for d in range(4,126):
        for k in range(2*d,251):
            R=k-2*d+4
            a,b=d-4,k-d
            assert b-a==R
            for x in (a,a+1):
                for y in range(a,b+1):
                    if y<=x:
                        continue
                    cut=min(y-x,R-2)
                    assert max(cut,y-x-cut)<=R-2
                    if y-x==R:
                        assert (x,y)==(a,b)
                        assert x+cut<=b-1 and x+y-x-cut<=b-1
                    cases+=1
            for s in range(1+min(d-4,R-4)):
                assert a+s+1-s < a-s+R-1
                assert R+s<=2*(R-2)
                assert d-2<=k-4-s and a-s>=0
                count+=1
    # Exact completion of deleted unit bits, allowing one fractional group.
    lattice=0
    for total,residue in product(product(range(5),repeat=4),range(5)):
        shifted=[v*5 for v in total]
        shifted[2]+=residue
        assert sum(z//5 for z in shifted)==sum(shifted)//5
        assert sum((z+4)//5 for z in shifted)==(sum(shifted)+4)//5
        lattice+=1
    return dict(chain_integer_cases=cases,exceptional_parameter_triples=count,
                unit_distributions=lattice)


def singleton():
    out=[]
    for t in range(2,7):
        n=2*t+1
        A=(1<<t)-1
        high=set()
        for mask in range(1<<n):
            w=t*mask.bit_count()+(A&mask).bit_count()
            if t*(t+1)<=w< t*(t+1)+t:
                high.add(mask)
        second={q for q in range(1<<n) if q.bit_count()==t+1 and q&A!=A}
        assert high=={A}|second
        assert min((x^A).bit_count() for x in second)==3
        assert all(len({x&(1<<j) for x in second})==2 for j in range(n))
        assert all(len({x&z for x in high})==1<<t for z in range(1<<n) if z.bit_count()==t)
        assert len({x&((1<<(t+1))-1) for x in high})<1<<(t+1)
        out.append(dict(t=t,high=len(high)))
    return out


def rich_arithmetic():
    # Endpoints of sorted lists are enough for the pressure inequalities.
    sums=[]
    for z in product(range(1,5),repeat=5):
        if sorted(z,reverse=True)!=list(z):
            continue
        sums.append(([sum(z[:i]) for i in range(5)],z[-1]))
    cases=0
    for (A,p),(B,b) in product(sums,repeat=2):
        assert A[3]-B[1]-b>A[1]-B[3]+p
        assert -2*B[3]+2*p-(A[1]-B[3]+p)<=-B[2]-b
        assert A[2]-B[1]-b>-B[3]+p
        assert 2*p+b-(B[3]-B[1])<=A[2]-b
        assert A[2]-b>p-B[2]
        cases+=1
    return cases


def signs():
    # Common positive magnitude P and common negative magnitude N. Both
    # contacts have equal singleton signs and the opposite double sign.
    rows=[]
    for d in range(4,8):
        m=2*d-5
        count=passes=0
        for k,A,B in product(range(m+1),(1,-1),(1,-1)):
            def gain(n,h):return n if h==1 else (-n if h==2 else 0)
            shapes=[]
            for x,y,s,t in product(range(k+1),range(m-k+1),range(3),range(3)):
                first=gain(A,s)
                second=gain(B,t)
                shapes.append((x,y,s,t,x+int(first>0)+int(second>0),y+int(first<0)+int(second<0)))
            # Only a nonempty high word consisting solely of one sign
            # already prevents isolation. Check all aggregate faces as well.
            demands=[]
            for given in product(*(range(min(v,d)+1) for v in (k,m-k,2,2))):
                if sum(given)!=d:
                    continue
                for ones in product(*(range(j+1) for j in given)):
                    demands.append((ones,tuple(n-b+a for n,b,a in zip((k,m-k,2,2),given,ones))))
            for p,n in product(range(1,9),repeat=2):
                count+=1
                small=[a*p-b*n for i,j,s,t,a,b in shapes if 0<i+j+s+t<=2]
                if 0 in small:continue
                lo=max(v for v in small if v<0)
                hi=min(v for v in small if v>0)
                allowed=[(i,j,s,t) for i,j,s,t,a,b in shapes if lo<a*p-b*n<hi]
                if all(any(all(a<=v<=b for a,v,b in zip(low,word,high)) for word in allowed)
                       for low,high in demands):
                    passes+=1
        assert not passes
        rows.append(dict(d=d,tests=count,passes=passes))
    return rows


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    data=dict(threshold=critical(),color=colorings(),chain=extras(),false_pivot=singleton(),
              signed=signs(),isolated_inequalities=rich_arithmetic())
    blob=(json.dumps(data,indent=2)+"\n").encode()
    target=HOME/"check.json"
    if args.create and not target.exists():
        with target.open("xb") as stream:stream.write(blob)
    assert target.read_bytes()==blob
    print(data,sha256(blob).hexdigest())
