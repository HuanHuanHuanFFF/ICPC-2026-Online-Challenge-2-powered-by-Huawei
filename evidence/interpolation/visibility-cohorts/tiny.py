"""Exhaust the larger class of all monotone interval fibres up to eight bits.
The oracle can see only the individual binary strings, not their cohorts.
"""
from collections import Counter


def formula(m,n,segments):
    sizes=[]
    steps=[]
    for (p,_,b),(q,c,_) in zip(segments,segments[1:]):
        steps.append(q-p+max(0,c-b))
        if b<m:
            sizes.append(n-q+b+2)
        if c:
            sizes.append(p+m-c+2)
        if q>p+1:
            sizes.append(n-q+p+2)
        if c>b+1:
            sizes.append(m-c+b+2)
    return min(sizes,default=m+n+1)-1,max(steps)


def enumerate_fibres(m,n):
    def more(y,previous):
        if y>n:
            yield previous
            return
        if 0<y<n:
            yield from more(y+1,previous)
        left,right=previous[-1][1:] if previous else (0,0)
        for a in range(left,m+1 if y else 1):
            for b in range(max(a,right) if y<n else m,m+1):
                yield from more(y+1,previous+[(y,a,b)])
    yield from more(0,[])


class Cube:
    def __init__(self,k):
        self.k=k
        self.all=(1<<(1<<k))-1
        self.high={1<<i:sum(1<<w for w in range(1<<k) if w&(1<<i))
                   for i in range(k)}

    def closures(self,F,all_masks=False):
        # For a set of erased coordinates, materialize all strings whose
        # still-visible coordinates match some element of F.
        closure=[self.all]*(self.k+1)
        dilated=[F]
        for removed in range(1,1<<self.k):
            w=removed&-removed
            x=dilated[removed^w]
            high=self.high[w]
            y=x|((x&high)>>w)|((x&~high)<<w)
            dilated.append(y)
            closure[self.k-removed.bit_count()] &= y
        closure[-1]=F
        return (closure,dilated) if all_masks else closure

    def radius(self,F):
        # Flood along Hamming balls in the original binary cube.
        for step in range(1,self.k+1):
            known=1
            while True:
                nxt=known
                for _ in range(step):
                    frontier=nxt
                    for w,high in self.high.items():
                        nxt|=((frontier&high)>>w)|((frontier&~high)<<w)
                nxt &= F
                if nxt>>(2**self.k-1):
                    return step
                if nxt==known:
                    break
                known=nxt
        raise AssertionError("unreachable endpoint")


def main():
    for k in range(2,9):
        cube=Cube(k)
        seen=Counter()
        projection_checks=0
        sharp=set()
        for n in range(1,k//2+1):
            m=k-n
            masks=[[0]*(m+1) for _ in range(n+1)]
            for w in range(1<<k):
                masks[(w>>m).bit_count()][(w&((1<<m)-1)).bit_count()] |= 1<<w
            for segments in enumerate_fibres(m,n):
                F=sum(mask for y,L,R in segments for mask in masks[y][L:R+1])
                d,r=formula(m,n,segments)
                views,masks_all=cube.closures(F,True)
                assert d==max(l for l,x in enumerate(views) if x==cube.all)
                assert r==cube.radius(F)
                assert r<=max(1,k-2*d+2)
                gaps=[(p,q,b,c,q-p,max(0,c-b)) for (p,_,b),(q,c,_)
                      in zip(segments,segments[1:])]
                known={}
                def radius(angles):
                    if angles not in known:
                        known[angles]=cube.radius(angles)
                    return known[angles]
                for width,V in enumerate(views):
                    forced=[1]
                    for p,q,b,c,g,h in gaps:
                        if n-g+2<=width:
                            forced.append(g)
                        if m-h+2<=width:
                            forced.append(h)
                        if h and max(n-q+b+2,m-c+p+2)<=width:
                            forced.append(g+h)
                    assert max(forced)==radius(V)
                for i in range(m+1):
                    for j in range(n+1):
                        if not i+j:
                            continue
                        shown=(1<<i)-1+(((1<<j)-1)<<m)
                        actual=radius(masks_all[((1<<k)-1)^shown])
                        expect=max([1]+[max(0,h-m+i)+max(0,g-n+j)
                                       for _,_,_,_,g,h in gaps])
                        assert expect==actual,(m,n,segments,i,j,expect,actual)
                        projection_checks+=1
                if r>1:
                    w=next(l for l in range(d+1,k+1) if radius(views[l])==r)
                    assert w<=k-r-d+3
                    if w==k-r-d+3:
                        sharp.add((d,r))
                seen[d,r]+=1
        expected={(d,r) for d in range(1,k+1) for r in range(1,max(1,k-2*d+2)+1)}
        assert seen.keys()==expected
        assert sharp=={(d,r) for d,r in expected if r>1}
        print("k",k,"families",sum(seen.values()),"d,r",len(seen),
              "sharp observation widths",len(sharp),
              "single projections",projection_checks,flush=True)


if __name__=="__main__":
    main()
