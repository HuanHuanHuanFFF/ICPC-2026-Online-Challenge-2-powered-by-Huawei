"""T99. Predict the next record using only current and older successors."""
from junction import *
def contract(p,seq):
    # Cycles are read in first-visit order. Open each immediately before its
    # earliest-visited vertex, keep every other edge, connect in that order.
    seen=[False]*len(p);out=[];count=0
    for a in seq:
        if seen[a]:continue
        count+=1
        while not seen[a]:
            out.append(a);seen[a]=True;a=p[a]
    assert len(out)==len(p) and out[0]==0
    return count,out
def main():
    E=HERE/'evidence';raw=read(E/'novelty.csv')
    observed=[];wins=[]
    for c in dev():
        group=[x for x in raw if x['case']==c]
        if not group:continue
        z,h=run.readcase(c)
        p=loadraw(c,100,7,z.n)['a'].astype(int)
        table=arcs(p);v=np.arange(z.n+1);order=np.pad(p,[(0,0),(1,0)]).tolist()
        for x in group:
            i=int(x['index']);B=table[i-1];visit=order[i-1]
            for lag in [1,2,4,12,32,64]:
                if i<=lag:continue
                A=table[i-1-lag]
                f=np.argsort(A)[B];Z=B[f]
                d=len(B)-contract(f.tolist(),visit)[0]
                k,w=contract(Z.tolist(),visit)
                dst=np.empty_like(Z);dst[w]=w[1:]+[0]
                assert np.sum(Z!=dst)==(k if k>1 else 0)
                rank=d-(k-1);assert rank>=0 and rank%2==0
                q=bench.score(z,np.array(w[1:])-1);ok=q['status']=='ok'
                old=float(x['before']);gain=q['score']-old if ok else 0.
                # The future is read only after the candidate is finalized.
                C=table[i];need=C!=B;mark=A!=B;novel=mark&(A!=Z)
                assert np.array_equal(mark,B!=Z)
                if gain>1.e-9:wins.append(dict(case=c,input_sha=h,key=i,lag=lag,score=q['score'],gain=gain,order=' '.join(map(str,w[1:]))))
                observed.append(dict(case=c,key=i,group=x['kind'],gap=x['interval'],lag=lag,changed=int(mark.sum()),target=int(need.sum()),rank=rank,d=d,
                    circles=k,old_hits=int((need&(C==A)).sum()),pred=int((need&(C==Z)).sum()),novel=int(novel.sum()),
                    novel_hits=int((need&novel&(C==Z)).sum()),closed_hits=int((need&(C==dst)).sum()),closed_size=int((dst!=B).sum()),
                    status=q['status'],gain=gain))
    write(E/'t99-records.csv',observed)
    if wins:write(E/'t99-wins.csv',wins)
    stats=[]
    for key in ['all','burst','wait','other']:
        for lag in [1,2,4,12,32,64]:
            v=[x for x in observed if (key=='all' or x['group']==key) and x['lag']==lag]
            g=dict(group=key,lag=lag,n=len(v),single=sum(x['circles']==1 for x in v),legal=sum(x['status']=='ok' for x in v),
                   better=sum(x['gain']>1.e-9 for x in v),median=np.median([x['circles'] for x in v]),
                   **{k:sum(x[k] for x in v) for k in ('changed','target','old_hits','pred','novel','novel_hits','closed_hits','closed_size')})
            stats.append(g)
            if key=='all':print(g)
    write(E/'t99-groups.csv',stats)
if __name__=='__main__':main()
