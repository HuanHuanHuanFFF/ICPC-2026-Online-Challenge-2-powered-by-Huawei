"""Budget cap sharpening and the three explicitly stated receiver menus."""
from bisect import bisect_left
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import sys
import json
import gzip
from five_check import Graph
from curve import price_factor,D,show
from bound import logratio,R,K,S,grid,nexp,scale,diff,mul

HERE=Path(__file__).resolve().parent
P,N=499000,500000


def sharper(m,j):
    # Grid and two-branch assumptions are checked in bound.grid.
    prior=grid(m,j)
    l,h=logratio(j)
    x=F(j,K)
    cusp=scale(100,diff((nexp(1-l*x)[0]/(h*(1+x)),nexp(1-h*x)[1]/(l*(1+x))),
                        (x/(1+x),x/(1+x))))
    if m>99000:
        Z=450000
        ratio=[(t-R)*10**15/(Z*Z) for t in (l,h)]
        assert 9<ratio[0]<ratio[1]<10
        assert nexp(F(2))[0]>F(1,8)
        lows=[(t-R)/Z+F(2250001,10**15) for t in (l,h)]
        assert (l-R)/7>lows[1]
    else:
        lows=[(t-R)*S for t in (l,h)]
    res=mul(cusp,(nexp(lows[1])[0],nexp(lows[0])[1]))
    return {"m":m,"J":j,"previous":prior["native_upper"],"T0_at_cusp_lower":show(*lows),
            "upper":show(*res)},res


def check(key,m,j,variant=None):
    cap,interval=sharper(m,j)
    g=Graph.parse(gzip.decompress((HERE/f"reserve-{key}.in.gz").read_bytes()) if variant is None else variant)
    if key=="wide":
        rs=[0,*range(2,249755,2),P]
    else:
        rs=[0,*range(4,P,5),P]
    B=g.B
    low=dict(peak=6705030,both=6683223,wide=9990437,sharp=6678782)[key]
    if variant is not None:
        assert key=="peak"
        low+=9*(sum(g.O)-446002)
    alpha=F(sum(g.O)*(95 if key=="wide" else 88 if key=="sharp" else 90),10)
    X=F(1)/(F(1,N)+alpha/B)
    def scores(r):
        c=low+r*alpha+(4 if key=="sharp" else 1)*(0<r<P)
        assert c.denominator==1 and c<=B
        return price_factor(int(c)*N+r*B,B*N)
    table={r:scores(r) for r in rs}
    tally=set()
    rounded=[]
    data=sha256()
    maximum=smallest=None
    for y in range(100001):
        a=5*y
        left=min(max(1,bisect_left(rs,-(-X.numerator//X.denominator)-a)-2),len(rs)-5)
        opts=[0,P,*rs[left:left+4]]
        pool=[(100*(a+r)*table[r][0],100*(a+r)*table[r][1],r) for r in opts]
        edge=max(pool[:2])
        win,runner,third=sorted(pool,reverse=True)[:3]
        assert win[0]>runner[1] and runner[0]>third[1]
        den=(a+P)*D
        def gap(z):
            return win[0]-z[1],win[1]-z[0],den,y,win[2],z[2],win,z
        z=gap(runner)
        data.update(f"{y} {win[2]} {runner[2]}\n".encode())
        if z[0]*10**10<=den:
            record=[]
            for off in (0,1):
                def quant(x):
                    return (2*x*10**10+den*off)//(2*den)
                first,second=quant(win[0]),quant(runner[0])
                assert first==quant(win[1]) and second==quant(runner[1])
                assert first>second
                record.append([first,second])
            rounded.append([y,record])
        if smallest is None or z[1]*smallest[2]<smallest[0]*den:
            smallest=z
        else:
            assert z[0]*smallest[2]>smallest[1]*den
        tally.add(win[2])
        if win[2] in (0,P):
            continue
        z=gap(edge)
        if maximum is None or z[0]*maximum[2]>maximum[1]*den:
            maximum=z
        else:
            assert z[1]*maximum[2]<maximum[0]*den
    count=len(tally-{0,P})
    assert count==(49951 if key=="wide" else 99800)
    def report(row):
        a,b,den,y,r,z,w,h=row
        def raw(pair):
            return show(F(pair[0],den),F(pair[1],den),25)
        return {"j":y,"r":r,"other":z,"gap":raw((a,b)),"winner":raw(w),"opponent":raw(h)}
    excess=diff(interval,(F(maximum[0],maximum[2]),F(maximum[1],maximum[2])))
    assert excess[0]>0 and excess[1]<F(1,10**(6 if key=="wide" else 9))
    return {"B":B,"M":count,"total":len(tally),"X":show(X,X),"t":show(P/X,P/X),
            "closest":report(smallest),"loss":report(maximum),"under_one_unit":rounded,
            "cap":cap,"remaining_interval":show(*excess),"sha":data.hexdigest()}


def offsets():
    out=[]
    for delta in (0,300000,-300000,600000,-600000):
        B=999999955303519+delta
        vals=[]
        for r in (P-1,P):
            z=price_factor((6683223+9*443579*r+(r<P))*N+r*B,B*N)
            den=(5+P)*D
            def val(x,off):
                return (200*(5+r)*x*10**10+off*den)//(2*den)
            assert all(val(z[0],off)==val(z[1],off) for off in (0,1))
            vals.append([val(z[0],off) for off in (0,1)])
        out.append([delta,[p-q for p,q in zip(*vals)]])
    return out


if __name__=="__main__":
    print(json.dumps({"offsets":offsets(),"peak":check("peak",99799,58081),
                      "both":check("both",99800,58082),"wide":check("wide",49950,15657),
                      "sharp":check("sharp",99800,58082)},indent=2))
