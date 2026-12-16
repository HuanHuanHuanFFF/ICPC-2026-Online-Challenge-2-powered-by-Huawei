"""Optional P16. Known-optimum full-window chains. Input labels are permuted."""
from labfast import *
from duel import validate,scorer
ROOT16=WORK/'widths'
def make(k,grouped):
    n=480
    seed=781634+k
    rng=random.Random(seed)
    ids=list(range(n));rng.shuffle(ids)
    succ=[-1]*n
    for a,b in zip(ids,ids[1:]):succ[a]=b
    lines=[f'{n} 1000 10000000000']+['40 100 10 10']*n
    for family in range(2):
        for i in range(n):
            if family:row=['0' if i==j or succ[i]==j else '0.'+str(rng.randint(110,590)) for j in range(n)]
            else:row=['0' if i==j else '100' if succ[i]==j else str(rng.randint(0,49)) for j in range(n)]
            lines.append(' '.join(row))
    if grouped:
        assert n%k==0
        edges=[(ids[i-1],ids[i]) for i in range(1,n) if i%(n//k)]
    else:edges=list(zip(ids,ids[k:]))
    assert len(edges)==n-k
    lines.append(str(len(edges)))
    lines.extend(f'{i+1} {j+1}' for i,j in edges)
    lines.extend([f'1 {n}']*n)
    raw=('\n'.join(lines)+'\n').encode()
    answer=' '.join(str(i+1) for i in ids).encode()+b'\n'
    return raw,answer,seed,100*math.exp(-(n*11000+1000*(n*(n-1)//2))/10**10)
def run_case(k,grouped,judge):
    folder=ROOT16/('k'+str(k)+('-group' if grouped else ''))
    folder.mkdir(exist_ok=True,parents=True)
    inp=folder/'test.in';best=folder/'target.out'
    raw,answer,seed,upper=make(k,grouped)
    inp.write_bytes(raw);best.write_bytes(answer)
    assert abs(validate(inp,answer)[0]-upper)<1.e-10
    tape=folder/'clock.bin'
    names=['hall-record','hall-play','hall-test2']
    labels=['rec','old','new']
    if k in [2,65] or grouped:names[1:]=names[:0:-1];labels[1:]=labels[:0:-1]
    t=folder/'result.json'
    meta=dict(k=k,grouped=grouped,seed=seed,sha=sha(inp),target=sha(best),judge=sha(judge),optimum=upper)
    if t.is_file():
        data=json.loads(t.read_text());assert all(data[x]==v for x,v in meta.items())
        return data
    saved=None
    for i,(x,name) in enumerate(zip(labels,names)):
        exe=WORK/(name+'.exe')
        with inp.open('rb') as f:
            st,out,err=run([str(exe)],f,dict(KEY='505302151',TAPE=str(tape),LIMIT='4.52'),'p16',24)
        if saved is None:saved=(out,err)
        else:assert (out,err)==saved,(k,grouped,x,saved[1],err)
        for tag in ['pid','when','wall','cpu','rss']:meta[x+'_'+tag]=st[tag]
        meta[x+'_sha']=sha(exe)
    final=folder/'actual.out';final.write_bytes(saved[0])
    for key,path in [('actual',final),('target',best)]:
        st,g,_=run([str(judge),str(inp),str(path)],subprocess.DEVNULL,{},'p16judge',6)
        score=validate(inp,path.read_bytes())[0]
        assert b'valid: yes' in g and abs(score-float(g.split(b'points:')[1]))<1.e-9
        meta[key+'_score']=score
    meta.update(zip('pay ntimes digest rnd chains steps scanned fee qg e'.split(),map(int,saved[1].split())))
    assert meta['ntimes']*8==tape.stat().st_size
    meta.update(result=sha(final),clock=sha(tape),cpu_ratio=meta['old_cpu']/meta['new_cpu'],
                wall_ratio=meta['old_wall']/meta['new_wall'],exact=(saved[0].split()==answer.split()))
    t.write_text(json.dumps(meta))
    print(k,grouped,meta['exact'],round(upper-meta['actual_score'],5),round(meta['cpu_ratio'],3),round(meta['wall_ratio'],3),round(cost(),1),flush=True)
    return meta
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--count',default=5,type=int)
    o=p.parse_args();j=scorer()
    q=[run_case(k,g,j) for k,g in [(8,False),(64,False),(65,False),(2,False),(8,True)][:o.count]]
    report(q,HERE/'p16.csv')
