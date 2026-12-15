#!/usr/bin/python3
"""hmz Linux to Windows desktop app-server. Restrict tools, validate process cwd/effort and gate turn starts."""
import os,json,pathlib,subprocess,sys,time,threading,hashlib,atexit
here=pathlib.Path(__file__).resolve().parent
root=here.parent
sys.path.insert(0,str(here))
from gate16 import Gate
exe=(here/'cli').read_text().strip()
cwd=pathlib.Path.cwd()
if 'app-server' not in sys.argv:os.execv(exe,[exe,*sys.argv[1:]])
assert cwd.parent==root/'work' and cwd.name in ['A','D','Test','Test2','Test3']
target=subprocess.check_output(['wslpath','-w',str(cwd)],text=True).strip()
class Local:
    f=None
    active=False
    def enter(self):
        self.f=cwd/('want-'+os.urandom(10).hex())
        self.f.touch()
        while not self.f.with_suffix('.go').is_file():
            self.check()
            time.sleep(.5)
        self.active=True
    def check(self):
        if time.time()>=1797301248 or (cwd/'STOP').is_file() or (self.active and self.f and (not self.f.with_suffix('.go').is_file() or time.time()-self.f.with_suffix('.go').stat().st_mtime>30)):raise RuntimeError('guard')
    def leave(self):
        self.active=False
        if self.f:self.f.unlink(missing_ok=True)
        self.f=None
gate=Local()
audit=cwd/(cwd.name+'.transport.jsonl')
def log(**x):
    with audit.open('a') as f:print(json.dumps(dict(time=time.time(),pid=os.getpid(),**x)),file=f)
def short(s):
    return hashlib.sha256(str(s).encode()).hexdigest()[:12]
args=[a for a in sys.argv[1:] if a!='--dangerously-bypass-hook-trust']
child=subprocess.Popen([exe,*args],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
log(stage='connected')
ids={}
def stop(rc):
    gate.leave()
    if child.poll() is None:
        child.terminate()
    os._exit(rc)
def watch():
    while child.poll() is None:
        time.sleep(3)
        try:gate.check()
        except Exception as e:
            log(guard=str(e))
            stop(22)
def replies():
    for raw in child.stdout:
        msg=json.loads(raw)
        method=ids.pop(msg.get('id'),None)
        if method:
            result=msg.get('result') or {}
            v={k:result.get(k) for k in ['model','modelProvider','serviceTier','reasoningEffort'] if k in result}
            if 'thread' in result:v['thread']=short(result['thread'].get('id'))
            log(response=method,keys=v,ok='error' not in msg,err=str(msg.get('error',''))[:260])
            if 'error' not in msg and method.startswith('thread/') and (result.get('model')!='gpt-6.3-astra' or result.get('modelProvider')!='openai' or result.get('cwd','').lower()!=target.lower() or result.get('serviceTier')=='priority'):
                log(stopped='model, cwd or tier mismatch')
                stop(23)
            if method=='turn/start' and 'error' in msg:gate.leave()
        if msg.get('method')=='turn/completed':
            p=msg.get('params',{})
            log(completed=p['turn']['status'],thread=short(p.get('threadId')))
            gate.leave()
        sys.stdout.buffer.write(raw);sys.stdout.buffer.flush()
    stop(child.wait())
threading.Thread(target=replies,daemon=True).start()
threading.Thread(target=watch,daemon=True).start()
try:
    for raw in sys.stdin.buffer:
        msg=json.loads(raw)
        method=msg.get('method')
        p=msg.get('params') or {}
        if method in ['thread/start','thread/resume','turn/start']:
            if p.get('cwd')==str(cwd):p['cwd']=target
            if method.startswith('thread/'):
                # Preserve hmz native sandbox and WSL fence.
                p['config']={**(p.get('config') or {}),'features.memories':False,'features.apps':False,'features.plugins':False,'features.hooks':False,'features.multi_agent':False,'features.multi_agent_v2':False,'web_search':'disabled','project_doc_max_bytes':0}
            if method=='turn/start':
                if p.get('effort')=='max' and cwd.name!='D':
                    log(hmz_effort='max',transport_effort='persistent')
                    p['effort']='persistent'
                # Keep upstream turn policy.
            brief={k:p[k] for k in ['model','effort','serviceTier','sandbox','approvalPolicy'] if k in p}
            log(request=method,keys=brief,thread=short(p.get('threadId')))
            if p.get('cwd',target)!=target or p.get('model','gpt-6.3-astra')!='gpt-6.3-astra' or p.get('serviceTier')=='priority' or (method=='turn/start' and p.get('effort') not in ('xhigh','high',('max' if cwd.name=='D' else 'persistent'))):
                log(stopped='model, directory or effort mismatch')
                break
            if method=='turn/start':gate.enter()
            ids[msg['id']]=method
            raw=(json.dumps(msg,ensure_ascii=False)+'\n').encode()
        child.stdin.write(raw);child.stdin.flush()
finally:
    child.stdin.close()
    try:child.wait(timeout=7)
    except subprocess.TimeoutExpired:child.terminate()
    gate.leave()


