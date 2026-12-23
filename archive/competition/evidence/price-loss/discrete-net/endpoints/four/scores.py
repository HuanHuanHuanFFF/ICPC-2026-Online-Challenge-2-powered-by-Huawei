"""Linear and true-score inequalities for the fixed lower-bound witness."""
from itertools import pairwise
from math import gcd
from lists import PIN,HEIGHT,LOW,HIGH,F,beta,nexp,cap,RB
from audit_graph import B,D,LC,HC,MC,G0,Q,W


def data(a):
    # Recover the grant and both endpoints in the same normalized price basis.
    m,l,width,N,A=RB
    assert (m,l,width,N,A)==(171467,-21,W,Q+49900000,18137742-G0)
    T=(MC-LC)*W-A*D
    assert T==356192016 and m*W-499000*A==l
    cut=F(-l*B,500000*T)
    assert LOW<cut<F(11434230,17139731)<F(22839425,8574644)<HIGH
    v,b,r=PIN[1]
    assert v==HEIGHT and gcd(b,r)==1 and F(b,r)==LOW
    x=N*(b*F(MC-LC,B)+r*F(m,500000))/A-v
    y=N*(b*F(HC-MC,B)+r*F(499000-m,500000))/(W-A)-v
    assert 0<x<F(1,3)<y<F(1,2)
    forced=(3*v+1,3*b,3*r)
    assert gcd(*forced)==1
    s=10**40
    vals=[]
    for c,g,v0 in a.bills:
        fac=F(100*(Q+g),N)
        lo,hi=nexp(F(c,B)+F(v0,500000))
        vals.append((fac*lo,fac*hi))
    low,high,champ=vals
    d=F(HC-LC,B)+beta
    u=1+F(LC,B)-d*F(Q+G0-1000,W)
    other=F(100*W,N)*nexp(u)[1]/d
    assert champ[0]>other and other<F('21.773651')
    assert low[0]>high[1]
    top=champ[1]-low[0]-cap[0]
    bottom=champ[0]-low[1]-cap[1]
    assert F('4.29402e-13')<bottom<top<F('4.29403e-13')
    return dict(T=T,l=l,threshold=str(cut),minimum_offset=str(x),maximum_offset=str(y),
                required_for_three=forced,scale=s,scores=[(x*s//1,-(-y*s//1)) for x,y in vals],
                competitor_ceiling=-(-other*s//1),excess=(bottom*s//1,-(-top*s//1)))


def availability(a,rows):
    # Signed difference after clearing both normalization denominators.
    def compare(v,cost,g,r):
        h,u,t=v
        return h*B*500000*(Q+g)-u*cost*(Q+49900000)*500000-t*r*(Q+49900000)*B
    exposed=[]
    for v in rows:
        low,high,champ=[compare(v,*bill) for bill in a.bills]
        if champ>=max(low,high):
            exposed.append([v,champ-max(low,high)])
    assert len(exposed)==1 and exposed[0][1]>0
    return exposed


def first_trial():
    # Earlier free-window three-word control. The orders are edge-disjoint.
    plain=list(range(1,501))
    cold=[*range(1,487,2),*range(2,487,2)]
    high=[*range(500,491,-1),488,491,490,489,487,*range(486,0,-1)]
    mid=[*cold[:2],487,*cold[2:335],*range(489,501,2),*range(490,501,2),
         *cold[335:439],488,*cold[439:]]
    fees=[]
    arcs=set()
    for word in (plain,high,mid):
        assert sorted(word)==plain
        arcs.update(pairwise(word))
        total=1
        c=0
        for v in word:
            price=10000-(v in (480,482,484)) if v<=487 else 1
            out=49915 if v==487 else 49997 if v==488 else 50000 if v>=489 else 0
            c+=total*price+out
            total+=out
        fees.append(c)
    assert fees==[LC,HC,MC] and len(arcs)==1497
    return dict(fees=fees,distinct_contacts=len(arcs))
