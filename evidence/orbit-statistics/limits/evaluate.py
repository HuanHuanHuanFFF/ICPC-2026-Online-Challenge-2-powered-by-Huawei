"""Aggregate the predeclared finite factor check and compare the frozen controls."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from json import loads,dumps
from math import sqrt

from contract import assess
from pieces import HERE,records


def summarize(data,orders,base):
    panels=defaultdict(Counter)
    unresolved=defaultdict(list)
    for j,(row,r,z) in enumerate(zip(orders,data,base['runs'],strict=True)):
        tag='REC' if row['panel']=='REC' else row['member']
        summary=panels[tag]
        obs={k:x/z['accepted'] for k,(x,_) in zip(base['columns'],z['moments'])}
        few=not r['unresolved']
        probs=list(map(F,r['certain']))
        widths=list(map(F,r['uncertainty']))
        exact=sum(widths)==0
        summary.update(rows=1,factors=len(r['parts']),colors=len(row['lengths']),
                       components_exact=sum('mass' in x for x in r['parts']),
                       exact_probability=few,exact_short=exact,old_exhaustive=z['seed'] is None,
                       exact_after_sampling=exact and z['seed'] is not None)
        for name,u,width in zip(('one','same_two','two_cross','short'),
                                 probs+[sum(probs)],widths+[sum(widths)]):
            summary[name+'_resolved']+=float(u)
            summary[name+'_excess_possible']+=float(width)
            summary[name+'_reference']+=obs[name]
            summary[name+'_fixed_rows']+=width==0
            if z['seed'] is None:
                assert -1e-9<=obs[name]-float(u)<=float(width)+1e-9,(j,name,r)
        if few and z['seed'] is None:
            assert F(r['mass_ratio'])==F(z['accepted'],z['trials'])
        if exact:
            summary['exact_sum']+=float(sum(probs))
            summary['sample_on_exact']+=obs['short']
            if z['seed'] is not None:
                n=z['accepted']
                sq=z['moments'][base['columns'].index('short')][1]
                summary['on_exact_se_sq']+=max(0,sq/n-obs['short']**2)/(n-1)
        else:
            sizes=row['lengths']
            unresolved[tag].append([j,[sizes[t] for t in r['unresolved']]])
    for sub in panels.values():
        sub['on_exact_se']=sqrt(sub.pop('on_exact_se_sq',0))
    return dict(panels=panels,residual=unresolved)


def run():
    rows=records()
    base=loads((HERE.parent/'colors.json').read_bytes())
    data=[assess(row) for row in rows]
    return dict(summary=summarize(data,rows,base),profiles=data)


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
