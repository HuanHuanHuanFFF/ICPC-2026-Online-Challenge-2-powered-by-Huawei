"""The measured search must be bit-identical under changes of the diagnostic target."""
from reach import *
import tempfile
OTHER=WORK/'reach-controls'
def replay_target(p,r,tag):
    res=json.loads(p.read_text())
    case=res['case'];n=len(res['order'])
    folder=OTHER/tag;folder.mkdir(exist_ok=True,parents=True)
    result=folder/p.name;file=result.with_suffix('.motifs')
    assert res['input_sha']==r['input_sha'] and r['case']==case and r['status']=='ok'
    if result.exists():
        old=json.loads(result.read_text())
        assert old['target']==r['order'] and old['run_sha']==sha(p) and old['motif_sha']==sha(file)
        return
    exe=BIN/'reach_replay.exe'
    assert sha(exe)==res['replay']['exe_sha']
    raw=p.with_suffix('.tape')
    assert sha(raw)==res['tape_sha']
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        ft=Path(tmp)/'clock';ft.write_bytes(zlib.decompress(raw.read_bytes()))
        goal=Path(tmp)/'target';goal.write_text(' '.join(map(str,r['order'])))
        data=Path(tmp)/'counts'
        env=dict(os.environ,OFF_TAPE=str(ft),OFF_TARGET=str(goal),OFF_COUNTS=str(data),OFF_SECONDS=str(res['seconds']),OFF_SEED=str(res['seed']))
        with inputfile(case).open('rb') as f:
            t=time.perf_counter()
            proc=subprocess.Popen([str(exe)],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env=env)
            try:out,err=proc.communicate(timeout=38)
            except subprocess.TimeoutExpired:
                proc.kill();proc.communicate();raise
            wall=time.perf_counter()-t
            cpu,rss=telemetry(proc)
        if proc.returncode:raise RuntimeError((case,proc.returncode,err[:800]))
        assert list(map(int,out.split()))==res['order'] and list(map(int,err.split()))==res['stat']
        counts0,m0=counts(p.with_suffix('.raw'),n)
        buf=data.read_bytes()
        assert buf[:counts0.nbytes]==counts0.tobytes()
        assert len(buf)==counts0.nbytes+m0.nbytes
        file.write_bytes(zlib.compress(buf[counts0.nbytes:]))
    dump(result,dict(case=case,run_sha=sha(p),target=r['order'],ref=r['path'].name,motif_sha=sha(file),cpu=cpu,wall=wall,rss=rss,stop=now()))
    print(tag,case,round(wall,3),flush=True)
def collect(folder,tag):
    out=[]
    for p in sorted(folder.glob('*.json')):
        orig=REC/p.name;z=json.loads(p.read_text())
        rr=json.loads(orig.read_text())
        n=len(z['target']);b=np.array(z['target']);a=np.array(rr['order'])
        q,m=counts(orig.with_suffix('.raw'),n)
        if tag!='long':
            assert z['run_sha']==sha(orig)
            mt=p.with_suffix('.motifs');assert z['motif_sha']==sha(mt)
            m=np.frombuffer(zlib.decompress(mt.read_bytes()),dtype='u1').reshape(len(STAGES),6,n)
        u=q[:,b[:-1],b[1:]]
        final1=np.diff(np.argsort(a)[b-1])==1
        for k in range(6):
            end=np.lib.stride_tricks.sliding_window_view(final1,k+1).all(axis=1)
            seen=m[:,k,:len(end)].astype(bool)
            before=seen[0]|seen[4]
            visit=before|seen[1]|seen[5]
            saved=before|seen[2]|seen[5]
            record=before|seen[3]|seen[5]
            if not k:
                any1=visit.copy();baserec=record.copy()
                assert np.all((u[3]>0)==seen[1])
            alone=np.lib.stride_tricks.sliding_window_view(any1,k+1).all(axis=1)
            alone_rec=np.lib.stride_tricks.sliding_window_view(baserec,k+1).all(axis=1)
            assert np.all(~end|record) and np.all(~saved|visit) and np.all(~record|visit)
            assert np.all(~visit|alone) and np.all(~record|alone_rec)
            row=dict(case=z['case'],tag=tag,k=k+1,n=len(end),final=end.sum(),visit=visit.sum(),alone=alone.sum(),
                     saved=saved.sum(),record=record.sum(),alone_rec=alone_rec.sum(),
                     scanned_only=int(((u[:3].sum(axis=0)>0)&~visit).sum()) if k==0 else '',
                     not_scanned=int(((u[:3].sum(axis=0)==0)&~visit).sum()) if k==0 else '')
            out.append(row)
    return out
def report(tags,save=None):
    frames=[collect(REC,'long')]+[collect(OTHER/t,t) for t in tags]
    cases=set.intersection(*[set(x['case'] for x in g) for g in frames])
    print('matched',len(cases))
    if not cases:return
    frames=[[row for row in g if row['case'] in cases] for g in frames]
    if save:table(save,sum(frames,[]))
    for g in frames:
        print(g[0]['tag'],'k total visit alone simultaneous/given all individual saved record final never visited/missed')
        for k in range(1,7):
            z=[x for x in g if x['k']==k]
            agg=lambda name:int(sum(x[name] for x in z))
            n=agg('n')
            print(k,n,round(agg('visit')/n,4),round(agg('alone')/n,4),round(agg('visit')/max(1,agg('alone')),4),
              *(round(agg(s)/n,4) for s in ['saved','record','final']),round((n-agg('visit'))/max(1,n-agg('final')),4))
            if k==1:print('not scanned',agg('not_scanned'),'scanned only',agg('scanned_only'))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--tags',default='short')
    p.add_argument('--run',action='store_true');p.add_argument('--until')
    p.add_argument('--save',type=Path)
    opt=p.parse_args()
    tags=opt.tags.split(',')
    if opt.run:
        refs={(r['version'],r['seed'],r['case']):r for r in load('ref')}
        for tag in tags:
            v,seed={'short':('AL262',SEED[0]),'mid':('AL262',SEED[2]),'other':('Probe',SEED[7])}[tag]
            for file in sorted(REC.glob('*.json')):
                case=json.loads(file.read_text())['case']
                if opt.until and time.time()+40>dt.datetime.fromisoformat(opt.until).timestamp():break
                if (v,seed,case) in refs:replay_target(file,refs[v,seed,case],tag)
    report(tags,opt.save)
