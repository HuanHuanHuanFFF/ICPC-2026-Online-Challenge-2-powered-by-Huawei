"""Which new successor ports at a record were truly unavailable to recombination?"""
from lab import *
ARCH=OLD/'findings/reference'
def arcs(x):
    seq=np.pad(x,[(0,0),(1,1)])
    a=np.zeros_like(seq[:,:-1])
    a[np.arange(len(x))[:,None],seq[:,:-1]]=seq[:,1:]
    return a
def transitions():
    summary=read(ARCH/'crossings.csv')
    for row in summary:
        if row['source']!='ref' or row['version']!='AL262' or row['reached']!='True':continue
        c=row['case'];z,h=run.readcase(c)
        f=CACHE/'runs'/'ref'/(run.key(('AL262',c,100,run.SEED[7]))+'.json')
        j=json.loads(f.read_text());assert j['input_sha']==h and j['trace_sha']==sha(f.with_suffix('.trz'))
        a=run.loadtrace(f.with_suffix('.trz').read_bytes(),z.n);x=a['a'].astype(np.int32)
        p=x-1;g=z.Q+z.s[p[:,:-1],p[:,1:]].sum(1);risk=z.r[p[:,:-1],p[:,1:]].sum(1)
        o=z.o[p];cost=(z.L+o.cumsum(1)-o)*z.p[p]+o*z.q[p]
        scores=100*g/(z.Q+100000*(z.n-1))*np.exp(-2.e-6*risk-cost.sum(1)/z.B)
        assert abs(scores[-1]-j['score'])<1.e-8
        edge=arcs(x);nodes=np.arange(z.n+1)
        last=np.full((z.n+1,z.n+1),-100000,np.int32)
        cutoff=len(p)-int(row['events_after'])
        recent=0
        for idx,q in enumerate(edge):
            gap=a['t'][idx]-a['t'][idx-1]
            if gap>=1:recent=5;kind='wait'
            elif recent>0:kind='burst';recent-=1
            else:kind='other'
            if idx>=cutoff:
                ages=idx-last[nodes,q]
                n=int(np.count_nonzero(ages>1))
                y=edges_old=edge[idx-1]
                marker=np.arange(len(q));prev=marker.copy();prev[y]=marker
                # Successor permutation of preceding versus new. Remaining in a cycle
                # are indexed by departure vertex, including source/end 0.
                dest=prev[q];masks=np.zeros(len(q),bool);sizes=[]
                for k in np.nonzero(dest!=marker)[0]:
                    if masks[k]:continue
                    u=k;s=0
                    while not masks[u]:masks[u]=True;s+=1;u=dest[u]
                    sizes.append(s)
                assert sum(sizes)==n
                v=dict(case=c,index=idx,time=a['t'][idx],interval=gap,kind=kind,before=scores[idx-1],after=scores[idx],gain=scores[idx]-scores[idx-1],cycles=len(sizes),largest=max(sizes,default=0))
                for h0 in (1,2,5,20,50,200,10000):v['miss'+str(h0)]=np.count_nonzero(ages>h0)
                yield v
            last[nodes,q]=idx
def summary():
    a=list(transitions());assert len(a)==1665
    write(HERE/'evidence'/'novelty.csv',a)
    rows=[]
    for kind in ['all','wait','burst','other']:
        t=[r for r in a if kind=='all' or r['kind']==kind];gain=sum(r['gain'] for r in t)
        for m in [1,2,5,20,50,200,10000]:
            tag='miss'+str(m)
            vals=[(x[tag],x['gain']) for x in t]
            pct=lambda q:sum(g for d,g in vals if d<=q)/gain
            rows.append(dict(kind=kind,window=m,n=len(vals),gain=gain,med=np.median([v for v,g in vals]),**{'at'+str(q):pct(q) for q in [0,1,2,3,5,10,30]}))
    write(HERE/'evidence'/'novelsum.csv',rows)
    for r in rows:
        if r['window'] in [2,20,10000]:print(*(round(float(x),4) if k!='kind' else x for k,x in r.items()))
if __name__=='__main__':summary()
