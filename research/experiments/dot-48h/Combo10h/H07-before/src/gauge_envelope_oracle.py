"""Independent true-score checks for covering affine tangent certificates."""
from pathlib import Path
import subprocess,math,itertools,random,json,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
P=Path('evidence/gauge-envelope-proof');P.mkdir(exist_ok=True,parents=True)
code=Path('src/cycle_mincut_oracle.py').read_text().split('record=[]',1)[0]
ns={};exec(code.replace("Path('evidence/cyclecut-proof')","Path('evidence/gauge-envelope-proof')").replace('485014018','736558311'),ns)
word=ns['word']
def certify(f,I,a,b):
 z=subprocess.run(['bin/gaugeenvelope-replay'],input=f.read_text()+word(a)+'\n'+word(b)+'\n',text=True,capture_output=True,timeout=7,check=True)
 q=I.judge(z.stdout.encode());assert q['valid']
 fields=z.stderr.splitlines()[0].split()[1:];stat=dict(zip(fields[::2],fields[1::2]))
 return q,bool(int(z.stderr.splitlines()[-1].split()[-1])),stat,z.stderr.strip()
data=[]
for i in range(280):
 f,I,a,b=ns['generated'](3+i%8)if i%3 else ns['planted'](3+i%8)[:4]
 z,t,stats,trace=certify(f,I,a,b)
 words=[I.judge(word(q).encode())for q in ns['rotatewords'](a,b)]
 opt=max(x['score']for x in words if x['valid'])
 delta=math.log(opt/z['score'])
 assert delta>=-3e-10
 bound=float(stats['gap'])
 if int(stats['exactProj']):assert bound+1e-8>=delta,(i,opt,z,t,bound,trace)
 if t:assert delta<2e-9,(i,opt,z,t,bound,trace)
 data.append(dict(i=i,verified=bool(int(stats['exactProj'])),certificate=t,all_words=len(words),optimum=opt,observed=z['score'],trace=trace))
f=Path('evidence/cyclecut-proof/wide.in');I=Instance(f)
a,b=[list(map(int,x.split()))for x in (f.parent/'wide.parents').read_text().splitlines()]
z,t,h,trace=certify(f,I,a,b);assert t and z['score']==I.judge((f.parent/'wide.optimal').read_bytes())['score'],(z,t,h)
summary=dict(small=dict(graphs=len(data),enumerated=sum(q['all_words']for q in data),has_upper=sum(q['verified']for q in data),certified_true_optimal=sum(q['certificate']for q in data)),wide=dict(n=480,variables=240,certified=t,result=z,trace=trace))
(P/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
(P/'small.jsonl').write_text('\n'.join(map(json.dumps,data))+'\n')
print(json.dumps(summary),flush=True)
