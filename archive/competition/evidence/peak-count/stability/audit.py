"""Independent direct score audit for path panels with nonconstant signs and ties."""
from collections import Counter
from decimal import Decimal, localcontext
from fractions import Fraction as F
from itertools import product
from random import Random


def mass(n):
    from math import comb
    return F(comb(n,n//2),1<<n)


def check(seed,k,mode,results):
    rng=Random(26783+seed)
    n=2*k
    # Each physical gap has one panel of size two (within) or four (across).
    # The rest of the off-path entries can all be set to zero.
    S,R={},{}
    def add(u,v,x):
        S[u,v]=20*x
        R[u,v]=100*x
        if mode=="noise":
            R[u,v]=max(0,R[u,v]+rng.randint(-1,1))
    for i in range(k):
        for x in range(2):
            add(2*i+x,2*i+1-x,0 if mode=="seams" else rng.randrange(5))
        if i+1<k:
            skip=mode=="mix" and rng.randrange(3)==0
            for x,y in product(range(2),repeat=2):
                add(2*i+1-x,2*i+2+y,0 if skip else rng.randrange(7))
    # Q is an exact multiple of .020 and 0<Q<=100, with p=q=L0=1, O=0.
    Q=100000-20*rng.randint(k,5*k)
    values=[]
    for state in range(1<<k):
        route=[r^((state>>(r//2))&1) for r in range(n)]
        assert sorted(route)==list(range(n))
        pairs=list(zip(route,route[1:]))
        g=Q+sum(S[e] for e in pairs)
        r=sum(R[e] for e in pairs)
        values.append((g,r))
    # Check comparisons by 45-digit exponentials; equal (g,r) means a genuine tie.
    risk={r:(-Decimal(r)/500000).exp() for g,r in values}
    score=[risk[r]*g for g,r in values]
    peaks=[s for s,z in enumerate(score) if all(z>score[s^(1<<i)] for i in range(k))]
    active=set()
    for i in range(k-1):
        a=1<<i
        if any(values[0][j]+values[3*a][j]!=values[a][j]+values[2*a][j] for j in (0,1)):
            active.add(i)
    chosen=[]
    odd=True
    for i in range(k):
        if i-1 not in active: odd=True
        if not odd: chosen.append(i)
        odd=not odd
    a=k-len(chosen)
    assert F(len(peaks),1<<k)<=mass(a)
    # All stars from one subfamily are isolated when the remaining centers are fixed.
    for offset in (0,1):
        centers=chosen[offset::2]
        fixed=chosen[1-offset::2]
        for settings in product((0,1),repeat=len(fixed)):
            mask=sum(1<<i for i in fixed)
            z=sum(bit<<i for bit,i in zip(settings,fixed))
            local=[w for w in peaks if w&mask==z]
            bad=0
            missing=False
            for y in centers:
                group=[y-1,y]+([y+1] if y in active else [])
                options=[sum(c<<i for i,c in zip(group,bits))
                         for bits in product((0,1),repeat=len(group))]
                footprint=sum(1<<i for i in group)
                if len({w&footprint for w in local})<len(options):
                    missing=True
                # Height by direct propagation in increasing quality order.
                depth={}
                valid=True
                for word in sorted(options,key=lambda w:values[z+w][0]):
                    depth[word]=1
                    for j in group:
                        nbr=word^(1<<j)
                        x,r=values[z+word]
                        y2,r2=values[z+nbr]
                        if (x-y2)*(r-r2)<=0: valid=False
                        if x>y2: depth[word]=max(depth[word],1+depth[nbr])
                bad+=int(not valid or max(depth.values())>len(group))
            density=F(len(local),2**(k-len(fixed)))
            if missing:
                assert density <= max(F(3,4)*mass(a-1),
                                      F(7,8)*mass(a-2) if a>=2 else 0)
            else:
                assert density<=mass(a+bad)
            results["slices"]+=1
            results["nonempty"]+=bool(local)
            results["complete"]+=not missing
            results["complete_bad"]+=bool(not missing and bad)
    results["instances"]+=1
    results["corners"]+=1<<k
    results["peaks"]+=len(peaks)


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=45
        for mode in ["seams","mix","noise"]:
            results=Counter()
            for k in range(2,11):
                for i in range(12):
                    check(200*k+i,k,mode,results)
            print(mode,dict(results))
