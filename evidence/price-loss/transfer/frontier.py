"""Budget family certificates for the two fixed tables in this directory."""
from fractions import Fraction as F
from hashlib import sha256
import json
import five_check
from bound import nexp,up,continuous,show
from curve import price_factor,D

P,N,K=499000,500000,99800
ERR=F(1,10**6)


def uniform():
    deriv=[]
    for i in range(100,200):
        t,r=F(i,100),F(i+1,100)
        z,w=nexp(t)[1],nexp(r)[0]
        a,b=1-t*z/(1-z),1-r*w/(1-w)
        upper=100*z*(1-nexp(up(b))[0]*(1+a*a/(r*(1-a))))
        deriv.append(upper)
    ceiling=continuous(F(0),F(2))[0][1]
    assert max(deriv)<F("5.48") and ceiling<F("8.22")
    assert nexp(F(2))[0]/(1-nexp(F(2))[0])-F(1,K)>F(".15")
    assert nexp(F(1))[1]/(1-nexp(F(1))[1])+F(1,K)<F(".59")
    raw=100*nexp(F("2.001"))[0]
    assert raw>F("13.5")
    return {"Fprime_upper":show(max(deriv),max(deriv),16)[1],
            "F2_upper":show(ceiling,ceiling,16)[1],"raw_lower":show(raw,raw,16)[0]}


def family(full):
    if full:
        g,a,d,c,info=five_check.read()
        rows,cert=five_check.rows(g,a,d,c)
        low=49967
        pitch=F(info["high"]-info["low"],P)
        alpha=F(3990000)
        tax=F(cert["max_slack_times_2495"],2495)
        assert tax<60265
        shift=F(3,4)
        rs=sorted(rows)
        delta=[rows[y][0]-rows[x][0]-pitch*(y-x) for x,y in zip(rs,rs[1:])]
        assert min(delta)>-400 and max(delta)<99
        assert min(delta[-2:])>-2
        assert F(4)*pitch/N>F("31.91")
        # Adjacent true margins after multiplying by B.
        ratio=4*pitch/N*(1-1/F(249000))**2
        left=(F(25,2)-5*(shift+ERR)*(1+1/F(249000)))*ratio
        right=((shift-ERR)*5+F(25,2)*(1-F(5,249000)))*ratio
        assert left>278 and right>518
    else:
        low=49951
        pitch=alpha=F(2499975)
        tax=F(1)
        c=5244970
        shift=F(2)
    def budget(m):
        if full and m==99800:
            return five_check.CAP[0]
        x=5*m-shift
        return round(pitch*N*x/(N-x))
    first=budget(low)
    assert budget(low-1)<c+P*pitch<=c+P*alpha<=first
    if full:
        assert F(2*first,500010**2)>15
        assert 3000*pitch/10**15>F(1,100000)
    else:
        assert 100*nexp(F("1.431"))[0]>23
        assert c/budget(70000)+F(P,349999)<F("1.431")
        for gap,which,score in ((F(3),low,F("13.5")),(F(2),70000,F(23))):
            eps=(gap-ERR)**2/(2*500010**2)-ERR**2/(2*249000**2)-1/F(budget(which))
            assert score*eps/(1+eps)>F(1,10**10)
    spread=F(0)
    prev=0
    dig=sha256()
    for m in range(low,99801):
        B=budget(m)
        assert prev<B<=10**15
        prev=B
        x=N*B/(B+N*pitch)
        if not full or m<99800:
            assert abs(x-(5*m-shift))<ERR
        else:
            assert abs(x-5*m)<2
        t=P/x
        span=F(K,m-1)-t
        assert F(1)<t<2 and span>0 and x>249000
        spread=max(spread,span)
        dig.update(f"{m} {B}\n".encode())
    grid=F(25,K)/F("1.15")**2
    rounded=F("5.48")*spread
    fixed=F("8.22")*c/first
    loss=F(2,249000**2)+tax/first
    assert loss<F(1,10**6)
    diff=rounded+grid+fixed+100*loss
    assert diff<(F(".00589") if full else F(".00036"))
    return {"interval":[low,99800],"budgets":[first,prev],"budget_sha":dig.hexdigest(),
            "first_excluded":[low-1,budget(low-1)],"high_fee":int(c+P*pitch),
            "terms_change_grid_base_other":[show(v,v,17)[1] for v in (rounded,grid,fixed,100*loss)],
            "uniform_loss_at_most":show(diff,diff,17)[1]}


def stripe():
    c,p,plus=7809452,1500000,10000
    l,h=F("1.994"),F("1.998")
    z,w=nexp(l)[1],nexp(h)[0]
    a,b=1-l*z/(1-z),1-h*w/(1-w)
    derivative=100*z*(1-nexp(up(b))[0]*(1+a*a/(h*(1-a))))
    assert derivative<F("1.631")
    prev=0
    span=F(0)
    narrow=F(100)
    dig=sha256()
    for m in range(49868,49967):
        ideal=5*m+410
        B=round(F(p*N*ideal,N-ideal))
        if m==49868:
            assert B<c+p*P
            B=748514921689
        X=F(N*B,B+N*p)
        assert abs(X-ideal)<(F("2.25") if m==49868 else ERR)
        assert c+p*P<=B<=10**15 and prev<B and l<=P/X<h
        span=max(span,min(h,F(K,m-1))-P/X)
        dig.update(f"{m} {B}\n".encode())
        prev=B
        if m==49868:
            continue
        for j in (m+40,m+41):
            def val(r,side):
                top=price_factor((c+p*r+plus*(r>0))*N+r*B,B*N)[side]
                return 100*(5*j+r)*top
            first,last=(415,0) if j==m+40 else (0,415)
            narrow=min(narrow,F(val(first,0)-val(last,1),D*(5*j+P)))
    assert narrow>F(1,10**9)
    first=748514921689
    assert span<F(".003315")
    cost=F("8.22")*c/first
    grid=F(25,K)/F("1.15")**2
    extra=100*(F(9,2*249000**2)+F(plus,first))
    total=span*derivative+grid+cost+extra
    assert total<F(".00589")
    return {"interval":[49868,49966],"budgets":[first,prev],"budget_sha":dig.hexdigest(),
            "max_span_difference":show(span,span),"min_short_tail_raw_after_first":show(narrow,narrow),
            "uniform_loss_at_most":show(total,total,17)[1]}


def short_menu():
    c,p=5244970,2499975
    m,j=49951,15657
    x=5*m-2
    B=round(F(p*N*x,N-x))
    def score(r,side):
        top=price_factor((c+p*r+(0<r<P))*N+r*B,B*N)[side]
        return 100*(5*j+r)*top
    r=x-5*j
    gap=F(score(r,0)-max(score(0,1),score(P,1)),D*(5*j+P))
    loss=continuous(F(0),F("1.998"))[0][1]-gap
    assert loss<F(".00036")
    return {"interval":[1,m-1],"B":B,"j":j,"r":r,"D_lower":show(gap,gap)[0],
            "uniform_loss_at_most":show(loss,loss,17)[1]}


if __name__=="__main__":
    print(json.dumps({"analytic":uniform(),"full":family(True),"menu":family(False),
                      "stripe":stripe(),"submenus":short_menu()},indent=2))
