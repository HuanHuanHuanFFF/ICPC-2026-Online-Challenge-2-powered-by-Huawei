"""Piecewise linear certificate for all normalized three-coordinate prices."""
from math import gcd
from outer import F, beta, eta0, omega, p, ql, qh, wl, wh
from region import RA, RB, Rmin, Rmax, qmin, qmax

upperD = F("242.2")
a,b = F(".344"),F(".657")
gain = F("21.77")
small = F("1e-7")
loT = (F(-5),F(4))
rates = (F(".655"),F(".377"))
bounds = (F("29.56"),F("24.22"))


def specs():
    qc = F(".13560662727557177377")
    out = []
    for i,vals in enumerate((("12","23","41.6","84"),("8.7","12"))):
        A0 = eta0+beta/omega[i]
        out += [(i,(1-qc)/(A0*(1-p*F(x)))) for x in vals]
    for i,vals in enumerate((("13.36","13.6","13.87","14.25","15.5","18.1","23.9"),
                             ("44","49.6","53.4","54.12","54.32","55.4","58","61.25"))):
        A0 = eta0+beta/omega[i]
        _,_,W,N,_ = (RA,RB)[i]
        out += [(i,F(W,N)/(A0-p*F(x))) for x in vals]
    assert all(price>0 for _,price in out)
    return out


def centers(prices,q,i):
    return sorted((eta0+beta/omega[i]-(1-q)/price)/p
                  for k,price in prices if k==i)


def coarse(prices):
    for i in range(2):
        test = [(k,c) for k,c in prices if k==i]
        assert any(all(max(a*(z-x),b*(x-z))<=230
                       for x in (0,252) for q in (qmin,qmax)
                       for z in centers([s],q,i)) for s in test)


def tuples():
    for risk in (171466,171467):
        d = gcd(risk,499000)
        period = 499000//d
        inv = pow(risk//d,-1,period)
        for l in range(-10000,10001,d):
            first = 43000000+(l//d*inv-43000000)%period
            for W in range(first,49900001,period):
                A = (risk*W-l)//499000
                assert A*499000+l==risk*W
                for N in range(max(49900000,-(-W//(1-qmin))),W//(1-qmax)+1):
                    yield risk,l,W,N,A


def lines(row):
    risk,l,W,N,A = row
    q,w = 1-F(W,N),F(A,W)
    dr = F(l,499000*W)/p
    peak = F("43.4")*max(0,wl-w,w-wh)**2/p
    return q,dr,peak,[(F(0),F(0)),(F("32.9")*ql,-F("32.9")*(q-ql)/p),
                      (-F("66.8")*qh,F("66.8")*((q-qh)/p-small))]


def crossings(ls):
    for j,(s,t) in enumerate(ls):
        for r,u in ls[:j]:
            if s!=r:
                yield (u-t)/(s-r)


def t_margin(i,dr):
    return -loT[i]/(Rmax if loT[i]<0 else Rmin)-beta*dr/omega[i]


def support(row,prices,j0,tail):
    _,l,W,N,A = row
    q,dr,peak,ls = lines(row)
    i = int(l<0)
    floor = F(j0)/Rmax
    if peak+F("9.8")*floor>340:
        return []
    tilted = beta*(1-1/omega[i])*dr
    terms = [(F("1.59")+s, peak+F("8.21")*floor+t) for s,t in ls]
    # H(v)=(Pi(v)-242.2)/21.77 + tilted. Cut off v if Pi(v)>340.
    low,high = floor,F(252)
    for s,t in terms:
        if s<0:
            low = max(low,(340-t)/s)
        else:
            high = min(high,(340-t)/s)
    if low>high:
        return []
    cover = [(s/gain,(t-upperD)/gain+tilted) for s,t in terms]
    if tail:
        cover.append((F(0),t_margin(i,dr)))
    prices_at = centers(prices,q,i)
    cross = [(b*x+a*y)/(a+b) for x,y in zip(prices_at,prices_at[1:])]
    checks = [low,high]+[x for x in [*cross,*crossings(cover)] if low<x<high]
    result = []
    for v in checks:
        top = max(s*v+t for s,t in cover)
        loss = min(max(a*(c-v),b*(v-c)) for c in prices_at)
        result.append((top-loss, v, top))
    return result


def filter_rows(prices):
    coarse(prices)
    counts = [0,0,0]
    critical = []
    smallest = F(1000)
    for row in tuples():
        counts[0] += 1
        jmin = 36 if row[0]==171466 else 35
        test = support(row,prices,jmin,False)
        if not test:
            continue
        counts[1] += 1
        if min(test)[0]<0:
            critical.append(row)
            test = support(row,prices,jmin,True)+support(row,prices,46,False)
        counts[2] += len(test)
        smallest = min(smallest,min(test)[0])
        assert smallest>=0,(row,float(smallest))
    assert critical==[RA,RB]
    for i,row in enumerate(critical):
        q,dr,peak,ls = lines(row)
        s,t = ls[i+1]
        base = upperD-peak-gain*beta*dr
        if i==0:
            base -= t
            rate = F("9.8")+s
        else:
            assert F("1.59")+s<0
            base += F("1.59")*t/s
            rate = F("8.21")
        assert 0<base*Rmax/gain<bounds[i] and rate/gain>rates[i]
    return dict(counts=counts,critical=critical,
                smallest_margin_floor_1e9=smallest*10**9//1)
