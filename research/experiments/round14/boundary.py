"""Boundary inputs for the exact V54.1 final source. No guessed official instances."""
from check import BUILD, oracle
import hashlib
from pathlib import Path
import re
import subprocess
import time
import json
from random import Random

def make(i):
    r=Random(32712+i)
    n = [11,20,500,500,500,500,500][i]
    k = [2,3,1,2,19,1,0][i]
    order=r.sample(range(n),n)
    edges=set()
    if k and i!=5:
        edges.update(zip(order,order[k:]))
    if i in (2,5):
        while len(edges)<5000:
            a,b=sorted(r.sample(range(n),2))
            edges.add((order[a],order[b]))
    win=[(1,n)]*n
    if i==5:
        for j,x in enumerate(order):
            if j%2==0:win[x]=(j+1,j+1)
    zero=i in (0,6)
    jobs=[('0' if zero else '100.000',0 if zero else 50000,10000,10000)]*n
    length=200000
    cost=sum((length+t*jobs[0][1])*10000+10000*jobs[0][1] for t in range(n))
    budget=cost if i in (0,1,2,5,6) else 10**15
    rows=[(n,length,budget),*jobs]
    for lim in (100000,1000):
        for x in range(n):
            vals=[0 if x==y or zero else f'{r.randint(0,lim)/1000:.3f}' for y in range(n)]
            rows.append(vals)
    rows.extend([(len(edges),),*((x+1,y+1) for x,y in sorted(edges)),*win])
    return ('\t' if i%2 else '\n').join(' '.join(map(str,z)) for z in rows)+'\n'

def main():
    d=BUILD/'r14'/'boundary'
    d.mkdir(exist_ok=True)
    exe=BUILD/'r14'/'check54_1'/'solve.exe'
    raw=(Path(__file__).resolve().parents[2]/'solvers'/'CF2291A-Fusion-DualArm-Codex-V54.1.cpp').read_bytes()
    assert hashlib.sha256(raw).hexdigest()==json.loads((exe.parent/'checks.jsonl').read_text().splitlines()[0])['sha256']
    with (d/'audit.jsonl').open('w') as log:
        for i in range(7):
            f=d/f'{i}.in'
            data=make(i)
            f.write_bytes(data.encode())
            out=f.with_suffix('.out')
            start=time.perf_counter()
            res=subprocess.run([exe],input=f.read_bytes(),capture_output=True,timeout=5,check=True)
            seconds=time.perf_counter()-start
            out.write_bytes(res.stdout)
            score=subprocess.check_output([BUILD/'score.exe',f,out],text=True)
            val,cost,_=oracle(data,out.read_text())
            assert 'valid: yes' in score and int(re.search(r'cost: (\d+)',score)[1])==cost
            assert abs(val-float(score.split()[-1]))<1e-8
            print(json.dumps(dict(i=i,seconds=seconds,cost=cost,points=val)),file=log,flush=True)
    print('7 boundary cases verified')
if __name__=='__main__':
    main()
