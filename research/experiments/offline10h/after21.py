"""Read immutable M H21-after oracle blobs, validate their SHA-256 and run as-is."""
from lab import *
import re
REF='eb482035da99cb1a72304244aa2e75376c160293'
PACK='research/experiments/dot-48h/M/H21-after'
DIR=WORK/'m21-after'
SHA={'residual':'141336eabb4b61af17b3c171d47854991fe61be4794d03f851fb625f1f5c7d58','route_wick':'27a6012c892c43294f129aeaa7c378ac5a3ddee7703636dcde7b37d6a6b3db13'}
def stage(k):
    p=DIR/(k+'_audit.py')
    b=subprocess.check_output(['git','show',f'{REF}:{PACK}/oracles/'+p.name],cwd=ROOT,creationflags=PRIO)
    assert build.sha(b)==SHA[k]
    DIR.mkdir(exist_ok=True)
    if not p.exists():p.write_bytes(b)
    assert sha(p)==SHA[k]
    return p
def main():
    rows=[];g=random.Random(7231847)
    for k in SHA:
        p=stage(k)
        if k=='residual':args=[['--r',r,'--shift',s] for r in range(7) for s in range(2)]
        else:
            args=[['--sizes',3,4,5,'--seed',295]]
            for i in range(23):
                v=[g.randint(1,6) for j in range(1+i%5)]
                while sum(v)-len(v)>11:v[v.index(max(v))]-=1
                args.append(['--sizes',*v,'--seed',100049+i*101])
        for a in args:
            t,out,err=invoke([sys.executable,'-I','-B',p,*a],p,timeout=40)
            text=out.decode('utf8').strip()
            rows.append(dict(oracle=k,sha=SHA[k],args=' '.join(map(str,a)),result=text,error=err.replace(str(DIR),'.'),**t))
            print(k,a,t['exit'],text[:155],err[-154:],flush=True)
    write(HERE/'evidence/m21-after.csv',rows)
    for j in range(0,14,2):
        def proj(a):return re.sub("'shift': [01]","'shift': *",a['result'])
        assert proj(rows[j])==proj(rows[j+1])
if __name__=='__main__':main()
