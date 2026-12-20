"""Finite lower bounds using both ends of the same fixed leaf ordering."""
from math import factorial
from counts import ring_table


def maxcap(u,x,y,z,d):
    # Return the maximum allowable b, or -1 for impossibility.
    if not z:
        return 100000
    p=u-x-y-z
    cap=100000
    if (1000-2*d)*(p+1)>=2000 and (1000-2*d)*(u+1-1-(x==z)-(y==z))>=2000*z:
        return cap
    for r in range(z,0,-1):
        s=p+1+min(x,r-1)+min(y,r-1)+r-1
        if (1000-2*d)*s<2000*r:
            cap=min(cap,((1000+2*d)*s-2000*r)//(2*d)-u)
            if cap<0:
                return -1
        elif (1000-2*d)*(p+1)>=2000:
            break  # remaining interval passes by concavity
    return cap


def report(h):
    n=3**h
    levels=(20,50,100,150,200,250,333,500)
    # cap histograms indexed by the single side's leaf count.
    cap=2*n//3
    records={(d,u):([0]*(cap+1),[0]*(cap+1)) for u in range(n+1) for d in levels}
    fac=[factorial(i) for i in range(n+1)]
    for u in range(n+1):
        total=0
        for z in range(u+1):
            if 2*z>u: break  # Even with no losses this side fails at its last leaf.
            for y in range(min(z,u-z)+1):
                for x in range(min(y,u-z-y)+1):
                    p=u-x-y-z
                    mult=1 if x==z else 3 if x==y or y==z else 6
                    weight=fac[u]*mult//(fac[p]*fac[x]*fac[y]*fac[z])
                    total+=weight
                    for d in levels:
                        a=min(cap,maxcap(u,x,y,z,d))
                        if a<0: break
                        b=min(a,1000*(u-2*z)//(2*d)-h+1)
                        flanks,full=records[d,u]
                        flanks[a]+=weight
                        if b>=0: full[b]+=weight
        assert total <= 4**u
    for pair in records.values():
        for row in pair:
            for i in range(cap,0,-1):
                row[i-1]+=row[i]
    outer=ring_table(h)
    print(f"h={h}, denominator={8**n}")
    for d in levels:
        both=either=0
        for (u,b),ways in outer.items():
            p,q=records[d,u]
            r,s=records[d,n-u]
            both+=ways*q[b]*s[b]
            either+=ways*(p[b]*r[b]-(p[b]-q[b])*(r[b]-s[b]))
        assert 0<=both<=either<=8**n
        print(f"delta={d}/1000 both={both/8**n:.10g} either={either/8**n:.10g} num={either}")


if __name__=="__main__":
    for h in [1,2,3,4]:
        report(h)
