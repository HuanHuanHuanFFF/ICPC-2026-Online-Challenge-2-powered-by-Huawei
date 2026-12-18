"""Prior exposure counts at fixed five-second checkpoints. No future record or threshold."""
from scan import *
times=[.44,.75,1.,1.5,2.,2.5,3.,3.5,4.,5.]
def generate(split):
    folder=out/'prior';folder.mkdir(exist_ok=True)
    for case,z,a,arr,pts,cost,g,e in series('AL262','full',lambda c:c.startswith('dev'+split+'-')):
        n=z.n
        edges=a[:,:-1]*n+a[:,1:]
        indexes=np.maximum(0,np.searchsorted(arr['t'],times,side='right')-1)
        with (folder/(case+'.bin')).open('wb') as f:
            for i in indexes:
                assert arr['t'][i]<=times[np.where(indexes==i)[0][0]]+1.e-6
                np.asarray(i,'<i4').tofile(f);np.asarray(pts[i],'<f8').tofile(f)
                for window in [8,32,128,1<<20]:
                    v=edges[max(0,i+1-window):i+1].ravel()
                    c=np.bincount(v,minlength=n*n)[edges[i]]
                    assert c.max()<65536 and c.min()>=1
                    np.asarray(c,'<u2').tofile(f)
def report(path):
    rows=read(out/path)
    v=collections.defaultdict(list)
    for r in rows:
        for cond in ['all',r['j']]:
            v[cond,int(r['mode'])].append(r)
    a=[]
    for (cond,mode),items in sorted(v.items()):
        value=lambda key:np.array([float(r[key]) for r in items])
        gain,remain,ns=value('gain'),value('rem'),value('ns')
        a.append(dict(t=times[int(cond)] if cond!='all' else 'all',mode=mode,roots=len(items),gain=gain.mean(),win=(gain>1e-8).sum(),better=(gain>remain+1.e-8).sum(),usec=ns.mean()*1.e-3,persec=1.e9*gain.sum()/ns.sum(),rem=remain.mean()))
    save(out/('mean-'+path),a)
    for k in [0,1,2,6,7,8,9]:
        g=[r for r in a if r['mode']==k]
        print(k,'avg gains',*[round(r['gain'],5) for r in g],'last mean us',round(g[-1]['usec'],2))
if __name__=='__main__':
    if sys.argv[1].endswith('.csv'):report(sys.argv[1])
    else:generate(sys.argv[1])
