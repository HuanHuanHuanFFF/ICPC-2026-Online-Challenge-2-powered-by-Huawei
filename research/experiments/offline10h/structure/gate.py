"""Paired active versus disabled and price-erased controls, grouped by complete instance."""
from common import *
from collections import defaultdict
def run(label):
    data=defaultdict(dict)
    for r in readcsv(HERE/(label+'.csv')):
        data[r['case'],int(r['seed'])][int(r['mode'])]=r
    result=[]
    for (c,s),arms in sorted(data.items()):
        a,b,u=[arms[j] for j in range(3)]
        T=b['err'].split();U=u['err'].split()
        note=dict(case=c,seed=s,shortage=int(T[3]),control=int(U[3]),active=int(float(T[2])>0),control_would=int(float(U[2])>0),vs_base=float(b['score'])-float(a['score']),vs_erased=float(b['score'])-float(u['score']),noise=float(u['score'])-float(a['score']))
        result.append(note)
    writecsv(HERE/(label+'-gate.csv'),result)
    for name,g in [('all',result),('both',[r for r in result if r['active'] and r['control_would']]),('neither',[r for r in result if not (r['active'] or r['control_would'])]),('different',[r for r in result if r['active']!=r['control_would']])]:
        if not g:continue
        print(name)
        for field in ['vs_base','vs_erased','noise']:
            bycase=defaultdict(list)
            for r in g:bycase[r['case']].append(r[field])
            a=np.array([statistics.mean(v) for v in bycase.values()])
            rng=np.random.default_rng(781091)
            v=rng.choice(a,size=(10000,len(a))).mean(axis=1)
            print(field,len(g),sum(r[field]>0 for r in g),len(a),sum(a>0),round(a.mean(),6),np.quantile(v,[.025,.975]),round((a.sum()-a.max())/max(1,len(a)-1),6))
if __name__=='__main__':run(sys.argv[1])
