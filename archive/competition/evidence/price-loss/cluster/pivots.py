"""Who can be deleted to restore the same true winner? No menus are generated."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from bisect import bisect_left,bisect_right
from math import comb
from json import loads,dumps
import gzip

from menu import HERE,K,UNIT,menus,bits
from basis import choose


def measures(g,check):
    n,h,d,b=g.n,g.h,g.d,g.b
    full=(1<<n)-1
    by_h=sorted(h)
    price_prefix=[0]
    allowed=[0]*n
    for x in sorted(range(n),key=lambda x:(h[x],-x)):
        allowed[x]=price_prefix[-1]
        price_prefix.append(price_prefix[-1]|(1<<x))
    def higher(t):
        return full^price_prefix[bisect_right(by_h,t)]
    tables={}
    plain=defaultdict(Counter)
    def data(a):
        if a in tables:
            return tables[a]
        maxprice=max(h[a:])
        threshold={x:b*(h[a]-h[x])//(d[a]-d[x]) for x in range(a+1,n)
                   if d[x]<d[a] and b*(h[a]-h[x])<maxprice*(d[a]-d[x])}
        ordered=sorted(threshold,key=lambda x:(threshold[x],x))
        prefix=[0]
        avoid={}
        for x in ordered:
            avoid[x]=prefix[-1]|higher(threshold[x])
            prefix.append(prefix[-1]|(1<<x))
        tlist=[threshold[x] for x in ordered]
        for x in ordered:
            extra=n-x-1
            t=threshold[x]
            donors=(higher(t)&(-1<<(x+1))).bit_count()
            # The first two rows by true rank are a,x. Only weaker donors can be added.
            kind='next_possible' if x==a+1 else 'later_possible'
            plain[kind][extra]+=1
            if t>=h[a]:
                plain[kind][extra-donors]-=1
        tables[a]=(tlist,threshold,prefix,avoid)
        return tables[a]

    totals=defaultdict(lambda:defaultdict(lambda:[0,0]))
    alternate=Counter()
    for a,i,j,w in g.buckets():
        tlist,threshold,prefix,avoid=data(a)
        p=h[i]
        t=threshold[j]
        active=prefix[bisect_left(tlist,p)]
        assert active>>j&1 and t<p
        higher_than_best=higher(t)
        gap=g.l[a]-g.l[j]
        q=2+(i!=a)
        size=w.bit_count()
        def add(label,term,count=q):
            slot=totals[label][count,term.bit_count()]
            slot[0]+=1
            slot[1]+=gap
        add('error',w)
        add('low',w&~active)
        if i==a or i>j:
            add('runner_chosen',w&(-1<<(j+1)))
            if t>=h[a]:
                add('runner_clean',w&(-1<<(j+1)))
        if j==a+1:
            add('consecutive',w)
        # Standardize to the actual A and I, redraw every other row uniformly.
        pool=allowed[i]&(-1<<(a+1))
        assert pool>>j&1
        if pool>>(a+1)&1:
            alternate[q,size,pool.bit_count()]+=1
        if t<h[a]:
            add('single_direct',w)
            continue
        assert q==3
        add('either_alone',w&~(active|higher_than_best))
        previous=prefix[bisect_left(tlist,t)]
        add('high',w&~(previous|higher_than_best))
        # If a lower threshold than t is present, partition by the first such row.
        for x in bits(w&previous):
            if threshold[x]>=h[a]:
                suppressed=avoid[x]|(1<<x)
                add('high',w&~suppressed,4)
        singleton=prefix[bisect_left(tlist,h[a])]
        add('no_single',w&~singleton)
        if i>j:
            add('clean_no_single',w&~singleton)
    # Every runner-up test that is positive necessarily corresponds to an error.
    # Champions with no errors cannot contribute to these sums.
    out={}
    for k in sorted({int(x) for x in check['counts'] if 2<=int(x)<=n}):
        record={}
        den=comb(n,k)
        for key,atoms in totals.items():
            record[key]=tuple(sum(v[i]*choose(w,k-q) for (q,w),v in atoms.items()) for i in (0,1))
        def v(name):
            return record.get(name,(0,0))
        for place,terms in [('both_work',[('either_alone',1)]),
                    ('only_high',[('high',1),('either_alone',-1)]),
                    ('only_low',[('low',1),('either_alone',-1)]),
                    ('neither',[('error',1),('low',-1),('high',-1),('either_alone',1)])]:
            record[place]=tuple(sum(coef*v(key)[i] for key,coef in terms) for i in (0,1))
            assert min(record[place])>=0
        theory=check['counts'][str(k)]
        for key,field in [('error','loss'),('no_single','pure_pair'),('high','new_high'),('low','new_low')]:
            assert v(key)[0]==theory[field], (g.name,k,key,v(key)[0],theory[field])
        restored=sum(c*choose(w,k-2) for t in plain.values() for w,c in t.items())
        near=sum(c*choose(w,k-2) for w,c in plain['next_possible'].items())
        assert v('consecutive')[0]<=near<=restored<=v('error')[0]
        assert v('runner_chosen')[0]<=restored
        resample=sum(F(c*choose(w,k-q)*(k-q+1),pool) for (q,w,pool),c in alternate.items())
        resample=F(resample)
        assert 0<=resample<=v('error')[0]
        out[str(k)]=dict(den=den,events=record,runner_possible=restored,next_possible=near,
                         next_matched=str(resample))
    return out


def summary(rows):
    result={}
    for k in K:
        data=[row[str(k)] for row in rows.values()]
        keys=sorted(set(key for r in data for key in r['events']))
        record={}
        for key in keys:
            record[key]=[float(sum(F(r['events'].get(key,(0,0))[idx],r['den']*(UNIT if idx else 1))
                                   for r in data)/len(data)) for idx in (0,1)]
        controls={key:float(sum(F(r[key])/r['den'] for r in data)/len(data))
                  for key in ('runner_possible','next_possible','next_matched')}
        result[str(k)]=dict(events=record,controls=controls)
    return result


def run():
    reference=loads((HERE.parent/'chains.json').read_bytes())['cases']
    data={g.name:measures(g,reference[g.name]) for g in menus()}
    large={k:v for k,v in data.items() if reference[k]['n']>=50}
    return summary(large),data


if __name__=='__main__':
    aggregate,raw=run()
    (HERE/'pivots.json.gz').write_bytes(gzip.compress(dumps(raw,separators=(',',':')).encode(),mtime=0))
    print(dumps(aggregate,indent=2))
