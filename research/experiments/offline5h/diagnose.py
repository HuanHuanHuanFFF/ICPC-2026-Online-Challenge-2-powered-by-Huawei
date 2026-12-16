"""Aggregate intervention frequency, computer load and same-binary controls."""
from trial import *
def diagnostics(dest,labels):
    out=[]
    for label in labels:
        data=load(label);by=collections.defaultdict(list)
        for r in data:by[r['version']].append(r)
        for v,rr in sorted(by.items()):
            ratio=np.array([r['cpu']/r['wall'] for r in rr])
            row=dict(label=label,version=v,n=len(rr),median_cpu_share=np.median(ratio),cpu_share_min=min(ratio),slow=int((ratio<.9).sum()),
                opens=0,multiple=0,switched=0,share=0,depth=0,heat_loss=0,ap_time=0)
            if label.startswith('r29'):
                p=np.array([list(map(float,r['diagnostics'].splitlines()[0].split()[1:])) for r in rr])
                x,y,z,t,l=p.sum(axis=0)
                row.update(opens=int(x),multiple=int(y),switched=int(z),share=z/max(1,x),depth=l/max(1,z),heat_loss=t/max(1,z))
            if label=='r30':
                row['ap_time']=np.mean([float(r['diagnostics'].split()[1]) for r in rr])
            out.append(row)
            if label.startswith('r29') and v.split('_')[-1] in ('1','8'):print(label,v,*(round(row[k],5) for k in ['share','depth','heat_loss','median_cpu_share']))
    if dest:table(dest,out)
def compare_double(label,base,control,versions):
    data=load(label);by=collections.defaultdict(dict)
    for r in data:by[r['case'],r['seed']][r['version']]=r
    out=[]
    for name in versions:
        for idx in range(3):
            delta=[];groups=collections.defaultdict(list)
            for (case,seed),rows in by.items():
                q=rows[base];t=rows[name];c=rows[control]
                assert q['input_sha']==t['input_sha']==c['input_sha'] and q['exe_sha']==t['exe_sha']==c['exe_sha']
                if label=='r28full':assert base=='R28_0' and control=='R28_00'
                d=t['score']-[q['score'],c['score'],.5*(q['score']+c['score'])][idx]
                groups[case].append(d);delta.append(d)
            arr=np.array([np.mean(g) for g in groups.values()])
            lo,hi=bootstrap(arr)
            pair=[base,control,'both'][idx]
            row=dict(label=label,version=name,base=pair,n=len(delta),graphs=len(groups),mean=np.mean(delta),lower=lo,upper=hi,
               median=np.median(delta),positive=int((arr>1.e-9).sum()),tie=int((abs(arr)<=1e-9).sum()))
            if pair=='both':print(label,name,pair,len(delta),row['positive'],np.round([row['mean'],lo,hi],6))
            out.append(row)
    return out
def clocks(dest):
    lines=[]
    for d in sorted((WORK/'runs').iterdir()):
        f=d/'load.tsv'
        if not f.is_file():continue
        rows=[]
        for l in f.read_text().splitlines():
            a=l.split()
            if len(a)==7:
                try:rows.append([float(x) for x in a[1:]])
                except ValueError:pass
        if not rows:continue
        a=np.array(rows)
        lines.append(dict(label=d.name,n=len(rows),median_load=np.median(a[:,0]),p95=np.percentile(a[:,0],95),
             max_load=max(a[:,0]),min_free=min(a[:,1]),median_free=np.median(a[:,1]),max_active=max(a[:,4]),
             n_below1000=int((a[:,1]<1000).sum()),n_paused=int(((a[:,4]==0)&(a[:,5]>0)).sum())))
    if dest:table(dest,lines)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--confirm',action='store_true');p.add_argument('--save',type=Path)
    o=p.parse_args()
    tags=['r29','r29full']+(['r29confirm'] if o.confirm else [])
    diagnostics(o.save/'activity.csv' if o.save else None,['r27','r28','r28full']+tags+['r30'])
    result=compare_double('r28full','R28_0','R28_00',['R28_2','R28_3'])
    for tag in tags:result+=compare_double(tag,'R29_0','R29_10',['R29_1','R29_8'])
    if o.save:table(o.save/'contrasts.csv',result)
    clocks(o.save/'load.csv' if o.save else None)
