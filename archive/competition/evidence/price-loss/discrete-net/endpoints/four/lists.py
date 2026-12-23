"""The two 98-point price lists and their normalized integer-height checks."""
from math import gcd
from pathlib import Path
import sys


HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from prices import (F,END,HIGH,LOW,NEAR,PIN,HEIGHT,RA,RB,NATIVE,p,pc,beta,eta0,
                    ql,qh,t0,upper,cap,nexp,rays,triple)
import angles
import ranks
from outer import CAP
sys.path.insert(0,str(HERE.parents[1]/'sparse'))
import wide
import narrow


def ordinary():
    # When reducing the fractions, move the three central prices slightly
    # inward so that both gap bounds from the wide proof stay valid.
    original=wide.fixed()[0]
    out=[]
    for i,x in enumerate(original):
        adjustment=F({18:1,19:-1,20:-2}.get(i,0),10**6)*p
        out.append((x+adjustment).limit_denominator(10**13))
    return out


def menu(three):
    a,c,r=PIN[0]
    high=[(1,1),(3,10),(1,10),(2,63),(2,131),(3,428),(1,301),(1,445),(1,0)]
    out=[(0,HIGH,F(k*c,k*a-d)) for k,d in high]
    a,c,r=PIN[1]
    if three:
        low=[(2,35),(2,4),(3,1),(1,0),(3,-8),(3,-20),(3,-59),(3,-132),(3,-279),(3,-866)]
        out.extend((1,LOW,F(k*c,k*a+d)) for k,d in low)
    else:
        out.extend(point for point in rays(True)[1] if point[0]==1)
    return out


def vectors(std,items,three):
    rows=[triple(F(1),x) for x in std]+[triple(om,lam) for side,om,lam in items]
    assert len(rows)==len(set(rows))==98
    assert len({F(c,r) for a,c,r in rows})==(3 if three else 4)
    assert all(LOW<=F(c,r)<=HIGH and gcd(a,c,r)==1 for a,c,r in rows)
    assert max(max(row) for row in rows)==(3*HEIGHT+1 if three else HEIGHT)
    assert all(pin in rows for pin in PIN)
    if three:
        a,b,r=PIN[1]
        assert (3*a+1,3*b,3*r) in rows
    return rows


def gaps(std):
    assert len(std)==79 and std==sorted(set(std))
    assert (std[0],std[-1])==(F('.22'),F('.625'))
    assert pc-3000*p<=std[18]<pc-10*p
    assert pc+15*p<std[19]<=pc+16*p and pc+26*p<std[20]<=pc+27*p
    assert std[19]-std[18]<=3016*p and std[20]-std[19]<=11*p
    slack=[]
    for j,(l,u) in enumerate(zip(std,std[1:])):
        if j<18:
            v=F('18.9')*((1-qh)/t0-u)-F('10.4')*(u-l)
        elif j>=20:
            v=F('10.65')*(l-(1-ql)/t0)-F('20.2')*(u-l)
        else:
            continue
        slack.append((v-upper[1]+cap[0])/p)
    assert len(slack)==76 and min(slack)>F('.08')
    return min(slack)*10**9//1


def central(std,items):
    # Constants for the tilted planes are uniform on the original interval.
    # Recheck the actual prices for both the wide and narrow integer gates.
    assert wide.omega[1]<LOW<HIGH<wide.omega[0]
    result=[]
    for j in (0,1):
        room=[]
        for i,om,lam in items:
            if i!=j:
                continue
            adj=abs(beta*(1-1/om))*F(5000,499000*49900000)/p
            center=lambda q:(eta0+beta/om-(1-q)/lam)/p
            need=max(F('.344')*center(wide.qp),
                     *(F('.657')*(wide.vmax(q)-center(q)) for q in [wide.qn,wide.qp]))
            room.append(adj-need)
        assert max(room)>0
        result.append(max(room)*10**9//1)
    sample=[(F(1),std[19]),(F(1),std[20])]+[(w,t) for i,w,t in items]
    counts=[0,0,0]
    longest=0
    for row in narrow.rows():
        counts[0]+=1
        q,lo,hi,terms=narrow.box(row)
        if lo<=hi:
            counts[1]+=1
            count=narrow.cover(row,sample,q,lo,hi,terms)
            assert count>0
            longest=max(longest,count)
            counts[2]+=int(count>1)
    assert counts[:2]==[11164,2701]
    return dict(room_floor_9=result,counts=counts,longest=longest,narrow=angles.angular(items))


def remaining(items,i,test):
    risk,l,W,N,A=(RA,RB)[i]
    q=1-F(W,N)
    dr=F(l,499000*W)/p
    relevant=[(z,beta*dr/om) for om,z in angles.offsets(items,i,q)]
    ties=[]
    first=[]
    final=[]
    for facts,v,t in test:
        best=min(t+r+max(F('.344')*(z-v),F('.657')*(v-z)) for z,r in relevant)
        if best<0:
            continue
        if best==0:
            ties.append(facts)
            continue
        first.append(facts)
        L,H,M,B=facts
        val=(q+F(A,N))*nexp(F(M,B)+F(risk,500000))[1]
        low=q*nexp(F(L,B))[0]
        high=nexp(F(H,B)+beta)[0]
        if 100*(val-max(low,high))>=cap[0]:
            final.append(facts)
    assert ties==[NATIVE[i]]
    if i==0:
        assert final==[(*CAP,CAP[1])]
    return dict(tie=ties,positive=len(first),surviving=final)


def physical(rows):
    cases=[]
    for bill in sorted(set(row[:3] for row in rows)):
        matching=list(ranks.invert(*bill))
        checks=[]
        for profile in matching:
            stats=ranks.classify(profile)
            checks.append([profile,dict(stats)])
        cases.append([bill,checks])
    return cases
