from exp import *
import statistics as st
from collections import defaultdict as dd

def probe(name):
    rows=list(csv.DictReader((out/(name+'.csv')).open()))
    keys=sorted({int(r['mode']) for r in rows})
    for k in keys:
        d=[r for r in rows if int(r['mode'])==k]
        print(k,sum(int(r['count']) for r in d),*[round(st.mean(float(r[x]) for r in d),5) for x in ('time','rsq','rho','raw','credit','peak','eligible')])
    for c in cases:
        d=[r for r in rows if r['name'].endswith('-'+c)]
        print(c,*(round(st.mean(float(r['eligible']) for r in d if int(r['mode'])==k),4) for k in keys))

def full(name):
    rows=list(csv.DictReader((out/(name+'.csv')).open()))
    keys=sorted({r['mode'] for r in rows})
    print(len(rows),'valid',sum(int(r['valid']) for r in rows),'max',max(float(r['time']) for r in rows),keys)
    graphs=dd(lambda:dd(dict))
    for r in rows: graphs[r['name']][r['mode']][int(r['round'])]=float(r['points'])
    for mode in keys:
        if mode=='v11':continue
        ds=[];rr=dd(float)
        for k,d in graphs.items():
            x=d[mode];y=d['v11']
            z=[x[i]-y[i] for i in x if i in y]
            if not z: continue
            for i in x:
                if i in y: rr[i]+=x[i]-y[i]
            print(mode,k,len(z),round(st.mean(z),6),*[round(d,4) for d in z])
            ds.append(st.mean(z))
        if ds:print(mode,len(ds),sum(d>0 for d in ds),sum(ds),sum(ds)-max(ds),rr)
if __name__=='__main__':
    if len(sys.argv)>2: full(sys.argv[1])
    else:probe(sys.argv[1])
