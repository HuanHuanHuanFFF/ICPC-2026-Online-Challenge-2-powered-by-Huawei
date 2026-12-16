"""Independent integer check of every two-exception grid cell via dual lower envelopes."""
from twins import *
import hashlib
TARGET=HERE/'findings'/'grid'
FORBID=10**15
def fixed_data(r):
    if r.get('fresh'):
        from grid_extra import altered
        raw=altered(r['kind'],r['n'],r['seed'])
    else:raw=getdata(r['kind'],r['n'],r['seed'])
    assert build.sha(raw)==r['preliminary']
    return b' '.join(raw.split(b'\n')[0].split()[:2]+[str(r['upper']).encode()])+b'\n'+raw.split(b'\n',1)[1]
def freeze(count):
    TARGET.mkdir(exist_ok=True)
    rows=[]
    for name,*_ in suite(count):
        r=json.loads((DUO/(name+'.json')).read_text())
        p=DUO/(name+'.z');assert sha(p)==r['certificate']
        lines=zlib.decompress(p.read_bytes()).decode().splitlines()
        m=r['m'];r['core']=[list(map(int,z.split()))for z in lines[1:1+m]]
        r['vectors']=[list(map(int,z.split()))for z in lines[1+m:-2]]
        assert len(r['vectors'])==r['cuts']
        r['input_sha']=build.sha(fixed_data(r));rows.append(r)
    dst=TARGET/'witnesses.jsonl'
    blob=''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n' for r in rows).encode()
    if dst.exists():assert dst.read_bytes()==blob
    else:dst.write_bytes(blob)
def restore_one(r):
    raw=fixed_data(r);p=casefile(r['case'])
    assert build.sha(raw)==r['input_sha']
    OUT.mkdir(parents=True,exist_ok=True)
    if not p.exists():p.write_bytes(raw)
    else:assert sha(p)==r['input_sha']
    meta=p.with_suffix('.json')
    if not meta.exists():dump(meta,dict(name=r['case'],seed=r['seed'],B=r['upper'],n=r['n'],sha256=sha(p)))
    else:assert json.loads(meta.read_text())['sha256']==sha(p)
    z=bench.parse(p);v=bench.inspect(z,' '.join(map(str,r['order'])))
    assert v['cost']==z.B==r['upper'] and v['status']=='ok'
    return z
def verify(r):
    z=restore_one(r);n=z.n
    pred,low,high=closure(z)
    pins={low[i]:i for i in range(n) if low[i]==high[i]}
    free=[i for i in range(n) if i not in pins]
    X=[r['x']-1,r['y']-1];m=r['m']
    ids=np.array([x-1 for x,h in r['core']]);h=np.array([h for x,h in r['core']],dtype=np.int64)
    assert len(free)==m+2 and set(ids)|set(X)|set(pins.values())==set(range(n))
    assert len(set(ids))==m and len(set(X))==2
    o=z.o.tolist();p=z.p.tolist()
    # Rebuild the constant without using the C++ starting permutation.
    C=z.L*sum(p)+sum(a*b for a,b in zip(o,z.q.tolist()))
    C+=sum(o[x]*p[y] for k,x in pins.items() for l,y in pins.items() if k<l)
    for a,x0 in enumerate(ids):
        x=int(x0)
        for b,y0 in enumerate(ids[:a]):
            y=int(y0)
            ca=o[x]*p[y]-int(h[a]);cb=o[y]*p[x]-int(h[b])
            if x not in pred[y] and y not in pred[x]:assert ca==cb
            C+=cb if y in pred[x] else ca
    assert C==r['K']
    L=np.array([sum(o[x]for t,x in pins.items()if t<k)for k in free],dtype=np.int64)
    R=np.array([sum(p[x]for t,x in pins.items()if t>k)for k in free],dtype=np.int64)
    # Rows are regular jobs, columns are their ranks. The predecessor mask is
    # the subset of exceptions consumed before reaching the regular slot.
    tables=[]
    for mask in range(4):
        seen={x for i,x in enumerate(X) if mask>>i&1};later=set(X)-seen
        J=np.arange(m)+len(seen);time=np.asarray(free)[J]
        V=h[:,None]*np.arange(m-1,-1,-1)[None,:]+z.p[ids,None]*(L[J]+sum(o[x]for x in seen))
        V+=z.o[ids,None]*(R[J]+sum(p[x] for x in later))
        legal=(np.array(low)[ids,None]<=time)&(time<=np.array(high)[ids,None])
        for i,x in enumerate(ids):
            if pred[x]&later or any(x in pred[y] for y in seen):legal[i]=False
        tables.append(np.where(legal,V,FORBID))
    A=np.array(tables,dtype=np.int64)
    directions=[];left=[];right=[];fees=[]
    for d,x in enumerate(X):
        y=X[1-d]
        if y in pred[x]:continue
        aa=np.flatnonzero((np.array(free)[:-1]>=low[x])&(np.array(free)[:-1]<=high[x]))
        bb=np.flatnonzero((np.array(free)[1:]>=low[y])&(np.array(free)[1:]<=high[y]))
        a,b=np.meshgrid(aa,bb,indexing='ij');use=a<=b;a,b=a[use],b[use]
        directions.extend([d]*len(a));left.extend(a);right.extend(b)
        fees.extend(L[a]*p[x]+R[a]*o[x]+L[b+1]*p[y]+R[b+1]*o[y]+o[x]*p[y])
    assert r['grid']==len(left)>0
    d=np.array(directions);i=np.array(left);j=np.array(right);F=np.array(fees,dtype=np.int64)
    env=np.full(len(d),-2**62,dtype=np.int64)
    nlive=[]
    for direction,a,b,val,*dual in r['vectors']:
        assert len(dual)==m and max(map(abs,dual))<3*FORBID
        # For any row potential, its compatible column price is simply the column minimum.
        reduced=(A-np.array(dual,dtype=np.int64)[None,:,None]).min(axis=1)
        s=np.pad(np.cumsum(reduced,axis=1),((0,0),(1,0)))
        B=C+F+sum(dual)+s[0,i]+(s[1+d,j]-s[1+d,i])+(s[3,m]-s[3,j])
        assert B[(d==direction)&(i==a)&(j==b)].tolist()==[val]
        env=np.maximum(env,B);nlive.append(int(np.sum(env<r['upper'])))
    assert nlive[-1]==r['missing'] and int(env.min())==r['lower']
    assert int(env.min())==r['upper']
    return dict(case=r['case'],grid=len(d),cuts=r['cuts'],left_after_first=nlive[0],left_final=nlive[-1],
                minimum=int(env.min()),seconds=r['seconds'],cpu=r['cpu'],changed=r['changed'],input_sha=r['input_sha'])
def all_cases(check=False,save=False):
    data=list(map(json.loads,(TARGET/'witnesses.jsonl').read_text().splitlines()))
    summary=[]
    for r in data:
        if check:
            q=verify(r);summary.append(q)
            print(q['case'],q['grid'],q['cuts'],q['left_after_first'],q['left_final'],q['minimum'],flush=True)
        else:restore_one(r)
    if check:
        print('certified',len(summary),'cells',sum(z['grid']for z in summary),'duals',sum(z['cuts']for z in summary),
              'first-solved',sum(z['grid']-z['left_after_first']for z in summary))
        if save:table(TARGET/'bounds.csv',summary)
    return [r['case'] for r in data]
if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('--freeze',type=int);ap.add_argument('--check',action='store_true')
    ap.add_argument('--run');ap.add_argument('--versions');ap.add_argument('--slots',type=int,default=1);ap.add_argument('--until')
    a=ap.parse_args()
    if a.freeze:freeze(a.freeze)
    cases=all_cases(a.check,bool(a.freeze))
    if a.run:
        import release
        rng=random.Random(681479)
        jobs=[]
        for c in cases:
            group=[(v+'-raw',c,4.52,0) for v in a.versions.split(',')]
            rng.shuffle(group);jobs+=group
        execute(a.run,jobs,a.slots,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None,False,timeout=5.)
        release.report(a.run)
