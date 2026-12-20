"""The 8-task pair with identical full raw score distributions. Units are .001."""
from collections import Counter
from itertools import permutations
from decimal import Decimal,localcontext
from pathlib import Path
import json

from margins import B,edges,measures,read,reach_at


def run():
    s,t = tuple(range(1,9)),(4,2,6,1,5,3,8,7)
    common = [(x,y) for x,y in permutations(s,2) if x<y and t.index(x)<t.index(y)]
    bands = [sorted((x,t.index(x)+1)) for x in s]
    words = [w for w in permutations(s) if all(l<=w.index(x)+1<=r for x,(l,r) in zip(s,bands))
             and all(w.index(x)<w.index(y) for x,y in common)]
    slots = [w for w in words if all(c in (a,b) for a,b,c in zip(s,t,w))]
    assert (len(words),len(slots))==(12,4)
    out = dict(endpoint=t,windows=bands,common=common,cases=[])
    H = 100000
    def points(g):
        with localcontext() as ctx:
            ctx.prec=50
            return f'{Decimal(100)*g/(H*7)*(-Decimal(8)/B).exp():.10f}'
    for price in [1,10000,50000,99999]:
        base = {(6,7):price,(3,8):price,(3,4):H-price,(6,1):H-price,(6,5):H-price}
        first = base|{(1,3):H,(4,6):H}
        second = base|{(1,6):H,(4,3):H}
        for w in slots:
            assert all(first.get(e,0)==second.get(e,0) for e in edges(w))
            assert read(w,first)==(H if w in (s,t) else H-price)
        a,b = (measures(8,words,f) for f in (first,second))
        assert all(a[k]==b[k] for k in ('rows_cols','feasible_rows_cols','weighted_rows_cols','slot_hist','total'))
        def profile(matrix):
            return Counter((i,sign,x,matrix.get(e,0))
                           for w in words for i,e in enumerate(edges(w)) for sign,x in enumerate(e))
        assert profile(first)==profile(second)
        u,v = ({w:read(w,f) for w in words} for f in (first,second))
        assert Counter(u.values())==Counter(v.values())
        def partner(w):
            if w in slots:
                return w
            x=list(w)
            x[0],x[2]=x[2],x[0]
            return tuple(x)
        assert all(partner(w) in words and partner(partner(w))==w and u[w]==v[partner(w)] for w in words)
        for w in words:
            assert all(1<=x<=8 for x in w)
            assert sum(1 for _ in w)==8<=B
        for values,goal in ((u,price),(v,H)):
            assert reach_at(s,t,words,values,goal,2)
            if goal<H:
                assert not reach_at(s,t,words,values,goal+1,2)
            assert reach_at(s,t,words,values,H,3)
        out['cases'].append(dict(lambda_milli=price,slot_floor_milli=H-price,
                                 full_floors_milli=[price,H],full_floors_points=[points(price),points(H)],
                                 sorted_milli=sorted(u.values()),
                                 scores_milli={''.join(map(str,w)):[u[w],v[w]] for w in words}))
    return out


if __name__=='__main__':
    data = run()
    for item in data['cases']:
        print(item['lambda_milli'],item['full_floors_points'],item['sorted_milli'])
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
