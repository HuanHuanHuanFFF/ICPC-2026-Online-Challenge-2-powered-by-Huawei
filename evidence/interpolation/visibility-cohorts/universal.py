"""Complete tiny angular domains, independent of score realizability."""
from tiny import Cube

for k in range(2,5):
    cube=Cube(k)
    checked=nontrivial=sharp=0
    misses=[]
    for bits in range(1<<(2**k-2)):
        F=(bits<<1)|1|(1<<((1<<k)-1))
        checked+=1
        r=cube.radius(F)
        if r==1:
            continue
        nontrivial+=1
        views=cube.closures(F)
        d=max(l for l,x in enumerate(views) if x==cube.all)
        first=next(w for w in range(d+1,k+1) if cube.radius(views[w])==r)
        assert first<=k-r+2
        sharp+=first==k-r+2
        if r+2*d>k+2:
            misses.append((r,d,[w for w in range(1<<k) if F>>w&1]))
    print("k",k,"families",checked,"r>1",nontrivial,"sharp",sharp,
          "two-cohort estimate fails",len(misses),"first",misses[:1])
