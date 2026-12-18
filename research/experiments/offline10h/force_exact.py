"""T63. Small AND trees certify exact minimum pin counts for positive matching cycles."""
from force import *
E0=HERE/'evidence'
def delta0(w,f):
    a=w[:,f];b=(np.where(a==NEG,0,a)-np.diag(a)[:,None])*(len(f)+1)+1
    np.fill_diagonal(b,NEG);b[a==NEG]=NEG
    return b
def separate(w,ban):
    # Floyd, stopping before a positive circuit can be traversed a second time.
    a=np.array([i for i in range(len(w)) if i not in ban],dtype=int)
    h=len(a);d=w[np.ix_(a,a)].copy();np.fill_diagonal(d,0)
    split=np.full_like(d,-1,dtype=np.int32)
    def route(x,y):
        k=split[x,y]
        return [x] if k<0 else route(x,k)+route(k,y)
    for k in range(h):
        good=np.where(d[:,k]+d[k,:]>0)[0]
        if len(good):
            j=good[0];path=a[route(j,k)+route(k,j)].tolist()
            # The shortest detected positive walk can include repeated segments.
            while len(set(path))<len(path):
                i=next(t for t,v in enumerate(path) if v in path[:t])
                t=path.index(path[i]);x=path[t:i]
                path=x if check_cycle(w,x)>0 else path[:t]+path[i:]
            assert check_cycle(w,path)>0
            return path,None
        z=d[:,k,None]+d[k,None,:]
        better=z>d
        split[better]=k
        np.maximum(d,z,out=d)
    pt=np.zeros(len(w),dtype=np.int64)
    if len(a):pt[a]=np.max(d,axis=0)
    assert np.all((pt[a][None,:]-pt[a][:,None])>=w[np.ix_(a,a)])
    return [],pt.tolist()
def check_cycle(w,seq):
    return sum(int(w[u,v]) for u,v in zip(seq,seq[1:]+seq[:1]))
def certify(w,r):
    forced=set(r['pin']);price=np.array(r['pot'],np.int64)
    good=np.array([j for j in range(len(w)) if j not in forced])
    assert len(forced)==r['upper'] and r['lower']<=r['upper']
    if len(good):assert np.all((price[good][None,:]-price[good][:,None])>=w[np.ix_(good,good)])
    def rec(x,used):
        assert len(x)==2
        seq,subs=x
        if subs:
            assert len(seq)==len(subs) and len(set(seq))==len(seq)>=2 and not set(seq)&used and check_cycle(w,seq)>0
            for j,y in zip(seq,subs):rec(y,used|{j})
        else:
            seen=used.copy()
            for c in seq:
                assert len(c)==len(set(c))>=2 and not seen&set(c) and check_cycle(w,c)>0
                seen.update(c)
            assert len(used)+len(seq)>=r['lower']
    rec(r['tree'],set())
def exact(w,pr,budget=1000):
    known={tuple(sorted(c)):c for c in pr['cycles']}
    pins=pr['pin'];pot=pr['pot'];ct=0;sep=0
    def attempt(k,used):
        nonlocal ct,sep,pins,pot
        if len(used)>=k:return [[],[]]
        ct+=1
        if ct>budget:raise TimeoutError()
        found=[];exclude=used.copy()
        for key,c in sorted(list(known.items()),key=lambda r:len(r[0])):
            if not exclude.intersection(key):
                found.append(c);exclude.update(key)
                if len(found)+len(used)>=k:return [found,[]]
        while True:
            sep+=1
            cycle,v=separate(w,exclude)
            if not cycle:
                if not found:
                    pins=sorted(used);pot=v
                    return None
                break
            known[tuple(sorted(cycle))]=cycle;found.append(cycle);exclude.update(cycle)
            if len(found)+len(used)>=k:return [found,[]]
        y=min(found,key=len)
        keys=[t for t in known if not used.intersection(t)]
        y=sorted(y,key=lambda i:-sum(i in t for t in keys))
        # Preserve the actual circuit order in the certificate.
        order=min(found,key=len)
        sub={}
        for i in y:
            q=attempt(k,used|{i})
            if q is None:return None
            sub[i]=q
        return [order,[sub[i] for i in order]]
    lb=len(pr['cycles']);tree=[pr['cycles'],[]]
    while len(pins)>lb:
        try:result=attempt(lb+1,set())
        except TimeoutError:break
        if result is not None:tree=result;lb+=1
    r=dict(pin=pins,pot=pot,tree=tree,upper=len(pins),lower=lb,nodes=ct,separated=sep)
    certify(w,r)
    return r
def work(replay=False):
    path=E0/'t63-certs.jsonl'
    old=[json.loads(s) for s in (E0/'t62-proof.jsonl').read_text().splitlines()]
    result=[];counts=[];storage=[]
    if replay:storage=[json.loads(s) for s in path.read_text().splitlines()]
    archive=[json.loads(s) for s in (E0/'t59-proof.jsonl').read_text().splitlines()]
    duration={(x['case'],x['tag']):float(x['wait']) for x in read(E0/'t59-records.csv')}
    for j,s in enumerate(archive):
        c,tag,p,q=(s[t] for t in ('case','tag','root','target'))
        lag=duration[c,tag]
        z,h=run.readcase(c);r=old[j]
        assert r['case']==c and r['tag']==tag and r['input']==h and truth(p,q)==(r['cuts'],r['f'])
        group=[]
        for alt,pr in enumerate(r['checks']):
            if len(pr['pin'])>10:continue
            w=table(z,p,r['cuts'],alt)
            m=delta0(w,r['f']);start=time.perf_counter()
            if replay:
                a=storage[len(result)];assert a['model']==alt and a['case']==c and a['tag']==tag
                y=a['proof'];certify(m,y)
            else:y=exact(m,pr)
            out,t=invoke0([(w,[(i,r['f'][i]) for i in y['pin']])],1,'t63')
            k=list(map(int,out[0].split()))
            assert k[1:]==r['f'] and material(p,r['cuts'],k[1:])==q
            data=dict(case=c,tag=tag,model=alt,wait=lag,n=len(w),old_lower=len(pr['cycles']),old_upper=len(pr['pin']),lower=y['lower'],upper=y['upper'],expanded=y['nodes'],calls=y['separated'],decode_ns=k[0],wall=time.perf_counter()-start)
            counts.append(data);print(data,flush=True)
            result.append(dict(case=c,tag=tag,model=alt,proof=y))
    if not replay:
        write(E0/'t63-summary.csv',counts)
        path.write_text(''.join(json.dumps(x,separators=(',',':'))+'\n' for x in result),newline='\n')
    print('closed',len(counts),sum(x['lower']==x['upper'] for x in counts))
if __name__=='__main__':work('--replay' in sys.argv)
