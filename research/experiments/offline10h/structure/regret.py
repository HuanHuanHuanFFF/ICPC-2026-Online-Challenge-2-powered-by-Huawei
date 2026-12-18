"""Report how far the ordinary release branches fell behind each complete proof."""
from common import *
from collections import defaultdict
def gaps():
    target={r['case']:float(r['score']) for r in readcsv(HERE/'certified.csv')}
    data=[]
    graph=defaultdict(dict)
    for r in readcsv(HERE/'anchored.csv'):
        c=r['case'];a=int(r['mode']);seed=int(r['seed'])
        err=target[c]-float(r['score'])
        assert err>=-1e-8
        detail=dict(case=c,seed=seed,mode=a,diagnostic_shortage=int(r['err'].split()[3]) if a else '',score=float(r['score']),cert=target[c],regret=err)
        graph[c].setdefault(a,[]).append(err)
        data.append(detail)
    writecsv(HERE/'anchor-gap.csv',data)
    for c in graph:print(c,[round(statistics.mean(graph[c][i]),7) for i in (0,1)])
if __name__=='__main__':gaps()
