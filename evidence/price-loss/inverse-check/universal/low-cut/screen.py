"""Finite arithmetic checks extending the two proven charge rows to omega_low <= 2/5."""
from fractions import Fraction as F
from pathlib import Path
from hashlib import sha256
from collections import defaultdict
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from verify import (BMAX,HMIN,L0,H0,eps,t0,qlo,qhi,wlo,whi,beta,TICKS,
                    dec,interval,hi,lo)
from enclosure import difference, score

LOW=F(4771325132413,11950041400000)
PREV=(F("8.21392740925238021186335303223527826"),
      F("8.21392740925238021186335303223527827"))


def recompute():
    # Same estimate as (6) of RAYS, extended to 3/2 in the negative direction.
    residual=F(3,2)*beta
    assert eps*499000*49900000/F("21.77")/residual < 198
    assert F(21*HMIN,500000*TICKS[1][2])/F(".4")>F("7.3935")
    assert F("7.3935")+F(".377")*46>F("24.124")
    assert F(3,8)<LOW<F(2,5)
    candidates=[]
    num=[]
    for m,b in [(171466,F("36.699")/BMAX),(171467,F("35.782")/BMAX)]:
        n=0
        for W in range(43000000,49900001):
            l=(W*m+197)%499000-197
            if l>474:
                continue
            n+=1
            N=round(W/F(".86439337272"))
            q=1-F(W,N)
            if N<49900000 or not qlo<=q<=qhi:
                continue
            A=(W*m-l)//499000
            w=F(A,W)
            assert W*m-A*499000==l
            shift=max(b,q/hi(-t0)-1-F("1e-19"))
            price=F("8.21")*b+F("1.59")*shift
            balance=F("32.9")*max(0,lo(-t0)*(1+b)-q)
            quality=F("43.4")*max(0,wlo-w,w-whi)**2
            risk=F("21.77")*abs(F(m,499000)-w)*(beta*F(5,8) if l>=0 else residual)
            candidates.append((price+balance+quality+risk,(m,l,W,N,A)))
        num.append(n)
    candidates.sort()
    assert [t for k,t in candidates if k<eps]==list(TICKS)
    assert candidates[2][0]>F("2.72e-10")
    return dict(n=num,total=len(candidates),
                first=[(dec(cost,32),v) for cost,v in candidates[:3]])


def rank_bound():
    # Retain the loss from lowering the number x of cold tasks after K only once.
    assert 74>5*9
    for k in range(5):
        for p in range(13):
            if p>=k:
                intercept=F(1857-487*k,p+1-k)
                assert min(486,intercept)<=572-35*p
                assert F(k+1,p+1-k)<=5
            else:
                a=486-min(486,(2343-k)//(k+1))
                assert 487<=572-35*p+5*a


def aggregate():
    m,l,W,N,A=TICKS[1]
    counts=[0]*4
    survivors=defaultdict(list)
    for d in range(74,108):
        for s in range(10):
            for e in range(13):
                for E in range(13-e):
                    if 3200000*(d+s)+700000*(e+E)<=266500000:
                        continue
                    for j in range(min(12*s,10)+1):
                        L=L0-14*d-13*s+j-e-E
                        base=H0-4860001*d-4870013*s-e*(650001-s)-E*(700001-d-s)
                        if L*H0-L0*(base+12*s)>=46*H0:
                            continue
                        counts[0]+=1
                        for k in range(5):
                            for b in range(E+1):
                                m0=L+50000*(23430000-k*(1+e))+(k+b)*d-j
                                diff=(m0-L)*W-(base-L)*A
                                G=(diff+5000*W)//(10000*W)
                                # Z<=108, V<=216, and |T'|<110 imply the nearest G.
                                if abs(diff-10000*W*G)>434*W:
                                    continue
                                counts[1]+=1
                                step=s if j==0 and s else 1
                                for z in range(0,12*s+1,step):
                                    H=base+z
                                    J=L*H0-L0*H
                                    for v in range(min(e+b,k)*s,(12+e+E)*s+1,step):
                                        M=m0-10000*G+v
                                        T=(M-L)*W-(H-L)*A
                                        if 10000*T<=73935*W:
                                            continue
                                        if 1000*T*H0+377*J*W>=24124*H0*W:
                                            break
                                        counts[2]+=1
                                        f=min(486,(2343-k)//(k+1))
                                        pmin=max(0,v-(e+E)*s)
                                        hiG=min(d*f+487*s,d*486+572*s-35*pmin)
                                        hiG+=5*(14*b+k*(E-b))
                                        if G>hiG:
                                            continue
                                        counts[3]+=1
                                        survivors[T].append((d,s,e,E,j,k,b,z,v,G,L,H,M))
    assert len(survivors)==7 and counts[3]==26
    return counts,survivors


def test_j0(T,rows):
    # V/s>=15 when only the first ordinary task of L has a shortfall.
    for d,s,e,E,j,k,b,z,v,G,L,H,M in rows:
        assert j==0 and v>=15*s and E==3 and k<=3
        assert v%s==0
        if v>15*s or b<3:
            continue
        assert d%s==0 and (G-5*14*E)%s!=0
    return "rank_12_divisibility"


def test_j1(T,rows):
    # For d=82 the two shortfalls are 2 and 1 at ranks p,q in M.
    rejected=0
    for d,s,e,E,j,k,b,z,v,G,L,H,M in rows:
        assert (d,s,e,E,j,b,z,v,G)==(82,3,0,3,1,3-k,1,27,40990-5*k)
        for p in range(13):
            for q in range(13):
                if p==q or 2*p+q<18:
                    continue
                assert p>=3>=k
                add=5*(14*b+k*(E-b))+int(q<k)
                if p==3:
                    # Necessarily q=12 and every price cut occurs after the last hot job.
                    assert q==12
                    if k==0:
                        assert 2*G>163*486+2343-7+2*add
                    rejected+=1
                    continue
                if p>=8:
                    # 2y+z <= 2 R/(p+1-k)+486.
                    slope=F(2,p+1-k)
                    extra=486
                else:
                    assert q>=k
                    # Both jobs follow K. Split the area into two rectangles.
                    if p<q:
                        slope=max(F(2,p+1-k),F(3,q+1-k))
                    else:
                        slope=max(F(1,q+1-k),F(3,p+1-k))
                    extra=0
                assert d>slope*(k+1)
                R=2343-k-486*(k+1)
                assert G>d*486+slope*R+extra+add
                rejected+=1
    return dict(rejected_pairs=rejected)


def points(L,H,M,x):
    m,l,W,N,A=TICKS[1]
    B=H+x
    mscore=score(N-W+A,N,M,B,m)
    lscore=score(N-W,N,L,B,0)
    hscore=score(N,N,H,B,499000)
    return mscore,lscore,hscore


def budget(T,rows):
    assert len(set(row[-3:] for row in rows))==1
    L,H,M=rows[0][-3:]
    sm,sl,sh=points(L,H,M,0)
    assert sm[0]>sl[1] and M*sm[1]<H*sh[0] and L<M<H
    # The low- and high-endpoint gaps increase and decrease, respectively.
    candidate=T==358501242
    pm,pl,ph=points(L,H,M,139 if candidate else 140)
    below=difference(pm,pl)
    pm,pl,ph=points(L,H,M,141)
    above=difference(pm,ph)
    assert max(below[1],above[1])<PREV[0]
    out=dict(left=interval(below,30),right=interval(above,30))
    if candidate:
        pm,pl,ph=points(L,H,M,140)
        assert ph[0]>pl[1]
        exact=difference(pm,ph)
        assert exact[0]>PREV[1] and exact[1]<F("8.21392740925277")
        assert LOW==F(21*(H+140),500000*T)
        out.update(cut=str(LOW),gap=interval(exact,40),
                   separation=interval(difference(exact,PREV),32))
    return out


if __name__=="__main__":
    rank_bound()
    coarse=recompute()
    counts,parts=aggregate()
    report=[]
    for T,rows in sorted(parts.items(),reverse=True):
        if T in (368747258,360672516,358501242):
            why=budget(T,rows)
        elif T==358909105:
            why=test_j1(T,rows)
        else:
            why=test_j0(T,rows)
        report.append(dict(T=T,rows=rows,check=why))
    result=dict(ticks=coarse,counts=counts,groups=report)
    text=json.dumps(result,indent=2)+"\n"
    dst=HERE/"screen.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
