"""Frozen graph-level summaries, including failures as recorded."""
from common import *
from collections import defaultdict
def report(label,modes):
    data=readcsv(HERE/(label+'.csv'))
    groups=defaultdict(dict)
    for x in data:groups[x['case'],int(x['seed'])][int(x['mode'])]=x
    output=[]
    for a,b in modes:
        per=defaultdict(list)
        for (c,seed),row in sorted(groups.items()):
            assert row[a]['input_sha']==row[b]['input_sha']
            per[c].append(float(row[a]['score'])-float(row[b]['score']))
        v=np.array([statistics.mean(x) for x in per.values()])
        rng=np.random.default_rng(781091)
        st=rng.choice(v,size=(10000,len(v))).mean(axis=1)
        lower,upper=np.quantile(st,[.025,.975])
        out=dict(panel=label,test=a,control=b,graphs=len(v),pairs=len(groups),wins=int((v>0).sum()),loss=int((v<0).sum()),mean=v.mean(),median=np.median(v),lower=lower,upper=upper,dropmax=(v.sum()-v.max())/(len(v)-1))
        print(out);output.append(out)
    return output
if __name__=='__main__':
    modes=[(4,0),(4,6),(6,0)]
    out=report('edge4',modes)+report('edge2',modes)+report('entropy2',modes)
    for v in ['fresh4','hall4']:out+=report(v,[(1,0),(1,2),(2,0)])
    writecsv(HERE/'paid.csv',out)
