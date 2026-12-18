"""Use the independent short/long reference archive; compare all-cut versus top-three selection."""
from pathlib import Path
from statistics import mean
import json,sys,subprocess,hashlib,os
sys.path.insert(0,'bench_evidence')
from judge import Instance
part,core=map(int,sys.argv[1:3]);assert part in (0,1)and core in (6,8)
os.sched_setaffinity(0,{core});os.nice(16)
P=Path('bench_evidence/budget-calibration');M=Path('evidence/companion-scope-audit');M.mkdir(exist_ok=True,parents=True)
rows=json.loads((P/'plan.json').read_text())
if isinstance(rows,dict):
    for k in ('cases','work','panel','inputs'):
       if k in rows:rows=rows[k];break
assert isinstance(rows,list) and len(rows)==4,rows
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
for i,meta in enumerate(rows):
    if i%2!=part:continue
    kind=meta.get('family',meta.get('case'))
    filename=meta.get('path',meta.get('file',meta.get('input')))
    if isinstance(filename,dict):filename=filename.get('path',filename.get('file'))
    if not filename:filename=kind+'-1.in'
    f=Path(filename)
    if not f.exists():f=Path('inputs/h10-independent')/f.name
    I=Instance(f)
    a,b,L=[(P/f'{i}-{k}.out').read_bytes().strip() for k in ('short0','short1','long')]
    q,w,full=[I.judge(p)for p in (a,b,L)]
    assert all(z['valid']for z in (q,w,full))
    if w['score']>q['score']:a,b,q,w=b,a,w,q
    wire=f.read_bytes()+a+b'\n'+b+b'\n'
    small=subprocess.run(['bin/companionideals-final-replay'],input=wire,capture_output=True,check=True,timeout=4)
    brute=subprocess.run(['bin/companionscopeaudit'],input=wire,capture_output=True,check=True,timeout=75)
    qr,sr=I.judge(brute.stdout),I.judge(small.stdout);assert qr['valid']and sr['valid']
    (M/f'{i}-all.out').write_bytes(brute.stdout)
    (M/f'{i}-top3.out').write_bytes(small.stdout)
    words=[list(map(int,z.split()))for z in (a,b,L,brute.stdout)]
    prefix_overlap=[]
    for value in words[2:]:
       setA,setB,setC=set(),set(),set()
       near=0
       for x,y,z in zip(words[0][:-1],words[1][:-1],value[:-1]):
          setA.add(x);setB.add(y);setC.add(z);near+=setC==setA or setC==setB
       prefix_overlap.append(near)
    u=dict(index=i,input=str(f),sha=sha(f),base=q,donor=w,long=full,big=qr,top3=sr,
       l_near_cut=prefix_overlap[0],new_near_cut=prefix_overlap[1],trace=brute.stderr.decode().strip(),small_trace=small.stderr.decode().strip())
    (M/f'{i}.json').write_text(json.dumps(u,indent=2)+'\n');print(json.dumps(u),flush=True)
