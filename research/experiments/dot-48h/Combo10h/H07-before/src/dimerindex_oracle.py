"""Same seed + fixed frame count ensures CPU is a comparison, not part of the simulated move choice."""
from pathlib import Path
import statistics,json,subprocess,sys,hashlib,re
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/dimerindex-proof');p.mkdir(exist_ok=True)
e=Path('batches/Dimer-fresh')
d=[json.loads(x) for x in (e/'runs.jsonl').read_text().splitlines()]
s=[]
for i,r in enumerate(d):
 f=Path('inputs/frozen4')/r['frozen']['file'];assert hashlib.sha256(f.read_bytes()).hexdigest()==r['frozen']['sha256']
 root=e/r['arms']['bin/gallery-quay-base']['output'];q=Instance(f)
 assert q.judge(root.read_bytes())['valid']
 name=f.stem
 for off in (0,1):
   opts={0:'index-reference',1:'index-replay'};runs={}
   for j in ((0,1)if (i+off)%2 else (1,0)):
      z=subprocess.run(['bin/'+opts[j]],input=f.read_bytes()+root.read_bytes()+f'\n{off} 2 3 6400\n'.encode(),capture_output=True,timeout=12,check=True)
      out=q.judge(z.stdout);assert out['valid']
      h=z.stderr.decode().strip()
      m=re.fullmatch(r'DINDEX try (\d+) allowed (\d+) accepted (\d+) record (\d+) gain ([\.0-9\-]+) cpu ([\.0-9]+)',h);assert m
      runs[j]=dict(stats=list(m.groups()[:5]),elapsed=float(m[6]),sha=hashlib.sha256(z.stdout).hexdigest(),out=out)
   assert runs[0]['stats']==runs[1]['stats'] and runs[0]['sha']==runs[1]['sha'],(name,off,runs)
   s.append(dict(fixture=name,off=off,reference=runs[0],index=runs[1],speed=runs[0]['elapsed']/runs[1]['elapsed']))
lines=[x['speed']for x in s]
summary=dict(pairs=len(s),proposals=sum(int(r['reference']['stats'][0])for r in s),equal_trajectories=True,
 median_ratio=statistics.median(lines),geometric_ratio=statistics.geometric_mean(lines),
 range=[min(lines),max(lines)],slower=sum(x<1 for x in lines))
(p/'pairs.jsonl').write_text('\n'.join(map(json.dumps,s))+'\n');(p/'result.json').write_text(json.dumps(summary,indent=2)+'\n');print(summary)
