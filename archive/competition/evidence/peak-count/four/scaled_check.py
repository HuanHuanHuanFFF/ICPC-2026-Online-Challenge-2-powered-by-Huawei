"""Independent exact integers on the four prescribed triangles. No scientific packages."""
from pathlib import Path
from itertools import product,combinations,permutations
from math import prod
import gzip
import json


def portions(tags):
    # Working in 0<=a<=b<=c<=d, columns are integer conic generators.
    initial=[(1,1,1,1),(0,1,1,1),(0,0,1,1),(0,0,0,1)]
    def divide(vectors,f):
        nonneg=[r for r in vectors if f(*r)>=0]
        nonpos=[r for r in vectors if f(*r)<=0]
        for r,s in product(vectors,repeat=2):
            if f(*r)>0>f(*s):
                z=tuple(f(*r)*y-f(*s)*x for x,y in zip(r,s))
                assert f(*z)==0
                nonneg.append(z);nonpos.append(z)
        return nonpos,nonneg
    if tags in ("+-00","+++0","++-0","++--","+-+-","+--+"):
        low,high=divide(initial,lambda a,b,c,d:a+b-d)
        if tags in ("+-+-","+--+"):
            lower,upper=divide(high,lambda a,b,c,d:3*a-c-d)
            return {"0":low,"10":lower,"11":upper}
        return {"0":low,"1":high}
    return {"*":initial}


def audit(tags,sector,information,anchor=None):
    kinds={"0":"abc","+":"HEDL","-":"HEDL"}
    states=list(product(*(kinds[t] for t in tags)))
    sizes=dict(a=2,b=4,c=2,H=3,E=3,D=1,L=1)
    values=dict(a=-1,b=0,c=1,H=-1,E=0,D=0,L=3)
    weights=[prod(sizes[j] for j in a) for a in states]
    def less(j,a,b):
        if tags[j]=="-":a,b=b,a
        return a+b in ("HE","HD","EL","HL","ab","bc","ac")
    def conflict(left,right):
        for u,v in [(left,right),(right,left)]:
            delta=[(values[b]-values[a])*(-1 if t=="-" else 1)
                   for a,b,t in zip(u,v,tags)]
            for j in range(4):
                if not less(j,u[j],v[j]):continue
                if sector is None:
                    minimum=[2*d if d>0 else 3*d if d<0 else -int(a!=b)
                             for d,a,b in zip(delta,u,v)]
                    if sum(minimum)-minimum[j]>=0:
                        assert sum(delta)-delta[j]>=1 or all(i==j or u[i]==v[i] for i in range(4))
                        return True
                elif all(sum(ray[i]*delta[i] for i in range(4) if i!=j)>=0 for ray in sector):
                    return True
        return False
    hit=[0]*len(states)
    residual=[0]*len(states)
    cost=0
    claimed,terms=information
    for op,*which,mul in terms:
        assert all(0<=v<len(states) for v in which)
        assert type(mul)==int and mul>0
        if op==0: # A comparable pair, with its predecessor potential
            i,j=which
            assert i!=j
            assert all(x==y or less(k,x,y) for k,(x,y) in enumerate(zip(states[i],states[j])))
            hit[i]+=mul;residual[i]+=mul;residual[j]-=mul
        elif op==1: # No two of the displayed representatives can coexist.
            assert 2<=len(which)<=3
            for i,j in combinations(which,2): assert conflict(states[i],states[j])
            for i in which:hit[i]+=mul
            cost+=mul
        elif op==2:
            (i,)=which
            hit[i]+=mul;residual[i]+=mul
            cost+=mul
        else:
            assert op==3 and tags=="+++-" and sector is None and which==[anchor]
            i=states.index(("E","E","E","E"))
            hit[i]+=mul*(-1 if anchor else 1)
            if anchor:cost-=mul
    assert min(residual)>=0
    assert all(x>=100000*w for x,w in zip(hit,weights))
    assert cost==claimed and cost<1119*100000
    return cost


if __name__=="__main__":
    cert=json.loads(gzip.decompress(Path(__file__).with_name("scaled.json.gz").read_bytes()))
    expected=set()
    for shape in ("+-00","+++0","++-0","++++","+++-","++--"):
        for marks in set(permutations(shape)):
            tags="".join(marks)
            if tags.count("+")==tags.count("-") and tags.lstrip("0")[0]=="-":continue
            expected.add(tags)
    assert set(cert)==expected
    counts=[]
    for tags in sorted(expected):
        specs=portions(tags)
        assert set(cert[tags])==set(specs)
        bounds=[audit(tags,r,cert[tags][desc]) for desc,r in specs.items()]
        print(tags,"scaled integer bounds",bounds)
        counts.extend(bounds)
    print(len(expected),"orders",len(counts),"subcones","largest integral bound",max(counts)//100000)
    robust=json.loads(gzip.decompress(Path(__file__).with_name("robust.json.gz").read_bytes()))
    for tags in ("+-00","+++0","++-0","++++","+++-","++--"):
        for bit in [0,1] if tags=="+++-" else [None]:
            key=tags if bit is None else tags+str(bit)
            value=audit(tags,None,robust[key],bit)
            assert value<1111*100000
            print(key,"ratio <=1.5 exact scaled bound",value)
