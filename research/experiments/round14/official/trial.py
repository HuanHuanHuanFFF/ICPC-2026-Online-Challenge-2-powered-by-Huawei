"""Run in a dedicated lane. Accept a reviewed contest file and local input stems."""
from pathlib import Path
import hashlib, subprocess, sys, time, json
p=Path.cwd()
src=Path(sys.argv[1])
assert src.is_file() and src.suffix=='.cpp' and src.parent==Path('.')
assert 0<src.stat().st_size<=60000
key=hashlib.sha256(src.read_bytes()).hexdigest()
exe=p/(key[:12]+'.exe')
subprocess.run(['g++','-O2','-std=gnu++23',src,'-o',exe],check=True,timeout=80)
for stem in sys.argv[2:] or ['sample1','sample2']:
    case=p/(stem+'.in')
    assert case.parent==p
    out=p/(key[:12]+'_'+stem+'.out')
    data=case.read_bytes()
    start=time.perf_counter()
    r=subprocess.run([exe],input=data,capture_output=True,check=True,timeout=5)
    elapsed=time.perf_counter()-start
    out.write_bytes(r.stdout)
    s=subprocess.check_output([p/'score.exe',case,out],text=True,timeout=10)
    assert 'valid: yes' in s
    row=dict(source=src.name,sha=key,case=stem,seconds=round(elapsed,4),points=float(s.split()[-1]))
    print(json.dumps(row),flush=True)
    with (p/'evidence.jsonl').open('a') as f:print(json.dumps(row),file=f)
