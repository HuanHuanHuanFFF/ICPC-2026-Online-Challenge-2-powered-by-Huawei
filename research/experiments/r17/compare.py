"""Read official totals and compare with historical records on a common 0.001 grid."""
from prepare import a
import csv,sys
from decimal import Decimal as D,ROUND_HALF_UP
def rows(f):return list(csv.DictReader(f.open(encoding='utf-8-sig')))
def q(x):return D(x).quantize(D('.001'),rounding=ROUND_HALF_UP)
def read():
    data={}
    for folder in [a.parent/'r16',a]:
        for x in rows(folder/'points.csv'):
            data.setdefault(x['version'],{})[int(x['test'])]=q(x['points'])
    return data
def calc():
    d=read()
    hist={int(x['test']):max(q(x['historical_record']),q(x['current_record'])) for x in rows(a.parent/'r16/coverage.csv')}
    assert sum(hist.values())==D('912.453')
    online=rows(a/'online.csv')
    versions=[z['version'] for z in online if z['official']]
    out=[]
    for k in hist:
        top=max(d[v][k] for v in versions)
        out.append(dict(test=k,history=hist[k],best=top,versions=' '.join(v for v in versions if d[v][k]==top),gain=max(D(0),top-hist[k])))
    with (a/'coverage.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(out[0]),lineterminator='\n')
        w.writeheader();w.writerows(out)
    print('envelope',sum(hist.values())+sum(x['gain'] for x in out),[(x['test'],str(x['gain']),x['versions']) for x in out if x['gain']])
    for v in versions[-3:]:
        for base in ['V131','V131.2',*sys.argv[1:]]:
            z=[d[v][i]-d[base][i] for i in hist]
            print(v,base,sum(t>0 for t in z),z.count(0),sum(t<0 for t in z),'rounded sum change',sum(z))
if __name__=='__main__':calc()
