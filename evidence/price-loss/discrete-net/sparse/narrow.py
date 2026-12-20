"""A finite union of intervals for the middle gap. Only Fraction and integer operations."""
from math import gcd
from wide import (F, p, omega, eta0, beta, t0, pc, vmax, ql, qh, qn, qp,
                  wl, wh2, fixed, planes, first, arc, filter_rows, grid, CAP, mesh, specs, nexp)
import json

def rows():
    a,b = (1-qn).as_integer_ratio()
    c,d = (1-qp).as_integer_ratio()
    for m in range(171463,171470):
        g = gcd(m,499000)
        step = 499000//g
        inv = pow(m//g,-1,step)
        for ell in range(-5000+5000%g,5001,g):
            start = 43000000+(ell//g*inv-43000000)%step
            for W in range(start,49900001,step):
                for N in range(max(49900000,-(-W*b//a)),W*d//c+1):
                    A = (m*W-ell)//499000
                    assert 499000*A+ell==m*W
                    yield m,ell,W,N,A


def box(row):
    m,l,W,N,A = row
    q = 1-F(W,N)
    assert qn<=q<=qp
    w = F(A,W)
    peak = F("43.4")*max(0,wl-w,w-wh2)**2/p
    terms = [(F("1.59"),peak),
             (F("1.59")+F("32.9")*ql,peak-F("32.9")*(q-ql)/p),
             (F("1.59")-F("66.8")*qh,peak+F("66.8")*((q-qh)/p-F("1e-6")))]
    lo = max(F(0),(t0-(1-q)/(pc-10*p))/p)
    hi = min(F(930),vmax(q))
    for s,t in terms:
        if s<0:
            lo = max(lo,(1250-t)/s)
        else:
            hi = min(hi,(1250-t)/s)
    return q,lo,hi,terms


def cover(row,prices,q,lo,hi,terms):
    _,l,W,_,_ = row
    dr = F(l,499000*W)/p
    a,b = F(".344"),F(".657")
    arcs = [(F(0),F("4.49"))]
    arcs.extend((s/F("21.78"),(t-F("242.12"))/F("21.78")) for s,t in terms)
    intervals = []
    for om,c in prices:
        z = (eta0+beta/om-(1-q)/c)/p
        k = beta*(1-1/om)*dr
        for s,t in arcs:
            assert -a<s<b
            down = (a*z-t-k)/(a+s)
            up = (b*z+t+k)/(b-s)
            if down<=lo and hi<=up:
                return 1
            if max(lo,down)<=min(hi,up):
                intervals.append((down,up))
    end = lo
    n = 0
    for down,up in sorted(intervals):
        if down>end:
            break
        if up>end or end==lo:
            n += 1
            end = up
            if end>=hi:
                return n
    raise AssertionError((row,float(lo),float(end),float(hi)))


def scan(angles):
    prices = [(F(1),pc+k*p) for k in (16,27)]+[(omega[i],c) for i,c in angles]
    counts = [0]*3
    longest = 0
    for row in rows():
        counts[0] += 1
        q,lo,hi,terms = box(row)
        if lo<=hi:
            counts[1] += 1
            n = cover(row,prices,q,lo,hi,terms)
            if n>1:
                counts[2] += 1
            longest = max(longest,n)
    return dict(counts=counts,most_intervals_used=longest)


def difference(pairlist):
    """Removing U leaves P unchanged, but flips the best fully visible row."""
    L,H,M = CAP
    q = 1-F(48401088,55994284)
    h = F(24224741,55994284)
    def lead(om,lam):
        a = q-lam*F(L,H)
        b = 1-lam*(1+beta/om)
        c = h-lam*(F(M,H)+F(171466,500000)/om)
        return c-max(a,b)
    scores = [lead(om,lam) for om,lam in pairlist]
    assert max(scores)<0
    assert q*nexp(F(L,H))[1]<nexp(1+beta)[0]
    lam = (1-q)/(F(H-L,H)+beta/4)
    exact = lead(F(4),lam)
    assert exact>0
    return dict(missed=len(scores),best=str(max(scores)),omega=4,
                exposed=str(lam),positive_margin=str(exact))


def run():
    ordinary,angles = fixed()
    first()
    arc()
    planes(angles)
    out = [(F(1),lam) for lam in ordinary]+[(omega[i],lam) for i,lam in angles]
    old = [(F(1),lam) for lam in mesh()[0]]+[(omega[i],lam) for i,lam in specs()]
    assert len(set(out))==99
    return dict(K=len(out),prices=[[str(x),str(y)] for x,y in out],
                interval_certificate=scan(angles),small_region=filter_rows(angles),
                final_costs=grid(angles),example99=difference(out),example116=difference(old))


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
