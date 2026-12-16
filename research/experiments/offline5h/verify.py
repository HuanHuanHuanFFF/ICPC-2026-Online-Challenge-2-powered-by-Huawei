"""Independent final score checks and vectorized replay of every stored record."""
import argparse, json, tempfile, subprocess, collections, math
from pathlib import Path
from run import inputfile,readcase,tname,loadtrace,tracefile,SEED,BASE,WORK,sha,bench,np,reference,spec,key
def replay(z,arr):
    a=arr['a'].astype(np.int32)-1
    assert len(a) and a.min()==0 and a.max()==z.n-1
    pos=np.full_like(a,-1)
    pos[np.arange(len(a))[:,None],a]=np.arange(z.n)
    assert pos.min()==0 and np.all(pos>=z.windows[:,0]) and np.all(pos<=z.windows[:,1])
    for h in range(0,len(z.edges),500):
        u,v=z.edges[h:h+500].T
        assert np.all(pos[:,u]<pos[:,v])
    o=z.o[a]
    c=((z.L+o.cumsum(axis=1)-o)*z.p[a]).sum(axis=1)+z.o@z.q
    assert c.max()<=z.B
    g=z.Q+z.s[a[:,:-1],a[:,1:]].sum(axis=1)
    e=z.r[a[:,:-1],a[:,1:]].sum(axis=1)
    d=z.Q+100000*(z.n-1)
    pts=100*(g/d if d else 1.)*np.exp(-c/z.B-2.e-6*e)
    assert np.all(np.diff(pts)>=-1e-9)
    for field in ['t','loops','work']:assert np.all(np.diff(arr[field])>=0),field
    return pts,c,g,e
def cf(inp,a,exe):
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        p=Path(tmp)/'out.txt'
        p.write_bytes(a if isinstance(a,bytes) else (' '.join(map(str,a))+'\n').encode())
        u=subprocess.run([str(exe),str(inp),str(p)],capture_output=True,timeout=10)
        assert u.returncode in [0,1],(u.returncode,u.stderr)
        data=dict(x.split(': ',1) for x in u.stdout.decode().strip().splitlines())
        assert (u.returncode==0)==(data['valid']=='yes')
        return data
def verify(label,scorer,recs,full=False,limit=None):
    d=tname(label)
    entries=sorted(d.glob('*.json'))
    assert entries
    if label=='ref' and full:
        expected={key(j) for j in reference(list(spec('dev')))}
        actual={p.stem for p in entries}
        assert expected==actual,(len(expected-actual),len(actual-expected))
    if limit:entries=entries[:limit]
    checked=events=0; counts=collections.Counter()
    for p in entries:
        r=json.loads(p.read_text())
        z,h=readcase(r['case'])
        assert h==r['input_sha'] and not r.get('timeout') and r['exit']==0
        assert p.stem==key((r['version'],r['case'],r['seconds'],r['seed']))
        res=bench.score(z,[x-1 for x in r['order']])
        for k,v in res.items():assert v==r[k],(k,v,r[k])
        if recs and r['trace']:
            tp=tracefile(p);assert sha(tp)==r['trace_sha']
            arr=loadtrace(tp.read_bytes(),z.n)
            assert len(arr)==r['events']
            if len(arr):
                assert arr['a'][-1].tolist()==r['order']
                for i in range(0,len(arr),320):
                    pts,c,g,e=replay(z,arr[i:i+321])
                    events+=min(320,len(arr)-i)
                assert abs(pts[-1]-r['score'])<1.e-9 and c[-1]==r['cost']
                assert arr['t'][-1]<=r['internal']+1.e-7
        if scorer:
            inp=inputfile(r['case'])
            zc=cf(inp,r['order'],scorer)
            assert (zc['valid']=='yes')==(r['status']=='ok') and abs(float(zc['points'])-r['score'])<1.e-9
            if 'cost' in zc:assert int(zc['cost'].split()[0])==r['cost']
            if not checked:
                a=r['order'][:];a[-1]=a[0]
                if len(a)==1:a[0]=0
                for bad in (a,b'+1',b'00000000001',b' '.join(str(k).encode() for k in r['order'])+b' 0'):
                    assert cf(inp,bad,scorer)['valid']=='no'
                    assert bench.inspect(z,bad if isinstance(bad,bytes) else ' '.join(map(str,bad)))['status']!='ok'
            checked+=1
        counts[r['status']]+=1
    print(label,dict(counts),'checked_by_cpp',checked,'replayed_events',events,flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('labels',nargs='+')
    p.add_argument('--scorer',type=Path,help='compiled CF local_scorer')
    p.add_argument('--events',action='store_true')
    p.add_argument('--full',action='store_true')
    p.add_argument('--limit',type=int)
    args=p.parse_args()
    for lab in args.labels:verify(lab,args.scorer,args.events,args.full,args.limit)
