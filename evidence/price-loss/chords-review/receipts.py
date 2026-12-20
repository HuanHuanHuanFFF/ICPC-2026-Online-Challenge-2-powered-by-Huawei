"""Exact score threshold, X-output rigidity and the remaining integer receipts.
The search space here consists solely of necessary numerical identities, not words.
"""
from enclosures import (F, T0, M, q, QA, alpha, D, CAP, neg, span, lower_residual,
                        all_vertices, interval, decimal, floor, ceil, grid_gap, json, save)

GOAL=F('8.2139109419858880')
BOUND=T0+F(347,10**14)
S=400000
A4=F(499,7)
D4=40004*S+50000*9999*10
P=171467
K=499000


def score(quality,fee,risk,budget):
    """Input quality and risk are in milli-units."""
    exponent=F(fee,budget)+F(risk,500000)
    return tuple(100*quality*t/(7828362+49900000) for t in neg(exponent))


def gap(C,delta,c,B):
    a,b,t=score(7828362,C,0,B),score(57728362,C+delta,K,B),score(24975062,C+c,P,B)
    return t[0]-max(a[1],b[1]),t[1]-max(a[0],b[0])


def length_bounds():
    # The preceding continuous and two-grid inequalities are checked in enclosures.py.
    assert grid_gap(alpha,BOUND)[1]<GOAL<grid_gap(alpha,T0)[0]
    assert BOUND<F('0.000004638')
    vertices=all_vertices(BOUND,F(1,8)+F(1,8*S))
    exception=lower_residual(8,4,F(1,8),BOUND)
    budget=-S*exception
    assert 0<budget<F('5.226')
    assert min(F('0.00016'),F(17,S),F(49999,S))>-exception
    assert (F(1,399992)-F(1,S))*3710000*(1-F('.00352'))>-exception
    # beta_t is the credit of a unit output against the last four columns.
    # Evaluate all 250 positions from the literal set of crossed cells.
    a4=(BOUND-F(1,S))*A4
    charge={}
    for t in range(1,251):
        cells=[j for j in range(1,243) if 1<=t-j<=8]
        edge_count=len(cells)
        assert edge_count<=251-t
        last=sum(j>=239 for j in cells)
        charge[t]=2*(251-t)-F(9999*edge_count,S)-a4*9999*last
    assert min(charge[t] for t in range(1,246))>budget
    assert charge[246]>F('3.78') and 2*charge[246]>budget
    q1=charge[250]
    assert all(charge[t]==(251-t)*q1 for t in range(247,251))
    assert q1>F('0.451')
    assert 12*q1>budget and charge[246]+4*q1>budget
    # Price defects of one unit in the exposed Y columns and anchor rows.
    assert S*a4/8>budget
    lower=F(3200016)/(BOUND*S-1)
    upper=A4*(D4+9999*11)/S
    assert lower>F('3742689.9') and upper<F(3742716)
    assert (BOUND-T0)*S*upper<F('5.196')
    # The fifth column's price deficit is at most 1,250. In fact <=1249
    # whenever the corresponding large anchor has nonzero output.
    u_upper=50005+F(9999*15,8)+F(9999*8,S)-9*lower/499
    assert u_upper<1250
    assert lower-F(9999*11,S)>3742689
    # If the true fee surplus m were at least 2, its exponential penalty
    # alone, evaluated on the champion, would exceed the remaining gap.
    minimum_champion=GOAL+100*q*neg(BOUND)[0]
    assert minimum_champion>F('21.7')
    maxm=(grid_gap(alpha)[1]-GOAL)*S*upper/(F('.992')*minimum_champion)
    assert maxm<2
    return dict(T_bound=str(BOUND),grid_at_bound=decimal(grid_gap(alpha,BOUND)[1],True),
                gamma=vertices,negative_budget=decimal(budget,True),
                minimum_cost_t_le_245=decimal(min(charge[t] for t in range(1,246))),
                t246=decimal(charge[246]),t250=decimal(q1),price_defect_cost=decimal(S*a4/8),
                W=interval(lower,upper),fifth_defect_cap=decimal(u_upper,True),
                fee_surplus_m=decimal(maxm,True))


def necessary():
    """U=8 W_X, J the anchor multiplicity, z=O_H246, u the Y238 price deficit
    if z=1. K0 counts selected cells with positive anchor output."""
    stats=[]
    candidates=[]
    for z in (0,1):
        count=0
        modular=0
        for J in (range(12) if not z else range(5,9)):
            allowed={9999*i % 50000:i for i in range(J)}
            assert len(allowed)==J
            cap=499*(D4+9999*(J-z))
            for U in range(8*3742689,8*3742716+1):
                low=3200016+(U+7)//8+2*J
                fresh=50000*U+9999*J
                # Allow 1250 as well, retaining a slight relaxation.
                for u in range(1250*z+1):
                    delta=fresh-u
                    if BOUND.denominator*low>=BOUND.numerator*delta or 7*delta>cap:
                        continue
                    count+=1
                    first=(P*delta+K-1)//K
                    for c in (first,first+1):
                        if c*K-P*delta>=2*K:
                            continue
                        valid=[]
                        if c%50000 in allowed:
                            valid.append(allowed[c%50000])
                        if (c-9999*J+u)%50000==0:
                            valid.append(J)
                        if not valid: continue
                        modular+=1
                        for K0 in valid:
                            V=(c-9999*K0+u*(K0==J))//50000
                            for C in range(low,ceil(BOUND*delta)):
                                candidates.append(dict(U=U,J=J,z=z,u=u,K=K0,V=V,
                                                       low=C,span=delta,excess=c))
        stats.append(dict(z=z,integer_options=count,modular=modular))
    return stats,candidates


def evaluate(rows):
    dlo,dhi=span(QA)
    unique=[]
    for row in rows:
        delta,c,C=row['span'],row['excess'],row['low']
        bmin,bmax=delta/(dhi-D),delta/(dlo-D)
        first=floor(bmin)
        assert first==floor(bmax) and first-1>=C+delta
        assert 0<=F(c,delta)-alpha<F('.001')
        assert D+F(delta,first+2)>F('1.99')
        # Nearest integers to each side, plus the two outward neighbors so
        # uniqueness of the maximizing budget is checked as well.
        receipts=[]
        for B in range(first-1,first+3):
            lo,hi=gap(C,delta,c,B)
            assert lo>GOAL or hi<GOAL
            if lo>GOAL:
                unique.append((row['u'],B,interval(lo,hi)))
            receipts.append(dict(B=B,gap=interval(lo,hi)))
        row.update(crossing=interval(bmin,bmax),receipts=receipts)
    assert len(unique)==1
    assert unique[0][:2]==(319,1497088692262)
    return unique[0]


def run():
    checks=length_bounds()
    stats,rows=necessary()
    assert [r['u'] for r in rows]==list(range(319,325))
    for r in rows:
        assert r['U']==29941632 and r['J']==6 and r['z']==1 and r['K']==1
        assert r['V']==10288581 and r['low']==6942732
        assert r['span']==1497081659994-r['u'] and r['excess']==514429059999
    winner=evaluate(rows)
    return dict(goal=str(GOAL),checks=checks,counts=stats,receipts=rows,strict_survivor=winner)


if __name__=='__main__':
    result=run()
    print(result['checks'],result['counts'],result['strict_survivor'])
    save('receipts.json',(json.dumps(result,indent=2)+'\n').encode())
