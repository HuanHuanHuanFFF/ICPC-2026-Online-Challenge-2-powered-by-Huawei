"""Finite, rational arithmetic certificates for the two full-order maxima.

This checks parameter inequalities from knowledge/mosaic.md. It reads neither
unseen inputs nor permutations, and constructs no candidate routes.
"""
from fractions import Fraction as F
from math import floor
from pathlib import Path
import json

from bounds import expo, ceiling

HERE = Path(__file__).resolve().parent
N = 500_000
BMAX = 501_000_000
TOL = F(1, 9000)
H = F(6, 1000)
SMALL = F(3, 10_000)
RESIDUAL = F(9, 10**7)
TAIL = F(18, 10**9)


def log_ratio(x, y):
    """For x>y, use log(x/y) = 2 atanh((x-y)/(x+y))."""
    u = F(x-y,x+y)
    assert 0 < u < 1
    lo = 2*sum(u**j/j for j in range(1, 56, 2))
    hi = lo + 2*u**57/(57*(1-u**2))
    return lo,hi


def coarse_bounds(k, initial, root, lower):
    m,l = k-1,k-2
    alpha = F(initial["alpha"])
    M = 1/(1+alpha)
    upper = F(initial["ceiling"])
    assert F(initial["other_cases_ceiling"]) < lower < upper
    assert upper < (1+TOL)*lower
    # After excluding the endpoints of the z-band by the unimodality in (5).
    zmin, zmax = F(36,100),F(385,1000)
    assert zmin < F(root[0]) < F(root[1]) < zmax
    for z in (zmin,zmax):
        q = 1-expo(M+H)[0]*(1+z/l)**l
        cap = F(300,499*l)*z*q*expo(alpha*M)[1]/((z+q)*(1+z/l)**m)
        assert cap < lower
    assert expo(M+H)[0]*(1+zmin/l)**l > F(1,2)
    assert -alpha+zmin/(F(1,2)+zmax) > F(39,100)
    assert F(39,100)*SMALL > TOL
    assert M-SMALL > F(999,1000)
    assert F(500_000_000,BMAX) < F(999,1000)
    # At most five earlier pairs with any output, at most one later pair,
    # at most 111 nonminimal positive gains.
    assert 6*F(999,1000)/50000 > TOL
    assert 2*F(999,1000)/10000 > TOL
    assert F(300_000,zmin)*(1+zmax/l)+1 < 10**6
    assert F(112,10**6) > TOL and 111+6 < m
    # Bounds on the discrete risk of a positive-gain block.
    assert TOL*(1+F(3,1000)) < F(1,8000)
    assert F(1,2)*TOL/zmin < F(16,100000)
    assert zmax/l*TOL < F(16,100000)
    assert F(16,100000)+SMALL+2*zmax/8000 < F(1,1000)
    return alpha, M, zmin, zmax


def positive_certificate(k,alpha,M,zmin,zmax,lower):
    m,l = k-1,k-2
    rmin, rmax = (1080,1180) if k == 167 else (720,790)
    assert 1/expo(F(rmin,N))[0]-1 < zmin/l
    assert 1/expo(F(rmax,N))[1]-1 > zmax/l*(1+F(1,8000))
    assert 1/expo(F(rmax,N))[0]-1 < F(3,1000)
    assert m*(1/expo(F(rmax,N))[0]-1) < F(2,5)
    assert expo(M+H)[0]/(1+F(3,1000)) > F(2,7)
    high_price = expo(alpha*(M-SMALL))[1]
    e0 = expo(M+H)[0]
    kept = []
    excluded = []
    for r in range(rmin,rmax+1):
        d = F(r,N)
        el,eh = expo(d)
        tlo,thi = 1/eh-1,1/el-1
        qlo,qhi = (1-v for v in reversed(expo(M+H-l*d)))
        lo = (1-TOL)*300_000*tlo/((1+F(1,8000))*(qhi+l*thi+F(1,1000)))
        hi = 300_000*thi/(qlo+l*tlo-F(1,1000))
        for b in range(lo.__ceil__(),floor(hi)+1):
            assert floor(b/thi) == floor(b/tlo)
            X = floor(b/thi)+1

            def cap(A,extra=0,extra_d=F(0)):
                x = F(b,A)
                power = (1+x)**m
                assert A-300000+l*b > 0
                first = b-(A-300000+l*b+extra)*(tlo+extra_d)
                second = b-A*power*e0*(1-eh)
                return high_price*min(first,second)/(499_000*power)

            bound = cap(X)
            if bound < lower:
                excluded.append(bound)
                continue
            assert bound < (1+RESIDUAL)*lower
            assert cap(X+1) < lower
            assert cap(X,extra=1) < lower
            assert cap(X,extra_d=F(1,BMAX)) < lower
            # Bound on how much the final pair's fee can vary.
            a,z = log_ratio(X+b,X)
            assert d-z > 0 and d-a < F(5,10**9)
            emax = floor((d-a)*BMAX)
            assert emax in (0,2)
            assert RESIDUAL+max(d-a,F(1,BMAX)) < F(1,N)
            assert RESIDUAL < F(999,1000)/50000
            assert RESIDUAL < F(999,1000)/10000
            kept.append((X,b,r,emax,bound))
    assert len(kept) == 1
    return kept[0],dict(r_interval=[rmin,rmax],excluded_pairs=len(excluded),
                        excluded_ceiling=ceiling(max(excluded),18))


def boundary_certificate(k,alpha,after,kept,witness,lower):
    X,b,r,emax,cap = kept
    m,l = k-1,k-2
    Y = X-300_000+m*b
    d = F(r,N)
    lo,hi = log_ratio(X,Y-b)
    # The interval is rounded outwards to keep the arithmetic short.
    tlo = F(floor((lo+l*d-H)*10**26),10**26)
    thi = F(((hi+l*d-H)*10**26).__ceil__(),10**26)
    assert F(999,1000) < tlo < thi < 1
    e_pos = 1/expo(d)[1]
    g0 = Y-(Y-b)*e_pos
    upper = g0*expo(m*d+alpha*tlo)[1]/499000
    assert upper < (1+TAIL)*lower
    assert TAIL*BMAX < 10
    assert TAIL < F(1,49_900_000)
    assert 31*alpha/N > TAIL

    def basic(O, P):
        return 499+P+(after+1)*O-alpha*O*P

    # This bilinear form has its minimum on a rectangle at a vertex.
    assert all(basic(O,P)>10 for O in (0,50000) for P in (1,9999))
    assert basic(49952,10000) > 10 and basic(50000,10000) == 0
    assert 11*(1-alpha)>10

    finalists = []
    eliminated = []
    for O in range(49953,50001):
        for h in range(11):
            for e in range(emax+1):
                A = O*10000-h+e
                C = 10499+(after+1)*O+h+(after+1)*bool(h)+e
                residual = C-alpha*A
                assert A > 490_000_000 and 0 <= residual and C < 220_000
                for j in range(31):
                    if residual/BMAX+alpha*j/N >= TAIL:
                        continue
                    left,right = tlo+F(j,N),thi+F(j,N)
                    assert floor(A/right) == floor(A/left)
                    B = floor(A/right)+1
                    slack = left-F(A,B)
                    assert 0 < slack < F(1,10**8)
                    # Increase in 1/B for this fixed tuple, since
                    # A*(Y-b) > C*Y. Test only the smallest admissible B.
                    assert A*(Y-b) > C*Y
                    p = F(C,B)
                    fee = 1-p+p*p/2-p**3/6+p**4/24
                    val = (g0-(Y-b)*e_pos*slack)*expo(m*d)[1]*fee/499000
                    if val < lower:
                        eliminated.append(val)
                    else:
                        assert h == e == 0 and B == witness["B"]
                        assert witness["Q"] == 0
                        assert witness["base_X_R_C"] == [X,3000-j,C+A]
                        assert witness["types"] == [[m,b,r,0],[1,-300000,j-3000,-A]]
                        finalists.append(dict(O=O,h=h,e=e,j=j,C=C,A=A,B=B))
    assert len(finalists) == 1
    return dict(X=X,b=b,r=r,last_fee_saving_cap=emax,
                lattice_ceiling=ceiling(cap,18),boundary_ceiling=ceiling(upper,18),
                contact_interval=[str(tlo),str(thi)],eliminated_tail=len(eliminated),
                eliminated_tail_ceiling=ceiling(max(eliminated),18),
                winner=finalists[0],gain=witness["gain"])


def main():
    assert __debug__
    initial = json.loads((HERE/"bounds.json").read_text("ascii"))
    reports = json.loads((HERE/"witnesses.json").read_text("ascii"))
    extreme = {e["k"]:e for e in reports["exact_corner_type_checks"]
               if e["family"]=="extreme"}
    records = {(e["family"],e["k"]):e for e in reports["exact_corner_type_checks"]}
    results = []
    for row in initial:
        k,after = row["k"],row["later_tasks"]
        witness = extreme[k]
        lower = F(witness["gain"][0])
        target = floor(lower*10**10)
        weak_lower = F(target,10**10)
        alpha, M, zmin, zmax = coarse_bounds(k,row,row["root"],weak_lower)
        kept,report = positive_certificate(k,alpha,M,zmin,zmax,weak_lower)
        report.update(boundary_certificate(k,alpha,after,kept,witness,lower))
        X,b,r,_,_ = kept
        Y = X-300000+(k-1)*b
        contact_cap = ((Y-(Y-b)/expo(F(r,N))[1])
                       *expo(F((k-1)*r,N)+alpha*(M-SMALL))[1]/499000)
        assert contact_cap*10**10 < target+1
        for mode,tag in (("nearest","rounded"),("floor","floor")):
            a,b0,c = records[mode,k][tag+"_units_base_proper_full"]
            assert b0 < a and c-a == target
        report.update(full_minus_proper_cap_in_units=ceiling(contact_cap*10**10,9),
                      strict_max_recorded_units=target)
        results.append(dict(k=k,**report))
    print(json.dumps(results,indent=2))
    (HERE/"native.json").write_bytes((json.dumps(results,indent=2)+"\n").encode("ascii"))


if __name__ == "__main__":
    main()
