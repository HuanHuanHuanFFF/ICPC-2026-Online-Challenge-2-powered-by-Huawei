"""An independent count by champion-conditioned chain graphs on the frozen record only."""
from bisect import bisect_left
from collections import Counter,defaultdict
from decimal import Decimal
from fractions import Fraction as F
from math import comb
import gzip
from hashlib import sha256
import json

from parents import BASE,FILE,SHA
from bounds import show
from subtables import widths


def count(g,ref):
    rows=g['readings']
    ids=sorted(rows)
    order=sorted(ids,key=lambda key:(Decimal(rows[key]['score']),key))
    n=len(order)
    den=g['B']*500000
    x=[g['Q']+rows[k]['g'] for k in order]
    t=[rows[k]['C']*500000+rows[k]['r']*g['B'] for k in order]
    assert max(x)<100000000
    # Positive and negative monomials in the binomial basis for each graph.
    # A term (l,b) encodes z^l(1+z)^b, including the champion.
    fail=Counter()
    replace=Counter()
    single=Counter()
    add_low=Counter()
    history=[]
    first=None
    witness1=witness2=0
    types=Counter()
    every_pair=0
    for a in range(n):
        h=x[a]
        anchors=[]
        threats=[]
        alone=[]
        for i in range(a):
            if x[i]>h:
                assert t[i]>t[a] and x[i]*(t[i]-t[a])>(x[i]-h)*den
                anchors.append((x[i],i))
            elif t[i]<t[a]:
                assert x[i]<h
                edge=(h-x[i])*den//(t[a]-t[i])
                # Threat inequality is strict, so its integer part suffices.
                if edge<h:
                    alone.append(i)
                else:
                    threats.append((edge,i))
        d=len(alone)
        b=a-d-len(anchors)
        thresholds=sorted(j for j,i in threats)
        values=sorted(anchors)
        profiles=[bisect_left(thresholds,j) for j,i in values]
        pairs=sum(profiles)
        every_pair+=pairs
        witness1+=d
        witness2+=pairs
        if d or pairs:
            types[('both' if d and pairs else 'single' if d else 'pair')]+=1
            first={'rank':n-a,'champion':order[a],'singles':d,'pairs':pairs}
            if d:
                first['example']=[order[alone[0]]]
            else:
                first['example']=[order[min(threats)[1]],order[values[-1][1]]]
        history.append((d,pairs,len(anchors),profiles))
        # All subsets with this champion, less the successful submenus.
        def term(l,b,coef):
            fail[l,b]+=coef
            replace[l,b]+=coef*(n-a-1)
        term(1,a,1)
        term(1,b,-1)
        single[1,a]+=1
        single[1,a-d]-=1
        add_low[2,b]+=d
        for j,cut in enumerate(profiles):
            term(2,b+j-cut,-1)
            add_low[3,b+j-cut]+=d+cut
    def expand(poly,k):
        return sum(v*comb(b,k-l) for (l,b),v in poly.items() if k>=l and v)
    def ask(k):
        if k not in cache:
            cache[k]=expand(fail,k)
        return cache[k]
    cache={}
    for k,z in ref['fixed_size'].items():
        k=int(k)
        assert ask(k)==z[1]
    assert ask(2)==witness1 if n>=2 else not witness1
    assert ask(n)==0
    ks=sorted(set(k for k in widths+[4,9,19,49,n-1,n] if 1<=k<=n))
    table={}
    for k in ks:
        f=ask(k)
        s=expand(single,k)
        assert 0<=s<=f<=comb(n,k)
        info={'subsets':comb(n,k),'loss':f,'single_present':s,'pure_pair':f-s}
        if k>1:
            # k-1 -> k. All oriented nested pairs have equal weight.
            old=ask(k-1)
            promoted=expand(replace,k-1)
            old_kept=old*(n-k+1)-promoted
            onset=(k-1)*f-old_kept
            low=expand(add_low,k)
            assert 0<=low<=onset<=2*f
            assert k*f-(n-k+1)*old==onset+f-promoted
            info.update({'new_low':low,'new_high':onset-low,'promotion_gain':f,'promotion_loss':promoted})
        table[k]=info
    return {'n':n,'first':first,'kinds':dict(types),'singleton_count':witness1,'edge_count':witness2,
            'profile_sha256':sha256(json.dumps(history).encode()).hexdigest(),'counts':table}


def pop(groups,k):
    count=Counter()
    for item in groups:
        row=item['counts'][k]
        for key in ('loss','single_present','pure_pair','new_low','new_high','promotion_gain','promotion_loss'):
            denom=row['subsets']*(1 if key in ('loss','single_present','pure_pair') else k)
            count[key]+=F(row[key],denom)
    return {key:show(value/len(groups),value/len(groups),16) for key,value in count.items()}


if __name__=='__main__':
    frozen=json.loads(gzip.decompress(FILE.read_bytes()))['graphs']
    ref=json.loads((BASE/'subtables.json').read_bytes())
    assert ref['source']==SHA
    data={name:count(g,ref['proofs'][name]) for name,g in frozen.items()}
    large=[r for r in data.values() if r['n']>=50]
    results={'source':SHA,'at_least_50':{str(k):pop(large,k) for k in widths},
             'singleton_count':sum(r['singleton_count'] for r in data.values()),
             'edge_count':sum(r['edge_count'] for r in data.values()),
             'untouched':sum(r['first'] is None for r in data.values()),
             'kinds':dict(sum((Counter(r['kinds']) for r in data.values()),Counter())),
             'cases':data}
    print(json.dumps(results,indent=2))
