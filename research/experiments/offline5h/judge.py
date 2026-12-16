"""Resumable, independent rerating of already saved final permutations by the CF C++ scorer."""
from run import *
import tempfile, collections
JUDGED=WORK/'judged'
def rerate(label,until=None,limit=None,below=False):
    scorer=WORK/'score.exe'
    source=WORK.parent/'files/local_scorer.cpp'
    sig='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
    assert sha(source)==sig
    exeh=sha(scorer)
    directory=JUDGED/label;directory.mkdir(exist_ok=True,parents=True)
    entries=sorted(tname(label).glob('*.json'))
    # First cover all long runs, then the shorter ones.
    entries.sort(key=lambda p:float(p.stem.split('__')[-2]),reverse=True)
    if limit:entries=entries[:limit]
    print(label,len(entries),'available',now(),flush=True)
    cnt=collections.Counter()
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        out=Path(tmp)/'output'
        for i,p in enumerate(entries):
            if until and time.time()+15>until:break
            r=json.loads(p.read_text())
            name=r['case'];inp=inputfile(name)
            bp=directory/p.name
            if bp.exists():
                old=json.loads(bp.read_text())
                assert old['input']==r['input_sha'] and old['row']==sha(p) and old['judge_source']==sig
                cnt['cached']+=1
                continue
            # For a pressured desktop do not compete for memory with foreground work.
            while memory()<1100:
                if until and time.time()+45>until:
                    print(label,'memory stop',dict(cnt),flush=True)
                    return
                time.sleep(5)
            assert sha(inp)==r['input_sha']
            order=r.get('order',[])
            out.write_bytes((' '.join(map(str,order))+'\n').encode())
            t=time.perf_counter()
            proc=subprocess.Popen([str(scorer),str(inp),str(out)],stdout=subprocess.PIPE,stderr=subprocess.PIPE,
                                creationflags=PRIO if below else (subprocess.IDLE_PRIORITY_CLASS|subprocess.CREATE_NO_WINDOW) if WIN else 0)
            try:o,e=proc.communicate(timeout=40)
            except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
            wall=time.perf_counter()-t
            cpu,rss=telemetry(proc)
            assert proc.returncode in (0,1),(proc.returncode,e[:300])
            res=dict(x.split(': ',1) for x in o.decode().strip().splitlines())
            assert (res['valid']=='yes')==(r['status']=='ok')
            assert abs(float(res['points'])-r['score'])<1.e-9
            if 'cost' in res:assert int(res['cost'].split()[0])==r['cost']
            dump(bp,dict(case=name,row=sha(p),input=sha(inp),judge_source=sig,judge_exe=exeh,
                         points=res['points'],valid=res['valid'],wall=wall,cpu=cpu,peak_ws=rss,stop=now()))
            cnt['rated']+=1
            if not (i+1)%25:print('rated',label,i+1,len(entries),now(),flush=True)
    print(label,dict(cnt),now(),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('labels',nargs='+')
    p.add_argument('--until');p.add_argument('--limit',type=int)
    p.add_argument('--below',action='store_true',help='Use BelowNormal for a dedicated scorer lane instead of Idle')
    opt=p.parse_args()
    for label in opt.labels:rerate(label,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None,opt.limit,opt.below)
