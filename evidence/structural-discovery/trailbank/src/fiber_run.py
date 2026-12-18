import sys,json,hashlib,subprocess
from pathlib import Path
D=Path(__file__).resolve().parents[1];M=json.loads((D/'raw/prefix_manifest.json').read_text())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
# invocation: python fiber_run.py <id> <mode 0..3 or cert>
i=int(sys.argv[1]);mode=sys.argv[2];e=M[i];graph=D.parent/'inputs/h10-independent'/Path(e['graph']).name;pre=D/f'prefix/{i}.pre'
assert sha(pre)==e['prefix_sha']and sha(graph)==e['graph_sha'];base=D/f'out/fib-{i}-{mode}'
if mode=='cert':cmd=[D/'bench/certprobe',graph,pre,'8','5','0','30'];words=None
else:
 assert mode in '0123' and len(mode)==1;words=base.with_suffix('.words');cmd=[D/'bench/fiberprobe',graph,pre,'8','5',mode,'30',words,'19571421']
csv=base.with_suffix('.csv');tim=base.with_suffix('.tim')
with csv.open('wb')as out,tim.open('wb')as err:subprocess.run(list(map(str,cmd)),stdout=out,stderr=err,timeout=150,check=True)
q=dict(id=i,mode=mode,cmd=[Path(cmd[0]).name,*map(str,cmd[3:])],graph_sha=sha(graph),prefix_sha=sha(pre),csv_sha=sha(csv),binary_sha=sha(Path(cmd[0])))
if words:q['words_sha']=sha(words)
(D/f'raw/fib_{i}_{mode}.json').write_text(json.dumps(q,indent=2)+'\n')
