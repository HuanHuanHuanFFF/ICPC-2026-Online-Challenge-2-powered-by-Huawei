"""Fixed small support tests for the bounded-group proof."""
from collections import Counter
from fractions import Fraction as F
from itertools import product,chain
from random import Random


def coefficients(edges,k,b,full):
    n=len(edges)+k
    seed=Random(274147+k+n)
    cases=product(range(-2,3),repeat=n) if full else (
        tuple(seed.randint(-8,8) for _ in range(n)) for _ in range(8000))
    count=live=near=equals=0
    incident=[[i]+[k+j for j,e in enumerate(edges) if i in e] for i in range(k)]
    signs=[tuple((1,)+z for z in product((-1,1),repeat=len(ids)-1)) for ids in incident]
    controls={
        (3,2): [0,4],
        (4,3): [4,5,6],
        (4,2): [4,6],
        (5,3): [4,5,7],
        (5,4): [4,5,6,7],
    }
    def small_perturbations():
        for u in range(12):
            yield tuple((1000 if i in controls[k,b] else 0)+(i+u)%3-1 for i in range(n))
    for a in chain(cases,small_perturbations()):
        count+=1
        if not all(any(a[i] for i in ids) for ids in incident):continue
        gaps=[]
        for ids,configs in zip(incident,signs):
            v=[sum(a[i]*x for i,x in zip(ids,z)) for z in configs]
            if not all(v):break
            gaps.append(v)
        if len(gaps)!=k:continue
        live+=1
        delta=min(abs(x) for row in gaps for x in row)
        selected={i for i,x in enumerate(a) if abs(x)>=delta}
        assert len(selected)>=b and all(selected.intersection(ids) for ids in incident)
        energy=sum(x*x for x in a)
        assert energy>=b*delta**2
        equals+=int(energy==b*delta**2)
        if k*energy>=(k*b+1)*delta**2:continue
        near+=1
        assert len(selected)==b
        for ids,configs,values in zip(incident,signs,gaps):
            assert len(selected.intersection(ids))%2
            for z,v in zip(configs,values):
                surrogate=sum(x*(1 if a[i]>0 else -1) for i,x in zip(ids,z) if i in selected)
                assert surrogate*v>0
    print(f"graph={edges} b={b} count={count} live={live} near={near} exact={equals}")


def steps():
    # Two fixed three-bit factors: one special and one regular with a perturbation.
    # Units are tenths. Minimum positive target gap is at least 10 on each edge.
    left=[-10]*3+[0]*4+[30]
    right=[-11,-11,-1,-1,1,1,11,11]
    values=Counter(a+b for a,b in product(left,right))
    n=sum(values.values())
    w=6
    weights=[6,8,9]
    carriers=list(product((0,1),repeat=len(weights)))
    net=Counter()
    out=volume=0
    def height(v):
        return v[0]+sum(x*y for x,y in zip(weights,v[1]))
    for x,y in product(values,repeat=2):
        if y-x<w:continue
        mass=values[x]*values[y]*(y-x)
        take=min(len(weights),max(0,(y-x)//10-1))
        for c in carriers:
            path=[(x,c)]
            high=list(c)
            for j in range(take):
                if high[j]==0:
                    high[j]=1
                    path.append((x,tuple(high)))
            z=list(c)
            for j in range(take):z[j]=0
            path.append((y,tuple(z)))
            for j in range(take):
                if c[j]:
                    z[j]=1
                    path.append((y,tuple(z)))
            assert len(path)==take+2
            for a,b in zip(path,path[1:]):
                assert height(b)-height(a)>=w
                net[a]+=mass
                net[b]-=mass
                out+=mass
            volume+=mass
    for x in values:
        for c in carriers:
            exact=values[x]*sum((y-x)*num for y,num in values.items() if abs(y-x)>=w)
            assert net[x,c]==exact
    d=n*n*len(carriers)
    var=F(sum(x*x*num for x,num in values.items()),100*n)
    print("fixed bundle original mean",F(volume,10*d),"after moves",F(out,10*d),"variance",var)


if __name__=="__main__":
    coefficients([(0,1),(1,2),(2,0)],3,2,True)
    coefficients([(0,1),(0,2),(0,3)],4,3,True)
    coefficients([(0,1),(1,2),(2,3)],4,2,True)
    coefficients([(0,1),(1,2),(2,3),(3,4),(4,0)],5,3,False)
    coefficients([(0,1),(0,2),(0,3),(0,4)],5,4,False)
    steps()
