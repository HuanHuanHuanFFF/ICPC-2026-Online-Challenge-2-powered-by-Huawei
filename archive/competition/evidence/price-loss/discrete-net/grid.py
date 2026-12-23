"""Integer rank constraints and the residual budget intervals."""
from outer import (F, L0, D0, rho, eta0, beta, omega, p, nexp, cap, CAP)
from region import RA, RB, Rmax
from net import a, b, gain, lines, loT, bounds, rates, centers, upperD


def costs(i):
    """Return a superset of possible cost triples using the 14 hot ranks."""
    _,_,W,N,A = (RA,RB)[i]
    out = set()
    cnt = [0]*4
    unit = 10**8
    lo = int(loT[i]*unit)
    limit = int(bounds[i]*unit)
    mult = int(rates[i]*1000)
    assert lo==loT[i]*unit and limit==bounds[i]*unit and mult==rates[i]*1000
    for d in range(70,108):
        for s in range(108-d):
            for j in range(min(12*s,46)+1):
                for e in range(50):
                    u = 42955*d+145924*s+100000*j+92900*e
                    if u>=4600000:
                        break
                    for E in range((4599999-u)//107700+1):
                        top = limit-(u+107700*E)*mult
                        if top<=lo:
                            break
                        L = L0-14*d-13*s+j-e-E
                        D = D0-4859987*d-4870000*s-j-e*(650000-s)-E*(700000-d-s)
                        step = s if j==0 and s else 1
                        for k in range(14):
                            X = min(486,(2343-k)//(k+1))
                            lead = 50000*(23430000-k*(1+e))+k*d-j
                            rough = lead-10000*(d*X+487*s+70*E)
                            if (rough*W-A*(D+12*s))*unit>=top*W:
                                continue
                            cnt[0] += 1
                            for f in range(E+1):
                                d0 = lead+f*d
                                vmax = (12+e+E)*s
                                bot = ((d0*W-A*(D+12*s))*unit-top*W)//(10000*unit*W)+1
                                end = (((d0+vmax)*W-A*D)*unit-lo*W-1)//(10000*unit*W)
                                for G in range(max(bot,0),end+1):
                                    cnt[1] += 1
                                    for Z in range(0,12*s+1,step):
                                        H = L+D+Z
                                        J = L-rho*H
                                        for v in range(0,vmax+1,step):
                                            if j==0 and v<s*min(e+f,k):
                                                continue
                                            M = L+d0-10000*G+v
                                            val = ((M-L)*W-A*(H-L))*unit
                                            if not lo*W<val<top*W:
                                                continue
                                            cnt[2] += 1
                                            use = max(v-(e+E)*s,0)
                                            charge = d*X+min(487*s,639*s-38*use)+5*(14*f+(E-f)*k)
                                            if G<=charge and (36-i)<J<46:
                                                cnt[3] += 1
                                                out.add((L,H,M))
    return sorted(out),cnt


def targets(i,prices,bag):
    from bisect import bisect_left
    row = (RA,RB)[i]
    risk,l,W,N,A = row
    q,dr,peak,terms = lines(row)
    xs = centers(prices,q,i)
    count = 0
    residual = []
    for L,H,M in bag:
        J = L-rho*H
        T = M-L-F(A,W)*(H-L)
        lo,hi = 0,215*Rmax//1
        for slope,offset in terms:
            other = peak+gain*beta*dr-upperD+offset
            constant = (F("9.8")+slope)*J+gain*T+other*p*H
            coeff = F("1.59")+slope*eta0+other*p
            assert coeff
            if coeff>0:
                hi = min(hi,-(constant//coeff)-1)
            else:
                lo = max(lo,(-constant)//coeff+1)
        for y in range(lo,hi+1):
            B = H+y
            R = B*p
            v = (J+eta0*y)/R
            count += 1
            k = bisect_left(xs,v)
            gap = min(max(a*(x-v),b*(v-x)) for x in xs[max(0,k-1):k+1])
            if T+R*(beta*dr/omega[i]+gap)>0:
                residual.append((L,H,M,B))
    return count,residual


def grid(prices):
    result = []
    for i,row in enumerate((RA,RB)):
        bag,counts = costs(i)
        size,miss = targets(i,prices,bag)
        risk,_,W,N,A = row
        q = 1-F(W,N)
        for L,H,M,B in miss:
            if i==0 and (L,H,M)==CAP and H==B:
                continue
            top = (q+F(A,N))*nexp(F(M,B)+F(risk,500000))[1]
            low = q*nexp(F(L,B))[0]
            high = nexp(F(H,B)+beta)[0]
            assert 100*(top-max(low,high))<cap[0], (i,L,H,M,B)
        result.append(dict(counts=counts,distinct=len(bag),budgets=size,final=miss))
    return result
