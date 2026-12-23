"""Fixed finite error ranges for the earlier large-color and local references."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from json import loads,dumps
from math import prod,sqrt
from statistics import median

from pieces import HERE,records,model
from extended import profiles


def det(a):
    if not a:
        return 1
    den=1
    for t in range(len(a)-1):
        assert a[t][t]>0
        for i in range(t+1,len(a)):
            for j in range(t+1,len(a)):
                numerator=a[i][j]*a[t][t]-a[t][j]*a[i][t]
                assert numerator%den==0
                a[i][j]=numerator//den
        den=a[t][t]
    return a[-1][-1]


def leading(row):
    p,_,c,g=model(row)
    m=row['lengths']
    e=Counter((c[x],c[y]) for x,y in p.items())
    trace1=sum(F(e[i,i],v) for i,v in enumerate(m))
    trace2=sum(F(k*e[j,i],m[i]*m[j]) for (i,j),k in e.items())/2
    ids=range(len(m)-1)
    cof=det([[m[i]*(i==j)-e[i,j] for j in ids] for i in ids])
    return trace1+trace2,F(2*cof,prod(m))


def error(rows,key):
    lower,upper=[],[]
    for r in rows:
        lo,hi,v=r['lo'],r['hi'],r[key]
        lower.append(max(F(0),lo-v,v-hi))
        upper.append(max(hi-v,v-lo))
    return dict(mae=[float(sum(a)/len(a)) for a in (lower,upper)],
                guaranteed_within_quarter=sum(x<=F(1,4) for x in upper),
                guaranteed_outside_quarter=sum(x>F(1,4) for x in lower),
                guaranteed_within_half=sum(x<=F(1,2) for x in upper),
                guaranteed_outside_half=sum(x>F(1,2) for x in lower))


def group(rows):
    lo,hi,m0,y,axes,active=(sum(x[k] for x in rows) for k in ('lo','hi','base','actual','axis','n'))
    ratio=[(lo-m0)/(y-m0),(hi-m0)/(y-m0)] if y!=m0 else None
    identified=[r for r in rows if r['prob'] is not None]
    ratios=[r['prob']/r['first'] for r in identified]
    eligibility=dict(exact_proportion_rows=len(identified),
        all_colors_ge_10=sum(min(r['m'])>=10 for r in rows),
        includes_size_2_or_3=sum(min(r['m'])<=3 for r in rows),
        single_color=sum(len(r['m'])==1 for r in rows),
        has_low_cut=sum(r['split'] for r in rows),
        probability_relative_error_over_20pct=sum(abs(r-1)>r/5 for r in ratios),
        probability_wrong_by_factor_two=sum(r>2 or r<F(1,2) for r in ratios))
    if ratios:
        eligibility.update(exact_to_leading=[float(min(ratios)),float(median(ratios)),float(max(ratios))])
    return dict(rows=len(rows),fully_exact=sum(x['lo']==x['hi'] for x in rows),
                exactly_increasing=sum(x['lo']>x['base'] for x in rows),
                exactly_decreasing=sum(x['hi']<x['base'] for x in rows),
                interval=[str(lo),str(hi)],enclosed=[float(lo),float(hi)],active=active,
                base=float(m0),actual=int(y),free_axes=float(axes),
                shift_ratio=list(map(float,ratio)) if ratio else None,
                angular_contribution=[float(axes-hi),float(axes-lo)],labels=float(y-axes),
                short_residual=[float(y-hi),float(y-lo)],
                per_hundred=[float((y-hi)*100/active),float((y-lo)*100/active)],
                eligibility=eligibility,
                errors={k:error(rows,k) for k in ('trace','local','actual','axis','base')})


def run():
    data=records()
    bounds=loads((HERE/'joint.json').read_bytes())['rows']
    flows=loads((HERE.parent/'flows.json').read_bytes())['profiles']
    local=loads((HERE.parent/'local.json').read_bytes())
    controls=loads((HERE.parent/'colors.json').read_bytes())
    panels=defaultdict(list)
    deviating=[]
    cases=defaultdict(list)
    for j,(row,p,b,old) in enumerate(zip(data,profiles(),bounds,flows,strict=True)):
        tag='REC' if row['panel']=='REC' else row['member']
        lo,hi=map(F,b[:2])
        base,axis,anchor,actual=(sum(map(F,z)) for z in old)
        trace,first=leading(row)
        simple=F(local['profiles'][j][local['columns'].index('short')])
        prob=F(p['mass_ratio']) if p['mass_ratio'] else None
        vals=dict(lo=lo,hi=hi,base=base,axis=axis,actual=actual,local=simple,trace=trace,
                  n=len(row['p']),m=row['lengths'],first=first,prob=prob,split=bool(p['cuts']))
        panels[tag].append(vals)
        cases[tag+'_'+row['case']].append(vals)
        c=controls['runs'][j]
        l=c['accepted']
        x,y=c['moments'][controls['columns'].index('short')]
        if lo<hi and (x/l<float(lo)-1e-8 or x/l>float(hi)+1e-8):
            se=sqrt((y/l-(x/l)**2)/(l-1))
            deviating.append(dict(index=j,estimate=x/l,se=se,low=float(lo),high=float(hi),
                                 gap_se=max(float(lo)-x/l,x/l-float(hi))/se))
    return dict(panels={k:group(v) for k,v in panels.items()},
                by_case={k:group(v) for k,v in cases.items()},mc_outside=deviating)


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
