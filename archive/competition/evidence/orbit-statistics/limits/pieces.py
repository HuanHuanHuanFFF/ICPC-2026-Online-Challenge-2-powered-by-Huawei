"""Independent conditional factors on the already given colored endpoint pairs."""

from collections import Counter
from itertools import combinations
from math import factorial,prod
from pathlib import Path
from json import loads,dumps

HERE=Path(__file__).resolve().parent


def induced(p,sigma,keep):
    """Freeze outside to the recorded legal completion; suppress outside positions."""
    keep=set(keep)
    out={}
    for x in keep:
        y=p[x]
        while y not in keep:
            y=p[sigma[y]]
        out[x]=y
    assert set(out.values())==keep
    return out


def model(row):
    p=dict(enumerate(row['p']))
    groups=[]
    sigma={}
    for m in row['lengths']:
        v=list(range(len(sigma),len(sigma)+m))
        groups.append(v)
        sigma.update(zip(v,v[1:]+v[:1]))
    color={x:j for j,g in enumerate(groups) for x in g}
    return p,sigma,color,groups


def find_cut(p,color):
    cross=Counter((color[x],color[y]) for x,y in p.items() if color[x]!=color[y])
    labels=sorted({color[x] for x in p})
    for size in range(1,len(labels)//2+1):
        for subset in combinations(labels,size):
            if size*2==len(labels) and subset[0]!=labels[0]:
                continue
            left=set(subset)
            r=sum(n for (i,j),n in cross.items() if i in left and j not in left)
            assert r
            if r<=2:
                return left,r
    return None,None


def split(p,sigma,color):
    left,r=find_cut(p,color)
    if r is None:
        return [(tuple(sorted({color[x] for x in p})),p)],[]
    a,b=({x for x in p if (color[x] in left)==member} for member in (True,False))
    g,ra=split(induced(p,sigma,a),sigma,color)
    h,rb=split(induced(p,sigma,b),sigma,color)
    return g+h,[r]+ra+rb


def records():
    return loads((HERE.parent/'orders.json').read_bytes())['pairs']


def report():
    summaries={}
    details=[]
    for j,row in enumerate(records()):
        name='REC' if row['panel']=='REC' else row['member']
        p,sigma,color,groups=model(row)
        factors,cuts=split(p,sigma,color)
        summary=summaries.setdefault(name,Counter())
        summary.update(rows=1,factors=len(factors),colors=len(groups),
                       one_cut=cuts.count(1),two_cut=cuts.count(2))
        exact=all(len(ids)==1 or prod(factorial(len(groups[i])-1) for i in ids)<=50000
                  for ids,r in factors)
        summary['small_or_single_rows']+=exact
        summary['all_single_rows']+=all(len(ids)==1 for ids,r in factors)
        for ids,r in factors:
            size=prod(factorial(len(groups[i])-1) for i in ids)
            summary['one_color']+=len(ids)==1
            summary['one_or_small']+=len(ids)==1 or size<=50000
            summary['joint']+=len(ids)>1
        details.append(dict(index=j,cuts=cuts,parts=[list(ids) for ids,r in factors]))
    return dict(summary=summaries,rows=details)


if __name__=='__main__':
    print(dumps(report(),separators=(',',':')))
