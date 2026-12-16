"""Report costs and opportunities separately for paid runs, preserving invalid rows."""
from paid import *
def work(label,arms):
    path=HERE/(label+'.csv')
    data=readcsv(path)
    out=report(label,arms)
    writecsv(HERE/(label+'-pay.csv'),out)
    base={(r['case'],r['seed']):r for r in data if r['mode']=='0'}
    for mode in sorted(set(r['mode'] for r in data)):
        ok=[r for r in data if r['mode']==mode and r['status']=='ok' and base[r['case'],r['seed']]['status']=='ok']
        tr=lambda x:np.array([list(map(float,r['err'].split())) for r in x])
        a=tr(ok);b=tr([base[r['case'],r['seed']] for r in ok])
        valid=(b[:,-3:]>0).all(axis=1)&(a[:,-3:]>0).all(axis=1)
        z=a.sum(axis=0)
        print(mode,'valid',len(ok),'counters',np.rint(z[1:-3]).astype(int),
              'per chain',np.round(z[1:-3]/z[-3],6),'work',np.round((a[valid,-3:]/b[valid,-3:]).mean(0),5))
if __name__=='__main__':
    for label in sys.argv[1:]:
        arms=[(i,0) for i in [1,2,3,4]]
        if label=='salvage2':arms+=[(1,4),(2,4),(3,4)]
        if label=='salvage4':arms=[(3,0),(3,4),(4,0)]
        if label=='focus4':arms=[(1,0),(1,2),(2,0)]
        work(label,arms)
