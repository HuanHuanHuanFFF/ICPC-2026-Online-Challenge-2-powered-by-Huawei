"""C57. Test a singleton-only specialization against C56 and sweep fixed coefficients."""
from unseen import *
def generate():
    hdr=(here/'market.hpp').read_text()
    a=hdr.index('        int v=0;')
    b=hdr.index('    }',a)
    hdr=hdr[:a]+'        return a.count();\n'+hdr[b:]
    hdr=hdr.replace('k=cuts.size()+1;','k=cuts.size()+1;assert(n==k);')
    (out/'fast.hpp').write_text(hdr)
    t=(here/'unseen.cpp').read_text().replace('"market.hpp"','"fast.hpp"')
    t=t.replace('model<6','model<30').replace('model&1','model<6&&(model&1)')
    t=t.replace('            z.load(0,model>=2?.05:0.,model>=4?.2:0.);','''            double span[]={.01,.02,.05,.1,.2,.5},fees[]={0,.2,.5,1.};
            if(model<6)z.load(0,model>=2?.05:0.,model>=4?.2:0.);
            else z.load(0,span[(model-6)/4],fees[(model-6)%4]);''')
    p=out/'scales.cpp';p.write_text(t);dest=out/'scales.exe'
    assert not run(['g++','-std=gnu++23','-O3','-I.',str(p),'-o',str(dest)],28)
    assert not run([str(dest),str(out/'AL262-roots'),str(out/'unseen.txt'),str(out/'scales.csv')],36)
def summarize():
    x=read(out/'scales.csv')
    key=lambda r:(r['case'],r['k'],r['model'])
    a={key(r):r for r in x}
    assert len(a)==64*30*3
    for q in read(out/'unseen.csv'):
        t=a[key(q)]
        for s in ['eligible','missing','picks','found']:assert t[s]==q[s]
    rows=[]
    for phase in [0,1]:
        for model in range(30):
            for k in [1,3,10]:
                z=[r for r in x if int(r['model'])==model and int(r['k'])==k and int(r['case'][:4]!='dev0')==phase]
                w=lambda v:np.array([float(r[v]) for r in z])
                delay=(w('geometry')+w('compute')+w('rank'))*1.e-6
                row=dict(phase=phase,model=model,k=k,n=len(z),missing=w('missing').sum(),candidate=w('eligible').sum(),offer=w('picks').sum(),hit=w('found').sum(),exact=(w('missing')==w('found')).sum(),ms=delay.mean(),maxms=delay.max())
                if model>=6:row['span']=[.01,.02,.05,.1,.2,.5][(model-6)//4];row['fee']=[0,.2,.5,1.][(model-6)%4]
                else:row['span']=.05 if model>=2 else 0.;row['fee']=.2 if model>=4 else 0.
                rows.append(row)
    best=max((r for r in rows if r['phase']==0 and r['model']>=6 and r['k']==1),key=lambda a:(a['hit'],-a['offer']))
    print(best)
    for r in rows:
        if r['phase']==1 and r['model'] in [0,4,5,best['model']]:print(*(round(float(q),5) for q in r.values()))
    save(out/'scales-summary.csv',rows)
if __name__=='__main__':
    if '--build' in sys.argv:generate()
    summarize()
