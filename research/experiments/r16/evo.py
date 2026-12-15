"""R16 bridge. SkyDiscover selects and evolves whole programs inside separate offline AppContainers."""
from pathlib import Path
import csv
import sys,asyncio,threading,concurrent.futures,json,time,os,shutil,ctypes,hashlib,traceback
from prepare import a,r,d,e,source,sha
from gate16 import Gate,END
from edits import decode,instruct
sys.path[:0]=[str(r.parent/'r15'),str(e)]
from box import launch,wait
from codex_backend import CodexBackend,AsyncCodex
from openai_codex.generated.v2_all import GetAccountRateLimitsResponse
rt=d/'runtime'
def install():
    native=(e/'native.py').read_text(encoding='utf8')
    native=native.replace('from evo15.official15','from official16').replace('initial_program=None, evaluator','initial_program=("first.cpp" if Path("first.cpp").exists() else None), evaluator').replace('Do not expand a parent above 45000 bytes; simplify it first.', 'Prefer removing complexity; avoid bloat, preserve clarity.')
    (rt/'evo16native.py').write_text(native,encoding='utf8')
    raw=(rt/'official15.py').read_text(encoding='utf8')
    raw=raw.replace("dest.mkdir(exist_ok=True)","""dest.mkdir(exist_ok=True)
            seed=Path('seedReceipts')/(key+'.json')
            if seed.exists() and not (dest/seed.name).exists():
                (dest/seed.name).write_bytes(seed.read_bytes())""")
    raw=raw.replace('while not receipt.exists():',"""while not receipt.exists():
                    if (dest/(key+'.pass')).exists():
                        (self.root/'awaiting.json').unlink(missing_ok=True)
                        return dict(validity=0,combined_score=0.,error='No official measurement: supervisor withheld this candidate; not an observed score.')""")
    (rt/'official16.py').write_text(raw,encoding='utf8')
    shutil.copyfile(a/'evochild.py',rt/'evo16resume.py')
    print('installed')
if sys.argv[1]=='install':
    install()
    sys.exit()
lane=sys.argv[1]
label='R16'+lane
effort='max' if lane[0]=='C' else 'xhigh'
problem=(e/'problem.txt').read_text(encoding='utf8')
task={
'B':"""Route B hard requirement. Develop an original, complete NON-annealing global construction solver from a blank slate. No simulated annealing or equivalent (temperature, Metropolis, reheating etc) at its core. Directly build high-quality feasible orders instead of weak permutations + extensive polishing. Select your own mathematical representation. Diagnose and redesign structure across generations; remain in this family. Argue novelty with short comments in the source.""",
'C':"""Route C hard requirement. Develop an original solver from scratch around new mathematics and global decisions integrating adjacency, all-pairs cost, partial orders and position windows. Choose your own representation, perhaps sets, state compression, matching, relaxation, decomposition, dynamic programming, duality or alternatives. Avoid simple multi-chain projection, assignment-pricing or local DP; seek a genuinely different globally coordinated decision rule. Avoid annealing-driven solutions. Justify the idea briefly in the code.""",
'E':"""Route E. Evolve entire mature programs using structural innovation, possibly by deleting, simplifying, combining, or rewriting. Target 913-915. Multiple mature solvers locked near 910.3, historical per-test envelope 912.36, short 2.4s programs can exceed 914. Tiny changes and more of the same local search failed repeatedly. Seek leaps comparable with changing search state, topology and dynamic objectives. Prior multi-chain projection, assignment pricing, port alternates and local DP failed to close the gap. Change the key assumption if revisiting any. Treat only official total and generalization risk as primary. Document new mechanism in brief source comments. Keep production timing legal.""",
'F':""}
assert lane.isalnum()
def prepare(work):
    (work/'problem.txt').write_text(problem+'\n'+task[lane[0]],encoding='utf8')
    if lane=='E4':
        from restore import recover
        recover(work)
        return
    if (r/(lane+'.resume')).exists():
        from rebuild import rebuild
        rebuild(work,lane)
        return
    if len(sys.argv)==3:
        # Upgrade a formerly seedless controller after its first frozen, CF-measured implementation.
        # Keep only the same lane's own first solution and its official measurement.
        assert lane[0] in 'BCF'
        with (a/'versions.csv').open() as f:
            [item]=[row for row in csv.DictReader(f) if row['version']==sys.argv[2] and row['lane'][0]==lane[0]]
        with (a/'online.csv').open() as f:
            [row]=[row for row in csv.DictReader(f) if row['sha256']==item['sha256'] and row['passed']=='25']
        x=source(sys.argv[2])
        assert sha(x)==row['sha256']==sha(d/('R16'+item['lane'])/'run'/item['job']/'candidate.cpp')
        canonical=x.read_bytes().replace(b'\r\n',b'\n')
        sig=hashlib.sha256(canonical).hexdigest()
        dest=work/'seedReceipts';dest.mkdir()
        (work/'first.cpp').write_bytes(canonical)
        value=dict(sha256=sig,submitted_sha256=sha(x),contest=2291,problem='A',account='HuanF',
                   submission=int(row['submission']),verdict=row['verdict'],official=float(row['official']))
        (dest/(sig+'.json')).write_text(json.dumps(value))
    if lane[0]=='E':
        dest=work/'seedReceipts';dest.mkdir()
        for fn,num,sid,pts in [('first','44.3',402052595,910.301),('second',29,402047690,910.288)]:
            x=source(num)
            shutil.copyfile(x,work/(fn+'.cpp'))
            canonical=x.read_text(encoding='utf8').encode()
            assert x.read_bytes().replace(b'\r\n',b'\n')==canonical
            sig=hashlib.sha256(canonical).hexdigest()
            row=dict(sha256=sig,submitted_sha256=sha(x),contest=2291,problem='A',account='HuanF',submission=sid,verdict='PARTIAL',official=pts)
            (dest/(sig+'.json')).write_text(json.dumps(row))
timeout=4300
child='continue16.py' if (r/(lane+'.resume')).exists() else 'evo16resume.py'
cmd=[str(rt/child),'--run','--output','run','--profile','full','--effort',effort,'--iterations','30','--model-timeout',str(timeout),'--cf-feedback','--switch','2' if lane[0] in 'EC' else '3','--problem','problem.txt']
lock=threading.Lock()
latch=threading.Event()
rawdir=d/(label+'-raw')
rawdir.mkdir()
def log(**kw):
    with lock,(d/(label+'.audit')).open('a',encoding='utf8') as f:
        print(json.dumps(dict(at=time.time(),**kw)),file=f)
class Guard(AsyncCodex):
    async def account(self,**kw):
        account=await super().account(**kw)
        for count in range(4):
            limits=await self._client.request('account/rateLimits/read',None,response_model=GetAccountRateLimitsResponse)
            w=limits.rate_limits.primary
            log(quota_attempt=count,window=w.window_duration_mins if w else None,used=w.used_percent if w else None,reset=w.resets_at if w else None)
            if w and w.window_duration_mins==10080 and w.resets_at in (1797852319,1797890544):
                metered=json.loads((r/'quota.json').read_bytes())
                if w.resets_at==1797890544:
                    estimate=max(24,metered.get('prior_peak',22))+w.used_percent
                else:
                    estimate=w.used_percent+metered.get('alternate_peak',0)
                if not metered['run'] or max(estimate,metered['used'])>=54:raise RuntimeError('weekly reserve')
                break
            if count==3:raise RuntimeError('weekly meter unavailable')
            await asyncio.sleep(6)
        log(weekly=w.used_percent)
        return account
Gate(r,lane).check(240)
i,o,proc=launch(label,cmd,prepare)
log(start=cmd,pid=os.getpid(),model='gpt-6.3-astra',effort=effort)
async def runone(s,p,g):
    cli=CodexBackend('gpt-6.3-astra',effort=effort,timeout=timeout,sdk=Guard)
    job=asyncio.create_task(cli._turn(s,p))
    try:
        while not job.done():
            g.check()
            if latch.is_set():raise RuntimeError('stopped')
            await asyncio.wait([job],timeout=4)
        return await job
    finally:
        if not job.done():job.cancel()
def reply(req):
    idx=req['id']
    g=Gate(r,lane)
    try:
        s,p=req['system'],req['prompt']
        assert isinstance(s,str) and isinstance(p,str) and len(s)+len(p)<500000
        parent=req['parent'] or ''
        iscode=s.startswith(('# Task Description','CF2291A. Independently design')) and 'CF2291A' in s and ('GNU C++23 solver' in s)
        if 'search algorithm' in s[:180].lower() and 'python' in s[:180].lower():iscode=False
        log(wait=idx,kind=s[:100],cpp=iscode,plen=len(p),slen=len(s),parent=hashlib.sha256(parent.encode()).hexdigest() if parent else '')
        if iscode:
            s+=instruct(parent)
            if parent and parent.strip() not in p and parent.strip() not in s:p+='\nSelected parent, exact content:\n'+parent
            if (r/(lane+'.inbox')).is_file() and lane[0]!='F':
                p+='\nController observations:\n'+(r/(lane+'.inbox')).read_text(encoding='utf8')[-3600:]
        (rawdir/f'{idx:04d}.input').write_text(s+'\n-------\n'+p,encoding='utf8')
        total=None
        if lane=='E5' and idx>=2 and iscode and not (rawdir/'inherited').exists():
            inherited=r/'main/Recovered4.cpp'
            if hashlib.sha256(parent.encode()).hexdigest()=='94652e2183710c6650b06a783d46b5c0b76f142799c4974d4f1c2d0e23d4d679':
                recovered,mode=decode((d/'R16E4-raw/0005-0.txt').read_text(encoding='utf8'),parent)
                assert recovered.rstrip().encode()==inherited.read_bytes()
                (rawdir/'inherited').write_text('E4/5')
                log(source=idx,mode='resume-edit-E4',bytes=len(recovered.rstrip().encode()),sha=sha(inherited))
                text=chr(96)*3+'cpp\n'+recovered.rstrip()+'\n'+chr(96)*3
                with lock:i.write((json.dumps(dict(id=idx,text=text,usage=None))+'\n').encode())
                return
            else:(rawdir/'inherited').write_text('different-parent')
        for attempt in range(2):
            g=Gate(r,lane)
            if latch.is_set():raise RuntimeError('stopped')
            g.enter()
            start=time.time()
            log(request=idx,attempt=attempt)
            try: result=asyncio.run(runone(s,p,g))
            finally:g.leave()
            u=result.usage.total.model_dump(mode='json') if result.usage else None
            if u:total={k:v+(total or {}).get(k,0) for k,v in u.items()}
            ans=result.final_response
            (rawdir/f'{idx:04d}-{attempt}.txt').write_text(ans,encoding='utf8')
            log(done=idx,attempt=attempt,usage=u,chars=len(ans),seconds=time.time()-start)
            if not iscode:break
            try:
                code,mode=decode(ans,parent)
                log(source=idx,mode=mode,bytes=len(code.encode()),sha=hashlib.sha256(code.rstrip().encode()).hexdigest())
                ans=chr(96)*3+'cpp\n'+code.rstrip()+'\n'+chr(96)*3
                break
            except ValueError as exc:
                log(rejected=idx,reason=str(exc))
                if attempt:
                    ans='Source transport rejected due to '+str(exc)
                    break
                p+='\nPrevious transmission rejected: '+str(exc)+'. Fix or simplify. If editing, match the original parent. Previous answer follows:\n'+ans[:60000]
        packet=dict(id=idx,text=ans,usage=total)
    except Exception as ex:
        latch.set()
        log(failed=idx,reason=str(ex)[:250])
        traceback.print_exc()
        packet=dict(id=idx,error=str(ex)[:250])
    finally:g.leave()
    with lock:
        i.write((json.dumps(packet,ensure_ascii=False)+'\n').encode())
def watch():
    while True:
        try:
            Gate(r,lane).check()
            if latch.is_set():raise RuntimeError('client failed')
        except Exception as e:
            log(guard=str(e))
            latch.set()
            try:i.close()
            except Exception:pass
            return
        time.sleep(3)
threading.Thread(target=watch,daemon=True).start()
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
    for x in range(240):
        line=o.readline(3000000)
        if not line:break
        q=json.loads(line)
        assert type(q['id'])==int
        pool.submit(reply,q)
    else:i.close()
code=wait(proc)
log(exit=code)
print(label,code)



