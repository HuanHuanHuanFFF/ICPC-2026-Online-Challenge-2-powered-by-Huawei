"""Direct fee expansion without mu, followed by the forward image in mu."""
from projection import (L0,H0,D0,W,A,M,H,L,BASE,verify,R)
from itertools import combinations_with_replacement
from collections import Counter


def ceiling(n,d):return -(-n//d)


def expand():
    steps=Counter()
    parameters=set()
    seen=[]
    feasible=[]
    for i in range(1,14):
        assert 1+min(486,2343//i)<=613-36*(i-1)
    # Keep k and b separate. Work on G', V' before any digit compression.
    for p in range(84,107):
        for s in range(10):
            d=p-s
            for h in range(11):
                for E in range(h+1):
                    e=h-E
                    cost=42955*d+145924*s+107700*E+92900*e
                    if cost>=4553400:continue
                    steps['physical']+=1
                    parameters.add((p,s,e,E))
                    low=L0-14*d-13*s-h
                    width=D0-4859987*d-4870000*s-e*(650000-s)-E*(700000-p)
                    high=low+width
                    zmax=12*s
                    vmax=(12+h)*s
                    for k in range(5):
                        f1=min(486,(2343-k)//(k+1))
                        for b in range(E+1):
                            center=low+BASE-50000*k*(1+e)+(k+b)*d
                            floor_cost=low+ceiling(A*width,W)
                            cap_cost=M*(high+zmax)//H
                            gmin=ceiling(center-cap_cost,10000)
                            gmax=(center+vmax-floor_cost)//10000
                            steps['before_G']+=1
                            assert gmax-gmin<1
                            for g in range(gmin,gmax+1):
                                steps['after_G']+=1
                                if g>486*d+487*s+70*E:continue
                                for z in range(zmax+1):
                                    v0=max(0,low+ceiling(A*(width+z),W)-center+10000*g)
                                    v1=min(vmax,M*(high+z)//H-center+10000*g)
                                    for v in range(v0,v1+1):
                                        mid=center-10000*g+v
                                        margin=W*(mid-low)-A*(width+z)
                                        steps['before_j']+=1
                                        for j in range(min(zmax,margin//(W-A),
                                                           (4553399-cost)//100000)+1):
                                            steps['after_j']+=1
                                            if not j and s and (z%s or v%s or v<s*min(e+b,k)):
                                                continue
                                            assert W*(mid-low-j)>=A*(width+z-j)
                                            assert mid*H<=M*(high+z)
                                            limit=f1*d+min(487*s,613*s-36*max(0,v-h*s))
                                            limit+=5*(14*b+(E-b)*k)
                                            item=(p,s,e,E,k,b,z,v,g,j,limit,low+j,high+z,mid)
                                            seen.append(item)
                                            if g<=limit:feasible.append(item)
    assert len(seen)==129
    assert feasible==[(91,3,0,3,3,3,33,12,42660,0,44439,L,H,M),
                      (91,3,0,3,4,2,33,12,42655,0,42717,L,H,M)]
    return dict(steps),parameters,seen,feasible


def project(line):
    p,s,e,E,k,b,z,v,g=line[:9]
    return 486*p+65*(e+E)+s+5*E,p,s,e,E,k+b,g+5*k*(1+e),z,v


def check_digits(params,expected):
    # Generate all physical (p,s,e,E), and explicitly check membership
    # in the author's inverse digit boxes. No inverse formula generates them.
    slots={}
    for mu in range(40824,52226):
        raw=W*BASE-A*(D0-10000*mu)
        y=(raw+5000*W)//(10000*W)
        if -1682*W<=raw-10000*y*W<1045*W:slots[mu]=y
    assert len(slots)==3107
    assert 14*106+22*9==1682 and 30+108+R('.344')*(23*106+90+108)<1045
    stages=[11402,len(slots),0,0,0,0,0]
    actual=set()
    last=[]
    for p,s,e,E in sorted(params):
        h=e+E
        d=p-s
        mu=486*p+65*h+s+5*E
        rem=mu-486*p
        assert 0<=rem<=709 and mu//486-p in (0,1)
        assert 65*h<=rem<=70*h+9 and s in (rem%5,rem%5+5)
        assert 40824<=mu<=52225
        if mu not in slots:continue
        y=slots[mu]
        stages[2]+=1
        if y>486*p+s+70*E+20*(1+e):continue
        stages[3]+=1
        l=L0-14*d-13*s-h
        m=l+BASE-10000*y
        hh=l+D0-10000*mu+(13+E)*d+h*s
        for z in range(12*s+1):
            # Directly count the tiny interval by testing each integer.
            for n in range((4+E)*d+(12+h)*s+1):
                if W*(m+n-l)<A*(hh+z-l) or (m+n)*H>M*(hh+z):continue
                stages[4]+=1
                needs_zero=W*(m+n-l-1)<A*(hh+z-l-1)
                for t in range(5+E):
                    v=n-t*d
                    if v<0 or v>(12+h)*s:continue
                    if needs_zero and s and (v%s or z%s or
                          v<s*min(e+max(0,t-4),max(0,t-E))):continue
                    stages[5]+=1
                    q=(mu,p,s,e,E,t,y,z,v)
                    actual.add(q)
                    if y<=486*d+610*s-35*max(0,v-h*s)+70*E+20*(1+e):
                        stages[6]+=1
                        last.append(q)
    assert stages==[11402,3107,393,275,396,34,1]
    assert actual==expected and last==[(44439,91,3,0,3,6,42675,33,12)]
    for mu,p,s,e,E,t,y,z,v in actual:assert slots[mu]==y
    return dict(counts=stages,projected_histogram=dict(Counter(k[0] for k in sorted(actual))),
                final=last)

def ranks():
    possible=[]
    for k,b,g in [(3,3,42660),(4,2,42655)]:
        first=k+1
        for second in range(1,15):
            if first==second:continue
            u=second-int(second>first)
            for ranks in combinations_with_replacement(range(15),3):
                if sum(t>=first for t in ranks)!=b:continue
                if u-1+sum(t>=second for t in ranks)!=4:continue
                raw=g-3*(second<first)-5*sum(ranks)
                for a in range(487):
                    f,rem=divmod(raw-88*a,3)
                    if rem or not 0<=f<=486:continue
                    anchors=sorted([(0,486),(first,a),(second,f),(15,0)])
                    low=high=a+f
                    for (left,top),(right,bot) in zip(anchors,anchors[1:]):
                        if top<bot+sum(j in ranks for j in range(left,right)):break
                        for i in range(left+1,right):
                            low+=bot+sum(j in ranks for j in range(i,right))
                            high+=top-sum(j in ranks for j in range(left,i))
                    else:
                        if low<=2343-k<=high:
                            possible.append((k,b,first,second,486+first-a,486+second-f,
                                             *ranks,a,f,sum(ranks),low,high))
    assert len(possible)==127 and {r[0] for r in possible}=={3}
    assert len(set((r[4],r[5]) for r in possible))==66
    assert (3,3,4,2,24,5,12,14,14,466,483,40) in {r[:12] for r in possible}
    return possible


def table(columns,data):
    return ('\n'.join([columns]+['\t'.join(map(str,row)) for row in data])+'\n').encode()


if __name__=='__main__':
    assert __debug__
    steps,params,rows,feasible=expand()
    mu=check_digits(params,{project(i) for i in rows})
    positions=ranks()
    summary=dict(steps=steps,after_divisibility=len(rows),after_bound=feasible,compressed=mu,
                 rank_counts=dict(Counter(i[3] for i in positions)),
                 position_counts=dict(Counter(i[0] for i in sorted({r[3:6] for r in positions}))))
    print(summary)
    verify({'fees.json':summary,
            'expanded.tsv':table('p\ts\te\tE\tk\tb\tZ\tV\tG\tj\tG_limit\tL\tH\tM',rows),
            'compressed.tsv':table('mu\tp\ts\te\tE\tt\tY\tZ\tV',sorted({project(i) for i in rows})),
            'positions.tsv':table('k\tb\trankX1\trankX2\tposX1\tposX2\tr1\tr2\tr3\tF1\tF2\tK\tlo\thi',positions)})
