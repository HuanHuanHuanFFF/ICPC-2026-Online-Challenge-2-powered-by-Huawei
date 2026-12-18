"""Offline-only structural experiments. Run from the repository root with python -B."""
import os, sys, hashlib, csv, json, time, subprocess, ctypes, argparse, random, statistics
from pathlib import Path
for k in ['OPENBLAS_NUM_THREADS','OMP_NUM_THREADS','MKL_NUM_THREADS','NUMEXPR_NUM_THREADS']:
    os.environ[k]='1'
import numpy as np
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
ARCH=HERE.parents[1]/'offline5h'
PUBLIC=ARCH/'findings/reference'
OLD=ROOT/'build/cf2291/offline5h'
WORK=ROOT/'build/cf2291/offline10h/structure'
WORK.mkdir(parents=True,exist_ok=True)
sys.path.insert(0,str(ARCH))
import cases
bench=cases.bench
def fn(case):
    if case.startswith('struct'):return WORK/'inputs'/(case+'.in')
    assert case.startswith(('dev0-','dev1-','dev2-','dev3-'))
    return OLD/'cases'/(case+'.in')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def readcsv(path):
    with path.open(encoding="utf8") as f:return list(csv.DictReader(f))
def writecsv(path,records):
    with path.open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,list(records[0]),lineterminator='\n')
        w.writeheader()
        for rec in records:w.writerow({k:round(v,10) if isinstance(v,float) else v for k,v in rec.items()})
SHORT=7189214737
LONG=6067990547
def inputs(version='AL262',kind=None):
    orders={}
    for line in (PUBLIC/'orders.txt').read_text().splitlines():
        tag,r=line.split(' ',1)
        case,v,t,s=tag.split('__')
        if v!=version or int(s) not in (SHORT,LONG):continue
        if kind and not any(k in case for k in kind):continue
        orders.setdefault(case,{})[int(s)]=np.fromstring(r,dtype=np.int64,sep=' ')-1
    rows={(r['case'],int(r['seed'])):r for r in readcsv(PUBLIC/'runs.csv') if r['version']==version}
    assert all(c.startswith(('dev0-','dev1-','dev2-','dev3-')) for c in orders)
    for c,d in orders.items():
        assert sha(fn(c))==rows[c,SHORT]['input_sha']==rows[c,LONG]['input_sha']
        z=bench.parse(fn(c))
        for s in (SHORT,LONG):assert abs(float(rows[c,s]['score'])-bench.score(z,d[s])['score'])<1e-8
        yield c,z,d[SHORT],d[LONG]
