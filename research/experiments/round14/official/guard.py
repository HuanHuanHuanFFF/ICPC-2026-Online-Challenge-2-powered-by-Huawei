#!/usr/bin/python3
"""Path translation only, for hmz (Linux) calling desktop Codex (Windows)."""
import json, os, sys, subprocess, pathlib, threading, time
exe=os.environ['CF_DESKTOP_CLI']
if 'app-server' not in sys.argv:
    os.execv(exe,[exe,*sys.argv[1:]])
cwd=pathlib.Path.cwd()
target=subprocess.check_output(['wslpath','-w',str(cwd)],text=True).strip()
if cwd.name not in ['A1','A2'] or cwd.parent.name!='official':
    sys.exit('Unexpected run directory')
audit=cwd/f'{cwd.name}.transport.jsonl'
def record(data):
    try:
        with audit.open("a") as f:print(json.dumps(dict(time=time.time(),**data)),file=f)
    except Exception as e:sys.exit(repr(e))
child=subprocess.Popen([exe,*sys.argv[1:]],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
threads={}
def replies():
    for raw in child.stdout:
        msg=json.loads(raw)
        method=threads.pop(msg.get('id'),None)
        if method:
            result=msg.get('result',{})
            v={k:result.get(k) for k in ['model','cwd','modelProvider','serviceTier'] if k in result}
            record(dict(response=method,keys=v,ok='error' not in msg))
            if method=='thread/start' and 'result' in msg and (result.get('model')!='gpt-6.3-astra' or result.get('modelProvider')!='openai' or result.get('cwd','').lower()!=target.lower() or result.get('serviceTier')=='priority'):
                record(dict(stopped='backend or directory mismatch'))
                child.terminate()
                return
        sys.stdout.buffer.write(raw);sys.stdout.buffer.flush()
    os._exit(child.wait())  # propagate app-server EOF even when hmz stdin remains open
th=threading.Thread(target=replies,daemon=True)
th.start()
try:
    for raw in sys.stdin.buffer:
        msg=json.loads(raw)
        method=msg.get('method')
        p=msg.get('params') or {}
        if method in ['thread/start','thread/resume','turn/start']:
            if p.get('cwd')==str(cwd):
                p['cwd']=target
                raw=(json.dumps(msg,ensure_ascii=False)+'\n').encode()
            brief={k:p[k] for k in ['model','effort','serviceTier','cwd','sandbox','approvalPolicy'] if k in p}
            record(dict(request=method,keys=brief,entry='dir_check'))
            if p.get('model','gpt-6.3-astra')!='gpt-6.3-astra' or p.get('serviceTier')=='priority' or (method=='turn/start' and p.get('effort')!=('max' if cwd.parent.parent.name=='deep' else 'xhigh')):
                record(dict(stopped='model or effort mismatch'))
                break
            threads[msg['id']]=method
        child.stdin.write(raw);child.stdin.flush()
finally:
    child.stdin.close()
    try: child.wait(timeout=5)
    except subprocess.TimeoutExpired:child.terminate()
    th.join(timeout=2)
