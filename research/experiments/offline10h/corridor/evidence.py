"""Compact archive for the local readouts. Writes only the selected folder."""
from scan import *
def collect(where):
    where.mkdir(parents=True,exist_ok=True)
    a=read(out/'AL262-after.csv')
    assert len(a)==1665 and len({r['case'] for r in a})==54
    assert len(list((out/'AL262-after').glob('*.bin')))==60
    names=['delay','delta','age','width','d','bw','maxcyc','numcyc','blind','reach','calls','changed']
    v={k:np.array([float(r[k]) for r in a]) for k in names}
    dt=v['delay'];ds=v['delta'];age=v['age']
    b=[]
    for label,mask in [('all',dt>=-1e-6),('delayed',dt>=1),('chasm',dt>=5),('adjacent',age==1),('first5',(age>0)&(age<=5)),('warm',age<0),('burst',dt<.01),('single',v['calls']==0)]:
        p=ds[mask]
        def med(a):
            idx=np.argsort(a[mask]);w=np.cumsum(p[idx])
            return float(a[mask][idx[np.searchsorted(w,w[-1]/2)]])
        b.append(dict(label=label,events=mask.sum(),seconds=dt[mask].sum(),total=p.sum(),**{k:med(v[k]) for k in names[3:]},**{t:np.sum(p*(v[k][mask]<=z))/p.sum() for t,k,z in [('w5','width',5),('bw5','bw',5),('d10','d',10),('d16','d',16),('cyc1','numcyc',1)]}))
    save(where/'geometry.csv',b);save(where/'pairs.csv',a)
    for file in ['assists.csv','market-summary.csv','summary-subsets.csv','mean-early0.csv','c10a-summary.csv','c11a-summary.csv','c11b-summary.csv','summary-restrict.csv','project-summary.csv','project-pairs.csv','pareto-summary.csv','panels-summary.csv','wider-summary.csv','checked.csv','summary-c20.csv','replay.csv','partial-summary.csv','wider.csv','signs-summary.csv','summary-gap0.csv','summary-gapall.csv','summary-movers.csv','c31-summary.csv']:
        if (out/file).exists():save(where/file,read(out/file))
    b=collections.defaultdict(collections.Counter)
    with (out/'c3.csv').open() as f:
        for r in csv.DictReader(f):
            d=b[(r['case'],int(r['arm']))];d['samples']+=1
            if int(r['valid']):
                d['paid']+=1
                for key in ['d','peak','versusPrior','versusTop','delta','over','global','clip','ns','tests']:d[key]+=float(r[key])
                for key in ['peak','over','global']:d[key+'Hit']+=float(r[key])>1.e-8
    rows=[]
    fields='samples paid d peak versusPrior versusTop delta over global clip ns tests peakHit overHit globalHit'.split()
    for (case,arm),d in sorted(b.items()):
        rows.append(dict(case=case,arm=arm,**{k:d[k] for k in fields}))
    save(where/'chain.csv',rows)
    for run in ['c4b','c6a','c9a','c12a','c16a','c16b','c23a','c29a','c30a','c30b','c33a','c34a']:
        f=out/(run+'-scores.csv')
        if f.exists():save(where/(run+'.csv'),read(f))
    if (out/'block-summary.csv').exists():save(where/'block-summary.csv',read(out/'block-summary.csv'))
if __name__=='__main__':
    collect(out/'summary')
