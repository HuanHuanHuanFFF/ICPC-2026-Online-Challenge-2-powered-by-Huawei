from common import *
from collections import defaultdict
def compute(label):
    records=readcsv(HERE/(label+'.csv'))
    agg=[]
    base={(r['case'],r['seed']):r for r in records if r['mode']=='0'}
    assert len(records)==len(set((r['case'],r['seed'],r['mode']) for r in records))
    for r in records:
        if r['mode']=='0':continue
        ref=base[r['case'],r['seed']]
        assert all(r[k]==ref[k] for k in ['input_sha','source','seconds'])
        c=fn(r['case']);B=int(c.read_bytes()[:100].split()[2])
        x=float(ref['score']);y=float(r['score'])
        note=dict(case=r['case'],seed=int(r['seed']),mode=int(r['mode']),d=y-x)
        if min(x,y)>0:
            g=np.log(float(r['quality'])/float(ref['quality']))
            e=.002*(float(ref['E'])-float(r['E']))
            cost=(int(ref['cost'])-int(r['cost']))/B
            w=x if abs(g+e+cost)<1e-8 else (y-x)/(g+e+cost)
            assert abs(g+e+cost-np.log(y/x))<1e-9
            note.update(gain=g*w,risk=e*w,cost=cost*w)
        a=list(map(float,r['err'].split()));b=list(map(float,ref['err'].split()))
        if len(a)==len(b)==7 and min(b[4:])>0:
            note.update(chains=a[4]/b[4],steps=a[5]/b[5],scans=a[6]/b[6])
        agg.append(note)
    writecsv(HERE/(label+'-pairs.csv'),agg)
    for mode in sorted(set(r['mode'] for r in agg)):
        bycase=defaultdict(list)
        sub=[r for r in agg if r['mode']==mode]
        for r in sub:bycase[r['case']].append(r['d'])
        means=np.array([statistics.mean(v) for v in bycase.values()])
        print(mode,'cases',len(means),'means',means.round(6),'mean',means.mean().round(6),'wins',sum(r['d']>0 for r in sub))
        print({k:round(statistics.mean(r[k] for r in sub if k in r),5) for k in sub[0] if k not in ['case','seed','mode']})
if __name__=='__main__':
    for label in sys.argv[1:]:compute(label)
