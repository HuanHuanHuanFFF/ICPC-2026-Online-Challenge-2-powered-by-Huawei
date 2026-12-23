"""All and only single two-task transpositions from the two archived endpoints."""
from readback import (HERE,PANEL,ARCH,Graph,Pair,inv,movement,rows,read,word_sha,
                      np,json,sys,sha256,D,fixed_script)
from cartesian import rational


def setup():
    rec=read(PANEL/'observed.tsv')[165]
    assert rec['case']=='dev-chain-braid-02' and int(rec['n'])==463
    a,b=[tuple(map(int,(ARCH/'worked'/f'{q}.txt').read_text().split())) for q in ('A','B')]
    assert (word_sha(a),word_sha(b))==(rec['A'],rec['B'])
    g=Graph(rec['case'],rec['graph'],a)
    return Pair(g,a,b,(0,1))


def check_swaps(p,origin):
    g=p.g
    n=g.n
    indices=np.arange(1,n+1,dtype=np.int32)
    lx,rx=np.triu_indices(n,1)
    total=len(lx)
    assert total==106953
    digest=sha256()
    windows=np.zeros(total,dtype=np.bool_)
    original=np.zeros_like(windows)
    endpoint=np.zeros_like(windows)
    common=np.zeros_like(windows)
    bills=np.empty((total,3),dtype=np.int64)
    for lo in range(0,total,512):
        hi=min(total,lo+512)
        s=slice(lo,hi)
        w=np.tile(np.asarray(origin,dtype=np.int32),(hi-lo,1))
        ids=np.arange(len(w))
        a,b=(ids,lx[s]),(ids,rx[s])
        w[a],w[b]=w[b],w[a]
        pos=np.zeros((len(w),n+1),np.int32)
        pos[ids[:,None],w]=indices
        assert np.all(pos[:,1:]>0)
        windows[s]=np.all((g.l<=pos[:,1:])&(pos[:,1:]<=g.r),axis=1)
        original[s]=np.all(pos[:,g.f]<pos[:,g.t],axis=1)
        endpoint[s]=np.all((p.lo<=pos[:,1:])&(pos[:,1:]<=p.hi),axis=1)
        common[s]=np.all(pos[:,p.x]<pos[:,p.y],axis=1)
        # Forward propagation independent of the suffix accounting in readback.
        tokens=g.L+np.cumsum(g.O[w],axis=1)-g.O[w]
        bills[s,0]=g.Q+g.G[w[:,:-1],w[:,1:]].sum(axis=1)
        bills[s,1]=(g.p[w]*tokens+g.O[w]*g.q[w]).sum(axis=1)
        bills[s,2]=g.R[w[:,:-1],w[:,1:]].sum(axis=1)
    raw=windows & original
    assert np.all(~(endpoint&common)|raw)
    held=bills[:,1]<=g.B
    thresholds=p.high(bills)
    h0,c0,r0=map(int,p.base)
    # Verify every original structural neighbor's score threshold using rationals.
    for j in np.flatnonzero(raw):
        assert bool(thresholds[j])==rational(*map(int,bills[j]),h0,c0,r0,g.B)
    packed=np.column_stack((lx+1,rx+1,bills,windows,original,endpoint,common,held,thresholds))
    digest.update(packed.astype('<i8',copy=False).tobytes())
    rec=dict(tested=total,window=int(windows.sum()),dag=int(original.sum()),bill_sha=digest.hexdigest())
    upper=[]
    for title,mask in [('original',raw),('plus_intervals',raw&endpoint),
                       ('plus_common',raw&common),('both',raw&endpoint&common)]:
        valid=mask&held
        hi=valid&thresholds
        in_scope=np.flatnonzero(valid)
        scores={int(i):p.g.score(bills[i]) for i in in_scope}
        assert sum(v>=p.low for v in scores.values())==hi.sum()
        stats=dict(structural=int(mask.sum()),legal=int(valid.sum()),above=int(hi.sum()))
        if scores:
            best=max(scores,key=scores.get)
            base=tuple(map(int,bills[best]))
            # The winner is unique. No rounded ordering is relied on.
            assert all(i==best or not rational(*map(int,bills[i]),*base,g.B) for i in scores)
            stats['highest']=str(scores[best])
            stats['margin']=str(scores[best]-p.low)
            stats['positions']=[int(lx[best]+1),int(rx[best]+1)]
        rec[title]=stats
    for i in np.flatnonzero(raw&held&thresholds):
        seq=list(origin)
        a,b=int(lx[i]),int(rx[i])
        seq[a],seq[b]=seq[b],seq[a]
        upper.append(dict(i=a+1,j=b+1,within=bool(endpoint[i]),common=bool(common[i]),
                          bill=bills[i].tolist(),score=str(g.score(bills[i])),sha=word_sha(seq)))
    assert rec['both']['above']==0
    return rec,upper


def paths(p):
    states=rows(HERE/'accepted.jsonl')
    assert len(states)==12
    seq=[tuple(s['word']) for s in states]
    for s,bill in zip(states,p.account(seq)):
        assert int(bill[1])<=p.g.B and p.g.score(bill)>=p.low
        assert word_sha(s['word'])==s['sha']
        assert list(bill)==[s['H'],s['C'],s['R']]
    # The following path is post hoc evidence from a fixed list of 12 words.
    route=[0,3,9,10,4,1]
    steps=[movement(seq[i],seq[j]) for i,j in zip(route,route[1:])]
    for i,j in zip(route,route[1:]):
        assert (seq[i][:263]==seq[j][:263]) != (seq[i][263:]==seq[j][263:])
    assert list(map(max,zip(*steps)))==[125,75,587,75]
    # Every edge entering the terminal B reaches the same lower bounds.
    terminal={i:movement(seq[i],seq[1]) for i in range(12) if i!=1}
    assert list(map(min,zip(*terminal.values())))==[125,75,587,75]
    nondecreasing={0}
    while True:
        new={j for j in range(12) for i in nondecreasing
             if D(states[i]['score'])<=D(states[j]['score']) and
             (seq[i][:263]==seq[j][:263] or seq[i][263:]==seq[j][263:])}
        if new==nondecreasing: break
        nondecreasing=new
    assert 1 not in new
    traces=[]
    for origin in [0,1]:
        begin,end=(p.a,p.b) if origin==0 else (p.b,p.a)
        for mirror in [False,True]:
            script=fixed_script(p.view(begin,1),p.view(end,1),mirror)
            for step,x in enumerate(script,1):
                for j in [9,10]:
                    if x==p.view(seq[j],1):
                        traces.append(dict(id=j,origin=origin,mirror=mirror,step=step))
    return dict(route=route,steps=steps,scores=[states[j]['score'] for j in route],
                entering_B=terminal,nondecreasing_seen=sorted(nondecreasing),sources=traces)


def run():
    p=setup()
    a,aw=check_swaps(p,p.a)
    b,bw=check_swaps(p,p.b)
    path=paths(p)
    print('A',a,'B',b)
    print('one-side path',path)
    return dict(A=a,B=b,above_A=aw,above_B=bw,product=path)


if __name__=='__main__':
    body=(json.dumps(run(),indent=2)+'\n').encode()
    dest=HERE/'neighbors.json'
    if sys.argv[1:]==['--record'] and not dest.exists(): dest.write_bytes(body)
    else: assert dest.read_bytes()==body
    print('neighbors.json',sha256(body).hexdigest())
