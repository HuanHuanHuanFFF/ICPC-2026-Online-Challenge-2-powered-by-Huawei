#!/usr/bin/env python3
import sys,datetime as dt,os,json,time,signal,subprocess,pathlib
clock=lambda:dt.datetime.now(dt.timezone.utc)
now=lambda:clock().isoformat()
cut=dt.datetime.fromisoformat('2026-12-19T'+sys.argv[1]+'+00:00');cap=dt.datetime.fromisoformat('2026-12-19T17:57:30+00:00');assert cut<=cap
tag=sys.argv[2];assert all(x.isalnum() or x in '-_.' for x in tag)
p=pathlib.Path(__file__).resolve().parent/'lead-run-guards'; p.mkdir(exist_ok=True);p=p/(tag+'.json')
r={'command':sys.argv[3:],'utc_start':now(),'deadline':cut.isoformat(),'pid_namespace':os.readlink('/proc/self/ns/pid'),'runner_pid':os.getpid(),'status':'starting'};f=p.open('x');json.dump(r,f);f.close()
def save():
 t=p.with_suffix('.part');t.write_text(json.dumps(r,indent=2)+'\n');os.replace(t,p)
if clock()>=cut:r.update(status='not-started:past-cut',utc_end=now());save();sys.exit(124)
child=subprocess.Popen(sys.argv[3:],start_new_session=True)
r.update(pgid=child.pid,starting_ticks=open(f'/proc/{child.pid}/stat').read().rsplit(')',1)[1].split()[19],status='running');save()
def stop(*unused):
 try:os.killpg(child.pid,signal.SIGTERM)
 except ProcessLookupError:pass
 try:child.wait(timeout=1.5)
 except subprocess.TimeoutExpired:
  try:os.killpg(child.pid,signal.SIGKILL)
  except ProcessLookupError:pass
  child.wait()
 r.update(status='stopped designated group',exit=child.returncode,utc_end=now());save();sys.exit(124)
signal.signal(signal.SIGTERM,stop);signal.signal(signal.SIGINT,stop)
try:ec=child.wait(timeout=max(0,(cut-clock()).total_seconds()))
except subprocess.TimeoutExpired:stop()
r.update(status='natural exit',exit=ec,utc_end=now());save();sys.exit(ec)
