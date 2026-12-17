"""Exploratory noise and outliers among two ordinary-path relatives, after E2."""
from lab import *
E=HERE/'evidence'
def compare2():
    r=read(E/'e2-results.csv');suite=read(E/'e2-inputs.csv')
    obs={(x['case'],x['v'],int(x['index'])):float(x['points']) for x in r}
    out=[];items=[]
    for q in suite:
        c=q['case'];g={v:np.array([obs[c,v,i] for i in range(3)]) for v in ['V208','V209','V213','AL262']}
        z=(g['V213']+g['V209'])*.5;d=g['V213']-g['V209']
        items.append(dict(case=c,panel=q['panel'],family=q['family'],sibling=d.mean(),sibling_rms=np.mean(d*d)**.5,
                        both_vs_base=np.mean(z-g['AL262']),both_vs_parent=np.mean(z-g['V208']),same=int(np.sum(abs(d)<1.e-10))))
    for name in ['standard','structure','shift','all']:
        a=[x for x in items if x['panel']==name or name=='all']
        for key in ['sibling','both_vs_base','both_vs_parent']:
            d=np.array([x[key] for x in a]);n=len(d)
            lo,hi=np.quantile(np.random.default_rng(4540211).choice(d,(20000,n)).mean(axis=1),[.025,.975])
            row=dict(panel=name,metric=key,n=n,low=lo,mean=d.mean(),high=hi,median=np.median(d),absolute=np.mean(abs(d)),wins=np.sum(d>1.e-10),
                largest=a[np.argmax(d)]['case'],smallest=a[np.argmin(d)]['case'],remove=np.sort(d)[:-1].mean())
            out.append(row);print(name,key,*(round(row[k],6) for k in ['low','mean','high','absolute','wins']))
    write(E/'e2-siblings.csv',items);write(E/'e2-differences.csv',out)
if __name__=='__main__':compare2()
