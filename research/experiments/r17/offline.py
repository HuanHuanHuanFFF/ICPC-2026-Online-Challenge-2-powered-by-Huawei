"""R17 bridge. SkyDiscover selects and evolves whole programs inside separate offline AppContainers."""
from pathlib import Path
import csv
import sys,asyncio,threading,concurrent.futures,json,time,os,shutil,ctypes,hashlib,traceback
a=Path(__file__).resolve().parent
r=Path('build/cf2291/r17')
d=Path((r.parent/'r15/runtime.txt').read_text().strip())
e=a.parent/'evox'
def source(num):return next((a.parents[1]/'solvers').glob(f'CF2291A-*-V{num}.cpp'))
def sha(x):return hashlib.sha256(x.read_bytes()).hexdigest()
from gate import Gate
from edits import decode,instruct
sys.path[:0]=[str(r.parent/'r15'),str(e)]
from box import launch,wait
from codex_backend import CodexBackend,AsyncCodex
from openai_codex.generated.v2_all import GetAccountRateLimitsResponse
rt=d/'runtime'
lane=sys.argv[1]
assert lane[0] in 'EG' and lane.isalnum()
label='R17'+lane
effort='xhigh'
problem=(e/'problem.txt').read_text(encoding='utf8')
vs=['131','44.3','131.2'] if lane[0]=='E' else ['125','114','124','122','130']
sibling=lane in ('E2','G2')
if sibling:
    vs=['166','162','131'] if lane=='E2' else ['167','125','130']
if lane not in ('E3','G3','E4','G5'):raise ValueError('temporary diagnostic lane')
vs=['166','162','131.2'] if lane=='E3' else ['167','163','125']
if lane=='E4':vs=['166','180','174']
if lane=='G5':vs=['181','167','191']
def prepare(work):
    (work/'problem.txt').write_text(problem+'\n'+(a/(lane[0]+'.md')).read_text(encoding='utf8'),encoding='utf8')
    dest=work/'seedReceipts';dest.mkdir()
    for j,num in enumerate(vs):
        x=source(num)
        canonical=x.read_bytes().replace(b'\r\n',b'\n')
        path=work/(f'seed{j}.cpp' if j else 'first.cpp')
        path.write_bytes(canonical)
        sig=sha(path)
        if num=='44.3':
            sid,pts=402052595,910.301
            assert sha(x)=='94652e2183710c6650b06a783d46b5c0b76f142799c4974d4f1c2d0e23d4d679'
        else:
            with (a/'online.csv' if float(num)>=157 else a.parent/'r16/online.csv').open() as fh:
                [z]=[z for z in csv.DictReader(fh) if z['sha256']==sha(x) and z['passed']=='25']
            sid,pts=int(z['submission']),float(z['official'])
        row=dict(sha256=sig,submitted_sha256=sha(x),contest=2291,problem='A',account='HuanF',submission=sid,verdict='PARTIAL',official=pts)
        (dest/(sig+'.json')).write_text(json.dumps(row))
timeout=6200
child='offline17.py'
cmd=[str(rt/child),'--run','--output','run','--profile','pareto','--effort',effort,'--iterations','3' if lane in ('E4','G5') else '4','--model-timeout',str(timeout),'--switch','2','--problem','problem.txt']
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
            if w and w.window_duration_mins==10080:
                metered=json.loads((r/'quota.json').read_bytes())
                if not metered['run'] or w.used_percent>=54 or abs(w.resets_at-metered['window'])>120:raise RuntimeError('weekly reserve')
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
            try:
                if (d/label/'run/receipts').exists():(d/label/'run/receipts/STOP').touch()
                i.close()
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



