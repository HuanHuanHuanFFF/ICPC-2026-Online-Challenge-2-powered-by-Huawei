"""Check the reported certificates directly from independently frozen integer ledgers."""
from collections import Counter,defaultdict
from decimal import Decimal as D, getcontext
from functools import lru_cache
from hashlib import sha256
from itertools import combinations
import csv
import gzip
import io
import json
import sys
from independent import HERE, REFERENCE, reachable, mask_of, barrier

getcontext().prec=90


@lru_cache(None)
def scale(name,identity):
    path=REFERENCE.parents[1]/'build'/'given-routes'/'native'/(name+'.in')
    data=path.read_bytes()
    assert sha256(data).hexdigest()==identity
    items=iter(data.split())
    n,L,B=[int(next(items)) for _ in range(3)]
    q=0
    for _ in range(n):
        q+=int(D(next(items).decode())*1000)
        next(items);next(items);next(items)
    return q+100000*(n-1),B


def projected(masks,k,cut):
    # Discard hidden coordinates individually, then close the explicit
    # finite adjacency matrix of the projected eligible masks.
    kept=[1<<i for i in range(k) if cut>>i & 1]
    compressed=set()
    for m in masks:
        compact=0
        for j,b in enumerate(kept):
            if m & b: compact |= 1<<j
        compressed.add(compact)
    active=sum(1<<j for j in compressed)
    return reachable(len(kept),active,False)


def smallest(masks,k,pairs):
    if pairs:
        return 2,min(pairs),len(pairs)
    for size in range(2,k+1):
        for coords in combinations(range(k),size):
            support=sum(1<<i for i in coords)
            if not projected(masks,k,support):
                return size,support,0
    raise AssertionError('no obstruction')


def prove(case,records):
    den,budget=scale(case['case'],case['graph'])
    k=int(case['k'])
    owners=list(map(int,case['slots'].split()))
    edges=Counter((1<<x)|(1<<y) for x,y in zip(owners,owners[1:]) if x!=y and x>=0 and y>=0)
    assert sum(edges.values())==int(case['seams'])
    assert len(records)==1<<k
    permitted=[]
    values=[[],[],[]]
    for c,h,r,u,v in records:
        permitted.append(c<=budget)
        cost=(-D(c)/budget).exp()*50/den
        real=(-D(r)/1000000).exp()*cost
        values[0].append(h*real)
        values[1].append(u*real)
        values[2].append(h*cost*(-D(v)/1000000).exp())
    active=mask_of(permitted)
    real=values[0]
    lo=min(real[0],real[-1])
    z=[barrier(k,ranks,active,False) for ranks in values]
    assert round(lo-z[0],24)==D(case['real_r'])
    summary=dict(case=case['case'],arm=case['arm'],index=case['index'],k=k,cuts=len(edges),
                 gap=round(lo-z[0],24),G_clipped=int(case['clip_gain']),R_clipped=int(case['clip_risk']),
                 G_removed_loss=round(lo-z[1],18),R_removed_loss=round(lo-z[2],18))
    detail=[]
    proofs=[]
    exact=[]
    where=[i for i,b in enumerate(permitted) if b]
    for pair,n in sorted(edges.items()):
        # For two visible coordinates any admissible path must separate
        # them. One mixed projected corner also suffices to connect the square.
        separates=[i for i in where if (i & pair).bit_count()==1]
        assert separates
        witness=max(separates,key=real.__getitem__)
        bound=real[witness]
        assert bound>=z[0]
        if bound<lo: proofs.append(pair)
        if bound<lo and bound==z[0]: exact.append(pair)
        detail.append((case['pair'],pair,n,witness,round(bound,27),round(lo-bound,27),
                       int(bound<lo),int(bound<lo and bound==z[0])))
    for tag,obstruction,eligible in [
            ('dip',proofs,[i for i in where if real[i]>=lo]),
            ('tight',exact,[i for i in where if real[i]>z[0]])]:
        w=(0,0,0)
        if z[0]<lo:
            w=smallest(eligible,k,obstruction)
            assert not projected(eligible,k,w[1])
        else:
            assert not obstruction
        for suffix,num in zip(('size','mask','seams'),w):
            summary[tag+'_'+suffix]=num
    return summary,detail


def summary(cases):
    gaps=[c for c in cases if c['gap']>0]
    s={'with_dip':len(gaps),'with_cut':sum(c['cuts']>0 for c in cases)}
    for stage in ('dip','tight'):
        s[stage+'_size']=dict(Counter(str(c[stage+'_size']) for c in gaps))
        s[stage+'_by_seam']=sum(c[stage+'_seams']>0 for c in gaps)
    for tag in ('G','R'):
        s[tag+'_clipped']=sum(c[tag+'_clipped'] for c in cases)
        s[tag+'_eliminated']=sum(c[tag+'_removed_loss']==0 for c in gaps)
        s[tag+'_created']=sum(c['gap']==0<c[tag+'_removed_loss'] for c in cases)
    return s


def run():
    src=csv.DictReader((REFERENCE/'certificates.tsv').read_text().splitlines(),delimiter='\t')
    recorded={(r['case'],r['arm'],r['index']):r for r in src}
    categories={'record':'probes-4','4':'dev-4','6':'dev-6'}
    reports=defaultdict(list)
    data=iter(gzip.decompress((HERE/'corners.tsv.gz').read_bytes()).splitlines(keepends=True))
    next(data)
    out=io.StringIO()
    writer=csv.writer(out,delimiter='\t',lineterminator='\n')
    writer.writerow(['pair','mask','edges','argmax_mixed','best_mixed','lo_minus_mixed','dip','exact'])
    for case in csv.DictReader((HERE/'pairs.tsv').read_text().splitlines(),delimiter='\t'):
        actual=[]
        body=[]
        for i in range(1<<int(case['k'])):
            line=next(data)
            body.append(line)
            j,t,*fields=map(int,line.split()[:7])
            assert j==int(case['pair']) and i==t
            actual.append(fields)
        assert sha256(b''.join(body)).hexdigest()==case['corners_sha256']
        verified,rows=prove(case,actual)
        original=recorded.pop((case['case'],case['arm'],case['index']))
        assert set(verified)==set(original)
        for k,v in verified.items():
            if str(v)!=original[k]:
                assert D(v)==D(original[k]), (case['pair'],k,v,original[k])
        reports[categories[case['arm']]].append(verified)
        writer.writerows(rows)
    assert not recorded and next(data,None) is None
    stats={name:summary(rows) for name,rows in reports.items()}
    assert stats==json.loads((REFERENCE/'certificates.json').read_text())
    stats['all']=summary(sum(reports.values(),[]))
    print(stats['all'])
    return {'projections.tsv':out.getvalue().encode(),
            'projections.json':(json.dumps(stats,indent=2)+'\n').encode()}


if __name__=='__main__':
    for filename,data in run().items():
        if sys.argv[1:]==['--record']: (HERE/filename).write_bytes(data)
        else: assert (HERE/filename).read_bytes()==data
        print(filename,sha256(data).hexdigest())
