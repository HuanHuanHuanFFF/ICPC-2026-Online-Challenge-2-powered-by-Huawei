"""Direct subset checks on stored rows. No additional permutations or artificial scores."""

from collections import defaultdict,Counter
from fractions import Fraction as F
from decimal import Decimal,localcontext
from itertools import combinations
from math import comb,prod
from json import dumps,loads

from menu import Menu,HERE,K,UNIT,menus
from clusters import Geometry
from controls import table as controls
from alternates import table as alternates
from pivots import measures
from shape import stage_profile


def inspect_truth(g,ids):
    a=min(ids)
    p=max(g.h[v] for v in ids)
    i=min(v for v in ids if g.h[v]==p)
    values={v:g.h[v]*g.b-p*g.d[v] for v in ids}
    best=max(values.values())
    j=min(v for v in ids if values[v]==best)
    return a,i,j


def subset(g,info):
    picked=[]
    if info['anchor']:
        picked.extend(q-1 for q in info['anchor']['longest_roles'])
    if g.n>9:
        center=picked[0] if picked else 0
        picked.extend([center,min((g.distance(center,i),i) for i in range(g.n) if i!=center)[1]])
        picked.append(max(range(g.n),key=lambda x:g.frequency[x]))
        picked.extend([0,1,g.n-1])
    picked+=sorted(range(g.n),key=g.ids.__getitem__)
    chosen=sorted(list(dict.fromkeys(picked))[:9])
    small=Menu.__new__(Menu)
    small.n=len(chosen)
    for key in ('tasks','b','name','kind','u'):
        setattr(small,key,getattr(g,key))
    for key in ('h','d','l','hi','frequency','ids','roles','groups'):
        setattr(small,key,[getattr(g,key)[i] for i in chosen])
    small.nearby=[{j:g.distance(x,y) for j,y in enumerate(chosen)} for x in chosen]
    return small


def unique_forced(g,ids):
    """Find the inspected but absent records before the third positive observation."""
    seen=set()
    present=set(ids)
    def pick(order):
        for v in order:
            seen.add(v)
            if v in present:
                return v
    rows=range(g.n)
    a=pick(rows)
    i=pick(sorted(rows,key=lambda j:(-g.h[j],j)))
    j=pick(sorted(rows,key=lambda x:(g.h[i]*g.d[x]-g.b*g.h[x],x)))
    for x in sorted(rows,key=lambda v:g.ids[v]):
        if len(seen&present)>=3:
            break
        seen.add(x)
    assert (a,i,j)==inspect_truth(g,ids)
    return len(seen-present)


def direct(g):
    geo=Geometry(g)
    n=g.n
    blocks=geo.blocks['5pct']
    mult=prod(map(len,blocks))
    reference={str(k):Counter(loss=0,pure_pair=0,new_high=0,new_low=0) for k in range(2,n+1)}
    triples={(a,i,j):w for a,i,j,w in g.buckets()}
    actual=defaultdict(Counter)
    support=defaultdict(lambda:defaultdict(Counter))
    weighted=defaultdict(Counter)
    colors=defaultdict(Counter)
    stages=Counter()
    tally=Counter()
    frequency=sum(g.frequency)
    kmax=min(5,frequency)
    width=defaultdict(Counter)
    for k in range(1,n+1):
        for rows in combinations(range(n),k):
            tally['subsets']+=1
            a,i,j=inspect_truth(g,rows)
            error=a!=j
            gap=g.l[a]-g.l[j]
            if k<=kmax:
                poly=[1]
                for u in rows:
                    factors=[0]+[comb(g.frequency[u],w) for w in range(1,min(g.frequency[u],kmax)+1)]
                    new=[0]*(kmax+1)
                    for y,v in enumerate(poly):
                        for t,coeff in enumerate(factors[:kmax+1-y]):
                            new[y+t]+=v*coeff
                    poly=new
                for size,count in enumerate(poly):
                    width[size][k]+=count
                    weighted[size]['total']+=count
                    weighted[size]['error']+=int(error)*count
                    weighted[size]['gap']+=gap*count
            group={geo.group[x] for x in rows}
            if len(group)==k:
                weight=prod(len(z) for t,z in enumerate(blocks) if t not in group)
                colors[k]['total']+=weight
                colors[k]['error']+=weight*int(error)
                colors[k]['gap']+=weight*gap
            if not error:
                continue
            tally['mistakes']+=1
            if k==3:
                stages[unique_forced(g,rows)]+=1
            free=triples[a,i,j]
            assert all((free>>x)&1 for x in set(rows)-{a,i,j})
            ref=reference[str(k)]
            rec=actual[k]
            ref['loss']+=1
            def beats(x,p):
                return (g.h[x]-g.h[a])*g.b>p*(g.d[x]-g.d[a])
            low=[x for x in rows if beats(x,g.h[i])]
            # Only low-penalty, lower-quality opponents count as singletons.
            single=any(g.h[x]<g.h[a] and beats(x,g.h[a]) for x in rows)
            ref['pure_pair']+=not single
            fix=[]
            for x in rows[1:]:
                if inspect_truth(g,[y for y in rows if y!=x])[2]==a:
                    fix.append(x)
            assert all(x==i or x==j for x in fix)
            ref['new_high']+=i in fix
            ref['new_low']+=j in fix
            name='both_work' if len(fix)==2 else 'only_high' if i in fix else 'only_low' if fix else 'neither'
            rec[name]+=1
            rec[name+'_amount']+=gap
            rec['runner_possible']+=beats(rows[1],g.h[i])
            rec['runner_chosen']+=rows[1]==j
            rec['next_possible']+=rows[1]==a+1 and beats(rows[1],g.h[i])
            donors=[x for x in rows if g.h[x]>g.h[a] and any(beats(y,g.h[x]) for y in low)]
            assert single or donors
            for label,items in [('low',low)]+([] if single else [('donors',donors),('low_pair_only',low)]):
                c=support[k][label]
                groups={geo.group[x] for x in items}
                c['sum_components']+=len(groups)
                c['one_component']+=len(groups)==1
                c['one_role']+=bool(set.intersection(*(g.roles[x] for x in items)))
                c['one_group']+=bool(set.intersection(*(g.groups[x] for x in items)))
                c['sum']+=len(items)
                c['any']+=1
                c['exact_1']+=len(items)==1
                c['six_or_more']+=len(items)>=6
    sizes=Counter()
    for (a,i,j),w in triples.items():
        sizes[2+int(a!=i),w.bit_count()]+=1
    series={t:(v,0) for t,v in sizes.items()}
    assert stage_profile(n,series,None)==[stages[r] for r in range(n-2)]
    predictions=measures(g,{'counts':reference})
    for k in range(2,n+1):
        row=predictions[str(k)]
        for name in ('both_work','only_high','only_low','neither'):
            assert row['events'][name]==(actual[k][name],actual[k][name+'_amount'])
        for name in ('runner_possible','next_possible'):
            assert row[name]==actual[k][name]
        assert row['events'].get('runner_chosen',(0,))[0]==actual[k]['runner_chosen']
    for k in K:
        predictions.setdefault(str(k),{'events':{}})
    calculated=alternates(g,predictions)
    for k in K:
        if k>n:
            continue
        for label,stats in support[k].items():
            v=calculated[str(k)]['data'][label]
            assert all(v.get(x,0)==y for x,y in stats.items()),(g.name,k,label,v,stats)
    result=controls(g)
    for k in K:
        if k<=kmax:
            v=weighted[k]
            assert v['total']==comb(frequency,k)
            assert result['versions']['records']['counts'][str(k)]==[v['total'],v['error'],v['gap']]
            raw=F(0)
            for d,count in width[k].items():
                if count:
                    raw+=F(count*reference.get(str(d),{}).get('loss',0),v['total']*comb(n,d))
            assert F(result['null'][str(k)][0])==raw
        if k<=len(blocks):
            v=colors[k]
            assert v['total']==comb(len(blocks),k)*mult
            assert result['versions']['uniform5']['counts'][str(k)]==[v['total'],v['error'],v['gap']]
    return tally


def run():
    reports=loads((HERE/'shape.json').read_bytes())['tables']
    total=Counter()
    with localcontext() as ctx:
        ctx.prec=65
        for g in menus(check_words=True):
            for h,t,x,y in zip(g.h,g.d,g.l,g.hi):
                direct_score=Decimal(100*h)/g.u*(-Decimal(t)/g.b).exp()*UNIT
                assert Decimal(x)<=direct_score<=Decimal(y)
            total.update(full_tables=1,score_enclosures=g.n)
            data=direct(subset(g,reports[g.name]))
            total.update(data)
            total['tables_with_errors']+=int(data['mistakes']>0)
    return total


if __name__=='__main__':
    print(dumps(run(),indent=2))
