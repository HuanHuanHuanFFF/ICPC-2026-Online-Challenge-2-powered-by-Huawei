"""Compare a hard-cap seam search and dynamic dual reopening after tight warmup."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed
import argparse

def make(policy,base='v11'):
    s=(auto/'solvers'/source_name(base)).read_text(encoding='utf8')
    s=replace(s,'double softBudget;','double softBudget;\ndouble savedPressure=1.;\nbool flex;')
    s=replace(s,'                    softBudget = budget / pressure;',
              '                    savedPressure=pressure;\n                    softBudget = budget / pressure;')
    s=replace(s,'    double mix=(tight?1.:policy.pivotShare)*routeEnd;',
              '    double mix=(tight?.58:policy.pivotShare)*routeEnd;')
    s=replace(s,'    if(broad || width)defect::campaign(until(routeEnd),width);',
              '    if(tight){flex=true;defect::tide(until(.956),width);flex=false;}\n    else if(broad || width)defect::campaign(until(routeEnd),width);')
    if policy=='hard':
        return s
    s=replace(s,'        return exchangeBlocks(p+1,q,q+gap+1,r,INF,-1,false);',
              '        return exchangeBlocks(p+1,q,q+gap+1,r,INF,flex?0:-1,false);')
    assert s.count('if(dc>budget-cur.cost) return;')==2
    s=s.replace('if(dc>budget-cur.cost) return;','if(!flex&&dc>budget-cur.cost) return;')
    s=replace(s,'            for(int j=0;j<=n;++j)old[j].set(strength);',
              '''            if(flex){
                double drift=double(cur.cost-budget)/max(1LL,budget-cheapest.cost);
                savedPressure=clamp(savedPressure*exp(clamp(.145*drift,-.045,.045)),1.,1024.);
                unitCost=savedPressure/(budget*edgeScale);
            }
            for(int j=0;j<=n;++j)old[j].set(strength);''')
    if policy=='pocket':
        s=replace(s,'                unitCost=savedPressure/(budget*edgeScale);',
                  '''                double tprice=savedPressure/(budget*edgeScale);
                double center=clamp(drift*tprice*max(1LL,budget-cheapest.cost),-1.,1.);
                unitCost=tprice*(1.+.25*center);''')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('policy',choices=['dual','hard','pocket'])
    p.add_argument('--base',default='v11')
    a=p.parse_args()
    s=make(a.policy,a.base)
    with (raw/(a.name+'.cpp')).open('x',encoding='utf8') as f:f.write(s)
    print(len(packed(s,a.name)))
