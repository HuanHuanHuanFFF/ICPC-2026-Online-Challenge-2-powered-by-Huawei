"""Independently validate multi-exception optimality without rerunning the C++ search.
Whole runs of unmarked jobs are contracted, then checked by vectorized suffix minima.
"""
from lattice import *
BOOK=HERE/'findings'/'lattice'
Never=3_000_000_000_000_000_000
def n_path_bound(n,r):return math.perm(n,r)
def freeze():
    BOOK.mkdir(parents=True,exist_ok=True)
    rows=[json.loads((LAT/(name+'.json')).read_text()) for name,*_ in tasks()]
    assert len(rows)==24
    data=''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n' for r in rows).encode()
    path=BOOK/'proofs.jsonl'
    if path.exists():assert data==path.read_bytes()
    else:path.write_bytes(data)
def validate(r):
    name=r['case'];raw=many_data(r['n'],r['kind'],r['nominal'],r['seed'])
    assert r['input_sha']==build.sha(raw)
    raw=b' '.join(raw.split(b'\n')[0].split()[:2]+[str(r['upper']).encode()])+b'\n'+raw.split(b'\n',1)[1]
    OUT.mkdir(parents=True,exist_ok=True)
    p0=casefile(name);meta=p0.with_suffix('.json')
    if p0.exists():assert p0.read_bytes()==raw
    else:p0.write_bytes(raw)
    if not meta.exists():dump(meta,dict(name=name,sha256=sha(p0),k=r['r'],n=r['n'],B=r['upper']))
    else:assert json.loads(meta.read_text())['sha256']==sha(p0)
    z=bench.parse(p0);score=bench.inspect(z,' '.join(map(str,r['order'])))
    assert score['status']=='ok' and score['cost']==z.B==r['upper']
    pred,low,high=closure(z)
    pins={low[x]:x for x in range(z.n)if low[x]==high[x]}
    slots=np.array([j for j in range(z.n) if j not in pins])
    tasks0=[x-1 for x,h in r['core']];h=np.array([h for x,h in r['core']],dtype=np.int64)
    mark=[x-1 for x in r['marked']]
    idx=np.array(tasks0);m=len(idx);k=len(mark);s0=1<<k;count=len(r['cuts'])
    assert set(tasks0+mark+list(pins.values()))==set(range(z.n)) and m+k+len(pins)==z.n
    assert m==r['m'] and k==r['r'] and 0<k<=8 and n_path_bound(len(slots),k)<2**63 and count>0
    o=z.o.tolist();p=z.p.tolist()
    base=z.L*sum(p)+sum(x*y for x,y in zip(o,z.q.tolist()))
    base+=sum(o[x]*p[y]for i,x in pins.items() for j,y in pins.items()if i<j)
    for i,x in enumerate(tasks0):
        for j,y in enumerate(tasks0[:i]):
            xy=o[x]*p[y]-int(h[i]);yx=o[y]*p[x]-int(h[j])
            if y not in pred[x] and x not in pred[y]:assert xy==yx
            base+=yx if y in pred[x] else xy
    assert base==r['K']
    L=np.array([sum(o[x]for t,x in pins.items() if t<slot)for slot in slots],dtype=np.int64)
    R=np.array([sum(p[x]for t,x in pins.items() if t>slot)for slot in slots],dtype=np.int64)
    U=np.array([c[2:]for c in r['cuts']],dtype=np.int64)
    assert U.shape==(count,m) and np.abs(U).max()<3*10**15
    roots=base+U.sum(axis=1);ranks=(m-1-np.arange(m))
    # One matrix at a time, never all assignment tables together.
    prefix=np.zeros((s0,count,m+1),dtype=np.int64)
    tail=np.zeros_like(prefix)
    choices=[[]for _ in range(s0)]
    ways=np.zeros((s0,m+1),dtype=np.int64)
    for s in reversed(range(s0)):
        past={x for i,x in enumerate(mark)if s>>i&1};future=set(mark)-past
        used=len(past);j=used+np.arange(m)
        left=L[j]+sum(o[x]for x in past);right=R[j]+sum(p[x]for x in future)
        A=h[:,None]*ranks+z.p[idx,None]*left+z.o[idx,None]*right
        legal=(np.array(low)[idx,None]<=slots[j])&(slots[j]<=np.array(high)[idx,None])
        for i,x in enumerate(tasks0):
            if pred[x]&future or any(x in pred[y] for y in past):legal[i]=False
        A[~legal]=10**15
        for i in range(count):
            prefix[s,i,1:]=np.cumsum((A-U[i,:,None]).min(axis=0))
        if not future:
            tail[s]=prefix[s,:,-1:]-prefix[s]
            ways[s]=1
            continue
        J=np.arange(m+1)+used
        next_min=np.full((count,m+1),Never,dtype=np.int64);r_ways=np.zeros(m+1,dtype=np.int64)
        for q,x in enumerate(mark):
            if x in past or pred[x]&future:continue
            dest=s|1<<q
            allowed=(low[x]<=slots[J])&(slots[J]<=high[x])&(ways[dest]>0)
            t=np.where(allowed)[0]
            if not len(t):continue
            fee=(L[J]+sum(o[y] for y in past))*p[x]+R[J]*o[x]
            choices[s].append((dest,t,fee[t]))
            next_min[:,t]=np.minimum(next_min[:,t],tail[dest][:,t]+fee[t])
            r_ways[t]+=ways[dest,t]
        ways[s]=np.cumsum(r_ways[::-1])[::-1]
        possible=next_min<Never
        nxt=np.where(possible,next_min+prefix[s],Never)
        min_suffix=np.minimum.accumulate(nxt[:,::-1],axis=1)[:,::-1]
        tail[s]=np.where(min_suffix<Never,min_suffix-prefix[s],Never)
    assert ways[0,0]>0
    expected=np.array([c[1]for c in r['cuts']])
    assert np.array_equal(roots+tail[0,:,0],expected)
    assert max(expected)==r['peak']<=z.B
    # Disprove existence of any insertion order whose entire vector is below the claimed fee.
    reached=0
    def search(s,start,pay):
        nonlocal reached
        reached+=1
        if (pay+tail[s,:,start]).max()>=z.B:return
        assert s!=s0-1,(name,'uncovered completion',pay.tolist(),start)
        for dest,t,fee in choices[s]:
            off=np.searchsorted(t,start);tt=t[off:]
            if not len(tt):continue
            extra=pay[:,None]-prefix[s,:,start,None]+prefix[s][:,tt]+fee[off:]
            candidates=np.flatnonzero((extra+tail[dest][:,tt]).max(axis=0)<z.B)
            for i in candidates:search(dest,int(tt[i]),extra[:,i])
    assert r['complete'],(name,'unfinished certificate')
    search(0,0,roots)
    return dict(case=name,n=z.n,m=m,k=k,paths=int(ways[0,0]),states=s0*(m+1),cuts=count,
        complete=int(r['complete']),upper=z.B,one_bound=int(max(expected)),single_gap=z.B-int(max(expected)),
        replay_nodes=reached,solver_nodes=r['nodes'],seconds=r['seconds'],cpu=r['cpu'],peak_ws=r['peak_ws'],sha256=sha(p0))
def main(save,throttle):
    rows=[]
    for line in (BOOK/'proofs.jsonl').read_text().splitlines():
        if throttle:
            while memory()<1350:time.sleep(4)
        r=validate(json.loads(line));rows.append(r)
        print(r['case'],r['paths'],r['cuts'],r['replay_nodes'],r['complete'],flush=True)
    print('covered',sum(x['complete'] for x in rows),'paths',sum(x['paths']for x in rows),'cuts',sum(x['cuts']for x in rows),
           'strict',sum(x['complete'] and x['single_gap']>0 for x in rows),'max memory',max(x['peak_ws']for x in rows),flush=True)
    if save:table(BOOK/'coverage.csv',rows)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--freeze',action='store_true');p.add_argument('--throttle',action='store_true')
    a=p.parse_args()
    if a.freeze:freeze()
    main(a.freeze,a.throttle)
