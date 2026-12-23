"""Verify the two-color conditional projections with small outside boundary."""

from fractions import Fraction as F
from functools import partial
from itertools import combinations
from json import dumps

from contract import Probe
from ports import caps
from bounds import run
from extended import profiles
from host import improve


def cross(idx,unknown,factors,c,g,edges,marks,events,odds,separate):
    total=F(0)
    for ids,p in factors:
        if len(ids)<3 or ids[0] not in unknown:
            continue
        improvement=F(0)
        for pair in combinations(ids,2):
            if max(len(g[i]) for i in pair)>24 or min(sum(c[p[x]]!=i for x in g[i]) for i in pair)>4:
                continue
            sub={x:y for x,y in p.items() if c[x] in pair}
            tx=[x for x,y in sub.items() if c[y] not in pair]
            if len(tx)>5:
                continue
            heads=[y for x,y in p.items() if c[x] not in pair and c[y] in pair]
            extra=[]
            paid=F(0)
            for i in pair:
                m=len(g[i])
                assert m>=3
                if m%2:
                    paid+=F(len(edges[i]),m)
                    if m==3:
                        paid+=F(len(edges[i])*(len(edges[i])-1),6)
            for (x,y),w in events.items():
                if x[0] not in pair and y[0] not in pair:
                    continue
                if x[0] in pair and y[0] in pair:
                    if len(g[x[0]])%2 and len(g[y[0]])%2:
                        paid+=F(w,len(g[x[0]])*len(g[y[0]]))
                    continue
                if y[0] in pair:
                    x,y=y,x
                a=x[0] in unknown and len(g[x[0]])%2==0 and len(g[x[0]])>2
                b=y[0] in unknown and len(g[y[0]])%2==0 and len(g[y[0]])>2
                if a:
                    extra.append((x,odds[y][idx]*F(w,1+b)))
            probe=Probe(c,edges,marks,events)
            vals=[]
            for perm,base in caps(sub,tx,heads,2):
                (z,one,two,between),tokens=probe.count(base)
                if z:
                    vals.append((F(one+two+between)+sum(tokens[x]*w for x,w in extra))/z-paid)
            assert vals
            candidate=(min,max)[idx](vals)-sum(separate[i] for i in pair)
            improvement=(max,min)[idx](improvement,candidate)
        total+=improvement
    return total


def calculate():
    return run(partial(improve,three=True),profiles(),cross)


if __name__=='__main__':
    print(dumps(calculate(),separators=(',',':')))
