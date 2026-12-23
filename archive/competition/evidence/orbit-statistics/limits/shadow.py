"""Hide exact information on solved rows and independently bracket the answer."""

from fractions import Fraction as F
from functools import partial
from json import dumps
from collections import Counter

from bounds import interval
from contract import assess
from envelope import probes
from extended import profiles
from host import improve
from joint import cross
from pieces import records,model,split
from table import table,parameters


def run():
    bands=table()
    count=Counter()
    details=[]
    for j,(row,exact) in enumerate(zip(records(),profiles(),strict=True)):
        if exact['unresolved']:
            continue
        count['available']+=1
        p,s,c,g=model(row)
        factors,_=split(p,s,c)
        if all(len(ids)==1 for ids,block in factors):
            count['already_singles']+=1
            continue
        for ids,block in factors:
            if len(ids)==1:
                continue
            for i in ids:
                m,z,small=parameters(block,c,g[i],i)
                if not small and z not in bands.get(m,{}):
                    bands.setdefault(m,{}).update(probes(m,[z]))
        partial_record=assess(row,cuts=2)
        lo,hi,_=interval(row,partial_record,bands,partial(improve,three=True),cross)
        truth=sum(map(F,exact['certain']))
        assert lo<=truth<=hi,(j,lo,hi,truth)
        count['held_back']+=1
        count['nontrivial']+=hi>lo
        details.append([j,str(lo),str(truth),str(hi)])
    return dict(counts=count,details=details)


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
