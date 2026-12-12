from random import Random

def audit():
    rng=Random(97856)
    cases=thin=blocked=dual=inward=0
    for n in range(4,13):
        for _ in range(36):
            O=[0]+[rng.randrange(50001) for x in range(n)]+[0]
            P=[0]+[rng.randrange(1,10001) for x in range(n)]+[0]
            L=[0]+[rng.randrange(1,x+1) for x in range(1,n+1)]+[n+1]
            R=[0]+[rng.randrange(x,n+1) for x in range(1,n+1)]+[n+1]
            arcs=[(x,y) for x in range(1,n+1) for y in range(x+1,n+1) if not rng.randrange(7)]
            route=list(range(1,n+1))
            def valid(a):
                pos=[0]*(n+1)
                for j,x in enumerate(a,1):
                    if j<L[x] or j>R[x]:return False
                    pos[x]=j
                return all(pos[x]<pos[y] for x,y in arcs)
            def rotate(h,i,j):
                p,q,r=sorted((h,i,j))
                return route[:p]+route[q:r]+route[p:q]+route[r:]
            def cost(a):
                return sum(O[x]*P[y] for i,x in enumerate(a) for y in a[i+1:])
            c=cost(route)
            for h in range(n+1):
                for i in range(n+1):
                    if h==i or i+1==h:continue
                    cases+=1
                    x=h;y=i+1
                    d=sum(O[:i+1])-sum(O[:h+1])
                    e=sum(P[:i+1])-sum(P[:h+1])
                    if h<i:
                        b1=not h or R[x]<i or any(u==x and v<=i for u,v in arcs)
                        b2=i==n or L[y]>h+1 or any(v==y and u>h for u,v in arcs)
                        j1,j2=h-1,i+1
                        js=[*range(h),*range(i+1,n+1)]
                    else:
                        b1=L[x]>i+1 or any(v==x and u>i for u,v in arcs)
                        b2=R[y]<h or any(u==y and v<=h for u,v in arcs)
                        j1,j2=h-1,i+1
                        js=range(i+1,h)
                    for j,b,fee in ((j1,b1,d*P[x]-e*O[x]),(j2,b2,O[y]*e-P[y]*d)):
                        if j<0 or j>n:continue
                        a=rotate(h,i,j)
                        assert cost(a)-c==fee
                        thin+=1
                        if b:
                            blocked+=1
                            assert not valid(a)
                    if b1 and b2:
                        ok=any(valid(rotate(h,i,j)) for j in js)
                        if h<i:
                            dual+=1
                            assert not ok
                        elif ok:inward+=1
    print('transport check: pairs',cases,'thin',thin,'blocked',blocked,'forward blocked lines',dual,'backward exceptions',inward)
if __name__=='__main__':audit()
