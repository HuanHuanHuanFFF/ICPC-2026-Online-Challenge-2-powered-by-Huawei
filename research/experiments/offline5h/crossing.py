"""Phase budget and the first recorded order beating five complete short runs."""
from analyze import *
X=[.09,.15,.30,.50,.70,.82,.87,.90,.95,.98]
def examine(dest=None):
    base=load('ref')
    data=sorted(base+load('repeat100')+load('focus'),key=lambda r:(r['case'],r['version'],r['seconds'],r['seed']))
    by=collections.defaultdict(list)
    for r in base:
        if r['seconds']==5:by[r['case'],r['version']].append(r)
    phases=[];report=[]
    for r in data:
        c=r['case'];v=r['version'];sec=r['seconds']
        short=by[c,v];assert len(short)==5
        source='ref' if sec<100 or r['seed']==SEED[7] else 'focus' if sec==300 else 'repeat'
        group=dict(source=source,case=c,version=v,seconds=sec,seed=r['seed'])
        t=records(r)
        idx=[max(0,int(t['t'].searchsorted(f*sec,side='right'))-1) for f in X]
        idx.extend(np.where(t['phase']<=i)[0][-1] for i in [1,2,3])
        if sec>=100:
            t,full,*_=events(r);vals=full[idx]
        else:
            z=readcase(c)[0]
            vals=replay(z,t[sorted(idx)])[0][np.argsort(np.argsort(idx))]
        row={k:r['score']-z for k,z in zip(['f'+str(round(f*100)) for f in X]+['after1','after2','after3'],vals)}
        phases.append(dict(**group,**row,last=t['t'][-1]/sec))
        if sec<100:continue
        best=max(short,key=lambda s:s['score']);first=next(s for s in short if s['seed']==SEED[0])
        a=t['a'].astype(np.int32)-1
        n=a.shape[1];goal=a[-1]
        freq=arc_counts([q['order'] for q in short])
        occ=freq[goal[:-1],goal[1:]]
        # For each terminal edge find the first record after which it never disappears.
        rank=np.argsort(a,axis=1)[:,goal].astype(np.int16)
        same=np.diff(rank,axis=1)==1
        stable=len(t)-np.argmax(~same[::-1],axis=0)
        stable[np.all(same,axis=0)]=0
        assert np.max(stable)<len(t)
        ids=np.flatnonzero(full>=best['score']-1e-9);j=int(ids[0]) if len(ids) else len(t)-1
        ix=np.flatnonzero(full>=first['score']-1e-9)
        values=dict(first=first['score'],best=best['score'],final=r['score'],reached=bool(len(ids)),reached_first=bool(len(ix)),
           t_first=float(t['t'][ix[0]]) if len(ix) else '',t_cross=float(t['t'][j]) if len(ids) else '',
           remaining=r['score']-full[j],new=int((occ==0).sum()),always=int((occ==5).sum()),
           stable50=np.median(t['t'][stable])/sec,stable90=np.percentile(t['t'][stable],90)/sec,
           final_at_cross=same[j].mean(),stable_at_cross=(stable<=j).mean(),events_after=len(t)-1-j)
        for k,mask in [('new',occ==0),('all5',occ==5)]:
            values['final_'+k+'_at_cross']=int((same[j]&mask).sum())
            values['stable_'+k+'_at_cross']=int(((stable<=j)&mask).sum())
        report.append(dict(**group,**values))
    for key in sorted({(a['source'],a['seconds'],a['version']) for a in phases}):
        chosen=[a for a in phases if (a['source'],a['seconds'],a['version'])==key]
        print(*key,len(chosen),*(round(np.mean([q[b] for q in chosen]),5) for b in ['f9','f15','f50','after1','after2','after3','last']),flush=True)
    for typ in ['ref','repeat','focus']:
        seq=[q for q in report if q['source']==typ]
        hit=[q for q in seq if q['reached']]
        print(typ,len(seq),'reach',len(hit),'median crossing',np.median([q['t_cross'] for q in hit]),
              'at_cross',*(round(np.mean([q[a] for q in hit]),5) for a in ['remaining','final_at_cross','stable_at_cross','events_after']),
              'stable50/90',*(round(np.mean([q[a] for q in seq]),5) for a in ['stable50','stable90']))
        print('new,at,stable,all5,at,stable',*[sum(q[k] for q in hit) for k in ['new','final_new_at_cross','stable_new_at_cross','always','final_all5_at_cross','stable_all5_at_cross']])
    if dest:
        table(dest/'phases.csv',phases);table(dest/'crossings.csv',report)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--folder',type=Path);a=p.parse_args();examine(a.folder)
