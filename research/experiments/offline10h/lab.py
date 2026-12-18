"""Offline helpers. Keep the old parent byte-for-byte and the two run trees separate."""
from pathlib import Path
import os,sys,csv,time,json,tempfile,subprocess,datetime as dt,random,zlib,hashlib,statistics,itertools,collections,math,ctypes as ct
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
OLD=HERE.parent/'offline5h'
CACHE=ROOT/'build/cf2291/offline5h'
WORK=ROOT/'build/cf2291/offline10h'
BIN=WORK/'bin'
SRC=WORK/'src'
for p in (WORK,SRC,BIN):p.mkdir(exist_ok=True,parents=True)
sys.path.insert(0,str(OLD))
import cases,build,reach,run,numpy as np
from run import memory,now,dump,telemetry,PRIO
from build import one
from cases import sha,bench
sys.path.insert(0,str(HERE))
AL=build.original('AL262')
PARENT=build.PARENTS['AL262']
def al():return AL.read_text(encoding='utf8')
def compile_cpp(name,s,parent=PARENT,flags=None):
    p=SRC/(name+'.cpp')
    b=s.encode() if type(s)==str else s
    if not p.exists() or p.read_bytes()!=b:p.write_bytes(b)
    saved=build.BIN
    try:
        build.BIN=BIN;build.compile_solver(name,p,parent,flags)
    finally:build.BIN=saved
    return BIN/(name+'.exe')
def exe_info(name):
    p=BIN/(name+'.exe');j=json.loads(p.with_suffix('.json').read_text())
    assert sha(p)==j['exe_sha'] and j['source_sha']==sha(SRC/(name+'.cpp'))
    return j
def dev(*indices):
    return [x[0] for x in cases.spec('dev') if not indices or int(x[0][3]) in indices]
def write(path,rows):
    rows=list(rows);assert rows
    path.parent.mkdir(exist_ok=True,parents=True)
    with path.open('w',newline='',encoding='utf8') as f:
        w=csv.DictWriter(f,list(rows[0]),lineterminator='\n')
        w.writeheader();w.writerows(rows)
def read(path):
    with path.open(encoding='utf8') as f:return list(csv.DictReader(f))
def invoke(args,path,env=None,timeout=12):
    with path.open('rb') as f:
        t=time.perf_counter()
        proc=subprocess.Popen(list(map(str,args)),stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env={**os.environ,**(env or {})})
        data=dict(pid=proc.pid,start=now())
        try:out,err=proc.communicate(timeout=timeout)
        except subprocess.TimeoutExpired:
            proc.kill();out,err=proc.communicate();data['timeout']=True
        wall=time.perf_counter()-t;cpu,rss=telemetry(proc)
        if run.WIN:
            a,b,c,d=[ct.c_uint64() for _ in range(4)]
            if run.k32.GetProcessTimes(ct.c_void_p(int(proc._handle)),ct.byref(a),ct.byref(b),ct.byref(c),ct.byref(d)):
                data['os_lifetime']=(b.value-a.value)*1.e-7
        data.update(stop=now(),wall=wall,cpu=cpu,peak_ws=rss,exit=proc.returncode)
        return data,out,err.decode(errors='replace').strip()
def freed():
    return memory()>=2560
def tape_source():
    s=reach.source()
    s=one(s,'#define OBSERVE(...) do {__VA_ARGS__;} while(false)','#define OBSERVE(...) ((void)0)')
    s=s[:s.index('    auto fp=fopen(getenv("OFF_TARGET")')]+s[s.index('#else\n    ticks.reserve'):]
    s=s[:s.index('    auto f=fopen(getenv("OFF_COUNTS")')]+s[s.index('#else\n    ft=fopen(getenv("OFF_TAPE")'):]
    return s
def rawtometa(name):return json.loads((BIN/(name+'.json')).read_text())
