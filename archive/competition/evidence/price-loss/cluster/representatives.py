"""Fix the strongest representative only in selected pre-existing near-neighbor components."""

from collections import Counter
from fractions import Fraction as F
from itertools import combinations
from json import loads,dumps
from math import prod
import gzip

from menu import HERE,UNIT,K,menus
from clusters import Geometry
from controls import distinct
from verify import subset,inspect_truth


def fix(blocks,head):
    return [[min(L)] if min(L)<head else L for L in blocks]


def rep(g,parts,tuples):
    kept={x for L in parts for x in L}
    return distinct(g,parts,[(f,w,c) for f,w,c in tuples if all(x in kept for x in f)])


def records(g):
    return [((a,j) if i==a else (a,i,j),w,g.l[a]-g.l[j]) for a,i,j,w in g.buckets()]


def check_small(g):
    labels=Geometry(g).blocks['5pct']
    tuples=records(g)
    count=0
    for head in (1,2,5):
        blocks=fix(labels,head)
        result=rep(g,blocks,tuples)
        index={x:j for j,L in enumerate(blocks) for x in L}
        for k in K:
            if k>len(blocks):
                continue
            actual=[0,0,0]
            for subset0 in combinations(sorted(index),k):
                used={index[x] for x in subset0}
                if len(used)!=k:
                    continue
                weight=prod(len(part) for j,part in enumerate(blocks) if j not in used)
                a,_,winner=inspect_truth(g,subset0)
                actual[0]+=weight
                actual[1]+=weight*(a!=winner)
                actual[2]+=weight*(g.l[a]-g.l[winner])
                count+=1
            assert actual==result['counts'][str(k)]
    return count


def calculate(g,old,h):
    blocks=Geometry(g).blocks['5pct']
    tuples=records(g)
    result={tag:old['versions'][tag] for tag in ('all','uniform5','5pct_best')}
    variants={f'first_{k}':fix(blocks,k) for k in (1,2,5)}
    for name,parts in variants.items():
        result[name]=rep(g,parts,tuples)
        assert not result[name]['counts']['full'][1]
    out=dict(versions=result,champions=[[i+1 for i in L] for L in blocks if min(L)<3])
    if h==1:
        second=[p for p in tuples if p[0][0]==1]
        out['second']={name:rep(g,parts,second) for name,parts in (
                       list(variants.items())+[('uniform5',blocks),('5pct_best',fix(blocks,g.n)),
                                                ('all',[[i] for i in range(g.n)])])}
        top=g.h[1:3]
        if g.d[1]>g.d[2]:
            threshold=(top[0]-top[1])*g.b//(g.d[1]-g.d[2])
            out['unary']=int(threshold<top[0])
            if not out['unary']:
                cnt=[sum(g.h[x]>threshold for x in L) for L in blocks]
                out['donor_singletons']=sum(x==1 and len(L)==1 for x,L in zip(cnt,blocks))
                out['donor_count']=sum(cnt)
    return out


def run():
    prior=loads(gzip.decompress((HERE/'controls.json.gz').read_bytes()))
    evidence=loads((HERE/'shape.json').read_bytes())['tables']
    basis=loads((HERE/'basis.json').read_bytes())
    rows={}
    checks=0
    for g in menus(edges=True):
        checks+=check_small(subset(g,evidence[g.name]))
        if g.n>=50 and prior[g.name]['versions']['uniform5']['n']>=50:
            rows[g.name]=calculate(g,prior[g.name],basis[g.name]['safe'])
    def rate(counts):
        total,errors,loss=counts
        return F(errors,total),F(loss,total*UNIT)
    result={}
    methods=('all','uniform5','first_1','first_2','first_5','5pct_best')
    for k in [*map(str,K),'full']:
        sums=Counter()
        local={}
        for name,row in rows.items():
            scores={method:rate(row['versions'][method]['counts'][k]) for method in methods}
            for method,point in scores.items():
                sums[method]+=point[0]
                sums[method+'_loss']+=point[1]
            case=dict(delta=float(scores['uniform5'][0]-scores['first_1'][0]))
            if 'second' in row:
                case['second']={method:float(rate(row['second'][method]['counts'][k])[0]) for method in methods}
            local[name]=case
        result[k]=dict(means={key:float(value/len(rows)) for key,value in sums.items()},
                       cases={name:s for name,s in local.items() if s['delta'] or 'second' in s})
        for field in ('','_loss'):
            change=sums['uniform5'+field]-sums['5pct_best'+field]
            if change:
                result[k]['share'+field]=float((sums['uniform5'+field]-sums['first_1'+field])/change)
    summary=dict(matched=len(rows),small_checks=checks,by_size=result,
                 anchors={name:{x:y for x,y in row.items() if x not in ('versions','second')}
                          for name,row in rows.items() if 'second' in row})
    return summary,rows


if __name__=='__main__':
    summary,raw=run()
    (HERE/'representatives.json.gz').write_bytes(gzip.compress(dumps(raw,separators=(',',':')).encode(),mtime=0))
    print(dumps(summary,indent=2))
