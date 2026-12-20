"""Independent raw input check and all-prices certificate from recovered deltas."""
from decimal import Decimal as D
from fractions import Fraction as F
import json

from audit import HERE,Input


def exp_bounds(x):
    # Positive Taylor terms with a geometric remainder. Reciprocal for x < 0.
    if x<0:
        lo,hi=exp_bounds(-x)
        return 1/hi,1/lo
    assert x<=2
    term=total=F(1)
    for i in range(1,25):
        term*=x/i
        total+=term
    return total,total+term*x/25/(1-x/26)


def rational_certificate(plus,minus,bonus,lam,x):
    assert plus+minus==249500
    w=F(499,1000)
    lo,hi=exp_bounds(w)
    u0,u1=w/(hi-1),w/(lo-1)
    guarantee=u0*exp_bounds(1-u1)[0]
    upper=max((1+(bonus+lam*100*r)/x)*exp_bounds(F(-r,500000))[1] for r in (plus,-minus))
    assert guarantee>F(969458049405,10**12)
    assert upper<F(969458050252,10**12)
    assert upper-guarantee<F(847,10**12)


def verify(row):
    g = Input(row)
    assert g.n==500 and g.b==500 and g.L==1
    assert all((o,p,q)==(0,1,1) for _,o,p,q in g.tasks)
    identity = [2*i+int(t>g.windows[i*2][0]) for t,i in enumerate(g.labels)]
    for a,b in zip(identity,identity[1:]):
        if a//2==b//2:
            continue
        for mat in (g.S,g.R):
            assert mat[a][b]+mat[a^1][b^1]==mat[a^1][b]+mat[a][b^1]
    zero = g.read([0]*250)
    assert zero==g.read([1]*250)
    lam = F(row["lambda0"])
    gain,risk = [],[]
    for i in range(250):
        flags = [0]*250
        flags[i]=1
        x,r,c,_ = g.read(flags)
        assert c==zero[2]==g.b
        gain.append(x-zero[0])
        risk.append(r-zero[1])
    assert sum(gain)==sum(risk)==0
    h = [v-100*lam*w for v,w in zip(gain,risk)]
    assert all(r==0 or r>0 and y or r<0 and y==0 for y,r in zip(h,risk))
    y = [v for v,s in zip(h,risk) if s>0]
    assert min(y)<0<max(y)
    # At lambda <= lam, every (positive risk,positive tilt) precedes all
    # negative-risk labels. At lambda >= lam, all negative-risk labels precede
    # every (positive risk,negative tilt), including at the tie price.
    plus = sum(r for r,z in zip(risk,h) if r>0 and z>0)
    minus = sum(r for r,z in zip(risk,h) if r>0 and z<0)
    total = sum(max(r,0) for r in risk)
    assert total==plus+minus
    bonus = sum(max(v,F(0)) for v in h)
    num = lambda f:D(f.numerator)/f.denominator
    ext = 1+num(bonus)/zero[0]
    alpha = num(lam)*50000000/zero[0]
    a,b = D(plus)/500000,D(minus)/500000
    assert alpha*(1-a)<=ext and alpha*(1+b)>=ext
    forced = max((ext+alpha*a)*(-a).exp(),(ext-alpha*b)*b.exp())
    omega = D(max(total,max(risk)-min(risk)))/500000
    x = omega/(omega.exp()-1)
    lower = x*(1-x).exp()
    assert lower<=forced<D("0.97")
    if row["name"]=="price-full":
        assert forced<D("0.96948") and total==249500
    if row["name"]=="price-tight":
        rational_certificate(plus,minus,bonus,lam,zero[0])
    out = dict(quality_milli=zero[0],risk_milli=zero[1],score10=f"{zero[3]:.10f}",
               forced=f"{forced:.15f}",guaranteed=f"{lower:.15f}",bonus_milli=str(bonus),
               plus_milli=plus,minus_milli=minus)
    for label in ("witness","priced"):
        seq = row[label]
        assert sorted(seq)==list(range(250))
        if label=="priced":
            assert [h[i] for i in seq]==sorted(h,reverse=True)
        flags = [0]*250
        x,r = zero[:2]
        worst = zero[3]
        width=0
        for i in seq:
            flags[i]=1
            x+=gain[i]
            r+=risk[i]
            actual = g.read(flags)
            assert actual[:3]==(x,r,500)
            worst = min(worst,actual[3])
            width = max(width,sum(flags[a]!=flags[b] for a,b in zip(g.labels,g.labels[1:])))
        if label=="witness":
            if row["name"]=="price-tight":
                assert worst/zero[3]>D("0.99997") and forced-lower<D("1e-9")
            else:
                assert worst==zero[3]
        else:
            assert lower<=worst/zero[3]<=forced+D("1e-65")
        out[label]=dict(worst10=f"{worst:.10f}",ratio=f"{worst/zero[3]:.15f}",cut=width)
    return out


if __name__=="__main__":
    assert __debug__
    data = json.loads((HERE/"single.json").read_bytes())
    output = {row["name"]:verify(row) for row in data["examples"]}
    tight=json.loads((HERE/"tight.json").read_bytes())
    output[tight["name"]]=verify(tight)
    print(output)
    (HERE/"single-audit.json").write_bytes((json.dumps(output,indent=2)+"\n").encode())
