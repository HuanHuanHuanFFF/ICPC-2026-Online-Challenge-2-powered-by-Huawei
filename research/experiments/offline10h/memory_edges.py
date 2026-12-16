"""T19. Exposure of future record edges to past only and to independent short searches."""
from novelty import *
def loadraw(c,secs,idx,n):
    p=CACHE/'runs'/'ref'/(run.key(('AL262',c,secs,run.SEED[idx]))+'.trz')
    assert sha(p)==json.loads(p.with_suffix('.json').read_text())['trace_sha']
    return run.loadtrace(p.read_bytes(),n)
def analyze():
    full=read(HERE/'evidence'/'novelty.csv')
    result=[]
    for c in dev():
        samples=[q for q in full if q['case']==c]
        if not samples:continue
        z,h=run.readcase(c);n=z.n
        data=loadraw(c,100,7,n)
        v=arcs(data['a'].astype(np.int32))
        a=loadraw(c,5,0,n);b=loadraw(c,5,1,n)
        unordered=np.arange(n+1)
        def matrix(x):
            f=np.zeros((n+1,n+1),np.int16)
            np.add.at(f,(np.broadcast_to(unordered,x.shape),x),1)
            return f
        shortA=matrix(arcs(a['a'].astype(np.int32)))
        shortB=matrix(arcs(b['a'].astype(np.int32)))
        h0=matrix(v[data['t']<=.9]);hwarm=matrix(v[data['t']<9.])
        start=min(int(q['index']) for q in samples)
        old=matrix(v[:start]);cold=matrix(v[(data['t']>=9.)&(np.arange(len(v))<start)])
        for r in samples:
            i=int(r['index']);new=v[i];idx=(unordered,new)
            change=new!=v[i-1]
            assert int(change.sum())==int(r['miss1'])
            curves={'whole':old>0,'same_time':h0>0,'warm':hwarm>0,'cool':cold>0,'repeated':old>=3,'short':shortA>0,'short2':shortB>0,'either':(shortA+shortB)>0,'agree':(shortA>0)&(shortB>0)}
            if float(data['t'][i])<9:
                # History never sees an edge before it occurs. The warm prefix is truncated.
                curves['warm']=old>0
            if float(data['t'][i])<.9:curves['same_time']=old>0
            for name,birth in curves.items():
                hits=birth[idx]&change
                absent=change.sum()-hits.sum();g=float(r['gain'])
                if name=='whole':assert absent==int(r['miss10000'])
                result.append((c,name,r['kind'],float(g),int(change.sum()),int(hits.sum()),int(absent),int(birth.sum()-birth[unordered,v[i-1]].sum())))
            old[idx]+=1
            if data['t'][i]>=9.:cold[idx]+=1
    rows=[]
    for key,g in itertools.groupby(sorted(result,key=lambda z:z[:3]),lambda z:z[:3]):
        subset=list(g);a=np.array([z[3:] for z in subset]);p=a[:,0]
        rows.append(dict(case=key[0],method=key[1],kind=key[2],n=len(a),gain=p.sum(),all=a[:,1].sum(),hit=a[:,2].sum(),paid=(p*(a[:,3]==0)).sum(),one=(p*(a[:,3]<=1)).sum(),pool=a[:,4].sum()))
    write(HERE/'evidence'/'past.csv',rows)
    for k in ['wait','burst','all']:
        for method in sorted(set(x['method'] for x in rows)):
            u=[r for r in rows if r['method']==method and (r['kind']==k or k=='all')]
            s=lambda t:sum(r[t] for r in u)
            print(k,method,*(round(float(s(x)/s(y)),5) for x,y in [('hit','all'),('paid','gain'),('one','gain'),('pool','n'),('hit','pool')]))
if __name__=='__main__':analyze()
