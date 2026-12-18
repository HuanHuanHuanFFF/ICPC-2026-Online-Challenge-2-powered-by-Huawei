"""One numerical table for comparisons cited by H3. The independent unit is an input."""
from lab import *
def compare(label,a,b):
    r=read(HERE/'evidence'/(label+'.csv'))
    def values(k):
        return {(x['case'],x['seed']):float(x['score']) if x['status']=='ok' else 0. for x in r if x['version']==k}
    u,v=values(a),values(b);assert u and set(u)==set(v)
    g=collections.defaultdict(list)
    for (c,k),t in u.items():g[c].append(v[c,k]-t)
    m=np.array([np.mean(g[c]) for c in sorted(g)])
    low,high=np.quantile(np.random.default_rng(6297823).choice(m,(4000,len(m))).mean(1),[.025,.975])
    return dict(batch=label,base=a,arm=b,pairs=len(v),n=len(m),wins=int(sum(m>0)),losses=int(sum(m<0)),avg=m.mean(),median=np.median(m),lo=low,hi=high,drop_best=np.sort(m)[:-1].mean(),best=sorted(g)[np.argmax(m)],max_gain=m.max(),worst=sorted(g)[np.argmin(m)],min_gain=m.min())
if __name__=='__main__':
    tasks={'t16b':([0,7],[4,8]),'t23':([0],[6]),'t25b':([0,10],[1,6,13]),'t27b':([0,13],[1,2,3,6]),'t31':([0,3],[1,2,7]),'t31b':([0,1],[2,3]),'t32':([0,12],[1,2,3,5,8])}
    groups=[]
    for name,(base,arms) in tasks.items():
        prefix='T13B' if name=='t13c' else 'T16' if name=='t16b' else 'T25' if name=='t25b' else name.upper()
        for i,j in itertools.product(base,arms):
            groups.append(compare(name,prefix+'_'+str(i),prefix+'_'+str(j)))
    write(HERE/'evidence/h3-effects.csv',groups)
    for r in groups:
        if r['batch'] in ('t31b','t16b'):print(r['base'],r['arm'],r['pairs'],r['wins'],*[round(r[k],6) for k in ['avg','lo','hi','drop_best']])
