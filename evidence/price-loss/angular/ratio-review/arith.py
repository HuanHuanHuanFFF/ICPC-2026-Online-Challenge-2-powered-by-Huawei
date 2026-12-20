"""Exact price breakpoints, linear margins and outward true-score intervals."""
from input_audit import B,D,G0,LOW,Q,W,F,chord,mix,position


QMAX=Q+49900000
SCALE=10**42


def exp_neg(t):
    assert 0<=t<=2
    partial=term=F(1)
    for k in range(1,55):
        term*=-t/k
        partial+=term
    low=partial-term*t/55
    assert 0<low<=partial and partial-low<F(1,10**55)
    return low,partial


def rounded(lower,upper):
    return lower*SCALE//1,-(-upper*SCALE//1)


def score(bill):
    c,g,r=bill
    factor=F(100*(Q+g),QMAX)
    return tuple(factor*x for x in exp_neg(F(c,B)+F(r,500000)))


def bill_gap(x,y):
    return rounded(x[0]-y[1],x[1]-y[0])


def fixed(t):
    assert isinstance(t,F)
    return [str(t),str(t*10**22//1)]


def review(a):
    bills=a.bills
    assert chord(bills['L'])==chord(bills['H'])==(0,0)
    rm,cm=chord(bills['M'])
    assert rm==F(8,499000) and cm==F(-20164573,D)
    omega=F(3408073460273,1260285812500)
    eta=position(omega)
    assert eta==rm/(rm-cm)>F(7,10)
    lam=F(W,QMAX)/(omega*D/B+F(499,500))
    def line(bill):
        c,g,r=bill
        return F(Q+g,QMAX)-lam*(omega*c/B+F(r,500000))
    assert line(bills['L'])==line(bills['M'])==line(bills['H'])
    assert all(line(bills[k])<line(bills['L']) for k in ('P','N','fourth'))
    assert mix(bills['fourth'],position(F(8,3)))>0
    assert all(LOW<bills[k][0]<B and 0<bills[k][2]<499000 for k in ('P','M','N'))
    assert bills['N'][0]<bills['M'][0] and bills['N'][2]<bills['M'][2]
    rp,cp=chord(bills['P'])
    rn,cn=chord(bills['N'])
    assert 9000<rp<12000<rn<41000
    assert 27000<cn<28000<cp<280000
    hinge=(rn-rp)/(cp-rp-cn+rn)
    turn=F(B*499000,D*500000)*hinge/(1-hinge)
    assert position(turn)==hinge<eta
    common=mix(bills['P'],hinge)
    assert common==mix(bills['N'],hinge)
    assert -cm<F(6,10**6)
    assert rn-cm<41000<mix(bills['P'],eta)<cp
    assert rn<41600 and cn<62000
    lower=rm/QMAX
    upper=rp/QMAX
    nearest=mix(bills['N'],eta)/QMAX
    weak=mix(bills['M'],position(F(8,3)))/QMAX
    assert 0<weak<lower<upper<min(rn,cn)/QMAX
    assert lower==F(1,3492643464500)
    assert nearest==F(5993992025,10795613963774)
    assert F('1.0824e-15')<weak<F('1.0825e-15')
    # Only L,H,M,N can exceed the stated universal score cap.
    one=position(F(1))
    assert mix(bills['P'],one)>50000
    assert (1-one)*41600+one*62000>50000
    assert (1-one)*12000+one*280000>50000
    d=F(D,B)+F(499,500)
    x=1+F(LOW,B)-F(Q+G0-50000,W)*d
    ceiling=F(100*W,QMAX)*exp_neg(x)[1]/d
    values={k:score(v) for k,v in bills.items()}
    m,n,h,l=(values[k] for k in ('M','N','H','L'))
    assert m[0]>n[1]>n[0]>ceiling>h[1]
    assert h[0]>l[1]
    assert F('8.213927409252774593132583499360436866')<m[0]-h[1]
    assert m[1]-h[0]<F('8.213927409252774593132583499360436867')
    assert n[0]-ceiling>F('0.014')
    rows={k:[str(j) for j in chord(bill)] for k,bill in bills.items()}
    return dict(JR_JC=rows,price_columns=['exact','floor_scaled_22'],
                omega_star=fixed(omega),theta_star=fixed(eta),lambda_star=fixed(lam),
                omega_turn=fixed(turn),theta_turn=fixed(hinge),common=fixed(common),
                tolerance=[fixed(lower),fixed(upper)],critical_regret=fixed(nearest),
                at_eight_thirds=fixed(weak),
                next_at_star=fixed(mix(bills['N'],eta)),score_scale=SCALE,
                scores={k:rounded(*v) for k,v in values.items()},lost=bill_gap(m,h),
                gap_first_second=bill_gap(m,n),gap_endpoints=bill_gap(h,l),
                all_others_ceiling=-(-ceiling*SCALE//1))
