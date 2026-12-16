"""Can a single early trajectory approximate independent short-run consensus?"""
from rank import *
times=(.1,.25,.44,.7,1.,1.75,3.,5.)
def clocks(r):
    tr=records(r)
    assert r['seconds']==5
    n=len(r['order'])
    ix=np.maximum(0,tr['t'].searchsorted(times,side='right')-1)
    assert tr['t'][0]<=times[0]
    return np.argsort(tr['a'][ix],axis=1),tr['phase'][ix]
def ranks(case,rows):
    by={(r['version'],r['seed']):r for r in rows}
    short=[r for r in rows if r['seconds']==5]
    mat,ti=run_tool(case,short,12)
    snapshots=[clocks(r) for r in short]
    out=[]
    for i,r in enumerate(short):
        v=r['version'];a=np.array(r['order'])-1
        others=[j for j,q in enumerate(short) if q['version']==v and q['seed']!=r['seed']]
        assert len(others)==4
        l=by[v,SEED[7]]
        y=arc_counts([l['order']])[a[:-1],a[1:]]
        raw,w,sj,sh,dj,dh,part,scale,span,cone=mat[i].T
        z=(w-dj-dh)/scale
        def dist(j):return abs(np.diff(snapshots[j][0][:,a],axis=1)-1)
        d=dist(i);ds=np.stack([dist(j) for j in others])
        for t,sec in enumerate(times):
            f=(ds[:,t,:]==0).sum(axis=0)
            freq=(d[:t+1,:]==0).mean(axis=0)
            far=-np.log(1.+d[t]/4.)
            alt=-np.log(1.+ds[:,t,:]/4.)
            exact=(d[t]==0)
            single=(ds[0,t,:]==0)
            vals={'W':w,'joint':z,'own_hit':exact,'own_dist':far,'own_count':freq,'external1':single,
                  'external4':f,'ext_dist':alt.mean(axis=0),'zw':z+.35*exact,
                  'zf':z+.22*far,'zfreq':z+.55*freq,'zext':z+.35*single,'zalt':z+.22*alt[0]}
            rec=dict(case=case,version=v,seed=r['seed'],sec=sec,hit=exact.mean(),exthit=single.mean(),phase=int(snapshots[i][1][t]))
            for name,x in vals.items():rec[name]=auc(x.astype(float),y)
            out.append(rec)
    return out
def show(out):
    keys=list(out[0])[4:6]+list(out[0])[7:]
    print('rows',len(out),'graphs',len(set(r['case'] for r in out)))
    print('time',' '.join(keys))
    for t in times:
        h=[r for r in out if r['sec']==t]
        print(t,' '.join('%.4f'%np.nanmean([r[k] for r in h]) for k in keys))
def compute(limit,save):
    by=collections.defaultdict(list)
    for r in load('ref'):by[r['case']].append(r)
    out=[]
    for case,kind,n,s in list(spec('dev'))[:limit]:
        if len(by[case])==24:out.extend(ranks(case,by[case]))
    show(out)
    if save:table(save,out)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--limit',type=int,default=16)
    p.add_argument('--save',type=Path)
    a=p.parse_args()
    compute(a.limit,a.save)
