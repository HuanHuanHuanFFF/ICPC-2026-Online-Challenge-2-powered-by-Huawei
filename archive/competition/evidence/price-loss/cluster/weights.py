"""Sensitivity of finite menu means to weights and common inclusion rates."""

from collections import defaultdict
from fractions import Fraction as F
from json import loads,dumps
from math import comb

from basis import curve
from menu import HERE,UNIT,frozen
from shape import homogeneous,isolate


def radius(changes):
    ordered=sorted(changes,key=changes.get,reverse=True)
    m=len(ordered)
    pos=sum(x for x in changes.values() if x>0)
    neg=-sum(x for x in changes.values() if x<0)
    baseline=(pos-neg)/m
    assert baseline>0 and neg>0
    # Concentrate transferred probability at the most negative menu.
    smallest=changes[ordered[-1]]
    remaining=baseline
    budget=F(0)
    for name in ordered:
        if not remaining:
            break
        advantage=changes[name]-smallest
        step=min(F(1,m),remaining/advantage)
        remaining-=step*advantage
        budget+=step
    assert remaining==0
    total=pos-neg
    removed=[]
    for name in ordered:
        total-=changes[name]
        removed.append(name)
        if total<0:
            break
    assert total<0 and total+changes[removed[-1]]>=0
    return dict(positive=int(sum(x>0 for x in changes.values())),negative=int(sum(x<0 for x in changes.values())),
                equal=float(baseline),weight_ratio=float(pos/neg),tv=float(budget),to=ordered[-1],
                deletions=len(removed),removed=removed)


def run():
    source=loads((HERE/'basis.json').read_bytes())
    menus=frozen('bills')['graphs']
    tables={name:data for name,data in source.items() if data['n']>=50}
    width=max(row['n'] for row in tables.values())
    kinds={'equal':lambda name,k:1,'words':lambda name,k:tables[name]['n'],
           'records':lambda name,k:len(menus[name]['order']),
           'subsets':lambda name,k:comb(tables[name]['n'],k)}
    retained=[F(1,10),F(1,4),F(1,2),F(3,4)]
    fixed=[2,20,50]
    groups={'all':list(tables),'without_first':[],'h1':[],'h2_5':[],'h6_10':[],'h11+':[]}
    stats={}
    rates={}
    for name,row in tables.items():
        n=row['n']
        h=row['safe']
        if h!=1:
            groups['without_first'].append(name)
        if h:
            groups['h1' if h==1 else 'h2_5' if h<=5 else 'h6_10' if h<=10 else 'h11+'].append(name)
        count,value=curve(n,{(q,w):(x,y) for q,w,x,y in row['series']})
        stats[name]={k:(F(count[k],comb(n,k)),F(value[k],comb(n,k)*UNIT)) for k in fixed}
        rates[name]={x:F(homogeneous(count,x),x.denominator**n) for x in retained}
    results={}
    for key,weight in kinds.items():
        record={}
        for k in fixed:
            total=sum(weight(name,k) for name in tables)
            means=[sum(stats[name][k][j]*weight(name,k) for name in tables)/total for j in (0,1)]
            record[k]=[float(x) for x in means]
        results[key]=record
    robustness={}
    for u,v in ((2,20),(20,50),(2,50)):
        changes={name:row[v][0]-row[u][0] for name,row in stats.items()}
        robustness[f'{u}-{v}']=radius(changes)
    profiles={}
    for kind,names in groups.items():
        series=defaultdict(lambda:[0,0])
        for name in names:
            row=tables[name]
            for q,w,x,y in row['series']:
                series[q,w+width-row['n']][0]+=x
        nums,_=curve(width,series)
        means={}
        for x in retained:
            p=sum(rates[name][x] for name in names)/len(names)
            assert p==F(homogeneous(nums,x),x.denominator**width*len(names))
            means[str(x)]=float(p)
        change={name:rates[name][F(1,2)]-rates[name][F(1,4)] for name in names}
        profiles[kind]=dict(n=len(names),rates=means,stationary=isolate(nums,len(names)),
                            up=sum(v>0 for v in change.values()),down=sum(v<0 for v in change.values()))
    return dict(weighted=results,limits=robustness,retained=profiles)


if __name__=='__main__':
    print(dumps(run(),indent=2))
