"""Native EvoX transport. Record samples and meta events; optionally populate a second exact seed."""
import asyncio, ctypes, hashlib, json, os, sys, threading
from types import SimpleNamespace
from pathlib import Path
from concurrent.futures import Future
import itertools
from time import time
v=ctypes.c_ulong()
assert ctypes.windll.advapi32.GetTokenInformation(ctypes.c_void_p(-4),29,ctypes.byref(v),4,ctypes.byref(ctypes.c_ulong())) and v.value==1
assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0xfff)
import native17 as native
from skydiscover.optimize.search.evox.controller import CoEvolutionController
from skydiscover.optimize.runner import Runner
from openai_codex.generated.v2_all import TokenUsageBreakdown
out=sys.stdout
sys.stdout=sys.stderr
pending={}
seq=itertools.count()
mutex=threading.Lock()
parentcode=None
def record(file,**kw):
    with Path(file+'.jsonl').open('a',encoding='utf8') as f:print(json.dumps(dict(at=time(),**kw)),file=f)
def read_replies():
    buf=bytearray()
    while True:
        while b'\n' not in buf:
            part=os.read(0,65536)
            if not part:os._exit(52)
            buf.extend(part)
        line,_,buf=buf.partition(b'\n')
        data=json.loads(line)
        future=pending.pop(data['id'])
        if 'error' in data:future.set_exception(RuntimeError(data['error']))
        else:
            usage=SimpleNamespace(total=TokenUsageBreakdown.model_validate(data['usage'])) if data['usage'] else None
            future.set_result(SimpleNamespace(final_response=data['text'],usage=usage))
threading.Thread(target=read_replies,daemon=True).start()
async def ask(self,system_message,prompt):
    idx=next(seq)
    f=pending[idx]=Future()
    with mutex:
        print(json.dumps(dict(id=idx,system=system_message,prompt=prompt,parent=parentcode),ensure_ascii=False),file=out,flush=True)
    return await asyncio.wrap_future(f)
native.CodexBackend._turn=ask
CoEvolutionController.DEFAULT_IMPROVEMENT_THRESHOLD=0.0005
old_add=Runner._add_initial_program
async def add(self,*a,**kw):
    original=self.initial_program_solution
    for p in sorted(Path('.').glob('seed*.cpp')):
        self.initial_program_solution=p.read_text(encoding='utf8')
        await old_add(self,*a,**kw)
    self.initial_program_solution=original
    await old_add(self,*a,**kw)
Runner._add_initial_program=add
old=CoEvolutionController._run_iteration
async def logged(self,iteration,*args,**kwargs):
    global parentcode
    db=self.database
    fn=db.sample
    def sample(*a,**kw):
        global parentcode
        answer=fn(*a,**kw)
        try:
            parent=answer[0]
            if isinstance(parent,dict):parent=next(iter(parent.values()))
            parentcode=parent.solution
            record('parents',iteration=iteration,strategy=type(db).__module__,method=Path(fn.__code__.co_filename).name,
                    count=len(db.programs),parent=parent.id,parent_iteration=parent.iteration_found,
                    sha256=hashlib.sha256(parent.solution.encode()).hexdigest())
        except Exception as exc:print('Observation failed:',exc,file=sys.stderr)
        return answer
    db.sample=sample
    try:return await old(self,iteration,*args,**kwargs)
    finally:db.sample=fn;parentcode=None
CoEvolutionController._run_iteration=logged
evolve=CoEvolutionController._evolve_search
async def meta(self,iteration,*a,**kw):
    before=type(self.database).__module__
    record('meta',iteration=iteration,before=before,event='attempt')
    try:
        z=await evolve(self,iteration,*a,**kw)
        record('meta',iteration=iteration,before=before,after=type(self.database).__module__,event='returned')
        return z
    except Exception as e:
        record('meta',iteration=iteration,event='failure',reason=str(e)[:240])
        raise
CoEvolutionController._evolve_search=meta
fb=CoEvolutionController._restore_fallback_database
def recover(self,*a,**kw):
    record('meta',event='restore',before=type(self.database).__module__)
    return fb(self,*a,**kw)
CoEvolutionController._restore_fallback_database=recover

if Path('resume/metadata.json').is_file():
    previous_run=Runner.run
    async def resumed(self,iterations=None,checkpoint_path=None):
        return await previous_run(self,iterations=iterations,checkpoint_path=str(Path('resume').resolve()))
    Runner.run=resumed
    prepare_ops=CoEvolutionController._generate_variation_operators
    async def interrupted(self,*args,**kwargs):
        await prepare_ops(self,*args,**kwargs)
        if not getattr(self,'resumed_r17',False):
            self.resumed_r17=True
            note=json.loads(Path('restore.json').read_bytes())
            assert len(self.database.programs)==note['count']
            self._last_tracked_best_score=self._get_best_score()
            self._stagnant_count=note['stalls']
            record('meta',event='resume-verified',**note)
    CoEvolutionController._generate_variation_operators=interrupted
native.main()
